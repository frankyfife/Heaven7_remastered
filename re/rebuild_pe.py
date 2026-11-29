"""Rebuild a clean, runnable PE from the output of unpack_upx.py.

Uses the original PE header + section table that UPX keeps at the end of its
payload, the decompressed section contents, and a freshly written import
directory (UPX discards the original one and keeps only a name list).

Usage: py -3 rebuild_pe.py <packed.exe> <out_dir_of_unpack> <unpacked.exe> [host.dll]

With a host DLL name given, the DirectDraw/DirectSound/USER32/WINMM imports are
bound to that DLL instead (see host/h7host.c), KERNEL32 stays as it is.
"""
import json
import os
import struct
import sys


# Imports that can be served by the host DLL instead of the system DLLs.
HOSTED_DLLS = {"DDRAW.DLL", "DSOUND.DLL", "USER32.DLL", "WINMM.DLL"}
ORDINAL_NAMES = {("DSOUND.DLL", 1): "DirectSoundCreate"}


def redirect_to_host(meta, host_dll):
    """Point the DirectDraw/DirectSound/USER32/WINMM imports at host_dll."""
    for d in meta["imports"]:
        key = d["dll"].upper()
        if key not in HOSTED_DLLS:
            continue
        for f in d["funcs"]:
            if "ordinal" in f:
                f["name"] = ORDINAL_NAMES[(key, f.pop("ordinal"))]
        d["dll"] = host_dll


def main(packed, work, dst, host_dll=None):
    raw = open(packed, "rb").read()
    meta = json.load(open(os.path.join(work, "unpack_meta.json")))
    if host_dll:
        redirect_to_host(meta, host_dll)
    image = bytearray(open(os.path.join(work, "image_dump.bin"), "rb").read())
    payload = open(os.path.join(work, "upx_payload.bin"), "rb").read()
    base = meta["image_base"]

    hdr = bytearray(payload[meta["extrainfo"]:])
    nsec, = struct.unpack_from("<H", hdr, 6)
    optsz, = struct.unpack_from("<H", hdr, 20)
    opt = 24
    sec_off = opt + optsz
    hdr = hdr[:sec_off + 40 * nsec]
    size_of_headers, = struct.unpack_from("<I", hdr, opt + 60)
    imp_rva, imp_size = struct.unpack_from("<II", hdr, opt + 96 + 8 * 1)
    iat_rva, iat_size = struct.unpack_from("<II", hdr, opt + 96 + 8 * 12)

    sections = []
    for i in range(nsec):
        o = sec_off + 40 * i
        name = bytes(hdr[o:o + 8]).rstrip(b"\0").decode()
        vsize, va, rsize, rptr = struct.unpack_from("<IIII", hdr, o + 8)
        sections.append((name, vsize, va, rsize, rptr))

    # ---- rebuild imports in place (.rdata has plenty of slack) --------------
    rdata = next(s for s in sections if s[2] <= imp_rva < s[2] + s[3])
    rdata_end = rdata[2] + rdata[3]
    ndll = len(meta["imports"])
    cur = imp_rva + 20 * (ndll + 1)                 # strings go behind the descriptors
    for k in range(imp_rva, rdata_end):             # clear old leftovers
        image[k] = 0
    desc = imp_rva
    for d in meta["imports"]:
        first_iat = d["funcs"][0]["iat"] - base
        name_rva = cur
        nm = d["dll"].encode() + b"\0"
        image[cur:cur + len(nm)] = nm
        cur += len(nm) + (len(nm) & 1)
        for f in d["funcs"]:
            slot = f["iat"] - base
            if "name" in f:
                ent = b"\0\0" + f["name"].encode() + b"\0"
                ent += b"\0" * (len(ent) & 1)
                image[cur:cur + len(ent)] = ent
                struct.pack_into("<I", image, slot, cur)
                cur += len(ent)
            else:
                struct.pack_into("<I", image, slot, 0x80000000 | f["ordinal"])
        struct.pack_into("<I", image, d["funcs"][-1]["iat"] - base + 4, 0)
        # OriginalFirstThunk=0, TimeDateStamp=0, ForwarderChain=0, Name, FirstThunk
        struct.pack_into("<IIIII", image, desc, 0, 0, 0, name_rva, first_iat)
        desc += 20
    struct.pack_into("<IIIII", image, desc, 0, 0, 0, 0, 0)
    assert cur <= rdata_end, "import strings do not fit into .rdata"

    # .rdata must be writable while the loader binds an IAT without lookup
    # tables on some Windows versions; keep original flags, the loader handles it.

    # ---- assemble file ------------------------------------------------------
    pe_off = struct.unpack_from("<I", raw, 0x3C)[0]
    out = bytearray(size_of_headers)
    out[:pe_off] = raw[:pe_off]
    out[pe_off:pe_off + len(hdr)] = hdr
    for name, vsize, va, rsize, rptr in sections:
        if len(out) < rptr + rsize:
            out.extend(b"\0" * (rptr + rsize - len(out)))
        out[rptr:rptr + rsize] = image[va:va + rsize]
    open(dst, "wb").write(out)
    print(f"wrote {dst} ({len(out)} bytes), OEP 0x{meta['oep']:08X}")
    for s in sections:
        print("  %-8s va 0x%05X vsize 0x%05X raw 0x%05X @0x%05X" % (s[0], s[2], s[1], s[3], s[4]))


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4] if len(sys.argv) > 4 else None)
