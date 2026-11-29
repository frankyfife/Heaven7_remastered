@echo off
rem Builds Heaven7Remaster.exe (64 bit) into ..\build\dist and puts h7host.dll next to it
rem in ..\build\dist\remaster (run ..\host\build.bat first).
setlocal
set "VS=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools"
call "%VS%\VC\Auxiliary\Build\vcvarsall.bat" x64 >nul || exit /b 1
set "SRC=%~dp0"
set "OUT=%~dp0..\build\dist"
set "OBJ=%~dp0..\build\obj64p"
if not exist "%OUT%\remaster" mkdir "%OUT%\remaster"
if not exist "%OBJ%" mkdir "%OBJ%"
rc /nologo /c65001 /fo "%OBJ%\player.res" "%SRC%player.rc" || exit /b 1
cl /nologo /std:c++17 /O2 /W3 /EHsc /MT /DUNICODE /D_UNICODE /D_CRT_SECURE_NO_WARNINGS /utf-8 ^
   "%SRC%main.cpp" "%SRC%farm.cpp" "%SRC%gfx.cpp" "%SRC%audio.cpp" "%SRC%unpack.cpp" "%SRC%common.cpp" ^
   /Fo"%OBJ%\\" /Fe"%OUT%\Heaven7Remaster.exe" ^
   /link /SUBSYSTEM:WINDOWS /MANIFEST:NO "%OBJ%\player.res" user32.lib gdi32.lib kernel32.lib || exit /b 1
copy /y "%~dp0..\build\run\h7host.dll" "%OUT%\remaster\h7host.dll" >nul || exit /b 1
echo built %OUT%\Heaven7Remaster.exe
