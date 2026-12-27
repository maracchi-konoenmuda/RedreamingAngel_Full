@echo off
rem build.cmd: builds the viewer and its tests into build\.
rem In:     src\5_play, tests; Visual Studio's C++ tools and a Windows SDK
rem Out:    build\RedreamingAngel.exe, build\tests\*.exe
setlocal
cd /d "%~dp0" || exit /b 1

if "%VSCMD_ARG_TGT_ARCH%"=="x64" goto tools_ready
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set "VS="
set "PATH=%PATH%;%ProgramFiles(x86)%\Microsoft Visual Studio\Installer"
if exist "%VSWHERE%" for /f "usebackq delims=" %%i in (`call "%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS=%%i"
if not defined VS (
    echo Visual Studio with "Desktop development with C++" is needed, and was not found.
    exit /b 1
)
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
:tools_ready

if not exist build\obj mkdir build\obj
if not exist build\tests mkdir build\tests
rem A test whose source is gone must not run on.
del /q build\tests\test_*.exe 2>nul

rem Shaders become headers, so that the program is one file.
for %%s in (floor axes words figure timeline) do (
    fxc /nologo /WX /O3 /T vs_5_1 /E %%s_vs /Vn %%s_vs /Fh build\obj\%%s_vs.h src\5_play\%%s.hlsl >nul || exit /b 1
    fxc /nologo /WX /O3 /T ps_5_1 /E %%s_ps /Vn %%s_ps /Fh build\obj\%%s_ps.h src\5_play\%%s.hlsl >nul || exit /b 1
)

fxc /nologo /WX /O3 /T vs_5_1 /E mark_line_vs /Vn mark_line_vs /Fh build\obj\mark_line_vs.h src\5_play\marks.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T ps_5_1 /E mark_line_ps /Vn mark_line_ps /Fh build\obj\mark_line_ps.h src\5_play\marks.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T vs_5_1 /E mark_number_vs /Vn mark_number_vs /Fh build\obj\mark_number_vs.h src\5_play\marks.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T ps_5_1 /E mark_number_ps /Vn mark_number_ps /Fh build\obj\mark_number_ps.h src\5_play\marks.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T ps_5_1 /E laid_over_ps /Vn laid_over_ps /Fh build\obj\laid_over_ps.h src\5_play\figure.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T ps_5_1 /E face_ps /Vn face_ps /Fh build\obj\face_ps.h src\5_play\face.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T vs_5_1 /E hair_shade_vs /Vn hair_shade_vs /Fh build\obj\hair_shade_vs.h src\5_play\face.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T ps_5_1 /E hair_shade_ps /Vn hair_shade_ps /Fh build\obj\hair_shade_ps.h src\5_play\face.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T ps_5_1 /E face_line_ps /Vn face_line_ps /Fh build\obj\face_line_ps.h src\5_play\face.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T ps_5_1 /E eyes_ps /Vn eyes_ps /Fh build\obj\eyes_ps.h src\5_play\face.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T ps_5_1 /E look_ps /Vn look_ps /Fh build\obj\look_ps.h src\5_play\look.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T ps_5_1 /E bangs_ps /Vn bangs_ps /Fh build\obj\bangs_ps.h src\5_play\look.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T vs_5_1 /E shadow_vs /Vn shadow_vs /Fh build\obj\shadow_vs.h src\5_play\shadow.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T vs_5_1 /E glow_vs /Vn glow_vs /Fh build\obj\glow_vs.h src\5_play\glow.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T ps_5_1 /E glow_take_ps /Vn glow_take_ps /Fh build\obj\glow_take_ps.h src\5_play\glow.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T ps_5_1 /E glow_smaller_ps /Vn glow_smaller_ps /Fh build\obj\glow_smaller_ps.h src\5_play\glow.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T ps_5_1 /E glow_larger_ps /Vn glow_larger_ps /Fh build\obj\glow_larger_ps.h src\5_play\glow.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T ps_5_1 /E glow_lay_ps /Vn glow_lay_ps /Fh build\obj\glow_lay_ps.h src\5_play\glow.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T vs_5_1 /E line_vs /Vn line_vs /Fh build\obj\line_vs.h src\5_play\look.hlsl >nul || exit /b 1
fxc /nologo /WX /O3 /T ps_5_1 /E line_ps /Vn line_ps /Fh build\obj\line_ps.h src\5_play\look.hlsl >nul || exit /b 1

set "FLAGS=/nologo /std:c17 /utf-8 /W4 /WX /O2 /MP /MT /Zi /DUNICODE /D_UNICODE /D_CRT_SECURE_NO_WARNINGS"
cl %FLAGS% /Ibuild\obj /Fobuild\obj\ /Fdbuild\obj\viewer.pdb /Febuild\RedreamingAngel.exe src\5_play\*.c ^
   /link /INCREMENTAL:NO /SUBSYSTEM:WINDOWS d3d12.lib dxgi.lib dxguid.lib user32.lib gdi32.lib shell32.lib ole32.lib windowscodecs.lib || exit /b 1

for %%t in (tests\5_play\test_*.c tests\run_all.c) do (
    cl %FLAGS% /Fobuild\obj\ /Fdbuild\obj\%%~nt.pdb /Febuild\tests\%%~nt.exe %%t /link /INCREMENTAL:NO || exit /b 1
)
echo Built build\RedreamingAngel.exe
