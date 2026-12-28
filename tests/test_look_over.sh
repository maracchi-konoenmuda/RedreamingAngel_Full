#!/bin/sh
# test_look_over.sh: look_over.sh with a viewer, an ffmpeg and an agy of our own in place of the real ones: nothing leaves the computer, and nothing is drawn.
# Run:    sh tests/test_look_over.sh

cd "$(dirname "$0")/.." || exit 1
place=$(mktemp -d) && trap 'rm -rf "${place:?}"' EXIT
passed=0; failed=0
check() { if [ "$1" = 0 ]; then passed=$((passed + 1)); else failed=$((failed + 1)); echo "FAILED: $2; it said: $said"; fi; }

# The first dancer goes half a metre to the audience's left between frames 10 and 20.
cat > "$place/viewer" <<'A'
#!/bin/sh
[ "$1 $3 $5 $7" = "--data --dance --hidden --out" ] || exit 1
awk '$1 == "dancer" { print $2 }' "$4" | tr -d '\r' > "$8/who"
awk -v who="$(tr '\n' ' ' < "$8/who")" -v out="$8" '
    BEGIN { n = split(who, her, " ") }
    $2 == "key" && $3 == "F6" { began = $1 }
    $2 == "write" { f = int(($1 - began) * 60 + 0.99); for (i = 1; i <= n; i++) printf "%s dances hips %.4f 1.0 0.0 wears default\n", her[i], i - 1 + (i > 1 || f <= 10 ? 0 : f >= 20 ? 0.5 : (f - 10) / 20)
                    print "bar 0 beat 0 time 0:00.00 frame " f " marker 1 section none" }
    $2 == "picture" { close(out "/" $3 ".bmp"); print "x" > (out "/" $3 ".bmp") }' "$6" > "$8/shown.txt"
A
# A sheet for each 32 frames of the look; it holds the side and the number.
cat > "$place/ffmpeg" <<'A'
#!/bin/sh
for last in "$@"; do :; done
while [ $# -gt 1 ]; do case $1 in -i) pictures=${2%/*} ;; -/filter:v) every=$(sed -n 's/.*mod(n,\([0-9]*\)).*/\1/p' "$2") ;; esac; shift; done
count=$(ls "$pictures" | grep -c 'bmp$'); shown=$(((count + every - 1) / every)); sheet=1
while [ $(((sheet - 1) * 32)) -lt $shown ]; do printf '%s' "$last" > "$(printf "$last" $sheet)"; sheet=$((sheet + 1)); done
A
cat > "$place/agy" <<'A'
#!/bin/sh
if [ "$1" = usage ]; then [ -z "$NO_USAGE" ] || exit 1; echo "Gemini Models	Weekly Limit Remaining	${LEFT:-90}%"; echo "Claude and GPT models	Weekly Limit Remaining	1%"; exit; fi
[ -z "$SILENT" ] || exit 3
[ -z "$SLOW" ] || { : > "$NOTES.now.$$"; sleep 1; ls "$NOTES".now.* | wc -l >> "$NOTES.at-once"; rm -f "$NOTES.now.$$"; }
frames=$(printf '%s' "$2" | sed -n 's/.*frame from \([0-9]*\) to \([0-9]*\)[,.].*/\1 \2/p')
echo "$frames $(ls | grep -c jpg) $(cat 1.jpg 2.jpg 3.jpg | grep -o '\(front\|side\|back\)-[a-z]*' | tr '\n' ' ')" >> "$NOTES"
# As it answers now and then: in a table, with a word before the frames, for all frames, or in a way that nobody can take apart.
if [ -n "$TABLE" ]; then
    printf 'frames | part | kind | what | sure\n|---|---|---|---|---|\nFrames 24-26 | right foot | floats | off the floor | 3\n| **12 to 13** (picture 2) | Left hand | goes into | in the skirt | 3 |\n'
    printf 'all frames | hips | leans | to her left | 2\n1 | 5-6 | neck | jerks | there and back | certain (3)\nleft knee | 20-21 | bent wrongly | sideways | 3\n'
    printf '| | shoulders | nothing | | |\nleft and right arm | nothing\nright hand, chest and back | nothing\nlegs | nothing\nleft foot | nothing\n'
    exit
fi
if [ -n "$ONE_PART" ]; then for f in 1 2 3 4 5 6 7 8 9; do echo "$f-$f | right foot | slides | a little | 1"; done; exit; fi
case "$frames" in
    "0 31") echo "24-26 | right foot | floats | it is off the floor in picture 2 | 2" ;;
    "32 63") printf '**34-35** | Right foot | floats | it hangs in the air | 3\r\n50 | head | leans | a little | 1\r\n' ;;
    "0 88") echo "Let me think about that." ;;
    "64 95") [ -z "$SHORT" ] || { echo "head | nothing"; exit; } ;;
esac
[ "$frames" = "0 88" ] || for part in head shoulders "left arm" "right arm" "left hand" "right hand" chest hips "left leg"; do echo "$part | nothing"; done
A
chmod +x "$place/viewer" "$place/ffmpeg" "$place/agy"
cat > "$place/dance.txt" <<'A'
name    A dance
song    song.wav
video   video.mp4
tempo   120
foot    1-2 left air
dancer  Somebody
mark    1 0
file    a.character
dance   a.dance
foot    3-4 left air
dancer  Another
mark    0 0
file    b.character
dance   b.dance
A
LOOKS="far near"; export LOOKS
export ASKED="$place/asked" NOTES="$place/notes"    # what is asked here is no question to anybody: it does not come among the real ones
export VIEWER="$place/viewer" FFMPEG="$place/ffmpeg" AGY="$place/agy"
look() { said=$(sh tests/look_over.sh "$place/dance.txt" "$@" 2>&1); code=$?; }

look 0 95 "$place/out"
[ $code -ne 0 ] && printf '%s' "$said" | grep -q "2 questions have no answer: this check is missing"; check $? "an answer that keeps to no form counts as none, and that is said"
her="$place/out/Somebody"
[ "$(grep -c '^dancer' "$her/alone.txt") $(grep -c 'foot\|Another\|b\.dance' "$her/alone.txt")" = "1 0" ]; check $? "each is shown by herself"
[ "$(ls "$her/sheets" | grep -c 'near.*jpg')" = 9 ]; check $? "every frame is on a sheet, from three sides"
[ "$(grep -c ' picture ' "$her/side/script.txt")" = 96 ]; check $? "each frame is a picture"
ls "$her"/*/*.bmp > /dev/null 2>&1; [ $? -ne 0 ]; check $? "the single pictures are gone"
moved=$(awk '$1 > 5 && $2 == "drag" { sum += $4 } END { print sum }' "$her/front/script.txt")
[ "$moved" -ge 109 ] && [ "$moved" -le 179 ]; check $? "the camera goes along with her, half a metre or 12 cm less or more, not $moved pixels"
[ "$(awk '$1 > 5 && $2 == "press" && $3 == "Down"' "$her/side/script.txt" | wc -l | tr -d ' ')" -ge 14 ]; check $? "and from her side it goes back as she comes nearer"
grep -q "^64 95 3 front-near side-near back-near $" "$NOTES"; check $? "one question has the same frames from three sides"
grep -q "^0 88 3 front-far side-far back-far $" "$NOTES"; check $? "and a far look follows a whole step"
grep -q "^24-35 | right foot | floats | 2 | 2.5 | it hangs in the air | near-001,near-002$" "$her/findings.txt"; check $? "findings of neighbouring frames are one: $(cat "$her/findings.txt")"
[ "$(grep -n 'right foot\|head |' "$her/findings.txt" | cut -d'|' -f2 | tr -d '\n')" = " right foot  head " ]; check $? "what is named most often and most surely stands first"
grep -q "^Answered of the near look: 3 of 3 questions" "$her/findings.txt" && grep -q "^Answered of the far look: 0 of 1 questions" "$her/findings.txt" && grep -q "^1 of the answers named nothing" "$her/findings.txt"; check $? "it says how many were answered"

count=$(wc -l < "$NOTES"); look 0 95 "$place/out" Somebody
[ $(($(wc -l < "$NOTES") - count)) = 2 ]; check $? "run again, it asks only what has no answer yet"
LOOKS=far; look 0 95 "$place/far" Somebody
[ "$(tail -n 1 "$NOTES" | cut -d' ' -f1-2) $(ls "$place/far/Somebody/answers" | grep -c near)" = "0 88 0" ]; check $? "the far look alone leaves the near one out"
awk '$2 == "drag" && $1 > 5 { print $1; exit }' "$her/front/script.txt" | awk '{ exit !($1 > 5 + 11 / 60) }'; check $? "the camera stands still as long as she only sways"
LOOKS="far near"; LEFT=5; export LEFT; look 0 95 "$place/little" Somebody
[ $code -ne 0 ] && [ -z "$(ls "$place/little/Somebody/answers")" ] && printf '%s' "$said" | grep -q "quota is nearly used up"; check $? "it stops when the quota runs out"
LEFT=15; SLOW=1; export SLOW; look 0 95 "$place/scarce" Somebody
[ "$(sort -n "$NOTES.at-once" | tail -n 1 | tr -d ' ')" = 1 ] && [ "$(ls "$place/scarce/Somebody/answers" | grep -c 'near.*txt$')" = 3 ]; check $? "with little of the quota left it asks one after another, as what is on its way is not counted yet"
unset SLOW
unset LEFT; SILENT=1; export SILENT; look 0 11 "$place/silent" Another
[ $code -ne 0 ] && printf '%s' "$said" | grep -q "2 questions have no answer"; check $? "without agy it says that the check is missing"
unset SILENT
look 0 63 "$place/out" Somebody; [ $code -ne 0 ] && printf '%s' "$said" | grep -q "other frames"; check $? "what is there of other frames is not taken for these"
SHORT=1; export SHORT; look 64 95 "$place/short" Somebody
[ $code -ne 0 ] && [ -z "$(ls "$place/short/Somebody/answers" | grep 'near.*txt$')" ]; check $? "a verdict on one part alone is no answer about all of her"
unset SHORT; NO_USAGE=1; export NO_USAGE; look 0 95 "$place/unknown" Somebody
[ -z "$(ls "$place/unknown/Somebody/answers")" ]; check $? "if nobody can say how much of the quota is left, it does not ask"
unset NO_USAGE

LOOKS=near; TABLE=1; export TABLE; look 0 31 "$place/table" Somebody; found="$place/table/Somebody/findings.txt"
[ $code -eq 0 ] && grep -q "^24-26 | right foot | floats | 1 | 3.0 | off the floor | near-001$" "$found"; check $? "a fault is found behind a word before its frames: $(cat "$found")"
grep -q "^12-13 | left hand | goes into | 1 | 3.0 | in the skirt | near-001$" "$found"; check $? "and in a row of a table"
grep -q "^5-6 | neck | jerks | 1 | 3.0 | there and back | near-001$" "$found"; check $? "and in a row that has a number of its own"
grep -q "^0-31 | hips | leans | 1 | 2.0 | to her left | near-001$" "$found"; check $? "one that is there in all frames is one of the whole sheet"
grep -q "^    near-001: left knee | 20-21 | bent wrongly | sideways | 3$" "$found"; check $? "a line that cannot be read is told as it stands"
[ "$(grep -c '^[0-9]* *near-001:\|^    near' "$found")" = 1 ] && grep -q "^0 of the answers named nothing" "$found"; check $? "and nothing else is"
unset TABLE
cp "$place/table/Somebody/answers/near-001.txt" "$place/kept.txt"; count=$(wc -l < "$NOTES"); rm "$found"
said=$(ONLY=findings VIEWER=nobody AGY=nobody sh tests/look_over.sh "$place/gone.txt" 0 31 "$place/table" 2>&1); code=$?
[ $code -eq 0 ] && grep -q "^24-26 | right foot" "$found" && [ "$(wc -l < "$NOTES")" = "$count" ] && cmp -s "$place/kept.txt" "$place/table/Somebody/answers/near-001.txt"; check $? "answers that are kept are read again without asking anybody"
ONE_PART=1; export ONE_PART; look 0 31 "$place/one-part" Somebody; unset ONE_PART
[ $code -ne 0 ] && [ -z "$(ls "$place/one-part/Somebody/answers" | grep 'txt$')" ]; check $? "nine lines about one part are no answer about all of her"

echo one > "$place/a.dance"; DATA="$place"; export DATA
look 0 31 "$place/anew" Somebody; first_time=$code; look 0 31 "$place/anew" Somebody; [ "$first_time $code" = "0 0" ]; check $? "a look over the same draft goes on"
STRIDE=4; export STRIDE; look 0 31 "$place/anew" Somebody; [ $code -ne 0 ] && printf '%s' "$said" | grep -q "other sheets"; check $? "but not with frames further apart or nearer"
unset STRIDE; DOWN=2; export DOWN; look 0 31 "$place/anew" Somebody; [ $code -ne 0 ] && printf '%s' "$said" | grep -q "other sheets"; check $? "nor with fewer of them on a sheet"
unset DOWN; echo two > "$place/a.dance"; look 0 31 "$place/anew" Somebody; [ $code -ne 0 ] && printf '%s' "$said" | grep -q "another draft"; check $? "nor when her dance was made anew under the same name"
look 5 1 "$place/none"; [ $code -ne 0 ]; check $? "frames that go backwards are refused"

echo "$passed passed, $failed failed"
[ $failed -eq 0 ]
