#!/bin/sh
# test_dance_is_tidy.sh: looks whether the wishes of every dance in the repo stand in columns, as into_code.exe --tidy lays them.
# In:     build/tools/into_code.exe; the folders in dances/ that hold a dance's code
# Out:    each file that is not tidy; ends with 1 if there is any
# Run:    sh tests/test_dance_is_tidy.sh, after build.cmd

cd "$(dirname "$0" | tr '\\' '/')/.." || exit 1
seen=0; failed=0
for file in dances/*/the_dance.c; do
    [ -f "$file" ] || continue
    folder=${file%/*}; seen=$((seen + 1))
    build/tools/into_code.exe --tidy --check "$folder" || { failed=1; echo "FAILED: lay it in columns by: build/tools/into_code.exe --tidy $folder"; }
done
[ "$seen" -gt 0 ] || { echo "FAILED: no dance was found in dances/"; exit 1; }
exit "$failed"
