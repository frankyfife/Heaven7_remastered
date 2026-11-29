#include "unpack.h"

#include "common.h"

#include <bcrypt.h>
#include <cstring>

#pragma comment(lib, "bcrypt.lib")

namespace {

// SHA-256 of the final Windows version of Heaven Seven (HEAVEN7W.EXE, 65536 bytes).
// All engine addresses used by h7host.dll belong to exactly this build.
const uint8_t kOriginalSha256[32] = {
    0x31, 0x71, 0xD7, 0xBB, 0xE7, 0xFA, 0xF7, 0x0D, 0x5F, 0x3A, 0x6F, 0x6E, 0x24, 0x29, 0x2E, 0x33,
    0xA5, 0x00, 0x73, 0x16, 0x15, 0x67, 0x34, 0xA6, 0x3B, 0x42, 0xCD, 0xF2, 0xF8, 0x80, 0x54, 0x53};

uint32_t Rd32(const uint8_t* p) { uint32_t v; memcpy(&v, p, 4); return v; }
uint16_t Rd16(const uint8_t* p) { uint16_t v; memcpy(&v, p, 2); return v; }
void Wr32(uint8_t* p, uint32_t v) { memcpy(p, &v, 4); }

bool Sha256(const std::vector<uint8_t>& data, uint8_t out[32])
{
    BCRYPT_ALG_HANDLE alg = nullptr;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) != 0) return false;
    bool ok = BCryptHash(alg, nullptr, 0, (PUCHAR)data.data(), (ULONG)data.size(), out, 32) == 0;
    BCryptCloseAlgorithmProvider(alg, 0);
    return ok;
}

uint32_t Adler32(const uint8_t* p, size_t n)
{
    uint32_t a = 1, b = 0;
    while (n) {
        size_t k = n < 5552 ? n : 5552;
        n -= k;
        while (k--) { a += *p++; b += a; }
        a %= 65521;
        b %= 65521;
    }
    return (b << 16) | a;
}

// UCL NRV2B decompression, little-endian 32-bit bit buffer (UPX method 2).
bool Nrv2bDecompress(const uint8_t* src, size_t srcLen, uint8_t* dst, size_t dstLen)
{
    size_t ip = 0, op = 0;
    uint32_t bb = 0;
    int bc = 0;
    uint32_t lastOff = 1;
    bool fail = false;
    auto bit = [&]() -> uint32_t {
        if (bc == 0) {
            if (ip + 4 > srcLen) { fail = true; return 0; }
            bb = Rd32(src + ip);
            ip += 4;
            bc = 32;
        }
        return (bb >> --bc) & 1;
    };
    for (;;) {
        while (bit()) {
            if (fail || ip >= srcLen || op >= dstLen) return false;
            dst[op++] = src[ip++];
        }
        if (fail) return false;
        uint32_t off = 1;
        do {
            off = off * 2 + bit();
            if (fail || off > 0x00FFFFFFu + 3) return false;
        } while (!bit());
        if (off == 2) {
            off = lastOff;
        } else {
            if (ip >= srcLen) return false;
            off = (off - 3) * 256 + src[ip++];
            if (off == 0xFFFFFFFFu) break;               // end of stream
            lastOff = ++off;
        }
        uint32_t len = bit();
        len = len * 2 + bit();
        if (len == 0) {
            len = 1;
            do {
                len = len * 2 + bit();
                if (fail || len >= dstLen) return false;
            } while (!bit());
            len += 2;
        }
        len += (off > 0xD00) ? 1 : 0;
        if (fail || off > op || op + len + 1 > dstLen) return false;
        const uint8_t* m = dst + op - off;
        dst[op++] = *m++;
        do dst[op++] = *m++; while (--len > 0);
    }
    return !fail && op == dstLen;
}

size_t Find(const std::vector<uint8_t>& hay, size_t from, size_t to, const char* needle, size_t n)
{
    if (to > hay.size()) to = hay.size();
    for (size_t i = from; i + n <= to; i++)
        if (memcmp(hay.data() + i, needle, n) == 0) return i;
    return (size_t)-1;
}

struct ImportFn { uint32_t iatRva; std::string name; uint32_t ordinal; };
struct ImportDll { std::string dll; std::vector<ImportFn> fns; };

bool IsHostedDll(const std::string& dll)
{
    return !_stricmp(dll.c_str(), "DDRAW.dll") || !_stricmp(dll.c_str(), "DSOUND.dll") ||
           !_stricmp(dll.c_str(), "USER32.dll") || !_stricmp(dll.c_str(), "WINMM.dll");
}

} // namespace

bool BuildEngineExe(const std::wstring& originalExe, const std::wstring& engineExe,
                    const char* hostDllName, std::wstring& error)
{
    std::vector<uint8_t> raw;
    if (!ReadFileAll(originalExe, raw)) {
        error = L"The original file HEAVEN7W.EXE was not found:\n" + originalExe;
        return false;
    }
    uint8_t sha[32];
    if (!Sha256(raw, sha) || memcmp(sha, kOriginalSha256, 32) != 0) {
        error = L"HEAVEN7W.EXE is not the expected final version (65536 bytes, May 2000).\n"
                L"The remaster only works with exactly this file.";
        return false;
    }

    // ---- packed PE ----------------------------------------------------------
    const uint32_t peOff = Rd32(&raw[0x3C]);
    const uint8_t* pe = &raw[peOff];
    const int nsec = Rd16(pe + 6);
    const int optSize = Rd16(pe + 20);
    const uint32_t entryRva = Rd32(pe + 24 + 16);
    const uint32_t imageBase = Rd32(pe + 24 + 28);
    const uint32_t sizeOfImage = (Rd32(pe + 24 + 56) + 0xFFF) & ~0xFFFu;
    const uint32_t sizeOfHeaders = Rd32(pe + 24 + 60);

    std::vector<uint8_t> image(sizeOfImage, 0);           // the image as the loader would map it
    memcpy(image.data(), raw.data(), sizeOfHeaders);
    for (int i = 0; i < nsec; i++) {
        const uint8_t* s = pe + 24 + optSize + 40 * i;
        uint32_t va = Rd32(s + 12), rawSize = Rd32(s + 16), rawPtr = Rd32(s + 20);
        if (rawSize && rawPtr + rawSize <= raw.size() && va + rawSize <= image.size())
            memcpy(&image[va], &raw[rawPtr], rawSize);
    }

    // ---- UPX pack header + decompressor stub --------------------------------
    size_t ph = Find(raw, 0, 0x1000, "UPX!", 4);
    if (ph == (size_t)-1 || raw[ph + 6] != 2 /* NRV2B_LE32 */) {
        error = L"Unexpected packer format in HEAVEN7W.EXE.";
        return false;
    }
    const uint32_t uAdler = Rd32(&raw[ph + 8]);
    const uint32_t uLen = Rd32(&raw[ph + 16]);
    const uint32_t cLen = Rd32(&raw[ph + 20]);
    const uint8_t filter = raw[ph + 28], cto = raw[ph + 29];

    // stub: pushad / mov esi, src / lea edi, [esi+disp] ...
    const uint8_t* stub = &image[entryRva];
    if (stub[0] != 0x60 || stub[1] != 0xBE || stub[6] != 0x8D || stub[7] != 0xBE) {
        error = L"Unexpected unpacker code in HEAVEN7W.EXE.";
        return false;
    }
    const uint32_t srcRva = Rd32(stub + 2) - imageBase;
    const uint32_t loadRva = srcRva + Rd32(stub + 8);       // where the payload ends up
    if (srcRva + cLen > image.size() || loadRva + uLen > image.size()) {
        error = L"Damaged HEAVEN7W.EXE (sizes).";
        return false;
    }

    std::vector<uint8_t> payload(uLen);
    if (!Nrv2bDecompress(&image[srcRva], cLen, payload.data(), uLen) ||
        Adler32(payload.data(), uLen) != uAdler) {
        error = L"HEAVEN7W.EXE could not be unpacked (checksum mismatch).";
        return false;
    }

    std::vector<uint8_t> stubBytes(stub, stub + 0x180);
    size_t popEsi = Find(stubBytes, 0, stubBytes.size(), "\x5E\x89\xF7\xB9", 4);
    size_t impLea = popEsi == (size_t)-1 ? popEsi : Find(stubBytes, popEsi + 8, stubBytes.size(), "\x8D\xBE", 2);
    size_t nameLea = impLea == (size_t)-1 ? impLea : Find(stubBytes, impLea, stubBytes.size(), "\x8D\x84\x30", 3);
    if (popEsi == (size_t)-1 || impLea == (size_t)-1 || nameLea == (size_t)-1) {
        error = L"Unexpected unpacker code in HEAVEN7W.EXE.";
        return false;
    }
    uint32_t fixups = Rd32(&stubBytes[popEsi + 4]);
    const uint32_t impOff = Rd32(&stubBytes[impLea + 2]);
    const uint32_t dllNameOff = Rd32(&stubBytes[nameLea + 3]);

    // ---- undo the call/jmp filter (UPX filter 0x26) ---------------------------
    if (filter == 0x26 && fixups) {
        uint8_t* b = payload.data();
        size_t i = 0;
        uint8_t al = (uint8_t)(b[i++] - 0xE8);
        for (;;) {
            while (!(al <= 1 && b[i] == cto)) {
                if (i + 5 >= uLen) { error = L"Damaged HEAVEN7W.EXE (filter)."; return false; }
                al = (uint8_t)(b[i++] - 0xE8);
            }
            uint32_t v = ((uint32_t)b[i + 1] << 16) | ((uint32_t)b[i + 2] << 8) | b[i + 3];
            uint8_t next = (uint8_t)(b[i + 4] - 0xE8);
            Wr32(b + i, v - (uint32_t)i);
            i += 5;
            al = next;
            if (--fixups == 0) break;
        }
    } else if (filter != 0) {
        error = L"Unexpected filter in HEAVEN7W.EXE.";
        return false;
    }
    memcpy(&image[loadRva], payload.data(), uLen);

    // ---- import list as recorded by UPX ---------------------------------------
    std::vector<ImportDll> imports;
    for (size_t p = loadRva + impOff;;) {
        if (p + 8 > image.size()) { error = L"Damaged import list."; return false; }
        uint32_t nameRel = Rd32(&image[p]), iatRel = Rd32(&image[p + 4]);
        if (nameRel == 0) break;
        ImportDll d;
        d.dll = (const char*)&image[loadRva + dllNameOff + nameRel];
        uint32_t iat = loadRva + iatRel;
        p += 8;
        for (;;) {
            uint8_t tag = image[p++];
            if (tag == 0) break;
            ImportFn f = {iat, "", 0};
            if (tag & 0x80) {
                f.ordinal = Rd16(&image[p]);
                p += 2;
            } else {
                f.name = (const char*)&image[p];
                p += f.name.size() + 1;
            }
            d.fns.push_back(f);
            iat += 4;
        }
        imports.push_back(d);
    }

    // ---- original PE header (UPX keeps it behind the data) ---------------------
    const uint32_t extra = Rd32(&payload[uLen - 4]);
    if (extra + 24 > uLen || memcmp(&payload[extra], "PE\0\0", 4) != 0) {
        error = L"Original program header not found.";
        return false;
    }
    const uint8_t* oh = &payload[extra];
    const int onsec = Rd16(oh + 6);
    const int oopt = Rd16(oh + 20);
    const size_t hdrLen = 24 + (size_t)oopt + 40 * (size_t)onsec;
    if (oopt < 0xE0 || extra + hdrLen > uLen) {
        error = L"Original program header is incomplete.";
        return false;
    }
    const uint32_t oHeaders = Rd32(oh + 24 + 60);
    const uint32_t impRva = Rd32(oh + 24 + 96 + 8 * 1);

    struct Sec { uint32_t vsize, va, rawSize, rawPtr; };
    std::vector<Sec> secs;
    for (int i = 0; i < onsec; i++) {
        const uint8_t* s = oh + 24 + oopt + 40 * i;
        secs.push_back({Rd32(s + 8), Rd32(s + 12), Rd32(s + 16), Rd32(s + 20)});
    }
    uint32_t rdataEnd = 0;
    for (const Sec& s : secs)
        if (s.va <= impRva && impRva < s.va + s.rawSize) rdataEnd = s.va + s.rawSize;
    if (!rdataEnd) { error = L"Import section not found."; return false; }

    // ---- write a fresh import directory into .rdata -----------------------------
    for (ImportDll& d : imports) {
        if (!IsHostedDll(d.dll)) continue;
        for (ImportFn& f : d.fns)
            if (f.name.empty() && !_stricmp(d.dll.c_str(), "DSOUND.dll") && f.ordinal == 1)
                f.name = "DirectSoundCreate";
        d.dll = hostDllName;
    }
    memset(&image[impRva], 0, rdataEnd - impRva);
    uint32_t cur = impRva + 20 * (uint32_t)(imports.size() + 1);
    uint32_t desc = impRva;
    auto put = [&](const std::string& s, bool hint) -> uint32_t {
        uint32_t at = cur;
        size_t n = (hint ? 2 : 0) + s.size() + 1;
        if (cur + n + 1 > rdataEnd) return 0;
        memcpy(&image[cur + (hint ? 2 : 0)], s.c_str(), s.size() + 1);
        cur += (uint32_t)(n + (n & 1));
        return at;
    };
    for (const ImportDll& d : imports) {
        uint32_t nameRva = put(d.dll, false);
        if (!nameRva) { error = L"Import table does not match."; return false; }
        for (const ImportFn& f : d.fns) {
            if (!f.name.empty()) {
                uint32_t at = put(f.name, true);
                if (!at) { error = L"Import table does not match."; return false; }
                Wr32(&image[f.iatRva], at);
            } else {
                Wr32(&image[f.iatRva], 0x80000000u | f.ordinal);
            }
        }
        Wr32(&image[d.fns.back().iatRva + 4], 0);
        Wr32(&image[desc + 12], nameRva);              // Name
        Wr32(&image[desc + 16], d.fns.front().iatRva); // FirstThunk
        desc += 20;
    }

    // ---- assemble the file --------------------------------------------------------
    std::vector<uint8_t> out(oHeaders, 0);
    memcpy(out.data(), raw.data(), peOff);
    memcpy(&out[peOff], oh, hdrLen);
    for (const Sec& s : secs) {
        if (out.size() < (size_t)s.rawPtr + s.rawSize) out.resize((size_t)s.rawPtr + s.rawSize, 0);
        memcpy(&out[s.rawPtr], &image[s.va], s.rawSize);
    }
    if (!WriteFileAll(engineExe, out.data(), out.size())) {
        error = L"The engine file could not be written:\n" + engineExe;
        return false;
    }
    return true;
}
