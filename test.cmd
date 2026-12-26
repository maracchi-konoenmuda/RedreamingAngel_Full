@echo off
rem test.cmd: builds everything, then runs all tests side by side.
setlocal
cd /d "%~dp0" || exit /b 1
call "%~dp0build.cmd" || exit /b 1
build\tests\run_all.exe
