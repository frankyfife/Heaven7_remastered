// Development tool: measures how many frames per second the farm can deliver.
// Nothing is shown or played.
//
//   farmtest <original.exe> <engine dir> <w> <h> <workers> <content fps> <seek s> <seconds> [dump dir] [dump every]
//
// Frames are consumed in order as soon as they are ready ("as fast as possible"),
// so the result is the farm's throughput, not a real-time playback.
#include "common.h"
#include "farm.h"
#include "unpack.h"

#include <cstdio>

int wmain(int argc, wchar_t** argv)
{
    if (argc < 9) {
        fwprintf(stderr, L"usage: farmtest <original.exe> <engine dir> <w> <h> <workers> <fps> <seek> <seconds> [dump dir] [every]\n");
        return 2;
    }
    const std::wstring original = argv[1], dir = argv[2];
    const int w = _wtoi(argv[3]), h = _wtoi(argv[4]), workers = _wtoi(argv[5]);
    const double fps = _wtof(argv[6]), seek = _wtof(argv[7]), seconds = _wtof(argv[8]);
    const std::wstring dumpDir = argc > 9 ? argv[9] : L"";
    const int dumpEvery = argc > 10 ? _wtoi(argv[10]) : 0;
    const int rt = argc > 11 ? _wtoi(argv[11]) : 0;
    const int rtLight = argc > 12 ? _wtoi(argv[12]) : 0;
    const int rtSpp = argc > 13 ? _wtoi(argv[13]) : 0;

    LogOpen(dir + L"\\farmtest.log");
    std::wstring err;
    const std::wstring engine = dir + L"\\h7engine.exe";
    if (!BuildEngineExe(original, engine, "h7host.dll", err)) {
        fwprintf(stderr, L"unpack failed: %s\n", err.c_str());
        return 1;
    }

    Farm farm;
    Farm::Config cfg;
    cfg.engineExe = engine;
    cfg.logDir = dir;
    cfg.width = w;
    cfg.height = h;
    cfg.workers = workers;
    cfg.slots = 3;
    cfg.rt = rt;
    cfg.rtLight = rtLight;
    cfg.rtSpp = rtSpp > 0 ? rtSpp : 0;       // negative: real-time path tracing with that many rays
    cfg.rtPt = rtSpp < 0 ? -rtSpp : 0;
    const double tStart = QpcSeconds();
    if (!farm.Start(cfg, err)) { fwprintf(stderr, L"farm start failed: %s\n", err.c_str()); return 1; }
    if (!farm.WaitReady(240.0)) { fwprintf(stderr, L"workers did not get ready\n"); return 1; }
    const double tReady = QpcSeconds();

    const uint32_t total = (uint32_t)(seconds * fps);
    const uint32_t ahead = (uint32_t)(workers * 2);
    uint32_t next = 0, consumed = 0;
    FILE* hashFile = dumpDir.empty() ? nullptr : _wfopen((dumpDir + L"\\hashes.txt").c_str(), L"w");
    const double t0 = QpcSeconds();
    double lastReport = t0;
    while (consumed < total) {
        while (next < total && next < consumed + ahead) {
            farm.Publish(seek + next / fps);
            next++;
        }
        Farm::State st = farm.FrameState(consumed);
        if (st == Farm::Ready || st == Farm::Failed) {
            if (st == Farm::Ready && hashFile) {
                uint64_t hsh = 1469598103934665603ULL;
                const uint32_t* q = (const uint32_t*)farm.FramePixels(consumed);
                for (size_t i = 0, n = (size_t)w * h; i < n; i++) hsh = (hsh ^ (q[i] & 0xFFFFFF)) * 1099511628211ULL;
                fprintf(hashFile, "%u %016llx\n", consumed, (unsigned long long)hsh);
            }
            if (st == Farm::Ready && dumpEvery > 0 && consumed % dumpEvery == 0 && !dumpDir.empty()) {
                wchar_t name[64];
                swprintf(name, 64, L"\\farm_%05u.bmp", consumed);
                WriteBmp32(dumpDir + name, farm.FramePixels(consumed), w, h, w * 4);
            }
            consumed++;
            farm.RetireBelow(consumed);
        } else {
            Sleep(0);
            if (farm.GetStats().ended) { fwprintf(stderr, L"a worker ended early\n"); break; }
        }
        if (QpcSeconds() - lastReport > 30.0) { lastReport = QpcSeconds(); fwprintf(stderr, L"  %u / %u\n", consumed, total); }
    }
    if (hashFile) fclose(hashFile);
    const double dt = QpcSeconds() - t0;
    Farm::Stats s = farm.GetStats();
    wprintf(L"size=%dx%d workers=%d frames=%u time=%.2fs throughput=%.1f fps  render_ms=%.1f step_ms=%.1f failed=%u startup=%.2fs\n",
            w, h, workers, consumed, dt, consumed / dt, s.renderMsAvg, s.stepMsAvg, s.failed, tReady - tStart);
    farm.Stop();
    return 0;
}
