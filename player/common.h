// Shared helpers for the Heaven Seven remaster player.
#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <cstdint>
#include <string>
#include <vector>

void LogOpen(const std::wstring& path);
void Log(const char* fmt, ...);            // printf style, one line per call
std::wstring ExeDir();                     // directory of the running .exe, no trailing slash
double QpcSeconds();                       // monotonic seconds
bool FileExists(const std::wstring& path);
bool ReadFileAll(const std::wstring& path, std::vector<uint8_t>& out);
bool WriteFileAll(const std::wstring& path, const void* data, size_t size);
bool WriteBmp32(const std::wstring& path, const uint8_t* bgra, int w, int h, int pitch);
std::string Narrow(const std::wstring& s);
std::wstring Widen(const std::string& s);
