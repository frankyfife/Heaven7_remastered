#include "farm.h"

#include <cmath>

namespace {

std::wstring ObjName(const wchar_t* kind, int index)
{
    wchar_t buf[96];
    swprintf(buf, 96, L"Local\\H7R_%lu_%s%d", GetCurrentProcessId(), kind, index);
    return buf;
}

void SetEnv(const wchar_t* name, const std::wstring& value)
{
    SetEnvironmentVariableW(name, value.c_str());
}

} // namespace

bool Farm::Start(const Config& cfg, std::wstring& error)
{
    Stop();
    m_cfg = cfg;
    if (m_cfg.slots < 2) m_cfg.slots = 2;
    if (m_cfg.slots > (int)H7_MAX_SLOTS) m_cfg.slots = H7_MAX_SLOTS;
    m_frames.assign(H7_TIMELINE_CAP, Frame());
    m_published = m_nextAssign = m_retiredBelow = m_completed = m_failed = 0;
    m_renderMs = m_stepMs = 0;
    m_ended = false;
    m_stop = false;

    const std::wstring tlName = ObjName(L"tl", 0), doneName = ObjName(L"done", 0);
    m_tlMapping = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0,
                                     (DWORD)sizeof(H7Timeline), tlName.c_str());
    m_tl = m_tlMapping ? (H7Timeline*)MapViewOfFile(m_tlMapping, FILE_MAP_ALL_ACCESS, 0, 0, 0) : nullptr;
    m_evDone = CreateEventW(nullptr, FALSE, FALSE, doneName.c_str());
    if (!m_tl || !m_evDone) { error = L"Shared memory could not be created."; return false; }
    memset(m_tl, 0, sizeof(H7Timeline));
    m_tl->magic = H7_MAGIC;
    m_tl->version = H7_PROTO_VERSION;

    // workers die with the player, whatever happens to it
    m_job = CreateJobObjectW(nullptr, nullptr);
    if (m_job) {
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION info = {};
        info.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        SetInformationJobObject(m_job, JobObjectExtendedLimitInformation, &info, sizeof info);
    }

    const uint32_t slotBytes = ((uint32_t)m_cfg.width * m_cfg.height * 4 + 0xFFFF) & ~0xFFFFu;
    const std::wstring exeDir = m_cfg.engineExe.substr(0, m_cfg.engineExe.find_last_of(L"\\/"));
    m_workers.resize(m_cfg.workers);

    SetEnv(L"H7_MODE", L"worker");
    SetEnv(L"H7_TIMELINE", tlName);
    SetEnv(L"H7_EVDONE", doneName);
    SetEnv(L"H7_PARENT", std::to_wstring(GetCurrentProcessId()));
    SetEnv(L"H7_OUT", m_cfg.logDir);
    SetEnv(L"H7_W", std::to_wstring(m_cfg.width));
    SetEnv(L"H7_H", std::to_wstring(m_cfg.height));
    SetEnv(L"H7_GLOW_REF", std::to_wstring(m_cfg.glowRef));
    SetEnv(L"H7_RT", m_cfg.rt > 0 ? L"1" : L"0");
    SetEnv(L"H7_RT_AA", std::to_wstring(m_cfg.rt > 0 ? m_cfg.rt : 1));
    SetEnv(L"H7_RT_SOFT", m_cfg.rtLight >= 1 ? L"0.015" : L"0");     // light radius as a fraction of the light's range
    SetEnv(L"H7_RT_AO", m_cfg.rtLight >= 2 ? L"0.6" : L"0");
    if (m_cfg.rtSpp > 0 || m_cfg.rtPt > 0) {
        // path tracing; the strengths can be overridden from outside for experiments
        auto envOr = [](const wchar_t* name, const wchar_t* def) {
            wchar_t buf[32];
            const DWORD n = GetEnvironmentVariableW(name, buf, 32);
            return std::wstring(n > 0 && n < 32 ? buf : def);
        };
        const std::wstring soft = envOr(L"H7_PT_SOFT", L"0.02"), ao = envOr(L"H7_PT_AO", L"0.6"),
                           reach = envOr(L"H7_PT_AOREACH", L"0.15"), gi = envOr(L"H7_PT_GI", L"0.5");
        SetEnv(L"H7_RT_SPP", std::to_wstring(m_cfg.rtSpp));
        SetEnv(L"H7_RT_PT", std::to_wstring(m_cfg.rtSpp > 0 ? 0 : m_cfg.rtPt));
        SetEnv(L"H7_RT_PT_AUTO", m_cfg.rtPtAuto ? L"1" : L"0");
        SetEnv(L"H7_RT_SOFT", soft);
        SetEnv(L"H7_RT_AO", ao);
        SetEnv(L"H7_RT_AOREACH", reach);
        SetEnv(L"H7_RT_GI", gi);
    }

    for (int i = 0; i < m_cfg.workers; i++) {
        Worker& w = m_workers[i];
        const std::wstring shmName = ObjName(L"w", i), jobName = ObjName(L"job", i);
        const uint64_t bytes = H7_PIXEL_OFFSET + (uint64_t)slotBytes * m_cfg.slots;
        w.mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE,
                                       (DWORD)(bytes >> 32), (DWORD)bytes, shmName.c_str());
        w.shm = w.mapping ? (H7WorkerShm*)MapViewOfFile(w.mapping, FILE_MAP_ALL_ACCESS, 0, 0, 0) : nullptr;
        w.evJob = CreateEventW(nullptr, FALSE, FALSE, jobName.c_str());
        if (!w.shm || !w.evJob) { error = L"Shared frame memory could not be created."; return false; }
        w.pixels = (uint8_t*)w.shm + H7_PIXEL_OFFSET;
        memset(w.shm, 0, sizeof(H7WorkerShm));
        w.shm->magic = H7_MAGIC;
        w.shm->version = H7_PROTO_VERSION;
        w.shm->width = m_cfg.width;
        w.shm->height = m_cfg.height;
        w.shm->slots = m_cfg.slots;
        w.shm->slot_bytes = slotBytes;

        SetEnv(L"H7_SHM", shmName);
        SetEnv(L"H7_EVJOB", jobName);
        SetEnv(L"H7_LOGNAME", L"worker" + std::to_wstring(i) + L".log");

        std::wstring cmd = L"\"" + m_cfg.engineExe + L"\" w 3";
        STARTUPINFOW si = {sizeof si};
        PROCESS_INFORMATION pi = {};
        if (!CreateProcessW(m_cfg.engineExe.c_str(), &cmd[0], nullptr, nullptr, FALSE,
                            CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS | CREATE_SUSPENDED,
                            nullptr, exeDir.c_str(), &si, &pi)) {
            error = L"The engine could not be started (error " + std::to_wstring(GetLastError()) + L").";
            return false;
        }
        if (m_job) AssignProcessToJobObject(m_job, pi.hProcess);
        ResumeThread(pi.hThread);
        CloseHandle(pi.hThread);
        w.process = pi.hProcess;
    }
    for (const wchar_t* v : {L"H7_MODE", L"H7_TIMELINE", L"H7_EVDONE", L"H7_PARENT", L"H7_OUT", L"H7_W",
                             L"H7_H", L"H7_SHM", L"H7_EVJOB", L"H7_LOGNAME", L"H7_GLOW_REF", L"H7_RT", L"H7_RT_AA", L"H7_RT_SOFT", L"H7_RT_AO", L"H7_RT_SPP", L"H7_RT_PT", L"H7_RT_PT_AUTO", L"H7_RT_AOREACH", L"H7_RT_GI"})
        SetEnvironmentVariableW(v, nullptr);

    m_thread = std::thread([this] { ThreadMain(); });
    return true;
}

void Farm::Stop()
{
    if (m_thread.joinable()) {
        { std::lock_guard<std::mutex> lock(m_mutex); m_stop = true; }
        SetEvent(m_evDone);
        m_thread.join();
    }
    for (Worker& w : m_workers) {
        if (w.shm) w.shm->quit = 1;
        if (w.evJob) SetEvent(w.evJob);
    }
    for (Worker& w : m_workers) {
        if (w.process) {
            if (WaitForSingleObject(w.process, 300) != WAIT_OBJECT_0) TerminateProcess(w.process, 0);
            CloseHandle(w.process);
        }
        if (w.shm) UnmapViewOfFile(w.shm);
        if (w.mapping) CloseHandle(w.mapping);
        if (w.evJob) CloseHandle(w.evJob);
    }
    m_workers.clear();
    if (m_tl) UnmapViewOfFile(m_tl);
    if (m_tlMapping) CloseHandle(m_tlMapping);
    if (m_evDone) CloseHandle(m_evDone);
    if (m_job) CloseHandle(m_job);
    m_tl = nullptr;
    m_tlMapping = m_evDone = m_job = nullptr;
}

bool Farm::WaitReady(double timeoutSec)
{
    const double t0 = QpcSeconds();
    for (;;) {
        bool all = true;
        for (Worker& w : m_workers) {
            if (WaitForSingleObject(w.process, 0) == WAIT_OBJECT_0) return false;   // died during start-up
            if (!w.shm->ready) all = false;
        }
        if (all) return true;
        if (QpcSeconds() - t0 > timeoutSec) return false;
        Sleep(5);
    }
}

uint32_t Farm::Publish(double demoSeconds)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_published >= H7_TIMELINE_CAP) return H7_TIMELINE_CAP - 1;
    const uint32_t f = m_published;
    m_tl->ticks[f] = (uint32_t)llround(demoSeconds * H7_TICKS_PER_SEC);
    m_tl->flags[f] = H7_FRAME_DENSE;
    m_frames[f].state = Queued;
    m_frames[f].t = demoSeconds;
    MemoryBarrier();
    m_tl->head = ++m_published;
    SetEvent(m_evDone);                      // wake the farm thread to hand it out
    return f;
}

uint32_t Farm::Published()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_published;
}

double Farm::FrameTime(uint32_t frame)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return frame < m_published ? m_frames[frame].t : 0.0;
}

Farm::State Farm::FrameState(uint32_t frame)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return frame < m_published ? m_frames[frame].state : Free;
}

const uint8_t* Farm::FramePixels(uint32_t frame)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (frame >= m_published || m_frames[frame].state != Ready) return nullptr;
    const Frame& fr = m_frames[frame];
    const Worker& w = m_workers[fr.worker];
    return w.pixels + (size_t)fr.slot * w.shm->slot_bytes;
}

void Farm::RetireBelow(uint32_t frame)
{
    std::lock_guard<std::mutex> lock(m_mutex);
    if (frame > m_published) frame = m_published;
    bool freed = false;
    for (uint32_t f = m_retiredBelow; f < frame; f++) {
        Frame& fr = m_frames[f];
        if (fr.state == Ready || fr.state == Failed) {
            if (fr.worker >= 0 && fr.slot >= 0) m_workers[fr.worker].slotUsed[fr.slot] = false;
            fr.state = Retired;
            freed = true;
        } else if (fr.state == Rendering) {
            fr.dropWhenDone = true;          // slot is released when the worker reports back
        } else if (fr.state == Queued) {
            fr.state = Retired;              // never handed out
        }
    }
    if (frame > m_retiredBelow) m_retiredBelow = frame;
    if (freed) SetEvent(m_evDone);
}

Farm::Stats Farm::GetStats()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    Stats s;
    s.published = m_published;
    s.completed = m_completed;
    s.failed = m_failed;
    s.renderMsAvg = m_renderMs;
    s.stepMsAvg = m_stepMs;
    s.ended = m_ended;
    for (const Worker& w : m_workers) {
        if (!w.dead) s.workersAlive++;
        if (w.busy) s.workersBusy++;
    }
    return s;
}

void Farm::Collect()
{
    for (size_t i = 0; i < m_workers.size(); i++) {
        Worker& w = m_workers[i];
        while (w.doneTail != w.shm->done_head) {
            const H7Done d = w.shm->done[w.doneTail % H7_JOB_RING];
            w.doneTail++;
            w.busy = false;
            if (d.frame >= m_published) continue;
            Frame& fr = m_frames[d.frame];
            m_completed++;
            m_renderMs += (d.render_ms - m_renderMs) * 0.05;
            m_stepMs += (d.step_ms - m_stepMs) * 0.05;
            if (fr.dropWhenDone || d.frame < m_retiredBelow) {
                w.slotUsed[d.slot] = false;
                fr.state = Retired;
            } else if (d.presented) {
                fr.state = Ready;
            } else {
                fr.state = Failed;
                m_failed++;
            }
        }
        if (!w.dead && (w.shm->ended || WaitForSingleObject(w.process, 0) == WAIT_OBJECT_0)) {
            w.dead = true;
            m_ended = true;
            Log("worker %d has ended", (int)i);
        }
    }
}

void Farm::Assign()
{
    while (m_nextAssign < m_published) {
        Frame& fr = m_frames[m_nextAssign];
        if (fr.state != Queued) { m_nextAssign++; continue; }
        int pick = -1, slot = -1;
        for (size_t i = 0; i < m_workers.size() && pick < 0; i++) {
            Worker& w = m_workers[i];
            if (w.busy || w.dead || !w.shm->ready) continue;
            for (int s = 0; s < m_cfg.slots; s++)
                if (!w.slotUsed[s]) { pick = (int)i; slot = s; break; }
        }
        if (pick < 0) return;                // everybody busy or out of slots
        Worker& w = m_workers[pick];
        w.slotUsed[slot] = true;
        w.busy = true;
        fr.state = Rendering;
        fr.worker = (int16_t)pick;
        fr.slot = (int16_t)slot;
        H7Job& job = w.shm->jobs[w.shm->job_head % H7_JOB_RING];
        job.frame = m_nextAssign;
        job.slot = (uint32_t)slot;
        MemoryBarrier();
        w.shm->job_head++;
        SetEvent(w.evJob);
        m_nextAssign++;
    }
}

void Farm::ThreadMain()
{
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
    for (;;) {
        WaitForSingleObject(m_evDone, 2);
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_stop) return;
        Collect();
        Assign();
    }
}
