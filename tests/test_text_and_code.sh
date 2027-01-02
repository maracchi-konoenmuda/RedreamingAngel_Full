#!/bin/sh
# test_text_and_code.sh: takes ReDreaming Angel out of git twice, as the last text that it was and as the first code that came of it, and sees that today's programs read the same from both, in every field.
# In:     git with its history; build/tools/into_code.exe
# Out:    what was wrong; ends with 1 if anything was
# Run:    sh tests/test_text_and_code.sh, after build.cmd
#
# So whoever changes the words of the code, or how either is read, has all that a real dance ever said to hold it against. The dance as it is now is not looked at: it goes on, and has no text any more.
# If words are meant to change, so that the first code cannot be compiled any longer, FIRST_CODE becomes the first commit whose code can, once somebody has seen that it says the same as FIRST_CODE's did.

LAST_TEXT=01974b9     # "Decisions: Trust the depth and facing maps fully (#28)": all 888 wishes are lines
FIRST_CODE=7abaa72    # "Dance: Let ReDreaming Angel stand as code, and take its text away (#122)"

. "$(dirname "$0" | tr '\\' '/')/checks.sh" || exit 1
cd "$(dirname "$0" | tr '\\' '/')/.." || exit 1
place=build/tests/text_and_code
mkdir -p "$place" && rm -rf build/tests/text_and_code/* && mkdir "$place/code" "$place/clothes" || exit 1
of_git() { git show "$1:$2" > "$place/$3" 2> "$place/said.txt" || { echo "FAILED: git has no $2 of $1; a clone needs its whole history: git fetch --unshallow"; exit 1; }; }
tool() { "$OLDPWD/build/tools/into_code.exe" "$@" > said.txt 2>&1; }

for kind in txt faces look sheet; do of_git $LAST_TEXT "dances/redreaming-angel.$kind" "text.$kind"; done
of_git $LAST_TEXT dances/eldreda-black.clothes black.clothes
for file in $(git ls-tree -r --name-only $FIRST_CODE dances/redreaming-angel); do of_git $FIRST_CODE "$file" "code/$(basename "$file")"; done
of_git $FIRST_CODE outfits/eldreda-black/clothes.c clothes/clothes.c
# In code a shape of a hand is known once a wish names it: so of the text's only these count, in the order in which they are named. They go before the first wish, and all else stays.
awk 'FNR == NR { if ($1 == "shape") is[$2] = $0
                 if ($1 == "change") for (i = 5; i < NF; i++) if ($i == "fingers" && ($(i + 1) in is) && !($(i + 1) in named)) { named[$(i + 1)] = 1; shapes = shapes is[$(i + 1)] "\n" }
                 next }
     $1 == "shape" { next }
     $1 == "change" && !put { printf "%s", shapes; put = 1 }
     { print }' "$place/text.txt" "$place/text.txt" > "$place/dance.txt"
wishes=$(grep -c "^change" "$place/text.txt")
cd "$place" || exit 1

is_so "the first code of the dance compiles with the words of today" tool --compile code
is_so "and so does that of the black clothes" tool --compile clothes
is_so "text and code are the same dance, in every field" tool --same-dance code --dance dance.txt
is_so "with every wish that stood in the text" says " $wishes changes, 9 shapes"
is_so "and each wish asks for the same shape of a hand, by how its fingers lie" tool --same code --dance dance.txt
for kind in faces look sheet; do is_so "text and code say the same $kind" tool --$kind text.$kind --same code/$kind.c --dance dance.txt; done
is_so "and the same clothes" tool --clothes black.clothes --same clothes/clothes.c
echo "$wishes wishes"
checks_end
