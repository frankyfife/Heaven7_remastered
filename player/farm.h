// Frame farm: several engine processes render the frames of one shared
// timeline.  Every worker steps through all frame times (cheap), so animation
// state is identical everywhere, and fully renders the frames assigned to it.
#pragma once
#include "common.h"
#include "../host/h7proto.h"

#include <mutex>
#include <thread>

class Farm {
public:
    struct Config {
        std::wstring engineExe;     // unpacked engine, h7host.dll next to it
        std::wstring logDir;        // worker logs go here
        int width = 0, height = 0;  // render size
        int workers = 4;
        int slots = 3;              // finished frames a worker can hold
        int glowRef = 640;          // glow tuned like this original width, 0 = engine's own
        int rt = 0;                 // GPU ray tracer: rays per pixel and axis (1..4), 0 = the engine's own tracer
        int rtLight = 0;            // GPU ray tracer: 0 hard shadows as in the original, 1 soft shadows, 2 plus ambient shading
        int rtSpp = 0;              // path tracing for the video export: random rays per pixel, 0 = off
        int rtPt = 0;               // path tracing in real time: rays per pixel before the denoiser, 0 = off
        bool rtPtAuto = false;      // rtPt is the most; fewer where the scene is expensive
    };
    enum State : uint8_t { Free, Queued, Rendering, Ready, Retired, Failed };
    struct Stats {
        uint32_t published = 0, completed = 0, failed = 0;
        double renderMsAvg = 0, stepMsAvg = 0;   // over the most recent results
        int workersAlive = 0, workersBusy = 0;
        bool ended = false;                      // a worker's engine has left its main loop
    };

    ~Farm() { Stop(); }
    bool Start(const Config& cfg, std::wstring& error);
    void Stop();
    bool WaitReady(double timeoutSec);           // all workers past their precalculation

    uint32_t Publish(double demoSeconds);        // append a frame, returns its index
    uint32_t Published();
    double FrameTime(uint32_t frame);            // demo time of a published frame
    State FrameState(uint32_t frame);
    const uint8_t* FramePixels(uint32_t frame);  // BGRX, width*4 pitch; valid while Ready
    void RetireBelow(uint32_t frame);            // frames < frame are no longer needed
    Stats GetStats();
    int Width() const { return m_cfg.width; }
    int Height() const { return m_cfg.height; }

private:
    struct Worker {
        HANDLE process = nullptr, mapping = nullptr, evJob = nullptr;
        H7WorkerShm* shm = nullptr;
        uint8_t* pixels = nullptr;
        uint32_t doneTail = 0;
        bool busy = false, dead = false;
        bool slotUsed[H7_MAX_SLOTS] = {};
    };
    struct Frame {
        State state = Free;
        bool dropWhenDone = false;
        int16_t worker = -1, slot = -1;
        double t = 0;
    };

    void ThreadMain();
    void Collect();
    void Assign();

    Config m_cfg;
    std::vector<Worker> m_workers;
    std::vector<Frame> m_frames;
    H7Timeline* m_tl = nullptr;
    HANDLE m_tlMapping = nullptr, m_evDone = nullptr, m_job = nullptr;
    std::mutex m_mutex;
    std::thread m_thread;
    bool m_stop = false;
    uint32_t m_published = 0, m_nextAssign = 0, m_retiredBelow = 0;
    uint32_t m_completed = 0, m_failed = 0;
    double m_renderMs = 0, m_stepMs = 0;
    bool m_ended = false;
};
