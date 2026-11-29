@echo off
rem Builds the development tool farmtest.exe (64 bit) into ..\build\tools
setlocal
set "VS=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools"
call "%VS%\VC\Auxiliary\Build\vcvarsall.bat" x64 >nul || exit /b 1
set "OUT=%~dp0..\build\tools"
set "OBJ=%~dp0..\build\obj64"
if not exist "%OUT%" mkdir "%OUT%"
if not exist "%OBJ%" mkdir "%OBJ%"
cl /nologo /std:c++17 /O2 /W3 /EHsc /MT /DUNICODE /D_UNICODE /D_CRT_SECURE_NO_WARNINGS ^
   "%~dp0farmtest.cpp" "%~dp0farm.cpp" "%~dp0unpack.cpp" "%~dp0common.cpp" ^
   /Fo"%OBJ%\\" /Fe"%OUT%\farmtest.exe" /link /SUBSYSTEM:CONSOLE || exit /b 1
echo built %OUT%\farmtest.exe
