#!/bin/sh
# try_fault.sh: puts a fault into a file, builds, runs one test, says whether the test saw it, and puts the file back.
# In:     a file, the fault as a sed expression, and the name of a test; without these it only puts back what is left
# Out:    ends with 0 if the test saw the fault, 1 if it did not see it, 2 if it did not build, 3 if none can be said
#         without words: 0 if nothing is left behind now, 3 if something is or another run is going on
# Test:   tests/test_try_fault.sh
# Run:    sh tests/try_fault.sh src/5_play/camera.c 's/0\.005f/0.05f/' test_free_camera
#         In PowerShell sh is "& 'C:\Program Files\Git\bin\sh.exe'", and a " in the expression is written \x22.
#
# The test has to pass without the fault: see that first. One that fails anyway counts here as one that saw the fault.
#
# A run that is stopped puts the file back at once. A run that is killed outright cannot, as nothing of it is left to
# do so. So the file as it was and the file with the fault lie in build/fault/ from before the fault goes in until it
# is out again. The next call finds them there, and puts the file back if it still is, byte for byte, the one with the
# fault. If somebody has worked in it since, it is left alone, and the call says where the file as it was lies.
# Until then test.cmd refuses to run.

TRIES=10   # to put the file back, a second apart: a program that was just stopped may hold it a moment longer

cd "$(dirname "$0" | tr '\\' '/')/.." || exit 3
kept=build/fault             # the file as it was (original), with the fault (faulty), its name (file), our id (run)
said=build/fault_said.txt    # what the build or the test said
child=

put_back() {   # ends with 1 if the fault could not be taken out
    [ -d "$kept" ] || return 0
    if [ -f "$kept/file" ]; then   # written last; without it no fault has gone in
        file=$(cat "$kept/file")
        if cmp -s "$file" "$kept/faulty"; then
            tries=$TRIES   # moved into place, so that the file is never there in part
            until cp "$kept/original" "$kept/next" && mv -f "$kept/next" "$file"; do
                tries=$((tries - 1))
                [ "$tries" -gt 0 ] || { echo "$file STILL HOLDS THE FAULT; as it was it lies in $kept/original"; return 1; }
                sleep 1
            done
            echo "$file is as it was before the fault"
        elif ! cmp -s "$file" "$kept/original"; then
            echo "$file was changed after the fault went in, and is left alone. As it was before, it lies in"
            echo "$kept/original, and with the fault in $kept/faulty. Take the fault out by hand, then delete $kept/"
            return 1
        fi
    fi
    rm -rf "$kept"
}

stop() {
    trap '' INT TERM HUP
    [ -z "$child" ] || taskkill //T //F //PID "$(cat "/proc/$child/winpid")" >/dev/null 2>&1   # and all it started
    echo "stopped"
    put_back
    exit 3
}

run() {   # in the background, as sh would hear of a stop only after a program in the foreground
    "$@" > "$said" 2>&1 &
    child=$!
    wait "$child"; code=$?
    child=
}

if [ -d "$kept" ]; then
    other=$(cat "$kept/run" 2>/dev/null)
    if [ -n "$other" ] && cat "/proc/$other/cmdline" 2>/dev/null | tr '\0' ' ' | grep -q try_fault; then
        echo "another fault is being tried in this folder; wait for its end"; exit 3
    fi
    echo "an earlier run was killed; its build may still be going on: if the next build fails, try again"
    put_back || exit 3
fi
[ $# -gt 0 ] || exit 0
[ $# -eq 3 ] || { echo "usage: sh tests/try_fault.sh <file> <sed expression> <test>"; exit 3; }
file=$(printf '%s' "$1" | tr '\\' '/'); fault=$2; test=$3
[ -f "$file" ] || { echo "there is no file $file"; exit 3; }

exec < /dev/null   # run_all gives its tests no input at all, and sed -b does not start without one
trap stop INT TERM HUP
mkdir -p build && mkdir "$kept" && echo $$ > "$kept/run" && cp "$file" "$kept/original" || exit 3
sed -b -e "$fault" "$kept/original" > "$kept/faulty" || { rm -rf "$kept"; echo "sed does not understand the fault"; exit 3; }
if cmp -s "$kept/original" "$kept/faulty"; then
    rm -rf "$kept"; echo "the fault changes nothing in $file"; exit 3
fi
cp "$kept/faulty" "$kept/next" && printf '%s\n' "$file" > "$kept/file" && mv -f "$kept/next" "$file" \
    || { put_back; echo "the fault could not be put into $file"; exit 3; }

run ./build.cmd
in_build=   # what is to be said of build/
if [ "$code" -ne 0 ]; then answer="it did not build with the fault, so the test did not run"; end=2
else
    in_build="what lies in build/ still holds the fault, until the next build"
    run build/tests/run_all.exe "$test"
    case $code in
        0) answer="the test did not see the fault"; end=1 ;;
        1) answer="the test saw the fault"; end=0 ;;
        *) answer="the test could not be run"; end=3 ;;
    esac
fi
put_back || end=3
cat "$said"
echo "$answer"
[ -z "$in_build" ] || echo "$in_build"
exit "$end"
