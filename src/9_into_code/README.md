# 9_into_code: the wishes of a dance's text as code

- **In:** a dance's text, and which of its lines; or two such texts
- **Out:** these lines as calls in C, with the comments between them; its dancers, moves and shapes of hands as constants; or whether two texts ask for the same changes, one by one

      build\tools\into_code.exe --names --into dances\<name of the dance>.h
      build\tools\into_code.exe --lines 1151-1556 --into dances\3_build_1.c [--text <new text>]
      build\tools\into_code.exe --same <a text> [--dance <another>]

Every kind of change has a call (ticket #122), and all wishes of the dance stand in code: `dances\1_intro_and_verse_1.c` and so on, in the order in which they are carried out. This program wrote them once. Whoever wants something else of the dance now writes it there by hand. Nothing is written over.

`--text` writes the dance's text with a line `code dances/3_build_1.c` in the place of those that were translated. Every program that reads the text takes the wishes of the code in there, in its order, and goes on as if they stood in the text. Lines of another kind among them stay in the text, before that one. Where shapes of hands stood a comment names them, as they are constants in the header. A line that its kind could not carry out either has no call: it says which, and writes nothing.

`--names` writes that header from a text whose shapes still stand in it. Two things that would be called the same in code are refused, and so is by the compiler what would be called like one of its words, as a move `Down` would: give it another name.

`--same` is how to know that nothing was lost: it holds each change against the one in the same place, in all that the kinds go by, and a shape by how its fingers lie. A number counts by what it is worth, so 0.10 is 0.1, and a turn without an axis goes about `up`.

## Which file has what

Order decides the dance, so the files were cut only where no line had to be moved past another. So some hold more than their section, or less:

| File | What is in it |
|---|---|
| `1_intro_and_verse_1.c` | Intro and both halves of Verse 1, as their lines stand among each other's |
| `2_pre_chorus_1.c`, `4_chorus_1.c`, `5_post_chorus_1.c` | nothing is carried out any more; what was, stands there as comments that begin with `done:`, to be read |
| `3_build_1.c` | bars 29 to 32, and 2 lines that lead over from Pre-chorus 1 |
| `6_bars_29_to_56.c` | what goes over Build 1 up to Post-chorus 1, such as calm, bounce, tables of arms and where feet point; some of its lines begin in the bar before |
| `7_chorus_1_once_more.c` | bars 33 to 44 of Chorus 1, by the depth and facing maps, with the nod before them |
| `8_chorus_2.c` | Chorus 2, which is Chorus 1 once more |
| `9_no_knee_snaps.c` | hips in Build 1, so that no knee snaps; last, so that no other line undoes it |

## How a wish is written

    turn(ELDREDA, RIGHT_ARM, frames(2953, 3003), about(LEFT, 14), ease(15, 29));
    place(dancers(ELDREDA, DRACAENE), ARMS, frames(3226, 3264), to(FRONT, 0.14, DOWN, 0.02), by(0.5));

Each begins with who, which part and when. Then comes what its kind is told, and at last, in any order, what may be left out.

| | In the text | In code |
|---|---|---|
| who | `all`, `Eldreda,Dracaene` | `ALL`, `dancers(ELDREDA, DRACAENE)` |
| part | `left-arm`, `chest,head` | `LEFT_ARM`, `parts(CHEST, HEAD)` |
| when | `2953-3003` | `frames(2953, 3003)` |
| | `33.1-34.2.5` | `between(beat(33, 1), beat(34, 2.5))` |
| | `600-57.3` | `between(frame(600), beat(57, 3))` |
| | `"Step to the side"` | `STEP_TO_THE_SIDE`, a constant in the header |
| for all kinds | `by 0.5`, `comes 15 goes 29` | `by(0.5)`, `ease(15, 29)`, or `comes(15)` and `goes(29)` alone |

| Kind | In the text | In code, behind who, part and when |
|---|---|---|
| `place` | `place left 0.1 along 0.2` | `to(LEFT, 0.1, ALONG, 0.2)` |
| `turn` | `turn 14 left`, `turn 15` | `about(LEFT, 14)`, `about(UP, 15)` |
| | for hands `turn 20 palm` | `about(PALM, 20)`; also `THUMB`, `LITTLE`, `IN`, `OUT`, `BACK` |
| | `turn audience`, `turn tilts <table>` | `TO_AUDIENCE`, `tilts("<table>")` |
| | `about 640`, `about key`, `about before` | `path_round(frame(640))`, `path_round(KEY_POSE)`, `path_round(POSE_BEFORE)` |
| `later`, `earlier` | `later 6 at 2703-2710`, `later 6` | `6, at(frames(2703, 2710))`, or `at(frame(2703))`; for a written move `6` alone |
| `moving-hold` | `moving-hold 12` | `moving_hold(...)`: `12`; when is a written move |
| `time` | `time 620-630 to 618-634` | `seen_in(frames(620, 630)), comes_in(frames(618, 634))` |
| `bend` | `bend palm 20 thumb 10 in 30` | `wrist(PALM, 20, THUMB, 10, IN, 30)` |
| `palm` | `palm own-front+up fingers up+up+left` | `looks(OWN_FRONT, UP), point(UP, UP, LEFT)` |
| `size` | `size 1.3 about before` | `1.3, stays(POSE_BEFORE)` |
| `steps` | `steps 1.2`, `steps 1.2 about 640` | `1.2`, and `stays(frame(640))` |
| `arc` | `arc 1.4` | `1.4` |
| `curve` | `curve 0.17 own-front up` | `0.17, toward(OWN_FRONT, UP)` |
| `mirror` | `mirror`, `mirror about 640` | nothing, or `path_round(frame(640))` |
| `take` | `take 2600-2690 from Eldreda` | `done_in(frames(2600, 2690)), done_by(ELDREDA)`, or one of both |
| `hand` | `hand Dancing01_Loop 405 left` | `clip_at("Dancing01_Loop", 405), as_its(LEFT_HAND)` |
| `fingers` | `fingers fist` | `FIST`, a constant in the header |
| | `fingers fingers 80 95 spread 3 thumb 15 40 40 65` | `bent(four_fingers(80, 95), spread(3), thumb(15, 40, 40, 65))`; also `index_finger(0, 2)` and so on, and a third number for the tip |
| `read-fingers` | `read-fingers by 0.8` | `read_fingers(...)`: only the options, as `by(0.8)` |
| `meet` | `meet index palm own-right 0.01` | `left_at(INDEX_TIP), right_at(IN_PALM), apart(OWN_RIGHT, 0.01)`; also `THUMB_TIP`, `MIDDLE_TIP`, `RING_TIP`, `LITTLE_TIP`, `ON_BACK`, `KNUCKLES`, `WRIST` |
| `life` | `life MC_Idle_Loop 80 elbows 3` | `clip_at("MC_Idle_Loop", 80), elbows(3)`; `clip("MC_Idle_Loop")` for frame 0 |
| `bounce` | `bounce 2 hop 0.9` | `2, hop(0.9)` |
| `soft-knees` | `soft-knees 4.5` | `soft_knees(...)`: `4.5` |
| `counter` | `counter hips 1.4 tilt 0.3 turn 1.6 lean -3` | `sway(HIPS_TILT, 1.4, TILT, 0.3, CHEST_TURNS, 1.6, LEAN, -3)` |
| `drag` | `drag 10` | `10` |
| `steady` | `steady 0.05 0 level` | `within(0.05, 0), level()` |
| `stand` | `stand MC_Idle_Loop at 10-280 sideways` | `clip("MC_Idle_Loop"), standing_in(frames(10, 280)), sideways()` |
| `step` | `step 315-341 up 0.03 left 0.02` | `frames(315, 341), halfway(UP, 0.03, LEFT, 0.02)` |
| `planted` | `planted 362` | `frame(362)` |
| `roll` | `roll inner 35 out 50 heel 10` | `over(INNER, 35, TOES_OUT, 50, HEEL_UP, 10)`; also `OUTER`, `TOES_IN`, `TOES_UP` |
| `held` | `held` | nothing |
| `look` | `look audience left 20 up 5` | `AUDIENCE, face_beside(LEFT, 20, UP, 5)`; also `HER_LEFT_HAND`, `HER_RIGHT_HAND`, `THE_FLOOR` for `down`, `AS_BEFORE` for `read`, or a dancer |
| `poke` | `poke x y z index x y z thumb x y z elbow x y z` | `spot(x, y, z), index_points(x, y, z), thumb_points(x, y, z), elbow_hangs(x, y, z)` |
| `through`, `footwork` | `through <table>` | `table("<table>")` |

What each means stands in [`src/2_change/`](../2_change/README.md). The words themselves are in `src/shared/dance_words.h` and the three files that it brings along. As it is C, a file may count and calculate. There may be six ways with a number each in one call, and twelve without.

**What has a name** stands in the header beside the files, and a new one goes in there by hand:

    static const struct dancer ELDREDA = { "Eldreda" };
    MOVE(STEP_TO_THE_SIDE, "Step to the side");
    SHAPE(FIST, "fist", four_fingers(80, 95), thumb(15, 40, 40, 65));

The words in quotes are those of the text: a move is looked for there by its name, and what a program says of a line calls a shape so.

**What is wrong, and who finds it.** The compiler refuses a wrong name, a wrong kind of thing in a place, a number that is missing, an option that the kind does not have, and a part that it has no use for, as a foot for anything but `roll`. What takes several parts together, or the dance itself, to know, such as a chest that is to be moved without its hips, a number beyond what a kind takes, a frame that is accepted, or a beat that a bar has not, is said when a program reads it or carries it out, with file and line.

## How it is compiled

`build.cmd` makes `build\dances\<file>.dll` of every `dances\*.c`. A program refuses a library that is older than its file or a header beside it. An open `wish.exe` compiles a changed file by itself, in 0.1 s for one with 66 wishes and 0.3 s for the largest, with 558, if nothing else runs; while builds and tests keep the computer busy it may wait for seconds. What a call hands on is kept small for that: pointers, and no large structures. The compiler must not optimise: with `/O1` it took 14 s for all 888 wishes of the dance.

| File | What it does |
|---|---|
| `into_code.c` | the command: writes the code, the names and the text, and compares two texts |
| `as_call.c` | one line as one call: who, part, when and options |
| `kinds_as_calls.c` | what each kind is told, in the words of its call |
