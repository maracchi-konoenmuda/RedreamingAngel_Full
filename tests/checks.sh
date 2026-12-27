# checks.sh: what the tests in sh share, to check what a program said and to count.
# In:     said.txt in the current folder, which holds what the program said
# Out:    what was wrong; checks_end ends with 1 if anything was
# Use:    . tests/checks.sh

passed=0; failed=0

is_so() {   # is_so "what should be so" command...
    what=$1; shift
    if "$@" >/dev/null 2>&1; then passed=$((passed + 1))
    else failed=$((failed + 1)); echo "FAILED: $what; it said:"; cat said.txt; fi
}
says() { grep -qF -- "$1" said.txt; }
silent_on() { ! says "$1"; }
checks_end() { echo "$passed passed, $failed failed"; [ "$failed" -eq 0 ]; }
