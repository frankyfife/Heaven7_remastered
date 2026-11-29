"""Unpack HEAVEN7W.EXE (UPX 1.01, NRV2B, filter 0x26) without external tools.

The original UPX stub is run inside the Unicorn CPU emulator up to the point
where it would start resolving imports.  The decompressed image is then
written out as a memory dump plus the import list UPX recorded.

Usage: py -3 unpack_upx.py <packed.exe> <out_dir>
"""
import json
import os
import struct
import sys
import zlib

import pefile
from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
from unicorn.x86_const import UC_X86_REG_ESP, UC_X86_REG_ESI, UC_X86_REG_EDI


def main(src, out_dir):
    raw = open(src, "rb").read()
    pe = pefile.PE(data=raw)
    base = pe.OPTIONAL_HEADER.ImageBase
    size = (pe.OPTIONAL_HEADER.SizeOfImage + 0xFFF) & ~0xFFF
    ep = base + pe.OPTIONAL_HEADER.AddressOfEntryPoint

    # UPX pack header sits right before the first section's raw data.
    ph = raw.index(b"UPX!")
    ver, fmt, method, level = raw[ph + 4:ph + 8]
    u_adler, c_adler, u_len, c_len, u_file_size = struct.unpack_from("<5I", raw, ph + 8)
    filt, cto = raw[ph + 28], raw[ph + 29]
    print(f"UPX header: ver={ver} fmt={fmt} method={method} level={level} "
          f"u_len=0x{u_len:X} c_len=0x{c_len:X} u_file_size=0x{u_file_size:X} "
          f"filter=0x{filt:02X} cto=0x{cto:02X}")

    uc = Uc(UC_ARCH_X86, UC_MODE_32)
    uc.mem_map(base, size)
    uc.mem_write(base, raw[:pe.OPTIONAL_HEADER.SizeOfHeaders])
    for s in pe.sections:
        data = s.get_data()
        if data:
            uc.mem_write(base + s.VirtualAddress, data)
    stack = 0x00100000
    uc.mem_map(stack, 0x10000)
    uc.reg_write(UC_X86_REG_ESP, stack + 0x8000)

    # Locate stub landmarks by byte pattern instead of hard-coded addresses.
    stub_rva = pe.OPTIONAL_HEADER.AddressOfEntryPoint
    stub = bytes(uc.mem_read(base + stub_rva, 0x200))
    pop_esi = stub.index(b"\x5E\x89\xF7\xB9")          # pop esi; mov edi,esi; mov ecx,n
    imp_lea = stub.index(b"\x8D\xBE", pop_esi)         # lea edi,[esi+imports]
    jmp_oep = stub.index(b"\x61\xE9", imp_lea)         # popad; jmp OEP
    va_pop = ep + pop_esi
    va_imp = ep + imp_lea
    oep = (ep + jmp_oep + 6 + struct.unpack_from("<i", stub, jmp_oep + 2)[0]) & 0xFFFFFFFF
    imp_off = struct.unpack_from("<I", stub, imp_lea + 2)[0]
    # lea eax,[eax+esi+dllnames]  -> 8D 84 30 imm32
    k = stub.index(b"\x8D\x84\x30", imp_lea)
    dllname_off = struct.unpack_from("<I", stub, k + 3)[0]

    uc.emu_start(ep, va_pop)
    load = uc.reg_read(UC_X86_REG_EDI) - u_len            # edi = end of output
    out = bytes(uc.mem_read(load, u_len))
    ok = (zlib.adler32(out) & 0xFFFFFFFF) == u_adler
    print(f"decompressed 0x{u_len:X} bytes to 0x{load:08X}, adler32 {'OK' if ok else 'MISMATCH'}")
    if not ok:
        raise SystemExit("decompression checksum mismatch")

    uc.emu_start(va_pop, va_imp)                           # undo the E8/E9 filter
    esi = uc.reg_read(UC_X86_REG_ESI)
    assert esi == load
    image = bytes(uc.mem_read(base, size))

    # ---- UPX import records -------------------------------------------------
    imports = []
    p = load + imp_off
    rd = lambda a, n: bytes(uc.mem_read(a, n))
    cstr = lambda a: rd(a, 256).split(b"\0")[0].decode("latin1")
    while True:
        name_rel, iat_rel = struct.unpack("<II", rd(p, 8))
        if name_rel == 0:
            break
        dll = cstr(load + dllname_off + name_rel)
        iat = load + iat_rel
        p += 8
        funcs = []
        while True:
            tag = rd(p, 1)[0]
            p += 1
            if tag == 0:
                break
            if tag & 0x80:
                funcs.append({"iat": iat, "ordinal": struct.unpack("<H", rd(p, 2))[0]})
                p += 2
            else:
                n = cstr(p)
                funcs.append({"iat": iat, "name": n})
                p += len(n) + 1
            iat += 4
        imports.append({"dll": dll, "funcs": funcs})

    # ---- original PE header that UPX stashed behind the data ----------------
    extra = struct.unpack_from("<I", out, u_len - 4)[0]
    print(f"extrainfo at +0x{extra:X} (VA 0x{load + extra:08X}), OEP 0x{oep:08X}")

    os.makedirs(out_dir, exist_ok=True)
    open(os.path.join(out_dir, "image_dump.bin"), "wb").write(image)
    open(os.path.join(out_dir, "upx_payload.bin"), "wb").write(
        bytes(uc.mem_read(load, u_len)))
    meta = {"image_base": base, "size": size, "load": load, "u_len": u_len,
            "oep": oep, "extrainfo": extra, "imports": imports}
    json.dump(meta, open(os.path.join(out_dir, "unpack_meta.json"), "w"), indent=1)
    for d in imports:
        print(f"  {d['dll']}:")
        for f in d["funcs"]:
            print(f"    0x{f['iat']:08X}  {f.get('name', '#%d' % f.get('ordinal', 0))}")


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
