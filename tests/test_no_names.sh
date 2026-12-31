#!/bin/sh
# test_no_names.sh: looks for the names of dances and dancers in the code. None may stand there: they come from the dances themselves.
# In:     dances/<name>/names.h and the_dance.c, dances/*.txt, and the code in src/
# Out:    each place where one stands; ends with 1 if there is any
# Run:    sh tests/test_no_names.sh

cd "$(dirname "$0" | tr '\\' '/')/.." || exit 1
# In a text a line "name" or "dancer"; in code name("...") and a dancer's constant.
names=$(
    for file in dances/*.txt; do [ ! -f "$file" ] || sed -n 's/^\(name\|dancer\)[[:space:]][[:space:]]*//p' "$file" | tr -d '\r'; done
    for file in dances/*/the_dance.c; do [ ! -f "$file" ] || sed -n 's/^[[:space:]]*name("\(.*\)");.*/\1/p' "$file" | tr -d '\r'; done
    for file in dances/*/names.h; do [ ! -f "$file" ] || sed -n 's/^static const \(one_dancer\|struct dancer\|struct who\) [A-Z0-9_]* = { "\(.*\)" };.*/\2/p' "$file" | tr -d '\r'; done
)
[ "$(printf '%s\n' "$names" | wc -l)" -ge 4 ] || { echo "FAILED: a dance and its dancers were not found in dances/"; exit 1; }
if printf '%s\n' "$names" | grep -rniF -f - --include='*.c' --include='*.h' --include='*.hlsl' --include='*.hlsli' --include='*.cu' src; then
    echo "FAILED: these names of a dance or a dancer stand in the code"; exit 1
fi
echo "no name of a dance or a dancer stands in the code"
