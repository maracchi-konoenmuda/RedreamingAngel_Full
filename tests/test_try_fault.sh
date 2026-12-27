#!/bin/sh
# test_try_fault.sh: lets try_fault.sh put faults into a made-up file, with a stand-in for the build.
# In:     tests/try_fault.sh, build/tests/run_all.exe
# Out:    what was wrong; ends with 1 if anything was
# Run:    sh tests/test_try_fault.sh, after build.cmd

TURNS=600            # to wait for a file; far longer than it takes, also on a busy computer
TURN=0.1             # s, so that waiting ends after a minute or a little more
LET_GO=3             # s; a build that was told to end holds the made-up folder until its next look, 1 s at most

. "$(dirname "$0")/checks.sh" || exit 1
here=$(cd "$(dirname "$0")" && pwd) || exit 1
place=$(mktemp -d) && trap 'rm -rf "$place"' EXIT
mkdir -p "$place/made up/tests" "$place/made up/build/tests" && cd "$place/made up" || exit 1
cp "$here/try_fault.sh" tests/ && cp "$here/../build/tests/run_all.exe" build/tests/ || exit 1

try() { sh tests/try_fault.sh "$@" > said.txt 2>&1; code=$?; }
came_back() { cmp code.c as_it_was; }

# Both kinds of line ending, and no last one: a file has to come back byte for byte.
printf 'size = 5;\r\ncolor = "red";\nlast' > code.c; cp code.c as_it_was
echo 'echo "looks at the size"; grep -q "size = 5" code.c' > tests/test_size.sh
printf '@findstr "broken" code.c && exit /b 1\r\n@exit /b 0\r\n' > build.cmd

try code.c 's/size = 5/size = 6/' test_size
is_so "a fault that the test sees is told" says "the test saw the fault"
is_so "it ends with 0 then" [ "$code" -eq 0 ]
is_so "the test's words are shown" says "looks at the size"
is_so "it says that build/ still holds the fault" says "still holds the fault"
is_so "the file is back after a fault that was seen" came_back

try code.c 's/red/blue/' test_size
is_so "a fault that the test does not see is told" says "the test did not see the fault"
is_so "it ends with 1 then" [ "$code" -eq 1 ]
is_so "the file is back after a fault that was not seen" came_back

try 'code.c' 's/size/broken/' test_size
is_so "a build that fails is told" says "it did not build"
is_so "what the build said is shown" says "broken = 5"
is_so "it does not say what build/ holds then" silent_on "still holds the fault"
is_so "it ends with 2 then" [ "$code" -eq 2 ]
is_so "the file is back after a build that failed" came_back

try code.c 's/size = 7/size = 6/' test_size
is_so "a fault that changes nothing is refused" says "changes nothing"
is_so "it ends with 3 then" [ "$code" -eq 3 ]
is_so "the file is as it was after a refusal" came_back

try code.c 's/size = 5/size = 6/' test_sise
is_so "a test that is not there did not see anything" says "the test could not be run"
is_so "it ends with 3 then too" [ "$code" -eq 3 ]
is_so "the file is back after a test that is not there" came_back

try nothing.c 's/size = 5/size = 6/' test_size
is_so "a file that is not there is told" says "there is no file nothing.c"

# From here on the build takes until it is let go, or until a minute is over, if nothing stops it.
cat > build.cmd <<'END'
@echo off
echo x> building.txt
rem Looks once a second whether it is let go, and ends by itself if the test is gone.
set MOST_LOOKS=60
for /l %%i in (1,1,%MOST_LOOKS%) do if not exist go.txt ping -n 2 127.0.0.1 >nul
echo x> built.txt
END
wait_for() { left=$TURNS; until "$@" || [ "$left" -eq 0 ]; do left=$((left - 1)); sleep "$TURN"; done; }
begin() {   # and come back once the build is under way
    rm -f go.txt building.txt built.txt
    sh tests/try_fault.sh code.c 's/size = 5/size = 6/' test_size > run.txt 2>&1 & run=$!
    wait_for [ -f building.txt ]
}
holds_fault() { grep -q "size = 6" code.c; }
end_build() { echo x > go.txt; wait_for [ -f built.txt ]; }   # the build of a killed run lives on without it
trap 'echo x > go.txt; cd /; rm -rf "$place" 2>/dev/null || { sleep "$LET_GO"; rm -rf "$place"; }' EXIT

begin
is_so "the fault is in while the build runs" holds_fault
try code.c 's/red/blue/' test_size
is_so "a second run at the same time is refused" says "another fault is being tried"
is_so "the first run's fault stays in meanwhile" holds_fault
kill -TERM "$run"; wait "$run"; code=$?; cp run.txt said.txt
is_so "the file is back after a stop" came_back
is_so "a stop does not wait for the build" [ ! -f built.txt ]
is_so "a stopped run ends with 3" [ "$code" -eq 3 ]

begin; kill -KILL "$run"; wait "$run" 2>/dev/null; end_build
is_so "a killed run leaves its fault behind" holds_fault
try
is_so "the next call puts the file back" came_back
is_so "it says so" says "code.c is as it was before the fault"
is_so "it says that the killed run's build may go on" says "its build may still be going on"
is_so "it ends with 0 then" [ "$code" -eq 0 ]

begin; kill -KILL "$run"; wait "$run" 2>/dev/null; end_build
try code.c 's/red/blue/' test_size
is_so "a new fault goes into the file as it was" says "the test did not see the fault"
is_so "the file is back after both" came_back

begin; kill -KILL "$run"; wait "$run" 2>/dev/null; end_build
echo "new work" >> code.c; cp code.c with_work
try code.c 's/red/blue/' test_size
is_so "a file with new work in it is left alone" cmp code.c with_work
is_so "it says so" says "is left alone"
is_so "it says where the file as it was lies" cmp build/fault/original as_it_was
is_so "it ends with 3 then" [ "$code" -eq 3 ]

checks_end
