#include "audio.h"

#include <objbase.h>
#include <xaudio2.h>

#include <algorithm>

#pragma comment(lib, "xaudio2.lib")
#pragma comment(lib, "ole32.lib")

bool Audio::Load(const std::wstring& wavPath)
{
    std::vector<uint8_t> file;
    if (!ReadFileAll(wavPath, file) || file.size() < 44 || memcmp(file.data(), "RIFF", 4) != 0 ||
        memcmp(file.data() + 8, "WAVE", 4) != 0)
        return false;
    bool haveFmt = false;
    size_t dataOff = 0, dataLen = 0;
    for (size_t p = 12; p + 8 <= file.size();) {
        uint32_t len;
        memcpy(&len, &file[p + 4], 4);
        if (!memcmp(&file[p], "fmt ", 4) && len >= 16 && p + 8 + 16 <= file.size()) {
            uint16_t tag;
            memcpy(&tag, &file[p + 8], 2);
            memcpy(&m_channels, &file[p + 10], 2);
            memcpy(&m_rate, &file[p + 12], 4);
            memcpy(&m_blockAlign, &file[p + 20], 2);
            m_blockAlign &= 0xFFFF;
            memcpy(&m_bits, &file[p + 22], 2);
            haveFmt = tag == 1;
        } else if (!memcmp(&file[p], "data", 4)) {
            dataOff = p + 8;
            dataLen = std::min<size_t>(len, file.size() - dataOff);
            break;
        }
        p += 8 + (size_t)len + (len & 1);
    }
    if (!haveFmt || !dataLen || !m_blockAlign || !m_rate) return false;
    dataLen -= dataLen % m_blockAlign;
    m_pcm.assign(file.begin() + dataOff, file.begin() + dataOff + dataLen);
    m_duration = (double)(dataLen / m_blockAlign) / m_rate;
    return true;
}

bool Audio::Start(double fromSeconds)
{
    if (m_pcm.empty()) return false;
    if (!m_xa) {
        m_comInit = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
        if (FAILED(XAudio2Create(&m_xa, 0, XAUDIO2_DEFAULT_PROCESSOR))) return false;
        if (FAILED(m_xa->CreateMasteringVoice(&m_master))) return false;
    }
    if (m_voice) { m_voice->DestroyVoice(); m_voice = nullptr; }
    WAVEFORMATEX wfx = {};
    wfx.wFormatTag = WAVE_FORMAT_PCM;
    wfx.nChannels = m_channels;
    wfx.nSamplesPerSec = m_rate;
    wfx.wBitsPerSample = m_bits;
    wfx.nBlockAlign = (WORD)m_blockAlign;
    wfx.nAvgBytesPerSec = m_rate * m_blockAlign;
    if (FAILED(m_xa->CreateSourceVoice(&m_voice, &wfx))) return false;
    m_voice->SetVolume(m_volume);

    const uint32_t frames = (uint32_t)(m_pcm.size() / m_blockAlign);
    uint32_t begin = fromSeconds > 0 ? (uint32_t)(fromSeconds * m_rate) : 0;
    if (begin >= frames) begin = frames ? frames - 1 : 0;
    XAUDIO2_BUFFER buf = {};
    buf.Flags = XAUDIO2_END_OF_STREAM;
    buf.AudioBytes = (UINT32)m_pcm.size();
    buf.pAudioData = m_pcm.data();
    buf.PlayBegin = begin;
    buf.PlayLength = frames - begin;
    if (FAILED(m_voice->SubmitSourceBuffer(&buf))) return false;
    m_startOffset = (double)begin / m_rate;
    m_playing = SUCCEEDED(m_voice->Start(0));
    return m_playing;
}

void Audio::Pause()
{
    if (m_voice && m_playing) { m_voice->Stop(0); m_playing = false; }
}

void Audio::Resume()
{
    if (m_voice && !m_playing) m_playing = SUCCEEDED(m_voice->Start(0));
}

void Audio::Close()
{
    if (m_voice) { m_voice->Stop(0); m_voice->DestroyVoice(); m_voice = nullptr; }
    if (m_master) { m_master->DestroyVoice(); m_master = nullptr; }
    if (m_xa) { m_xa->Release(); m_xa = nullptr; }
    if (m_comInit) { CoUninitialize(); m_comInit = false; }
    m_playing = false;
}

double Audio::Position() const
{
    if (!m_voice) return m_startOffset;
    XAUDIO2_VOICE_STATE st;
    m_voice->GetState(&st, 0);
    return m_startOffset + (double)st.SamplesPlayed / m_rate;
}
