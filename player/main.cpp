// Heaven Seven Remaster - launcher and real-time player.
//
// The original engine (unpacked from HEAVEN7W.EXE at start-up) runs in several
// hidden worker processes; this program schedules the frames, shows them with
// Direct3D 11 and plays the soundtrack, which is also the master clock.
//
//   Heaven7Remaster.exe                      launcher dialog, then playback
//   Heaven7Remaster.exe --selftest [...]     no window, no sound: runs the whole
//                                            pipeline offscreen and writes a report
#include "audio.h"
#include "common.h"
#include "farm.h"
#include "gfx.h"
#include "resource.h"
#include "unpack.h"

#include <commctrl.h>
#include <dwmapi.h>
#include <dxgi1_6.h>
#include <mmsystem.h>
#include <shellapi.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <thread>

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "shell32.lib")

namespace {

const double kDemoEnd = 167.0;            // the engine's script ends at 167.19 s
const int kAspectW = 160, kAspectH = 88;  // render sizes are multiples of 160 x 88 (20:11)
const wchar_t kHostDll[] = L"h7host.dll";

struct Paths {
    std::wstring base, remaster, cache, original, host, engine, music, musicRemaster, settings;
} g_paths;

struct Settings {
    int fullscreen = 1;
    int resK = 0;        // 0 = fit the screen, otherwise width = 160 * resK
    int rateDiv = 0;     // 0 = automatic, otherwise content rate = refresh / rateDiv
    int aa = 1;          // 0 off, 1 FXAA
    int workers = 0;     // 0 = automatic
    int audio = 2;       // 0 silent, 1 original soundtrack, 2 remaster made by tools\pep_audio.py (if the file is there)
    int glow = 640;      // glow reach as in this original mode width, 0 = untouched engine glow
    int smooth = 1;      // texture smoothing: 0 off, 1 subtle, 2 stronger
    int hdr = 1;         // HDR output (only if the display is in HDR mode): 0 off, 1 subtle, 2 strong
    int rt = 2;          // GPU ray tracer: rays per pixel and axis, 0 = the engine's own tracer (CPU, 8x8 grid)
    int rtLight = 2;     // GPU ray tracer: 0 hard shadows, 1 soft shadows, 2 soft shadows and ambient shading
};

struct PlayConfig {
    int renderW = 1920, renderH = 1056;
    int workers = 8;
    int aa = 1;
    bool audio = true;
    bool audioRemaster = true;             // prefer music_remaster.wav when it exists
    bool fullscreen = true;
    int rateDiv = 1;
    int glowRef = 640;
    int smooth = 1;
    int hdr = 0;
    double hdrWhite = 0, hdrPeak = 0;      // nits; 0 = ask the display
    int rt = 0, rtLight = 0;
    HMONITOR monitor = nullptr;
    // self tests
    bool headless = false;                 // no window at all, offscreen target, timer instead of vsync
    bool hidden = false, mute = false;     // real window and audio device, but invisible and silent
    int outW = 1920, outH = 1080;
    double simHz = 60.0;
    double seek = 0.0, seconds = 0.0;      // seconds == 0: play to the end
    std::wstring dumpPath;
    double dumpAt = -1.0;
};

struct PlayResult {
    uint32_t shown = 0, dropped = 0, late = 0, published = 0, resyncs = 0, presents = 0;
    int slowdown = 1;
    double seconds = 0, renderMs = 0, stepMs = 0, maxLagMs = 0, startupSec = 0, refreshHz = 0;
    double clockCorrMs = 0, audioPos = 0;
    bool audioUsed = false;
    std::wstring error;
};

// ---- environment ---------------------------------------------------------------
void InitPaths(const std::wstring& originalOverride)
{
    g_paths.base = ExeDir();
    g_paths.remaster = g_paths.base + L"\\remaster";
    g_paths.cache = g_paths.remaster + L"\\cache";
    g_paths.original = originalOverride.empty() ? g_paths.base + L"\\HEAVEN7W.EXE" : originalOverride;
    g_paths.host = g_paths.remaster + L"\\" + kHostDll;
    g_paths.engine = g_paths.remaster + L"\\h7engine.exe";
    g_paths.music = g_paths.cache + L"\\music_original.wav";
    g_paths.musicRemaster = g_paths.cache + L"\\music_remaster.wav";   // made by tools\\remaster_audio.py
    g_paths.settings = g_paths.remaster + L"\\settings.ini";
    CreateDirectoryW(g_paths.remaster.c_str(), nullptr);
    CreateDirectoryW(g_paths.cache.c_str(), nullptr);
}

int PhysicalCores()
{
    DWORD len = 0;
    GetLogicalProcessorInformationEx(RelationProcessorCore, nullptr, &len);
    std::vector<uint8_t> buf(len);
    if (!len || !GetLogicalProcessorInformationEx(RelationProcessorCore,
            (PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX)buf.data(), &len)) {
        SYSTEM_INFO si;
        GetSystemInfo(&si);
        return std::max(1, (int)si.dwNumberOfProcessors / 2);
    }
    int cores = 0;
    for (DWORD off = 0; off < len;) {
        auto* info = (PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX)(buf.data() + off);
        if (info->Relationship == RelationProcessorCore) cores++;
        off += info->Size;
    }
    return std::max(1, cores);
}

int AutoWorkers() { return std::clamp(PhysicalCores(), 2, 24); }

double DisplayPeriod()
{
    DWM_TIMING_INFO ti = {};
    ti.cbSize = sizeof ti;
    if (SUCCEEDED(DwmGetCompositionTimingInfo(nullptr, &ti)) && ti.qpcRefreshPeriod) {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        double p = (double)ti.qpcRefreshPeriod / (double)f.QuadPart;
        if (p > 1.0 / 1000 && p < 1.0 / 20) return p;
    }
    DEVMODEW dm = {};
    dm.dmSize = sizeof dm;
    if (EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &dm) && dm.dmDisplayFrequency > 20)
        return 1.0 / dm.dmDisplayFrequency;
    return 1.0 / 60.0;
}

void MonitorSize(HMONITOR mon, int& w, int& h, RECT* rc = nullptr)
{
    MONITORINFO mi = {};
    mi.cbSize = sizeof mi;
    if (!mon) mon = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    GetMonitorInfoW(mon, &mi);
    w = mi.rcMonitor.right - mi.rcMonitor.left;
    h = mi.rcMonitor.bottom - mi.rcMonitor.top;
    if (rc) *rc = mi.rcMonitor;
}

int FitK(int w, int h) { return std::clamp(std::min(w / kAspectW, h / kAspectH), 2, 36); }
int AutoRateDiv(double hz) { int d = 1; while (hz / d > 61.0 && d < 4) d++; return d; }

Settings LoadSettings()
{
    Settings s;
    const wchar_t* f = g_paths.settings.c_str();
    s.fullscreen = GetPrivateProfileIntW(L"player", L"fullscreen", s.fullscreen, f);
    s.resK = GetPrivateProfileIntW(L"player", L"res_k", s.resK, f);
    s.rateDiv = GetPrivateProfileIntW(L"player", L"rate_div", s.rateDiv, f);
    s.aa = GetPrivateProfileIntW(L"player", L"aa", s.aa, f);
    s.workers = GetPrivateProfileIntW(L"player", L"workers", s.workers, f);
    s.audio = GetPrivateProfileIntW(L"player", L"audio_mode", s.audio, f);
    s.glow = GetPrivateProfileIntW(L"player", L"glow", s.glow, f);
    s.smooth = GetPrivateProfileIntW(L"player", L"smooth", s.smooth, f);
    s.hdr = GetPrivateProfileIntW(L"player", L"hdr", s.hdr, f);
    s.rt = (int)GetPrivateProfileIntW(L"player", L"raytracer", s.rt, f);
    if (s.rt != 100 && s.rt != 102 && s.rt != 104 && s.rt != 108) s.rt = std::clamp(s.rt, 0, 4);
    s.rtLight = std::clamp((int)GetPrivateProfileIntW(L"player", L"raytracer_light", s.rtLight, f), 0, 2);
    return s;
}

void SaveSettings(const Settings& s)
{
    const wchar_t* f = g_paths.settings.c_str();
    auto put = [&](const wchar_t* key, int v) {
        WritePrivateProfileStringW(L"player", key, std::to_wstring(v).c_str(), f);
    };
    put(L"fullscreen", s.fullscreen);
    put(L"res_k", s.resK);
    put(L"rate_div", s.rateDiv);
    put(L"aa", s.aa);
    put(L"workers", s.workers);
    put(L"audio_mode", s.audio);
    put(L"glow", s.glow);
    put(L"smooth", s.smooth);
    put(L"hdr", s.hdr);
    put(L"raytracer", s.rt);
    put(L"raytracer_light", s.rtLight);
}

// ---- preparation: engine + soundtrack -------------------------------------------
bool CaptureMusic(std::wstring& error)
{
    const std::wstring tmp = g_paths.music + L".tmp";
    DeleteFileW(tmp.c_str());
    SetEnvironmentVariableW(L"H7_MODE", L"audiocap");
    SetEnvironmentVariableW(L"H7_WAV", tmp.c_str());
    SetEnvironmentVariableW(L"H7_OUT", g_paths.cache.c_str());
    SetEnvironmentVariableW(L"H7_LOGNAME", L"audiocap.log");
    SetEnvironmentVariableW(L"H7_W", L"320");
    SetEnvironmentVariableW(L"H7_H", L"176");
    std::wstring cmd = L"\"" + g_paths.engine + L"\" w 3";
    STARTUPINFOW si = {sizeof si};
    PROCESS_INFORMATION pi = {};
    BOOL ok = CreateProcessW(g_paths.engine.c_str(), &cmd[0], nullptr, nullptr, FALSE, CREATE_NO_WINDOW,
                             nullptr, g_paths.remaster.c_str(), &si, &pi);
    for (const wchar_t* v : {L"H7_MODE", L"H7_WAV", L"H7_OUT", L"H7_LOGNAME", L"H7_W", L"H7_H"})
        SetEnvironmentVariableW(v, nullptr);
    if (!ok) { error = L"The engine could not be started to record the music."; return false; }
    if (WaitForSingleObject(pi.hProcess, 180000) != WAIT_OBJECT_0) TerminateProcess(pi.hProcess, 1);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);

    WIN32_FILE_ATTRIBUTE_DATA fa;
    if (!GetFileAttributesExW(tmp.c_str(), GetFileExInfoStandard, &fa) || fa.nFileSizeLow < 20u * 1000 * 1000) {
        DeleteFileW(tmp.c_str());
        error = L"The original music could not be recorded.";
        return false;
    }
    DeleteFileW(g_paths.music.c_str());
    return MoveFileW(tmp.c_str(), g_paths.music.c_str()) != 0;
}

template <typename StatusFn>
bool Prepare(bool wantAudio, StatusFn status, std::wstring& error)
{
    if (!FileExists(g_paths.host)) {
        error = L"The file remaster\\h7host.dll is missing.";
        return false;
    }
    status(L"Preparing the engine …");
    if (!BuildEngineExe(g_paths.original, g_paths.engine, "h7host.dll", error)) return false;
    if (wantAudio && !FileExists(g_paths.music)) {
        status(L"Recording the original music once (about 15 seconds) …");
        std::wstring audioError;
        if (!CaptureMusic(audioError)) Log("music capture failed: %s", Narrow(audioError).c_str());
    }
    return true;
}

// ---- player window -----------------------------------------------------------------
std::atomic<bool> g_quit{false}, g_pauseToggle{false}, g_resized{false};
int g_resizeW, g_resizeH;
bool g_windowFullscreen;

LRESULT CALLBACK PlayerWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_KEYDOWN:
        if (wp == VK_ESCAPE || wp == 'Q') g_quit = true;
        else if (wp == VK_SPACE && !(lp & (1 << 30))) g_pauseToggle = true;
        return 0;
    case WM_CLOSE:
        g_quit = true;
        return 0;
    case WM_SIZE:
        if (wp != SIZE_MINIMIZED) {
            g_resizeW = LOWORD(lp);
            g_resizeH = HIWORD(lp);
            g_resized = true;
        }
        return 0;
    case WM_SETCURSOR:
        if (g_windowFullscreen && LOWORD(lp) == HTCLIENT) { SetCursor(nullptr); return TRUE; }
        break;
    case WM_ERASEBKGND:
        return 1;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

HWND CreatePlayerWindow(const PlayConfig& pc)
{
    WNDCLASSW wc = {};
    wc.lpfnWndProc = PlayerWndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = L"H7RemasterPlayer";
    RegisterClassW(&wc);

    RECT mon;
    int mw, mh;
    MonitorSize(pc.monitor, mw, mh, &mon);
    g_windowFullscreen = pc.fullscreen;
    HWND hwnd;
    if (pc.fullscreen) {
        hwnd = CreateWindowExW(WS_EX_APPWINDOW, wc.lpszClassName, L"Heaven Seven Remaster", WS_POPUP,
                               mon.left, mon.top, mw, mh, nullptr, nullptr, wc.hInstance, nullptr);
    } else {
        // largest 20:11 client area that fits comfortably on the monitor, at most the render size
        int cw = std::min(pc.renderW, mw * 3 / 4);
        int ch = cw * kAspectH / kAspectW;
        if (ch > mh * 3 / 4) { ch = mh * 3 / 4; cw = ch * kAspectW / kAspectH; }
        RECT r = {0, 0, cw, ch};
        const DWORD style = WS_OVERLAPPEDWINDOW;
        AdjustWindowRectEx(&r, style, FALSE, 0);
        const int ww = r.right - r.left, wh = r.bottom - r.top;
        hwnd = CreateWindowExW(0, wc.lpszClassName, L"Heaven Seven Remaster", style,
                               mon.left + (mw - ww) / 2, mon.top + (mh - wh) / 2, ww, wh,
                               nullptr, nullptr, wc.hInstance, nullptr);
    }
    return hwnd;
}

bool PumpMessages()
{
    MSG msg;
    while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) g_quit = true;
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return !g_quit;
}

// ---- master clock ---------------------------------------------------------------------
// Runs on the performance counter and is gently pulled towards the audio position, whose
// own readings only advance in steps of about 10 ms.
struct Clock {
    double base = 0, qpc0 = 0, corr = 0, frozen = 0;
    bool running = false;
    void Start(double demoTime) { base = demoTime; qpc0 = QpcSeconds(); corr = 0; running = true; }
    double Now() const { return running ? base + (QpcSeconds() - qpc0) + corr : frozen; }
    void Pause() { frozen = Now(); running = false; }
    void Resume() { base = frozen; qpc0 = QpcSeconds(); corr = 0; running = true; }
    void FollowAudio(double audioPos)
    {
        if (!running) return;
        const double raw = base + (QpcSeconds() - qpc0);
        const double want = audioPos + 0.005 - raw;      // +5 ms: middle of the 10 ms step
        corr += (want - corr) * 0.02;
    }
};

// ---- playback -----------------------------------------------------------------------------
bool Play(const PlayConfig& pc, PlayResult& res)
{
    const double tBegin = QpcSeconds();
    Farm farm;
    Farm::Config fc;
    fc.engineExe = g_paths.engine;
    fc.logDir = g_paths.cache;
    fc.width = pc.renderW;
    fc.height = pc.renderH;
    fc.workers = pc.workers;
    fc.glowRef = pc.glowRef;
    fc.rt = pc.rt >= 100 ? 1 : pc.rt;
    fc.rtPt = pc.rt == 100 ? 8 : pc.rt > 100 ? pc.rt - 100 : 0;      // 100: automatic, up to 8 rays
    fc.rtPtAuto = pc.rt == 100;
    fc.rtLight = pc.rtLight;
    fc.slots = ((double)pc.renderW * pc.renderH > 14e6) ? 2 : 3;
    if (!farm.Start(fc, res.error)) return false;

    HWND hwnd = nullptr;
    Gfx gfx;
    double refresh = 1.0 / pc.simHz;
    {
        Gfx::Hdr h;
        h.mode = pc.hdr;
        h.whiteNits = (float)pc.hdrWhite;
        h.peakNits = (float)pc.hdrPeak;
        gfx.SetHdr(h);
    }
    if (pc.headless) {
        if (!gfx.InitOffscreen(pc.outW, pc.outH, res.error)) return false;
    } else {
        hwnd = CreatePlayerWindow(pc);
        if (!hwnd) { res.error = L"The window could not be created."; return false; }
        if (!gfx.InitWindow(hwnd, res.error)) { DestroyWindow(hwnd); return false; }
        if (!pc.hidden) {
            ShowWindow(hwnd, SW_SHOW);
            SetForegroundWindow(hwnd);
        }
        refresh = DisplayPeriod();
        SetThreadExecutionState(ES_CONTINUOUS | ES_DISPLAY_REQUIRED | ES_SYSTEM_REQUIRED);
    }
    res.refreshHz = 1.0 / refresh;
    if (!gfx.SetSource(pc.renderW, pc.renderH)) { res.error = L"The frame texture could not be created."; return false; }

    // show a black frame while the workers precalculate
    const Gfx::Aa aa = pc.aa ? Gfx::AaFxaa : Gfx::AaOff;
    gfx.Draw(aa, pc.smooth);
    gfx.Present(1);
    for (double t0 = QpcSeconds(); !farm.WaitReady(0.05);) {
        if (!pc.headless && !PumpMessages()) { farm.Stop(); DestroyWindow(hwnd); return true; }
        if (QpcSeconds() - t0 > 240.0 || farm.GetStats().ended) {
            res.error = L"The engine processes did not start (see remaster\\cache\\worker0.log).";
            if (hwnd) DestroyWindow(hwnd);
            return false;
        }
    }

    Audio audio;
    const bool useRemaster = pc.audioRemaster && FileExists(g_paths.musicRemaster);
    const bool haveAudio = pc.audio && !pc.headless &&
                           ((useRemaster && audio.Load(g_paths.musicRemaster)) || audio.Load(g_paths.music));
    if (haveAudio) Log("audio: %s", useRemaster ? "remaster" : "original");
    if (pc.mute) audio.SetVolume(0.0f);
    res.audioUsed = haveAudio;
    Log("play: render %dx%d, out %dx%d, %.3f Hz, div %d, workers %d, audio %d", pc.renderW, pc.renderH,
        gfx.OutW(), gfx.OutH(), 1.0 / refresh, pc.rateDiv, pc.workers, (int)haveAudio);

    const double P0 = refresh * pc.rateDiv;                // content frame period at full rate
    const double tEnd = pc.seconds > 0 ? std::min(kDemoEnd, pc.seek + pc.seconds) : kDemoEnd;
    const int64_t ahead = std::min<int64_t>(std::max<int64_t>(6, pc.workers + pc.workers / 2 + 2),
                                            (int64_t)pc.workers * (fc.slots - 1));
    int slow = 1;                                          // 2 = every frame shown twice, ...
    double period = P0, errFilt = 0;
    double lastT = pc.seek - P0;
    int64_t disp = -1;
    bool finishedPublishing = false;

    auto publishMore = [&] {
        while ((int64_t)farm.Published() - (disp + 1) < ahead) {
            const double t = lastT + period;
            if (t >= tEnd || farm.Published() >= H7_TIMELINE_CAP - 1) { finishedPublishing = true; break; }
            lastT = t;
            farm.Publish(t);
        }
    };

    // pre-roll: let the farm get ahead before the clock starts
    publishMore();
    for (double t0 = QpcSeconds();;) {
        if (!pc.headless && !PumpMessages()) break;
        const Farm::Stats s = farm.GetStats();
        const uint32_t need = std::min<uint32_t>((uint32_t)pc.workers, farm.Published());
        if (farm.FrameState(0) == Farm::Ready && s.completed >= need) break;
        if (QpcSeconds() - t0 > 15.0 || s.ended) break;
        Sleep(1);
    }
    res.startupSec = QpcSeconds() - tBegin;

    Clock clock;
    clock.Start(pc.seek);
    if (haveAudio) audio.Start(pc.seek);
    timeBeginPeriod(1);

    bool paused = false, dumped = false;
    double lastResync = -1e9, lastTrouble = QpcSeconds(), recoverAfter = 4.0;   // slow-down control
    double nextVsync = QpcSeconds() + refresh * pc.rateDiv;
    double lastPresent = QpcSeconds();
    double statT = QpcSeconds();
    uint32_t statShown = 0;
    const double t0 = QpcSeconds();

    while (pc.headless ? true : PumpMessages()) {
        if (g_pauseToggle.exchange(false)) {
            paused = !paused;
            if (paused) { clock.Pause(); audio.Pause(); } else { clock.Resume(); audio.Resume(); }
        }
        if (g_resized.exchange(false)) gfx.Resize(g_resizeW, g_resizeH);

        const double now = clock.Now();
        const double target = now + refresh;               // roughly when this present gets visible
        const uint32_t pub = farm.Published();

        // the frame that belongs on screen now, and the newest finished frame up to it
        int64_t want = disp;
        while (want + 1 < (int64_t)pub && farm.FrameTime((uint32_t)(want + 1)) <= target + 0.5 * period) want++;
        int64_t show = -1;
        for (int64_t f = want; f > disp; f--)
            if (farm.FrameState((uint32_t)f) == Farm::Ready) { show = f; break; }
        if (show >= 0) {
            gfx.Upload(farm.FramePixels((uint32_t)show), pc.renderW * 4);
            if (disp >= 0) res.dropped += (uint32_t)(show - disp - 1);
            disp = show;
            res.shown++;
            farm.RetireBelow((uint32_t)disp + 1);
            errFilt += ((farm.FrameTime((uint32_t)disp) - target) - errFilt) * 0.1;
        } else if (want > disp && !paused) {
            res.late++;
            lastTrouble = QpcSeconds();
        }

        if (disp >= 0 && !paused) {
            const double lag = target - farm.FrameTime((uint32_t)disp);
            res.maxLagMs = std::max(res.maxLagMs, lag * 1000.0);
            if (lag > std::max(0.30, ahead * period * 0.9) && !finishedPublishing) {
                // The farm has fallen behind: forget what is queued and continue ahead of the
                // clock.  If that happens twice in a row it is not a hiccup - render fewer
                // frames per second then, and wait longer before trying the full rate again.
                res.resyncs++;
                if (QpcSeconds() - lastResync < 6.0 && slow < 4) {
                    slow++;
                    recoverAfter = std::min(60.0, recoverAfter * 2.0);
                }
                lastResync = lastTrouble = QpcSeconds();
                period = P0 * slow;
                farm.RetireBelow(farm.Published());
                disp = (int64_t)farm.Published() - 1;
                lastT = target + 0.6 * ahead * period;
                errFilt = 0;
                res.slowdown = std::max(res.slowdown, slow);
                Log("resync at %.2f s: lag %.0f ms, every frame is shown %d time(s)", now, lag * 1000.0, slow);
            }
        }

        // frame spacing follows the display; a small correction keeps it locked to the clock
        period = P0 * slow * (1.0 - std::clamp(0.05 * errFilt / (P0 * slow), -0.01, 0.01));
        publishMore();

        gfx.Draw(aa, pc.smooth);
        if (pc.headless) {
            if (!dumped && pc.dumpAt >= 0 && disp >= 0 && farm.FrameTime((uint32_t)disp) >= pc.dumpAt) {
                std::vector<uint8_t> px;
                int w, h;
                if (gfx.Readback(px, w, h)) {
                    if (gfx.HdrOn()) WriteFileAll(pc.dumpPath, px.data(), px.size());   // raw RGBA half floats
                    else WriteBmp32(pc.dumpPath, px.data(), w, h, w * 4);
                }
                dumped = true;
            }
            gfx.Present(0);
            while (QpcSeconds() < nextVsync) Sleep(QpcSeconds() + 0.002 < nextVsync ? 1 : 0);
            nextVsync += refresh * pc.rateDiv;
        } else {
            if (!gfx.Present(pc.rateDiv)) {
                res.error = L"The graphics output was interrupted.";
                break;
            }
            // A hidden or covered window does not wait for the display: pace by hand then.
            const double due = lastPresent + refresh * pc.rateDiv;
            if (QpcSeconds() < due - 0.5 * refresh * pc.rateDiv) {
                while (QpcSeconds() < due) Sleep(QpcSeconds() + 0.002 < due ? 1 : 0);
                lastPresent = due;
            } else {
                lastPresent = QpcSeconds();
            }
        }
        res.presents++;
        if (haveAudio && !paused) clock.FollowAudio(audio.Position());

        if (QpcSeconds() - statT >= 1.0) {
            const Farm::Stats s = farm.GetStats();
            Log("t=%7.2f shown/s=%u dropped=%u late=%u lag=%.0fms render=%.1fms step=%.1fms busy=%d/%d",
                now, res.shown - statShown, res.dropped, res.late,
                disp >= 0 ? (target - farm.FrameTime((uint32_t)disp)) * 1000.0 : 0.0,
                s.renderMsAvg, s.stepMsAvg, s.workersBusy, s.workersAlive);
            statShown = res.shown;
            statT = QpcSeconds();
            if (slow > 1 && statT - lastTrouble > recoverAfter) {      // calm for a while: speed up again
                slow--;
                lastTrouble = statT;
                Log("back to showing every frame %d time(s)", slow);
            }
            if (s.ended && !finishedPublishing) { res.error = L"An engine process ended unexpectedly."; break; }
        }
        if (now >= tEnd) break;
    }
    timeEndPeriod(1);

    const Farm::Stats s = farm.GetStats();
    res.seconds = QpcSeconds() - t0;
    res.published = s.published;
    res.renderMs = s.renderMsAvg;
    res.stepMs = s.stepMsAvg;
    res.slowdown = std::max(res.slowdown, slow);
    res.clockCorrMs = clock.corr * 1000.0;
    res.audioPos = haveAudio ? audio.Position() : 0.0;
    audio.Close();
    farm.Stop();
    if (hwnd) {
        SetThreadExecutionState(ES_CONTINUOUS);
        DestroyWindow(hwnd);
    }
    return res.error.empty();
}

// ---- launcher dialog ---------------------------------------------------------------------
const int kResChoices[] = {0, 5, 8, 12, 16, 20, 24, 32};          // 0 = fit the screen
const int kWorkerChoices[] = {0, 2, 4, 6, 8, 12, 16, 20, 24, 32};  // 0 = automatic
const int kGlowChoices[] = {640, 320, 800, 0};                    // reference width, 0 = engine's own
// rays per pixel and axis, 0 = engine's tracer; 100 + n = path tracing with n rays per pixel and a denoiser,
// 100 = path tracing with as many rays as the scene allows
const int kRtChoices[] = {2, 1, 3, 100, 104, 102, 108, 0};
#define WM_APP_STATUS (WM_APP + 1)   // lParam: heap-allocated std::wstring*
#define WM_APP_READY  (WM_APP + 2)   // wParam: 1 ok / 0 failed, lParam: std::wstring* error

struct LauncherState {
    Settings s;
    int monW = 0, monH = 0;
    double hz = 60;
    HFONT titleFont = nullptr;
    std::thread prep;
    bool busy = false;
};

void ComboAdd(HWND dlg, int id, const std::wstring& text)
{
    SendDlgItemMessageW(dlg, id, CB_ADDSTRING, 0, (LPARAM)text.c_str());
}

int ComboSel(HWND dlg, int id) { return (int)SendDlgItemMessageW(dlg, id, CB_GETCURSEL, 0, 0); }

template <size_t N>
int IndexOf(const int (&arr)[N], int value)
{
    for (size_t i = 0; i < N; i++)
        if (arr[i] == value) return (int)i;
    return 0;
}

void LauncherFill(HWND dlg, LauncherState& st)
{
    wchar_t buf[128];
    ComboAdd(dlg, IDC_DISPLAY, L"Fullscreen (borderless)");
    ComboAdd(dlg, IDC_DISPLAY, L"Window");
    SendDlgItemMessageW(dlg, IDC_DISPLAY, CB_SETCURSEL, st.s.fullscreen ? 0 : 1, 0);

    const int fit = FitK(st.monW, st.monH);
    for (int k : kResChoices) {
        const int kk = k ? k : fit;
        if (k == 0) swprintf(buf, 128, L"Fit the screen (%d × %d)", kk * kAspectW, kk * kAspectH);
        else swprintf(buf, 128, L"%d × %d%s", kk * kAspectW, kk * kAspectH,
                      k == 5 ? L"  (Original)" : (k > fit ? L"  (Supersampling)" : L""));
        ComboAdd(dlg, IDC_RES, buf);
    }
    SendDlgItemMessageW(dlg, IDC_RES, CB_SETCURSEL, IndexOf(kResChoices, st.s.resK), 0);

    swprintf(buf, 128, L"Automatic (%.0f fps)", st.hz / AutoRateDiv(st.hz));
    ComboAdd(dlg, IDC_RATE, buf);
    for (int d = 1; d <= 4; d++) {
        swprintf(buf, 128, L"%.0f fps", st.hz / d);
        ComboAdd(dlg, IDC_RATE, buf);
    }
    SendDlgItemMessageW(dlg, IDC_RATE, CB_SETCURSEL, std::clamp(st.s.rateDiv, 0, 4), 0);

    ComboAdd(dlg, IDC_AA, L"FXAA");
    ComboAdd(dlg, IDC_AA, L"Off");
    SendDlgItemMessageW(dlg, IDC_AA, CB_SETCURSEL, st.s.aa ? 0 : 1, 0);

    ComboAdd(dlg, IDC_GLOW, L"Medium (as at 640 \u00D7 480)");
    ComboAdd(dlg, IDC_GLOW, L"Strong (as at 320 \u00D7 240)");
    ComboAdd(dlg, IDC_GLOW, L"Subtle (as at 800 \u00D7 600)");
    ComboAdd(dlg, IDC_GLOW, L"Unchanged (fixed reach in pixels)");
    SendDlgItemMessageW(dlg, IDC_GLOW, CB_SETCURSEL, IndexOf(kGlowChoices, st.s.glow), 0);

    ComboAdd(dlg, IDC_SMOOTH, L"Subtle");
    ComboAdd(dlg, IDC_SMOOTH, L"Stronger");
    ComboAdd(dlg, IDC_SMOOTH, L"Off");
    SendDlgItemMessageW(dlg, IDC_SMOOTH, CB_SETCURSEL, st.s.smooth == 1 ? 0 : st.s.smooth == 2 ? 1 : 2, 0);
    ComboAdd(dlg, IDC_RT, L"GPU, edges with 4 rays");
    ComboAdd(dlg, IDC_RT, L"GPU, 1 ray per pixel");
    ComboAdd(dlg, IDC_RT, L"GPU, edges with 9 rays (up to 1440p)");
    ComboAdd(dlg, IDC_RT, L"Path tracing, automatic (1 to 8 rays)");
    ComboAdd(dlg, IDC_RT, L"Path tracing, 4 rays, denoised");
    ComboAdd(dlg, IDC_RT, L"Path tracing, 2 rays, denoised");
    ComboAdd(dlg, IDC_RT, L"Path tracing, 8 rays, denoised (up to 1440p)");
    ComboAdd(dlg, IDC_RT, L"Original engine (CPU, 8\u00D78 grid)");
    SendDlgItemMessageW(dlg, IDC_RT, CB_SETCURSEL, IndexOf(kRtChoices, st.s.rt), 0);
    ComboAdd(dlg, IDC_RTLIGHT, L"Soft shadows and contact shadows");
    ComboAdd(dlg, IDC_RTLIGHT, L"Soft shadows");
    ComboAdd(dlg, IDC_RTLIGHT, L"As in the original (hard shadows)");
    SendDlgItemMessageW(dlg, IDC_RTLIGHT, CB_SETCURSEL, 2 - std::clamp(st.s.rtLight, 0, 2), 0);
    ComboAdd(dlg, IDC_HDR, L"Subtle (highlights up to 2.5\u00D7)");
    ComboAdd(dlg, IDC_HDR, L"Strong (highlights up to 5\u00D7)");
    ComboAdd(dlg, IDC_HDR, L"Off");
    SendDlgItemMessageW(dlg, IDC_HDR, CB_SETCURSEL, st.s.hdr == 1 ? 0 : st.s.hdr == 2 ? 1 : 2, 0);

    for (int n : kWorkerChoices) {
        if (n == 0) swprintf(buf, 128, L"Automatic (%d)", AutoWorkers());
        else swprintf(buf, 128, L"%d", n);
        ComboAdd(dlg, IDC_WORKERS, buf);
    }
    SendDlgItemMessageW(dlg, IDC_WORKERS, CB_SETCURSEL, IndexOf(kWorkerChoices, st.s.workers), 0);

    const bool haveRemaster = FileExists(g_paths.musicRemaster);
    ComboAdd(dlg, IDC_AUDIO, haveRemaster ? L"Remastered (more punch, slightly wider)" : L"Remastered (file missing, plays the original)");
    ComboAdd(dlg, IDC_AUDIO, L"Original music");
    ComboAdd(dlg, IDC_AUDIO, L"No sound");
    SendDlgItemMessageW(dlg, IDC_AUDIO, CB_SETCURSEL, st.s.audio == 2 ? 0 : st.s.audio == 1 ? 1 : 2, 0);

    swprintf(buf, 128, L"Screen %d × %d at %.0f Hz · %d CPU cores\nEsc quits, Space pauses.",
             st.monW, st.monH, st.hz, PhysicalCores());
    SetDlgItemTextW(dlg, IDC_STATUS, buf);
}

void LauncherRead(HWND dlg, LauncherState& st)
{
    st.s.fullscreen = ComboSel(dlg, IDC_DISPLAY) == 0;
    st.s.resK = kResChoices[std::clamp(ComboSel(dlg, IDC_RES), 0, (int)std::size(kResChoices) - 1)];
    st.s.rateDiv = std::clamp(ComboSel(dlg, IDC_RATE), 0, 4);
    st.s.aa = ComboSel(dlg, IDC_AA) == 0;
    st.s.workers = kWorkerChoices[std::clamp(ComboSel(dlg, IDC_WORKERS), 0, (int)std::size(kWorkerChoices) - 1)];
    st.s.audio = ComboSel(dlg, IDC_AUDIO) == 0 ? 2 : ComboSel(dlg, IDC_AUDIO) == 1 ? 1 : 0;
    st.s.smooth = ComboSel(dlg, IDC_SMOOTH) == 0 ? 1 : ComboSel(dlg, IDC_SMOOTH) == 1 ? 2 : 0;
    st.s.hdr = ComboSel(dlg, IDC_HDR) == 0 ? 1 : ComboSel(dlg, IDC_HDR) == 1 ? 2 : 0;
    st.s.rtLight = 2 - std::clamp(ComboSel(dlg, IDC_RTLIGHT), 0, 2);
    st.s.rt = kRtChoices[std::clamp(ComboSel(dlg, IDC_RT), 0, (int)std::size(kRtChoices) - 1)];
    st.s.glow = kGlowChoices[std::clamp(ComboSel(dlg, IDC_GLOW), 0, (int)std::size(kGlowChoices) - 1)];
}

void LauncherEnable(HWND dlg, bool on)
{
    for (int id : {IDC_DISPLAY, IDC_RES, IDC_RATE, IDC_AA, IDC_SMOOTH, IDC_GLOW, IDC_HDR, IDC_RT, IDC_RTLIGHT, IDC_WORKERS, IDC_AUDIO, IDOK})
        EnableWindow(GetDlgItem(dlg, id), on);
}

INT_PTR CALLBACK LauncherProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
{
    auto* st = (LauncherState*)GetWindowLongPtrW(dlg, GWLP_USERDATA);
    switch (msg) {
    case WM_INITDIALOG: {
        st = (LauncherState*)lp;
        SetWindowLongPtrW(dlg, GWLP_USERDATA, (LONG_PTR)st);
        MonitorSize(MonitorFromWindow(dlg, MONITOR_DEFAULTTOPRIMARY), st->monW, st->monH);
        st->hz = 1.0 / DisplayPeriod();
        LOGFONTW lf = {};
        GetObjectW((HFONT)SendMessageW(dlg, WM_GETFONT, 0, 0), sizeof lf, &lf);
        lf.lfHeight = lf.lfHeight * 2;
        lf.lfWeight = FW_LIGHT;
        st->titleFont = CreateFontIndirectW(&lf);
        SendDlgItemMessageW(dlg, IDC_TITLE, WM_SETFONT, (WPARAM)st->titleFont, TRUE);
        LauncherFill(dlg, *st);
        return TRUE;
    }
    case WM_COMMAND:
        if (LOWORD(wp) == IDOK && !st->busy) {
            LauncherRead(dlg, *st);
            SaveSettings(st->s);
            st->busy = true;
            LauncherEnable(dlg, false);
            const bool wantAudio = st->s.audio != 0;
            st->prep = std::thread([dlg, wantAudio] {
                auto* err = new std::wstring;
                const bool ok = Prepare(wantAudio, [dlg](const wchar_t* text) {
                    PostMessageW(dlg, WM_APP_STATUS, 0, (LPARAM) new std::wstring(text));
                }, *err);
                PostMessageW(dlg, WM_APP_READY, ok ? 1 : 0, (LPARAM)err);
            });
            return TRUE;
        }
        if (LOWORD(wp) == IDCANCEL && !st->busy) { EndDialog(dlg, IDCANCEL); return TRUE; }
        break;
    case WM_APP_STATUS: {
        auto* text = (std::wstring*)lp;
        SetDlgItemTextW(dlg, IDC_STATUS, text->c_str());
        delete text;
        return TRUE;
    }
    case WM_APP_READY: {
        auto* err = (std::wstring*)lp;
        if (st->prep.joinable()) st->prep.join();
        st->busy = false;
        if (wp) {
            delete err;
            EndDialog(dlg, IDOK);
        } else {
            SetDlgItemTextW(dlg, IDC_STATUS, err->c_str());
            delete err;
            LauncherEnable(dlg, true);
        }
        return TRUE;
    }
    case WM_DESTROY:
        if (st && st->titleFont) DeleteObject(st->titleFont);
        break;
    }
    return FALSE;
}

// ---- command line ---------------------------------------------------------------------------
struct Args {
    std::vector<std::wstring> v;
    bool Has(const wchar_t* name) const { return std::find(v.begin(), v.end(), name) != v.end(); }
    std::wstring Str(const wchar_t* name, const wchar_t* def = L"") const
    {
        auto it = std::find(v.begin(), v.end(), name);
        return (it != v.end() && it + 1 != v.end()) ? *(it + 1) : def;
    }
    double Num(const wchar_t* name, double def) const
    {
        const std::wstring s = Str(name);
        return s.empty() ? def : _wtof(s.c_str());
    }
};

// Writes what the displays report about HDR (no window is opened).
int HdrInfo(const Args& a)
{
    std::string out = "[";
    Microsoft::WRL::ComPtr<IDXGIFactory1> factory;
    if (SUCCEEDED(CreateDXGIFactory1(IID_PPV_ARGS(&factory)))) {
        Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter;
        for (UINT ai = 0; factory->EnumAdapters1(ai, &adapter) != DXGI_ERROR_NOT_FOUND; ai++) {
            DXGI_ADAPTER_DESC1 ad = {};
            adapter->GetDesc1(&ad);
            Microsoft::WRL::ComPtr<IDXGIOutput> output;
            for (UINT oi = 0; adapter->EnumOutputs(oi, &output) != DXGI_ERROR_NOT_FOUND; oi++) {
                Microsoft::WRL::ComPtr<IDXGIOutput6> o6;
                DXGI_OUTPUT_DESC1 d = {};
                if (SUCCEEDED(output.As(&o6)) && SUCCEEDED(o6->GetDesc1(&d))) {
                    char buf[512];
                    snprintf(buf, sizeof buf, "%s\n {\"adapter\": \"%s\", \"output\": \"%s\", \"size\": \"%ldx%ld\", \"bits_per_color\": %u, \"hdr_active\": %s, \"max_nits\": %.0f, \"max_full_frame_nits\": %.0f, \"min_nits\": %.4f}",
                             out.size() > 1 ? "," : "", Narrow(ad.Description).c_str(), Narrow(d.DeviceName).c_str(),
                             d.DesktopCoordinates.right - d.DesktopCoordinates.left, d.DesktopCoordinates.bottom - d.DesktopCoordinates.top,
                             d.BitsPerColor, d.ColorSpace == DXGI_COLOR_SPACE_RGB_FULL_G2084_NONE_P2020 ? "true" : "false",
                             d.MaxLuminance, d.MaxFullFrameLuminance, d.MinLuminance);
                    out += buf;
                }
                output.Reset();
            }
            adapter.Reset();
        }
    }
    out += "\n]\n";
    const std::wstring path = a.Str(L"--report", (g_paths.cache + L"\\hdrinfo.json").c_str());
    WriteFileAll(path, out.data(), out.size());
    return 0;
}

int SelfTest(const Args& a)
{
    const bool smoke = a.Has(L"--smoke");   // real swap chain and audio device, hidden and muted
    PlayConfig pc;
    pc.headless = !smoke;
    pc.hidden = pc.mute = pc.audio = smoke;
    pc.fullscreen = false;
    pc.renderW = (int)a.Num(L"--w", 1920);
    pc.renderH = (int)a.Num(L"--h", pc.renderW * kAspectH / kAspectW);
    pc.outW = (int)a.Num(L"--out-w", pc.renderW);
    pc.outH = (int)a.Num(L"--out-h", pc.outW * 9 / 16);
    pc.simHz = a.Num(L"--hz", 60);
    pc.rateDiv = (int)a.Num(L"--div", smoke ? AutoRateDiv(1.0 / DisplayPeriod()) : 1);
    pc.workers = (int)a.Num(L"--workers", AutoWorkers());
    pc.aa = (int)a.Num(L"--aa", 1);
    pc.glowRef = (int)a.Num(L"--glow", 640);
    pc.smooth = (int)a.Num(L"--smooth", 1);
    pc.hdr = (int)a.Num(L"--hdr", 0);
    pc.rt = (int)a.Num(L"--rt", 0);
    pc.rtLight = (int)a.Num(L"--rtlight", 0);
    pc.hdrWhite = a.Num(L"--hdr-white", 0);
    pc.hdrPeak = a.Num(L"--hdr-peak", 0);
    pc.seek = a.Num(L"--seek", 0);
    pc.seconds = a.Num(L"--seconds", 6);
    pc.dumpPath = a.Str(L"--dump");
    pc.dumpAt = pc.dumpPath.empty() ? -1.0 : a.Num(L"--dump-at", pc.seek + pc.seconds * 0.5);

    std::wstring err;
    if (!Prepare(smoke, [](const wchar_t*) {}, err)) {
        Log("prepare failed: %s", Narrow(err).c_str());
        return 2;
    }
    PlayResult r;
    const bool ok = Play(pc, r);
    const double contentFps = (smoke ? r.refreshHz : pc.simHz) / pc.rateDiv;
    char json[1536];
    snprintf(json, sizeof json,
             "{\n \"ok\": %s,\n \"error\": \"%s\",\n \"render\": \"%dx%d\",\n \"output\": \"%dx%d\",\n"
             " \"workers\": %d,\n \"target_fps\": %.2f,\n \"seconds\": %.2f,\n \"presents\": %u,\n"
             " \"shown\": %u,\n \"shown_fps\": %.2f,\n \"dropped\": %u,\n \"late\": %u,\n \"resyncs\": %u,\n"
             " \"slowdown\": %d,\n \"max_lag_ms\": %.1f,\n \"render_ms\": %.1f,\n \"step_ms\": %.1f,\n"
             " \"startup_s\": %.2f,\n \"refresh_hz\": %.3f,\n \"audio\": %s,\n \"audio_pos_s\": %.3f,\n \"clock_corr_ms\": %.1f\n}\n",
             ok ? "true" : "false", Narrow(r.error).c_str(), pc.renderW, pc.renderH, pc.outW, pc.outH,
             pc.workers, contentFps, r.seconds, r.presents, r.shown, r.seconds > 0 ? r.shown / r.seconds : 0.0,
             r.dropped, r.late, r.resyncs, r.slowdown, r.maxLagMs, r.renderMs, r.stepMs, r.startupSec,
             r.refreshHz, r.audioUsed ? "true" : "false", r.audioPos, r.clockCorrMs);
    const std::wstring out = a.Str(L"--report", (g_paths.cache + L"\\selftest.json").c_str());
    WriteFileAll(out, json, strlen(json));
    return ok ? 0 : 1;
}

// ---- video export ------------------------------------------------------------------------
// Not real time: every frame is path traced with many rays per pixel, goes through the same
// output stage as in the player and is handed to ffmpeg together with the soundtrack.
//
//   Heaven7Remaster.exe --export <file.mkv|.mp4> [--w 3840] [--fps 60] [--spp 256]
//                       [--seek s] [--seconds s] [--workers n] [--crf 12] [--audio 0|1|2]
//                       [--ffmpeg <path>]
//
// Progress is written to remaster\cache\export.log and export_progress.txt.  Creating the file
// remaster\cache\export.stop ends the export early; the video is then complete up to that point.
int Export(const Args& a)
{
    const std::wstring out = a.Str(L"--export");
    const Settings st = LoadSettings();
    const int renderW = std::max(320, (int)a.Num(L"--w", 3840)) / kAspectW * kAspectW;
    const int renderH = renderW / kAspectW * kAspectH;
    const int outW = renderW, outH = (renderW * 9 / 16 + 1) & ~1;
    const double fps = a.Num(L"--fps", 60);
    const int spp = std::max(1, (int)a.Num(L"--spp", 256));
    const int workers = std::clamp((int)a.Num(L"--workers", std::min(AutoWorkers(), 6)), 1, 32);
    const double seek = a.Num(L"--seek", 0);
    const double tEnd = a.Has(L"--seconds") ? std::min(kDemoEnd, seek + a.Num(L"--seconds", 0)) : kDemoEnd;
    const int audioSel = (int)a.Num(L"--audio", st.audio ? st.audio : 2);
    const std::wstring progressPath = g_paths.cache + L"\\export_progress.txt", stopPath = g_paths.cache + L"\\export.stop";
    auto fail = [&](const std::string& why) {
        Log("export failed: %s", why.c_str());
        const std::string text = "failed: " + why + "\n";
        WriteFileAll(progressPath, text.data(), text.size());
        return 1;
    };
    if (out.empty() || fps <= 0 || tEnd <= seek) return fail("bad arguments");

    std::wstring ffmpeg = a.Str(L"--ffmpeg");
    if (ffmpeg.empty()) {
        wchar_t found[MAX_PATH];
        if (SearchPathW(nullptr, L"ffmpeg.exe", nullptr, MAX_PATH, found, nullptr)) ffmpeg = found;
    }
    if (ffmpeg.empty() || !FileExists(ffmpeg)) return fail("ffmpeg.exe not found (pass --ffmpeg <path>)");

    std::wstring err;
    if (!Prepare(audioSel != 0, [](const wchar_t*) {}, err)) return fail(Narrow(err));
    std::wstring music;
    if (audioSel == 2 && FileExists(g_paths.musicRemaster)) music = g_paths.musicRemaster;
    else if (audioSel != 0 && FileExists(g_paths.music)) music = g_paths.music;

    Farm farm;
    Farm::Config fc;
    fc.engineExe = g_paths.engine;
    fc.logDir = g_paths.cache;
    fc.width = renderW;
    fc.height = renderH;
    fc.workers = workers;
    fc.glowRef = st.glow;
    fc.rt = 1;
    fc.rtSpp = spp;
    fc.slots = 2;
    if (!farm.Start(fc, err)) return fail(Narrow(err));

    Gfx gfx;
    if (!gfx.InitOffscreen(outW, outH, err) || !gfx.SetSource(renderW, renderH)) { farm.Stop(); return fail("graphics: " + Narrow(err)); }
    if (!farm.WaitReady(600.0)) { farm.Stop(); return fail("the engine processes did not start"); }

    // ffmpeg: raw frames on its standard input, the soundtrack from the WAV file
    const uint32_t total = (uint32_t)std::min<double>(std::floor((tEnd - seek) * fps + 0.5), H7_TIMELINE_CAP - 1);
    const bool mp4 = out.size() > 4 && _wcsicmp(out.c_str() + out.size() - 4, L".mp4") == 0;
    wchar_t num[512];
    swprintf(num, 512, L" -hide_banner -loglevel warning -y -f rawvideo -pix_fmt bgra -video_size %dx%d -framerate %.6f -i -", outW, outH, fps);
    std::wstring cmd = L"\"" + ffmpeg + L"\"" + num;
    if (!music.empty()) {
        swprintf(num, 512, L" -ss %.6f -t %.6f -i \"", seek, total / fps);
        cmd += num + music + L"\"";
    }
    swprintf(num, 512, L" -map 0:v%s -vf scale=out_color_matrix=bt709:out_range=tv:flags=accurate_rnd+full_chroma_int+bicubic"
                       L" -c:v libx265 -preset slow -crf %.1f -pix_fmt yuv420p10le -x265-params log-level=warning:aq-mode=3"
                       L" -colorspace bt709 -color_primaries bt709 -color_trc bt709 -color_range tv -tag:v hvc1",
             music.empty() ? L"" : L" -map 1:a", a.Num(L"--crf", 12));
    cmd += num;
    if (!music.empty()) cmd += mp4 ? L" -c:a aac -b:a 320k" : L" -c:a flac -compression_level 8";
    if (mp4) cmd += L" -movflags +faststart";
    cmd += L" \"" + out + L"\"";
    Log("export: %ls", cmd.c_str());

    SECURITY_ATTRIBUTES sa = {sizeof sa, nullptr, TRUE};
    HANDLE pipeRead = nullptr, pipeWrite = nullptr;
    if (!CreatePipe(&pipeRead, &pipeWrite, &sa, 64 << 20)) { farm.Stop(); return fail("pipe"); }
    SetHandleInformation(pipeWrite, HANDLE_FLAG_INHERIT, 0);
    HANDLE ffLog = CreateFileW((g_paths.cache + L"\\export_ffmpeg.log").c_str(), GENERIC_WRITE, FILE_SHARE_READ, &sa, CREATE_ALWAYS, 0, nullptr);
    STARTUPINFOW si = {sizeof si};
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = pipeRead;
    si.hStdOutput = si.hStdError = ffLog;
    PROCESS_INFORMATION pi = {};
    const BOOL started = CreateProcessW(ffmpeg.c_str(), &cmd[0], nullptr, nullptr, TRUE, CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS,
                                        nullptr, nullptr, &si, &pi);
    CloseHandle(pipeRead);
    if (ffLog != INVALID_HANDLE_VALUE) CloseHandle(ffLog);
    if (!started) { CloseHandle(pipeWrite); farm.Stop(); return fail("ffmpeg could not be started"); }

    DeleteFileW(stopPath.c_str());
    SetThreadExecutionState(ES_CONTINUOUS | ES_SYSTEM_REQUIRED);
    const Gfx::Aa aa = st.aa ? Gfx::AaFxaa : Gfx::AaOff;
    const uint32_t ahead = (uint32_t)workers * (fc.slots - 1) + 1;
    uint32_t next = 0, done = 0, failed = 0;
    std::vector<uint8_t> px;
    std::string why;
    const double t0 = QpcSeconds();
    double lastReport = 0;
    while (done < total) {
        while (next < total && next < done + ahead) farm.Publish(seek + next++ / fps);
        const Farm::State s = farm.FrameState(done);
        if (s != Farm::Ready && s != Farm::Failed) {
            if (farm.GetStats().ended) { why = "an engine process ended early"; break; }
            if (WaitForSingleObject(pi.hProcess, 0) == WAIT_OBJECT_0) { why = "ffmpeg ended early (see export_ffmpeg.log)"; break; }
            Sleep(2);
            continue;
        }
        if (s == Farm::Ready) gfx.Upload(farm.FramePixels(done), renderW * 4);
        else failed++;                                     // the previous picture is repeated
        gfx.Draw(aa, st.smooth);
        int w = 0, h = 0;
        if (!gfx.Readback(px, w, h) || w != outW || h != outH) { why = "read-back failed"; break; }
        gfx.Present(0);
        DWORD wrote = 0;
        bool ok = true;
        for (size_t off = 0; ok && off < px.size(); off += wrote)
            ok = WriteFile(pipeWrite, px.data() + off, (DWORD)std::min<size_t>(px.size() - off, 16u << 20), &wrote, nullptr) != 0;
        if (!ok) { why = "ffmpeg stopped taking frames (see export_ffmpeg.log)"; break; }
        done++;
        farm.RetireBelow(done);

        const double el = QpcSeconds() - t0;
        if (el - lastReport > 5.0 || done == total) {
            lastReport = el;
            char text[256];
            snprintf(text, sizeof text, "frame %u of %u (%.1f %%), %.0f min elapsed, about %.0f min left, %.2f frames/s, failed %u\n",
                     done, total, 100.0 * done / total, el / 60, el / done * (total - done) / 60, done / el, failed);
            WriteFileAll(progressPath, text, strlen(text));
            if (FileExists(stopPath)) { DeleteFileW(stopPath.c_str()); Log("export: stopped on request at frame %u", done); break; }
        }
    }
    CloseHandle(pipeWrite);                                // end of input: ffmpeg finishes the file
    const bool ffOk = WaitForSingleObject(pi.hProcess, 600000) == WAIT_OBJECT_0;
    DWORD code = 1;
    GetExitCodeProcess(pi.hProcess, &code);
    if (!ffOk) TerminateProcess(pi.hProcess, 1);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    const Farm::Stats fs = farm.GetStats();
    farm.Stop();
    SetThreadExecutionState(ES_CONTINUOUS);
    if (!why.empty()) return fail(why);
    if (!ffOk || code != 0) return fail("ffmpeg reported an error (see export_ffmpeg.log)");
    const double el = QpcSeconds() - t0;
    char text[384];
    snprintf(text, sizeof text, "done: %u frames (%.2f s of video) in %.1f min, %.2f frames/s, render %.0f ms per frame, failed %u\n",
             done, done / fps, el / 60, done / el, fs.renderMsAvg, failed);
    WriteFileAll(progressPath, text, strlen(text));
    Log("export %s", text);
    return 0;
}

} // namespace

int WINAPI wWinMain(_In_ HINSTANCE inst, _In_opt_ HINSTANCE, _In_ PWSTR, _In_ int)
{
    Args args;
    int argc = 0;
    if (LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc)) {
        for (int i = 1; i < argc; i++) args.v.push_back(argv[i]);
        LocalFree(argv);
    }
    InitPaths(args.Str(L"--original"));
    const bool test = args.Has(L"--selftest") || args.Has(L"--smoke");
    const bool exporting = args.Has(L"--export");
    LogOpen(g_paths.cache + (exporting ? L"\\export.log" : test ? L"\\selftest.log" : L"\\player.log"));
    if (args.Has(L"--hdrinfo")) return HdrInfo(args);
    if (exporting) return Export(args);
    if (test) return SelfTest(args);

    INITCOMMONCONTROLSEX icc = {sizeof icc, ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&icc);

    LauncherState st;
    st.s = LoadSettings();
    if (DialogBoxParamW(inst, MAKEINTRESOURCEW(IDD_LAUNCHER), nullptr, LauncherProc, (LPARAM)&st) != IDOK)
        return 0;

    PlayConfig pc;
    pc.monitor = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
    int mw, mh;
    MonitorSize(pc.monitor, mw, mh);
    const int k = st.s.resK ? st.s.resK : FitK(mw, mh);
    pc.renderW = k * kAspectW;
    pc.renderH = k * kAspectH;
    pc.fullscreen = st.s.fullscreen != 0;
    pc.rateDiv = st.s.rateDiv ? st.s.rateDiv : AutoRateDiv(1.0 / DisplayPeriod());
    pc.aa = st.s.aa;
    pc.workers = st.s.workers ? st.s.workers : AutoWorkers();
    pc.audio = st.s.audio != 0;
    pc.audioRemaster = st.s.audio == 2;
    pc.glowRef = st.s.glow;
    pc.smooth = st.s.smooth;
    pc.hdr = st.s.hdr;
    pc.rt = st.s.rt;
    pc.rtLight = st.s.rtLight;

    PlayResult r;
    if (!Play(pc, r) && !r.error.empty())
        MessageBoxW(nullptr, r.error.c_str(), L"Heaven Seven Remaster", MB_OK | MB_ICONWARNING);
    Log("done: shown %u, dropped %u, late %u, resyncs %u, slowdown %d, max lag %.0f ms",
        r.shown, r.dropped, r.late, r.resyncs, r.slowdown, r.maxLagMs);
    return 0;
}
