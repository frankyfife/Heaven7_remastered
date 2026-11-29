@echo off
rem Builds h7host.dll (32 bit, static CRT) into ..\build\run
setlocal
set "VS=C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools"
call "%VS%\VC\Auxiliary\Build\vcvarsall.bat" x86 >nul || exit /b 1
set "OUT=%~dp0..\build\run"
set "OBJ=%~dp0..\build\obj"
if not exist "%OUT%" mkdir "%OUT%"
if not exist "%OBJ%" mkdir "%OBJ%"
cl /nologo /O2 /W3 /MT /EHsc /LD "%~dp0h7host.c" "%~dp0h7gpu.cpp" /Fo"%OBJ%\\" /Fe"%OUT%\h7host.dll" ^
   /link /DEF:"%~dp0h7host.def" /IMPLIB:"%OBJ%\h7host.lib" /PDB:"%OBJ%\h7host.pdb" user32.lib kernel32.lib winmm.lib || exit /b 1
echo built %OUT%\h7host.dll
