@echo off
rem test.cmd: builds everything, then runs all tests side by side, or only those that are named: test.cmd test_dance
rem In:     what build.cmd needs, and Git for the test of the commit check
rem Out:    what each test said; ends with 0 only if all passed
setlocal
cd /d "%~dp0" || exit /b 1
if exist build\fault (
    echo A fault of tests\try_fault.sh is still in a file, or being tried: see build\fault\file.
    echo If no such run is going on, take it out in Git Bash: sh tests/try_fault.sh
    exit /b 1
)
call "%~dp0build.cmd" || exit /b 1
build\tests\run_all.exe %*
