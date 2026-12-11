@echo off
setlocal
cd /d "%~dp0"
if errorlevel 1 exit /b 1

set "VCVARS=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
if not exist "%VCVARS%" (
    echo Visual C++ environment script not found: "%VCVARS%" 1>&2
    exit /b 1
)

call "%VCVARS%"
if errorlevel 1 exit /b 1

if not exist "build\" mkdir "build"
if not exist "build\" (
    echo Failed to create the build directory. 1>&2
    exit /b 1
)

cl /nologo /TC /W4 /utf-8 /Od /Zi /DUNICODE /D_UNICODE src\main.c /Fo:build\main.obj /Fd:build\compiler.pdb /Fe:build\app.exe /link /DEBUG /INCREMENTAL:NO /SUBSYSTEM:WINDOWS /PDB:build\app.pdb user32.lib
exit /b %errorlevel%
