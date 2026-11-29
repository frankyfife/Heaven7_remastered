// Plays the soundtrack (a WAV file) through XAudio2 and reports the playback
// position, which serves as the master clock of the player.
#pragma once
#include "common.h"

struct IXAudio2;
struct IXAudio2MasteringVoice;
struct IXAudio2SourceVoice;

class Audio {
public:
    ~Audio() { Close(); }
    bool Load(const std::wstring& wavPath);     // 16 bit PCM
    bool Start(double fromSeconds);             // begin playback at this position
    void Pause();
    void Resume();
    void SetVolume(float volume) { m_volume = volume; }   // takes effect at Start
    void Close();
    double Position() const;                    // seconds into the file
    double Duration() const { return m_duration; }
    bool Playing() const { return m_playing; }

private:
    IXAudio2* m_xa = nullptr;
    IXAudio2MasteringVoice* m_master = nullptr;
    IXAudio2SourceVoice* m_voice = nullptr;
    std::vector<uint8_t> m_pcm;
    uint32_t m_rate = 44100, m_blockAlign = 4;
    uint16_t m_channels = 2, m_bits = 16;
    double m_duration = 0, m_startOffset = 0;
    bool m_playing = false, m_comInit = false;
    float m_volume = 1.0f;
};
