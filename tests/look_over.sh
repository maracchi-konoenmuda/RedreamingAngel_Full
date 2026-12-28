#!/bin/sh
# look_over.sh: has Gemini look over a draft of the dance, each dancer by herself, frame by frame, from three sides (docs/adr/0006-gemini-as-a-second-pair-of-eyes.md).
# In:     the draft's text file, the first and the last frame of the timeline, a folder for all that comes out, and the names of the dancers, if not all
# Out:    in that folder <dancer>/findings.txt, what was named most often and most surely first, with the sheet to see it in, and before it what could not be read; the sheets and answers,
#         and lines.txt, each line of the answers as it was taken
# Test:   tests/test_look_over.sh
# Run:    DATA="<main folder>/data" sh tests/look_over.sh build/tries/i1/redreaming-angel.txt 0 745 build/looked-over/i1
#         Run again, it goes on where it stopped: what is there already is not made or asked once more. So another draft needs another folder.
#
# DATA is the folder that the draft's own paths are seen from. VIEWER is the review room's program, if it is not build/RedreamingAngel.exe.
# ONLY=pictures stops before anything is asked. ONLY=findings makes and asks nothing: it reads the answers again that a folder holds, of whatever draft they are,
# and needs neither the viewer nor the draft's files. Only our own renders leave this computer.

VIEWER=${VIEWER:-build/RedreamingAngel.exe}
DATA=${DATA:-data}
FFMPEG=${FFMPEG:-ffmpeg}
AGY=${AGY:-agy}              # as in ask_gemini.sh
AT_ONCE=${AT_ONCE:-16}       # questions side by side
LONGEST=${LONGEST:-600}      # seconds for one answer; with 96 frames in it one takes some minutes
VIEWERS=${VIEWERS:-3}        # hidden viewers side by side; each reads all of her files, and keeps a core or two busy
ACROSS=${ACROSS:-8}; DOWN=${DOWN:-4}           # frames on a sheet
WIDTH=${WIDTH:-400}; HEIGHT=${HEIGHT:-624}     # of one frame, in pixels
LOOKS=${LOOKS:-far}          # far: every STRIDEth frame, so that one sheet shows whole steps; "far near": then every frame too, which costs STRIDE times as much
STRIDE=${STRIDE:-8} 
LEAST_LEFT=${LEAST_LEFT:-10} # percent of the quota; below that no more is asked
VERDICTS=${VERDICTS:-8}      # different ones of the 12 parts that are asked about: an answer about fewer is none
EACH_COSTS=${EACH_COSTS:-4}  # percent that one question may still take while its answer is on the way

say() { echo "$(date +%H:%M:%S) $*"; }

# --- Pictures -------------------------------------------------------------------------------------------------------------------------------

hidden() { "$VIEWER" --data "$DATA" --dance "$1" --hidden "$2/script.txt" --out "$2" || { tail -n 2 "$2/shown.txt" >&2; return 1; }; }

# The moment at which a frame is shown, as a hidden run counts 60 pictures a second. The song begins at AT; before that the camera takes its place.
MOMENTS='function due(f) { return AT + f / 60 - (f ? 0.008 : 0) } BEGIN { AT = 5 }'

# Where the hips of each dancer are in each frame.
places() {
    [ -s "$out/places.txt" ] && return
    mkdir -p "$out/places" && awk -v first="$first" -v last="$last" "$MOMENTS"' BEGIN {
        print "0 size 200 200\n0 key H\n0 key F5\n" AT " key F6"
        for (f = first; f <= last; f++) printf "%.4f write\n", due(f) }' > "$out/places/script.txt"
    hidden "$dance" "$out/places" || return 1
    awk '$2 == "dances" && $3 == "hips" { her[++n] = $1 " " $4 " " $5 " " $6 }
         $1 == "bar" { for (i = 1; i < NF; i++) if ($i == "frame") for (k = 1; k <= n; k++) print $(i + 1), her[k]; n = 0 }' \
        "$out/places/shown.txt" > "$out/places.txt"
}

# The dance's text with her alone, and without what only the other programs need.
alone() {
    awk -v her="$1" '$1 == "dancer" { any = 1; mine = $2 == her }
        !any && $1 ~ /^(name|song|video|tempo|beats|first-bar|begins|section)$/ || mine && $1 ~ /^(dancer|mark|file|dance)$/' "$dance"
}

# The viewer has no camera that goes along with a dancer. So the script drags it to her, as a hand would: across and up with the right button,
# nearer or farther with the arrow keys. What a drag does stands in src/5_play/camera.c and controls.c.
# It stays where it is until her hips are ROAM from the middle: if it went along with each breath, feet that stand would seem to slide.
camera() {   # <dancer> <side>
    awk -v her="$1" -v side="$2" -v first="$first" -v last="$last" -v width="$WIDTH" -v height="$HEIGHT" "$MOMENTS"'
        function whole(n) { return sprintf("%.0f", n) + 0 }
        function go(when, f,    dx, dy, dz, right, down) {
            dx = x[f] - tx; dy = middle - ty; dz = z[f] - tz
            right = whole(-(dx * rx + dz * rz) / metre); down = whole((dx * ux + dy * uy + dz * uz) / metre)
            tx += (down * ux - right * rx) * metre; ty += down * uy * metre; tz += (down * uz - right * rz) * metre
            if (right || down) printf "%.4f drag right %d %d\n", when, right, down
        }
        function ahead(f) { return -(x[f] - tx) * sin(turn) - (z[f] - tz) * cos(turn) }
        function walk(way) { tx -= sin(turn) * way; tz -= cos(turn) * way }
        $2 == her { x[$1] = $3; z[$1] = $5; if (!hips) hips = $4 }
        END {
            if (!hips) { print "nobody by the name of " her " dances there" > "/dev/stderr"; exit 1 }
            VIEW = 2 * 0.31530; TURN = 0.005; TILT = 0.09; START = 8; CLOSER = 0.9; GO = 2 / 60; ROAM = 0.12    # m
            shown = 2.25 * hips; middle = 0.98 * hips            # so much of the height is seen: from below the floor to above her head
            turns = side == "front" ? 0 : side == "side" ? 314 : 628    # pixels; 0, 90 and 180 degrees
            turn = turns * TURN
            notches = whole(log(shown / VIEW / START) / log(CLOSER))
            metre = VIEW * START * CLOSER ^ notches / height     # of one pixel
            rx = -cos(turn); rz = sin(turn); ux = -sin(turn) * sin(TILT); uy = cos(TILT); uz = -cos(turn) * sin(TILT)
            ty = 1
            printf "0 size %d %d\n0 key H\n0 key F5\n0 drag left %d 0\n0 wheel %d\n", width, height, turns, notches
            way = ahead(first); steps = whole((way < 0 ? -way : way) / GO); key = way > 0 ? "Up" : "Down"
            if (steps) { printf "0.992 press %s\n%.4f release %s\n", key, 0.992 + steps / 60, key; walk((way > 0 ? 1 : -1) * steps * GO) }
            go(AT - 0.5, first)
            print AT " key F6"
            key = ""
            for (f = first; f <= last; f++) {
                if (key) printf "%.4f release %s\n", due(f), key
                key = ""
                far = sqrt((x[f] - tx) ^ 2 + (z[f] - tz) ^ 2)
                if (far > ROAM) comes = 1
                if (comes) go(due(f), f)
                printf "%.4f picture %05d\n", due(f), f
                if (f == last) break
                way = comes ? ahead(f + 1) : 0
                if (way <= GO && way >= -GO) comes = 0           # there; it stays now
                else {                                           # the key is held until the next frame
                    key = way > 0 ? "Up" : "Down"
                    printf "%.4f press %s\n", due(f), key
                    walk(way > 0 ? GO : -GO)
                }
            }
        }' "$out/places.txt"
}

# The viewer draws a dark stage and has no other. So the sheets are made brighter, for dark clothes to stand out from it.
sheets() {   # <pictures> <how the sheets' names begin> <every so many frames>
    cat > "$1/filter.txt" <<F
eq=gamma=1.7,drawtext=fontfile='C\:/Windows/Fonts/arialbd.ttf':text='%{eif\:n+$first\:d}':x=8:y=6:fontsize=36:fontcolor=yellow:box=1:boxcolor=black,select='not(mod(n,$3))',tile=${ACROSS}x$DOWN:padding=4:color=white
F
    "$FFMPEG" -v error -nostdin -y -start_number "$first" -i "$1/%05d.bmp" -/filter:v "$1/filter.txt" -fps_mode vfr -q:v 2 "$2%03d.jpg"
}

# One dancer from one side, for both looks at her. The single pictures go as soon as the sheets are there, as they are large.
pictures() {   # <dancer> <side>
    sheets="$out/$1/sheets"; run="$out/$1/$2"
    [ -f "$sheets/$2.done" ] && return
    mkdir -p "$run" "$sheets"
    camera "$1" "$2" > "$run/script.txt" && hidden "$out/$1/alone.txt" "$run" || return 1
    [ "$(ls "$run" | grep -c '\.bmp$')" -eq $((last - first + 1)) ] || { echo "$1, $2: there is not a picture for each frame" >&2; return 1; }
    sheets "$run" "$sheets/$2-near-" 1 && sheets "$run" "$sheets/$2-far-" "$STRIDE" || return 1
    rm -f "${run:?}"/[0-9]*.bmp; : > "$sheets/$2.done"
}

# --- Questions ------------------------------------------------------------------------------------------------------------------------------

question() {   # <near or far> <first> <last frame of the sheet>
    if [ "$1" = near ]; then time="every frame from $2 to $3, 1/60 of a second apart, so neighbours hardly differ"
    else time="every ${STRIDE}th frame from $2 to $3"; fi
    cat <<Q
Three sheets of the same frames of one 3D anime dancer: picture 1 from the front of the stage, 2 from a side of the stage, 3 from behind it. The yellow numbers are the frames: $time.

She stands calmly or dances, and may face any way. Meant to be so: the anime style, her horns or ears, a wide costume, heels higher than toes in her high-heeled shoes, the dark stage and her shadow. How hair and costume hang does not matter.

Go down her as a strict animator who looks for what is still wrong in a draft, and give a verdict on each part by itself:
head and neck; shoulders; left arm; right arm; left hand; right hand; chest and back; hips; left leg; right leg; left foot; right foot. Left and right are her own.
- Arms and hands: where exactly do fist, fingers and forearm end, and the body and the clothes begin? Is there air or touch between them, or is a piece of them swallowed?
- Head, chest, back, hips: draw the line from the middle between her feet over the hips and the neck to the head, from the front, the side and behind. Is it upright, or which way does it tip?
- Legs and feet: the camera shifts now and then, and all of the picture with it, so go by the dots of the floor beside each shoe and not by the edge of the picture. In which frames is each foot down, in which in the air? Is that one natural step, or does it float, sink, slide by more than half its own width from the dots, or go up and down more than once?
- Everything: does it bend as no body can, jerk, or go there and back without a reason?

Answer with nothing but lines, no other words. For a part with a fault, a line for each fault:
first frame-last frame | part | kind | what is wrong in a few words, and in which picture it is seen | sure
kind is one of: goes into, bent wrongly, leans, floats, sinks, slides, jerks, other. sure is a number from 1 (perhaps) to 3 (certain).
For a part without one:
part | nothing
Q
}

left() { "$AGY" usage 2>/dev/null | awk '/^Gemini/ { for (i = 1; i <= NF; i++) if ($i ~ /%$/) { p = $i + 0; if (!n++ || p < least) least = p } } END { print n ? least : 0 }'; }    # what does not say so counts as nothing

# What a line of an answer says. Gemini does not always keep to the form: it writes "Frames 24-26", or a table whose rows begin and end with "|".
# read_line() gives back FAULT, with from, to, part, kind, what and sure; NOTHING, with part; NO_VERDICT, for what is no word about her; or UNREAD: it may be a fault, and
# nobody can tell which. from is "" if a fault has no frames: then it holds for all of the sheet.
READ='
    function plain(s) { gsub(/[*`\r\t]/, " ", s); gsub(/^[ -]+|[ ]+$/, "", s); return s }
    function read_line(line,    n, f, i, first, numbers, k) {
        from = to = part = kind = what = ""; sure = 1
        line = plain(line); gsub(/^[|] *| *[|]$/, "", line)
        n = split(line, f, "|")
        for (i = 1; i <= n; i++) f[i] = plain(f[i])
        if (line ~ /^[-:| ]*$/ || tolower(f[1]) ~ /^nothing[.]?$/) return "NO_VERDICT"
        if (n < 2) return line ~ /[0-9]/ ? "UNREAD" : "NO_VERDICT"
        for (i = 2; i <= n && i <= 3; i++) if (tolower(f[i]) ~ /^(nothing|none)/) { part = tolower(f[i - 1]); return "NOTHING" }
        first = f[1] ~ /^[0-9]+[.)]?$/ && f[2] ~ /^[^0-9]*[0-9]+[^0-9]+[0-9]+$/ ? 2 : 1      # its rows are numbered
        if (n < first + 3) return "UNREAD"
        if (tolower(f[first + 1]) == "part" && tolower(f[first + 2]) == "kind") return "NO_VERDICT"
        part = tolower(f[first + 1]); kind = tolower(f[first + 2]); what = f[first + 3]
        if (n > first + 3) { gsub(/[^0-9.]/, " ", f[first + 4]); sure = f[first + 4] + 0; if (sure < 1) sure = 1; if (sure > 3) sure = 3 }
        if (!split(part, k, /[^0-9]+/) || part ~ /[0-9]/) return "UNREAD"      # the frames stand elsewhere than they should
        gsub(/[(][^)]*[)]|picture[s]? *[0-9]+/, " ", f[first])                 # "24-26 (picture 2)"
        numbers = split(f[first], k, /[^0-9]+/)
        for (i = 1; i <= numbers; i++) if (k[i] != "") { if (from == "" || k[i] + 0 < from) from = k[i] + 0; if (k[i] + 0 > to + 0) to = k[i] + 0 }
        return "FAULT"
    }
    # Which of the 12 parts a name stands for, each as a word in PARTS: two may stand in one line, and "hands" are both.
    function parts_of(name,    n, piece, i, side, limb, sides, all) {
        if (name ~ /(all|every|any).*(other|else|part|rest)|^(the )?(rest|others|everything)/) return PARTS
        gsub(/[,;\/&+]| and /, "|", name)
        n = split(name, piece, "|"); all = ""; side = ""
        for (i = 1; i <= n; i++) {
            sides = ""
            if (piece[i] ~ /left|both/) sides = "left"
            if (piece[i] ~ /right|both/) sides = sides " right"
            limb = piece[i] ~ /hand|fist|finger|wrist/ ? "hand" : piece[i] ~ /arm|elbow/ ? "arm" : piece[i] ~ /foot|feet|ankle|toe|heel|shoe/ ? "foot" : piece[i] ~ /leg|knee|thigh|shin/ ? "leg" : ""
            if (piece[i] ~ /head|neck/) all = all " head"
            else if (piece[i] ~ /shoulder/) all = all " shoulders"
            else if (piece[i] ~ /chest|back|spine|torso/) all = all " chest"
            else if (piece[i] ~ /hip|pelvis|waist/) all = all " hips"
            else if (limb == "") { if (sides != "") side = side " " sides }        # "left and right hand": the hand comes yet
            else {
                if (sides != "") side = side " " sides
                if (side == "") side = "left right"                                # "hands"
                if (side ~ /left/) all = all " left-" limb
                if (side ~ /right/) all = all " right-" limb
                side = sides                                                       # "left hand and forearm": the forearm is the left one too
            }
        }
        return all
    }
    BEGIN { PARTS = "head shoulders left-arm right-arm left-hand right-hand chest hips left-leg right-leg left-foot right-foot" }'

# An answer has a verdict on most of the parts that are asked about. What counts is how many different ones they are, and not how many lines.
answered() {   # <answer>
    awk -v least="$VERDICTS" "$READ"'
        { is = read_line($0); if (is == "FAULT" || is == "NOTHING") { n = split(parts_of(part), p, " "); for (i = 1; i <= n; i++) if (!(p[i] in told)) { told[p[i]]; count++ } } }
        END { exit !(count >= least) }' "$1"
}
how_many_answered() {   # <dancer> <near or far>
    ( count=0; for answer in "$out/$1/answers/$2"-*.txt; do [ -f "$answer" ] && answered "$answer" && count=$((count + 1)); done; echo $count )
}

# The quota shows only what is answered. So each question on its way counts as much as it may cost, and the next waits until there is room for it.
allowed() {   # <name of the question>; one after another, or two would both take the last of it
    while :; do
        while ! mkdir "$out/asking/lock" 2>/dev/null; do sleep 0.2; done
        others=$(ls "$out/asking" | grep -vc '^lock$')
        if [ $(($(left) - (others + 1) * EACH_COSTS)) -ge "$LEAST_LEFT" ]; then may=0; : > "$out/asking/$1"; elif [ "$others" -eq 0 ]; then may=1; else may=2; fi
        rmdir "$out/asking/lock"
        [ $may = 2 ] || return $may
        sleep 2
        [ ! -f "$out/stopped" ] || return 1
    done
}

of_sheet() {   # <near or far> <number of the sheet>; from and to: its first and its last frame
    each=1; [ "$1" = near ] || each=$STRIDE
    from=$((first + (${2#"${2%%[!0]*}"} - 1) * frames * each)); to=$((from + (frames - 1) * each))
    while [ $to -gt "$last" ]; do to=$((to - each)); done
}

ask() {   # <dancer> <near or far> <number of the sheet>
    answer="$out/$1/answers/$2-$3"; sheets="$out/$1/sheets"
    [ -f "$answer.txt" ] && answered "$answer.txt" || [ -f "$out/stopped" ] && return 0
    allowed "$1-$2-$3" || { : > "$out/stopped"; return 0; }
    of_sheet "$2" "$3"
    for try in 1 2; do
        FORM=own sh "$here/ask_gemini.sh" "$(question "$2" $from $to)" "$sheets/front-$2-$3.jpg" "$sheets/side-$2-$3.jpg" "$sheets/back-$2-$3.jpg" \
            > "$answer.none" 2>&1 && answered "$answer.none" && { mv "$answer.none" "$answer.txt"; break; }
    done
    rm -f "$out/asking/$1-$2-$3"
    return 0
}

# --- The list -------------------------------------------------------------------------------------------------------------------------------

# Each line of all answers, as read_line() takes it: what it is, part, kind, first and last frame, how sure, sheet, and what is wrong, or the line itself.
all_lines() {   # <dancer>
    for answer in "$out/$1/answers"/*.txt; do
        [ -f "$answer" ] || continue
        sheet=$(basename "$answer" .txt); of_sheet "${sheet%-*}" "${sheet#*-}"
        awk -v sheet="$sheet" -v first="$from" -v last="$to" "$READ"'
            { is = read_line($0); if (is == "FAULT" && from == "") { from = first; to = last }
              printf "%s\t%s\t%s\t%d\t%d\t%d\t%s\t%s\n", is, part, kind, from, to, sure, sheet, is == "UNREAD" ? plain($0) : what }' "$answer"
    done
}

# Findings of the same part and kind become one, if no more than a sheet lies between them. A line that may be a fault and cannot be read is told as it stands.
findings() {   # <dancer>
    of="$out/$1"; tab=$(printf '\t')
    all_lines "$1" > "$of/lines.txt"
    echo "$1, frames $first to $last: what Gemini named. It is an opinion: look at each before you believe it."
    echo "The sheets are sheets/front-, side- and back-<name>.jpg: near has every frame, far every ${STRIDE}th."
    for look in far near; do echo "Answered of the $look look: $(how_many_answered "$1" $look) of $(ls "$of/sheets" | grep -c "^front-$look.*jpg$") questions."; done
    echo "$(for answer in "$of"/answers/*.txt; do [ -f "$answer" ] && basename "$answer" .txt; done | awk -F'\t' 'lines { if ($1 == "FAULT" || $1 == "UNREAD") named[$7]; next } !($0 in named) { n++ } END { print n + 0 }' lines=1 "$of/lines.txt" lines= -) of the answers named nothing wrong."
    awk -F'\t' '$1 == "UNREAD" { if (!n++) print "These lines of the answers could not be read, and may name faults:"; print "    " $7 ": " $8 }' "$of/lines.txt"
    echo "frames | part | kind | named so many times | how sure, of 3 | what | sheets"
    grep "^FAULT$tab" "$of/lines.txt" | cut -f 2- | sort -t "$tab" -k1,1 -k2,2 -k3,3n | awk -F'\t' -v gap="$frames" '
        function close_it() { if (n) printf "%d\t%d-%d | %s | %s | %d | %.1f | %s | %s\n", total, from, to, part, kind, n, total / n, best, seen }
        $1 != part || $2 != kind || $3 > to + gap { close_it(); n = total = top = to = 0; seen = ""; part = $1; kind = $2; from = $3 }
        { n++; total += $5; if ($4 > to) to = $4; if ($5 > top) { top = $5; best = $7 }
          if (index("," seen ",", "," $6 ",") == 0) seen = seen (seen ? "," : "") $6 }
        END { close_it() }' | sort -t "$tab" -k1,1nr | cut -f 2-
}

# --- All of it ------------------------------------------------------------------------------------------------------------------------------

# xargs calls this script again for each of the jobs that run side by side.
if [ -n "$LOOK_OVER_JOB" ]; then "$@"; exit; fi

[ $# -ge 4 ] || { echo "look_over.sh <dance.txt> <first frame> <last frame> <folder> [<dancer>...]" >&2; exit 1; }
here=$(cd "$(dirname "$0")" && pwd)
dance=$1; first=$2; last=$3; out=$4; shift 4
[ "$ONLY" = findings ] || [ -f "$dance" ] || { echo "$dance is not there" >&2; exit 1; }
[ "$first" -ge 0 ] && [ "$last" -ge "$first" ] || { echo "the frames go from a first to a last" >&2; exit 1; }
[ "$ONLY" = findings ] || command -v "$VIEWER" > /dev/null || { echo "$VIEWER is not there: build it, or name it as VIEWER" >&2; exit 1; }
frames=$((ACROSS * DOWN))
export VIEWER DATA FFMPEG AGY LONGEST ACROSS DOWN WIDTH HEIGHT STRIDE LEAST_LEFT EACH_COSTS VERDICTS here dance first last out frames
if [ "$ONLY" = findings ]; then
    [ $# -gt 0 ] || set -- $(cd "$out" && for her in */; do [ ! -d "$her/answers" ] || echo "${her%/}"; done)
    [ $# -gt 0 ] || { echo "$out holds no answers" >&2; exit 1; }
    [ ! -f "$out/of.txt" ] || [ "$(head -n 1 "$out/of.txt" | cut -d' ' -f1-2)" = "$first $last" ] || { echo "$out holds a look over other frames" >&2; exit 1; }
    for her in "$@"; do findings "$her" > "$out/$her/findings.txt"; say "$out/$her/findings.txt"; done
    exit 0
fi
mkdir -p "$out" && rm -rf "${out:?}/stopped" "${out:?}/asking" && mkdir "$out/asking" || exit 1
# What is there of other frames, of another draft or of other sheets would pass for this one's. A draft made anew under the same names has the same text, so her files count too.
sums() {
    awk '$1 == "file" || $1 == "dance" { sub(/^[^ \t]+[ \t]+/, ""); sub(/[ \t\r]+$/, ""); print }' "$dance" | while read -r file; do
        if [ -f "$DATA/$file" ]; then echo "$(cksum < "$DATA/$file") $file"; else echo "none $file"; fi
    done
}
of="$first $last $(cksum < "$dance")
sheets of $ACROSS by $DOWN, ${WIDTH}x$HEIGHT, every ${STRIDE}th
$(sums)"
if [ -f "$out/of.txt" ]; then [ "$(cat "$out/of.txt")" = "$of" ] || { echo "$out holds a look over other frames, another draft or other sheets: choose another folder" >&2; exit 1; }
else echo "$of" > "$out/of.txt"; fi
[ $# -gt 0 ] || set -- $(awk '$1 == "dancer" { print $2 }' "$dance" | tr -d '\r')
side_by_side() { LOOK_OVER_JOB=1 xargs -P "$1" -L 1 sh "$here/look_over.sh"; }

say "Where they are, in each frame"
places || exit 1
say "Pictures"
for her in "$@"; do mkdir -p "$out/$her/answers"; alone "$her" > "$out/$her/alone.txt"; done
for her in "$@"; do for side in front side back; do echo "pictures $her $side"; done; done | side_by_side "$VIEWERS" || { echo "not all pictures could be made" >&2; exit 1; }
[ "$ONLY" != pictures ] || exit 0

say "Questions; $(left)% of the quota is left"
for look in $LOOKS; do      # sheet by sheet of all of them: if the quota ends, all have been looked over equally far
    for her in "$@"; do ls "$out/$her/sheets" | sed -n "s/^front-$look-\([0-9]*\)\.jpg$/ask $her $look \1/p"; done | sort -s -k4,4n
done | side_by_side "$AT_ONCE"
missing=0
for her in "$@"; do
    findings "$her" > "$out/$her/findings.txt"
    for look in $LOOKS; do missing=$((missing + $(ls "$out/$her/sheets" | grep -c "^front-$look.*jpg$") - $(how_many_answered "$her" "$look"))); done
    say "$out/$her/findings.txt"
done
say "Done; $(left)% of the quota is left"
[ ! -f "$out/stopped" ] || echo "The quota is nearly used up, so it stopped. Run it again later: it goes on from there." >&2
[ $missing -eq 0 ] || { echo "$missing questions have no answer: this check is missing for them, say so. Run it again to ask them once more." >&2; exit 1; }
