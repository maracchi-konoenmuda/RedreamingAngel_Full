#!/bin/sh
# test_run_all.sh: lets run_all.exe run tiny made-up tests in a made-up folder, and reads what it says and keeps.
# Run:    sh tests/test_run_all.sh, after build.cmd

runner=$(cd "$(dirname "$0")/../build/tests" && pwd)/run_all.exe
place=$(mktemp -d) && trap 'rm -rf "$place"' EXIT
cd "$place" && mkdir -p tests build/tests || exit 1
passed=0; failed=0

is_so() {   # is_so "what should be so" command...
    what=$1; shift
    if "$@" >/dev/null 2>&1; then passed=$((passed + 1))
    else failed=$((failed + 1)); echo "FAILED: $what; it said:"; cat said.txt; fi
}
run() { "$runner" "$@" > said.txt 2>&1; code=$?; tr -d '\r' < said.txt > lines.txt; mv lines.txt said.txt; }
says() { grep -qF -- "$1" said.txt; }
silent_on() { ! says "$1"; }
kept_words() { cat "build/tests/failed/test_bad-$1.txt" 2>/dev/null; }

echo 'echo all is well' > tests/test_good.sh
printf 'echo "words of the first run"\nexit 1\n' > tests/test_bad.sh
cp "$SYSTEMROOT/System32/hostname.exe" build/tests/test_program.exe || exit 1   # any program that ends with 0

run
is_so "a run with a failed test ends with 1" [ "$code" -eq 1 ]
is_so "all tests run without a name" says "1 of 3 tests failed"
is_so "a passed test's words are shown" says "all is well"
tail -n 2 said.txt > last.txt
is_so "the last lines name the failed test and where its words are" \
    grep -qxF 'FAILED test_bad.sh: build\tests\failed\test_bad-1.txt' last.txt
is_so "the last lines name no passed test" [ "$(grep -c FAILED last.txt)" -eq 1 ]
is_so "the failed test's words are kept" [ "$(kept_words 1)" = "words of the first run
ended with 1" ]

printf 'echo "words of the second run"\nexit 7\n' > tests/test_bad.sh
run
is_so "the next failure is kept beside the first" says 'build\tests\failed\test_bad-2.txt'
is_so "the first failure's words are still there" [ "$(kept_words 1 | head -n 1)" = "words of the first run" ]
is_so "the second failure's words and code are kept" [ "$(kept_words 2)" = "words of the second run
ended with 7" ]

run test_good
is_so "a named test runs alone" says "0 of 1 tests failed"
is_so "a named test that passes ends with 0" [ "$code" -eq 0 ]
is_so "a named test leaves the others out" silent_on "test_bad"
run test_program
is_so "a test program can be named too" says "passed test_program.exe"
is_so "a test program runs alone" says "0 of 1 tests failed"

run test_god
is_so "a name that no test has is told" says 'no test is called "test_god"'
is_so "the names there are, are told" says "test_good"
is_so "a name that no test has ends with 2" [ "$code" -eq 2 ]
run test_good test_god
is_so "nothing runs if one of two names is wrong" silent_on "all is well"

rm tests/* build/tests/test_program.exe
run
is_so "a folder without tests does not pass" [ "$code" -ne 0 ]

echo "$passed passed, $failed failed"
[ "$failed" -eq 0 ]
