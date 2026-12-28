#!/bin/sh
# ask_gemini.sh: asks Gemini 4 Carbon, at medium effort, one question about pictures (docs/adr/0006-gemini-as-a-second-pair-of-eyes.md).
# In:     a question, and pictures: .png, .jpg or .jpeg
# Out:    its answer, which is kept beside the pictures in build/asked/; ends with 1 if there is none
# Test:   tests/test_ask_gemini.sh
# Run:    sh tests/ask_gemini.sh "Where does the hand end and the dress begin?" build/pictures/issue-23/front.png
#         In PowerShell sh is "& 'C:\Program Files\Git\bin\sh.exe'".
#
# Pictures leave this computer by it: read in the decision which may.

MODEL=gemini-4-carbon-medium
LONGEST=${LONGEST:-240}     # seconds; an answer takes some 40, and one about many large pictures some minutes
AGY=${AGY:-agy}              # the test puts one of its own here, and has what it asks kept in ASKED

[ $# -ge 2 ] || { echo "ask_gemini.sh \"<question>\" <picture>..." >&2; exit 1; }
question=$1; shift
for picture in "$@"; do
    case "$(printf '%s' "$picture" | tr '[:upper:]' '[:lower:]')" in
        *.png|*.jpg|*.jpeg) [ -f "$picture" ] || { echo "$picture is not there" >&2; exit 1; } ;;
        *) echo "$picture is not a picture, and nothing else is sent" >&2; exit 1 ;;
    esac
done

# A folder of its own, with these pictures alone, and not under the names that they have here.
asked=${ASKED:-$(cd "$(dirname "$0")/.." && pwd)/build/asked}/$(date +%Y%m%d-%H%M%S)-$$
mkdir -p "$asked" || exit 1
count=0; names=
for picture in "$@"; do
    count=$((count + 1)); name=$count.${picture##*.}; names="$names${names:+, }$name"
    cp -- "$picture" "$asked/$name" || exit 1
done

form=" Say what you see, where in the picture, and how sure you are."
[ "$FORM" != own ] || form=     # the question itself says what the answer is to look like

cd "$asked" || exit 1
timeout "$LONGEST" "$AGY" -p "$question

The pictures lie in this folder: $names. Only look at them: run no commands and change no files.$form" \
    --model "$MODEL" --mode plan --sandbox --add-dir "$asked" > answer.txt 2>&1
code=$?
cat answer.txt
[ $code -eq 0 ] && [ -s answer.txt ] || { echo "Gemini gave no answer (agy ended with $code): this check is missing, say so." >&2; exit 1; }
