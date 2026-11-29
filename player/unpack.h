// Turns the original, UPX-packed HEAVEN7W.EXE into the engine executable the
// remaster runs: same code and data, unpacked, with the DirectDraw / DirectSound
// / USER32 / WINMM imports bound to h7host.dll.
#pragma once
#include <string>

// Returns true on success; on failure `error` holds a message for the user.
bool BuildEngineExe(const std::wstring& originalExe, const std::wstring& engineExe,
                    const char* hostDllName, std::wstring& error);
