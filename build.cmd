@echo off
rem build.cmd: builds the viewer, the tools of the steps before it, the check, and the tests into build\. The viewer lies there itself, the tools in build\tools\, what only the compiler needs in build\obj\.
rem In:     src, tests, what stands in code: the folders in dances\ and outfits\, and stretches of a dance that is a text, dances\*.c; Visual Studio's C++ tools and a Windows SDK; NVIDIA's CUDA toolkit if the tools are to use the graphics card; the folder of NVIDIA's DLSS kit in the variable DLSS_KIT if the viewer is to have it
rem Out:    build\card.dll and build\tools\card.dll if NVIDIA's CUDA toolkit is there; build\RedreamingAngel.exe, build\tools\separate.exe, build\tools\dress.exe, build\tools\camera.exe, build\tools\read.exe, build\tools\hands.exe, build\tools\maps.exe, build\tools\poses.exe, build\tools\carry.exe, build\tools\bring.exe, build\tools\change.exe, build\tools\weigh.exe, build\tools\wish.exe, build\tools\clear.exe, build\tools\swing.exe, build\tools\join.exe, build\tools\check.exe, build\tools\same.exe, build\tools\flow.exe, build\tools\ways.exe, build\tools\make.exe, build\tools\clean.exe, build\tools\sheet.exe, build\tools\into_code.exe, build\dances\*.dll, build\outfits\*.dll, build\tests\*.exe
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
if not exist build\tools mkdir build\tools
if not exist build\dances mkdir build\dances
if not exist build\outfits mkdir build\outfits
rem A test whose source is gone, or that cannot be built, must not run on.
del /q build\tests\test_*.exe build\tests\run_all.exe 2>nul

rem What asks the graphics card is a library of its own, in CUDA. Without NVIDIA's toolkit there is none, and the tools do the same in C, to the last digit but for a chest that gives way; an old one must not stay, as it would be of
rem another version. -fmad=false: a product and a sum stay two steps, as in C, or the dance would be another one. The runtime is part of the library, so nothing has to lie beside it.
rem Made ready for the owner's card (sm_120); for any other from the RTX 20s on the driver finishes it when it is first used.
del /q build\card.dll build\tools\card.dll 2>nul
set "HELD="
if exist build\card.dll set "HELD=1"
if exist build\tools\card.dll set "HELD=1"
if defined HELD (
    echo card.dll in build\ or build\tools\ cannot be replaced: a program that uses it is still running.
    exit /b 1
)
set "NVCC="
if defined CUDA_PATH if exist "%CUDA_PATH%\bin\nvcc.exe" set "NVCC=%CUDA_PATH%\bin\nvcc.exe"
if not defined NVCC for /f "delims=" %%i in ('where nvcc.exe 2^>nul') do if not defined NVCC set "NVCC=%%i"
set CARD=-shared -std=c++17 -O3 -fmad=false -Werror all-warnings -cudart static -gencode arch=compute_75,code=sm_120 -gencode arch=compute_75,code=compute_75 -Isrc\shared -Isrc\card -Xcompiler "/utf-8 /O2 /MT /W3"
if not defined NVCC echo Without NVIDIA's CUDA toolkit build\card.dll is not built: the tools work without the graphics card, and take longer.
if not defined NVCC goto card_ready
"%NVCC%" %CARD% -Xlinker /IMPLIB:build\obj\card.lib -o build\card.dll src\card\library.cu src\card\block.cu src\card\groups.cu src\card\in_body.cu src\card\hair.cu src\card\weighing.cu src\card\painting.cu src\card\chest.cu src\card\drawing.cu src\card\level.cu src\card\light.cu && goto card_built
rem Is it our code, or can this toolkit build nothing at all, as it is older than 13.3 or does not go with this Visual Studio? An empty file tells.
del /q build\card.dll 2>nul
type nul >build\obj\nothing.cu
"%NVCC%" %CARD% -o build\obj\nothing.dll build\obj\nothing.cu >nul 2>&1 && exit /b 1
echo This CUDA toolkit cannot build build\card.dll: the tools work without the graphics card, and take longer. It was made with toolkit 13.3.
goto card_ready
:card_built
rem Each program looks for it only beside itself: the viewer in build\, the tools in build\tools\.
copy /y build\card.dll build\tools\card.dll >nul || exit /b 1
:card_ready

rem Shaders become headers, so that the program is one file. Each: its file, vs or ps, and its name without that.
for %%s in (
    "floor vs floor" "floor ps floor" "axes vs axes" "axes ps axes" "words vs words" "words ps words"
    "figure vs figure" "figure ps figure" "figure ps laid_over" "timeline vs timeline" "timeline ps timeline"
    "marks vs mark_line" "marks ps mark_line" "marks vs mark_number" "marks ps mark_number"
    "face ps face" "face vs hair_shade" "face ps hair_shade" "face ps face_line" "face ps eyes"
    "look ps look" "look ps bangs" "look vs line" "look ps line" "shadow vs shadow"
    "glow vs glow" "glow ps glow_take" "glow ps glow_smaller" "glow ps glow_larger" "glow ps glow_lay"
    "video vs video" "video ps video"
) do for /f "tokens=1-3" %%f in (%%s) do (
    fxc /nologo /WX /O3 /I src\shared /T %%g_5_1 /E %%h_%%g /Vn %%h_%%g /Fh build\obj\%%h_%%g.h src\5_play\%%f.hlsl >nul || exit /b 1
)
rem The ray-traced stage alone needs the second compiler of the Windows SDK, as fxc knows no rays (docs\adr\0014). Each: its file, and its name without _cs.
for %%s in (
    "hall_reach reach" "hall_trace trace" "hall_place place" "hall_finish take" "hall_finish smaller" "hall_finish larger" "hall_finish lay" "hall_handed hand"
) do for /f "tokens=1-2" %%f in (%%s) do (
    dxc -nologo -WX -O3 -HV 2021 -I src\shared -T cs_6_6 -E %%g_cs -Vn %%g_cs -Fh build\obj\%%g_cs.h src\5_play\%%f.hlsl >nul || exit /b 1
)

set "FLAGS=/nologo /std:c17 /utf-8 /W4 /WX /O2 /MP /MT /Zi /DUNICODE /D_UNICODE /D_CRT_SECURE_NO_WARNINGS"
rem NVIDIA DLSS for F9 on the ray-traced stage: the variable DLSS_KIT names the folder of its kit (github.com/NVIDIA/DLSS, 310.9.16), which lies outside this repo and is never in it. Without the variable there is no F9, and all else is the same. Whenever F9 starts DLSS, NVIDIA's driver looks online for newer versions of it.
set "KIT="
set "KIT_LIBS="
if not defined DLSS_KIT goto kit_ready
for %%f in ("include\nvsdk_ngx.h" "lib\Windows_x86_64\x64\nvsdk_ngx_s.lib" "lib\Windows_x86_64\rel\nvngx_dlssd.dll") do if not exist "%DLSS_KIT%\%%~f" (
    echo DLSS_KIT names a folder without %%~f.
    exit /b 1
)
set KIT=/DWITH_DLSS /external:I"%DLSS_KIT%\include" /external:W0
set KIT_LIBS="%DLSS_KIT%\lib\Windows_x86_64\x64\nvsdk_ngx_s.lib" advapi32.lib
copy /y "%DLSS_KIT%\lib\Windows_x86_64\rel\nvngx_dlssd.dll" build\ >nul || exit /b 1
:kit_ready
rem After a jump the review room works on several cores too: what swings is then worked out anew.
cl %FLAGS% %KIT% /openmp /Ibuild\obj /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\viewer.pdb /Febuild\RedreamingAngel.exe src\5_play\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\RedreamingAngel.exe.pdb /SUBSYSTEM:WINDOWS d3d12.lib dxgi.lib dxguid.lib user32.lib gdi32.lib shell32.lib ole32.lib windowscodecs.lib ^
   mfplat.lib mfreadwrite.lib mfuuid.lib strmiids.lib %KIT_LIBS% || exit /b 1

cl %FLAGS% /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\separate.pdb /Febuild\tools\separate.exe src\0_separate\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\separate.exe.pdb || exit /b 1

cl %FLAGS% /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\dress.pdb /Febuild\tools\dress.exe src\0_dress\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\dress.exe.pdb || exit /b 1

rem Measuring how the camera moved looks for many spots in many pictures, and so works on all cores.
cl %FLAGS% /openmp /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\camera.pdb /Febuild\tools\camera.exe src\1_camera\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\camera.exe.pdb || exit /b 1

cl %FLAGS% /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\read.pdb /Febuild\tools\read.exe src\1_read\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\read.exe.pdb || exit /b 1

cl %FLAGS% /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\hands.pdb /Febuild\tools\hands.exe src\1_hands\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\hands.exe.pdb || exit /b 1

rem Putting the depth maps on one scale reads thousands of pictures. It knows the room as the measuring of the camera does.
cl %FLAGS% /openmp /Isrc\shared /Isrc\1_camera /Fobuild\obj\ /Fdbuild\obj\maps.pdb /Febuild\tools\maps.exe src\1_maps\*.c src\1_camera\room.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\maps.exe.pdb || exit /b 1

rem Enlarging the pictures of the poses goes over many pixels.
cl %FLAGS% /openmp /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\poses.pdb /Febuild\tools\poses.exe src\1_poses\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\poses.exe.pdb shell32.lib || exit /b 1

rem Carrying over, changing, giving weight, clearing, swinging, joining, the check and the measuring of the moves work on all cores, by OpenMP.
cl %FLAGS% /openmp /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\carry.pdb /Febuild\tools\carry.exe src\2_carry\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\carry.exe.pdb || exit /b 1

rem What is brought from a clip made elsewhere: the earlier project's files are read by the code that took them apart, the figure of the stored movement by that of 2_carry, and bodies and feet are seen as the changes see them.
cl %FLAGS% /openmp /Isrc\shared /Isrc\0_separate /Isrc\2_change /Isrc\2_carry /Fobuild\obj\ /Fdbuild\obj\bring.pdb /Febuild\tools\bring.exe src\2_bring\*.c src\0_separate\earlier.c src\2_carry\stored.c src\2_change\body.c src\2_change\small_bones.c src\2_change\feet.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\bring.exe.pdb || exit /b 1

cl %FLAGS% /openmp /Isrc\shared /Isrc\7_flow /Fobuild\obj\ /Fdbuild\obj\change.pdb /Febuild\tools\change.exe src\2_change\*.c src\7_flow\tsume.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\change.exe.pdb || exit /b 1

rem A way of an arm that gets a tsume is measured as the moves are, so both that carry out changes take tsume.c of the measuring.
rem Whoever gives weight sees the dancers as the changes do.
cl %FLAGS% /openmp /Isrc\shared /Isrc\2_change /Fobuild\obj\ /Fdbuild\obj\weigh.pdb /Febuild\tools\weigh.exe src\2_weigh\*.c src\2_change\body.c src\2_change\small_bones.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\weigh.exe.pdb || exit /b 1

rem Whoever stays open for wishes carries out the changes and gives weight by the same code; two files are the commands of these and stay out.
set "WISHES="
for %%f in (src\2_change\*.c src\2_weigh\*.c) do if not "%%~nxf"=="change.c" if not "%%~nxf"=="weigh.c" call set "WISHES=%%WISHES%% %%f"
rem It also asks the check about the joints that it has worked out itself, so of the check it takes all but what opens and measures dances.
set "ASKED="
for %%f in (all_held by_bearing by_bounce by_herself by_hops by_steadiness compared face found held_against laid moved_by reading scene_ask stands stretches) do call set "ASKED=%%ASKED%% src\6_check\%%f.c"
cl %FLAGS% /openmp /Isrc\shared /Isrc\2_change /Isrc\2_weigh /Isrc\7_flow /Fobuild\obj\ /Fdbuild\obj\wish.pdb /Febuild\tools\wish.exe src\2_wish\*.c %WISHES% %ASKED% src\7_flow\tsume.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\wish.exe.pdb || exit /b 1

cl %FLAGS% /openmp /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\clear.pdb /Febuild\tools\clear.exe src\3_clear\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\clear.exe.pdb || exit /b 1

cl %FLAGS% /openmp /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\swing.pdb /Febuild\tools\swing.exe src\3_swing\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\swing.exe.pdb || exit /b 1

cl %FLAGS% /openmp /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\join.pdb /Febuild\tools\join.exe src\4_join\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\join.exe.pdb || exit /b 1

cl %FLAGS% /openmp /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\check.pdb /Febuild\tools\check.exe src\6_check\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\check.exe.pdb || exit /b 1

cl %FLAGS% /openmp /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\same.pdb /Febuild\tools\same.exe src\6_same\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\same.exe.pdb || exit /b 1

cl %FLAGS% /openmp /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\flow.pdb /Febuild\tools\flow.exe src\7_flow\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\flow.exe.pdb || exit /b 1

rem Whoever measures the ways of single joints opens a dancer, and finds a tsume, as the measuring of the moves does.
cl %FLAGS% /openmp /Isrc\shared /Isrc\7_flow /Fobuild\obj\ /Fdbuild\obj\ways.pdb /Febuild\tools\ways.exe src\7_ways\*.c src\7_flow\dancer.c src\7_flow\tsume.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\ways.exe.pdb || exit /b 1

cl %FLAGS% /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\make.pdb /Febuild\tools\make.exe src\8_make\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\make.exe.pdb || exit /b 1

rem Cleaning the clothes' colors goes over some 60 million pixels on all cores where there is no card.
cl %FLAGS% /openmp /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\clean.pdb /Febuild\tools\clean.exe src\9_clean\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\clean.exe.pdb || exit /b 1

cl %FLAGS% /openmp /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\sheet.pdb /Febuild\tools\sheet.exe src\9_sheet\*.c src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\sheet.exe.pdb || exit /b 1

rem Whoever writes the other texts as code reads them as those do for whom they are.
set "READERS=src\4_join\faces_text.c src\9_clean\look_text.c src\9_sheet\sheet_text.c src\0_dress\clothes_text.c"
cl %FLAGS% /Isrc\shared /Isrc\4_join /Isrc\9_clean /Isrc\9_sheet /Isrc\0_dress /Fobuild\obj\ /Fdbuild\obj\into_code.pdb /Febuild\tools\into_code.exe src\9_into_code\*.c %READERS% src\shared\*.c ^
   /link /INCREMENTAL:NO /PDB:build\obj\into_code.exe.pdb || exit /b 1

rem The code of a dance becomes a small library. How that is done lies in build\obj\code.txt: where the compiler is, what it is told, and what the linker is. wish.exe goes by it, as it compiles a file
rem as soon as somebody has changed it. Neither optimising nor C's own library: the code only gives out what is wished, and so is there in a tenth of a second.
set "CODE_COMPILES=/nologo /std:c17 /utf-8 /W4 /WX /Od /GS- /Zc:preprocessor /LD /Isrc\shared"
set "CODE_LINKS=/link /NODEFAULTLIB /NOENTRY /INCREMENTAL:NO /NOEXP /NOIMPLIB /NOLOGO "%VCToolsInstallDir%lib\x64\chkstk.obj""
del /q build\obj\code.txt build\dances\*.dll build\outfits\*.dll 2>nul
for %%c in (cl.exe) do >build\obj\code.txt echo %%~$PATH:c
>>build\obj\code.txt echo %CODE_COMPILES%
>>build\obj\code.txt echo %CODE_LINKS%
for %%c in (dances\*.c) do cl %CODE_COMPILES% /Fobuild\obj\%%~nc.code.obj /Febuild\dances\%%~nc.dll %%c %CODE_LINKS% || exit /b 1
rem All files of a folder in dances\ or outfits\ become one library, called like the folder: a dance with its faces, look and sheet; what an outfit is made of.
for %%g in (dances outfits) do for /d %%d in (%%g\*) do if exist "%%d\*.c" (
    if not exist "build\obj\%%g\%%~nxd" mkdir "build\obj\%%g\%%~nxd"
    cl %CODE_COMPILES% /MP "/Fobuild\obj\%%g\%%~nxd\\" "/Febuild\%%g\%%~nxd.dll" "%%d\*.c" %CODE_LINKS% || exit /b 1
)

rem The tests are compiled side by side. What the compiler says of one lies in build\obj\<test>.said, which goes once
rem that test is built: those that are left failed. findstr ends when the last compiler has let go of the pipe.
rem Two tests of one name would be built into one file, and one of them would never run.
del /q build\obj\*.said 2>nul
set "SOURCES=tests\0_separate\test_*.c tests\0_dress\test_*.c tests\1_camera\test_*.c tests\1_read\test_*.c tests\1_hands\test_*.c tests\1_maps\test_*.c tests\1_poses\test_*.c tests\2_bring\test_*.c tests\2_carry\test_*.c tests\2_change\test_*.c tests\2_weigh\test_*.c tests\2_wish\test_*.c tests\3_clear\test_*.c tests\3_swing\test_*.c tests\4_join\test_*.c tests\5_play\test_*.c tests\6_check\test_*.c tests\6_same\test_*.c tests\7_flow\test_*.c tests\7_ways\test_*.c tests\8_make\test_*.c tests\shared\test_*.c tests\run_all.c tests\9_clean\test_*.c tests\9_sheet\test_*.c"
for %%t in (%SOURCES%) do if exist build\obj\%%~nt.said (echo Two tests are called %%~nt, and only one of them would be run.& exit /b 1) else echo %%t was not compiled>build\obj\%%~nt.said
(for %%t in (%SOURCES%) do @start "" /b cmd /c "cl %FLAGS% /Isrc\shared /Fobuild\obj\ /Fdbuild\obj\%%~nt.pdb /Febuild\tests\%%~nt.exe %%t /link /INCREMENTAL:NO >build\obj\%%~nt.said 2>&1 && del build\obj\%%~nt.said") | findstr "^"
if exist build\obj\*.said (
    type build\obj\*.said 2>nul
    echo The tests named here could not be built.
    exit /b 1
)
echo Built build\RedreamingAngel.exe, build\tools\separate.exe, build\tools\dress.exe, build\tools\camera.exe, build\tools\read.exe, build\tools\hands.exe, build\tools\maps.exe, build\tools\poses.exe, build\tools\carry.exe, build\tools\bring.exe, build\tools\change.exe, build\tools\weigh.exe, build\tools\wish.exe, build\tools\clear.exe, build\tools\swing.exe, build\tools\join.exe, build\tools\check.exe, build\tools\same.exe, build\tools\flow.exe, build\tools\ways.exe, build\tools\make.exe, build\tools\clean.exe, build\tools\sheet.exe and build\tools\into_code.exe
exit /b 0
