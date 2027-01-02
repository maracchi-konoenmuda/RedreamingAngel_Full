# 9_into_code: the wishes of a dance's text as code

- **In:** a dance's text, all of it or some of its lines; or two dances, each a text, a folder with code or a record
- **Out:** the folder with the dance as code, or these lines as calls in C, with the comments between them; or whether two dances say the same

      build\tools\into_code.exe --names --into dances\<name of the dance>.h
      build\tools\into_code.exe --lines 1151-1556 --into dances\3_build_1.c [--text <new text>]
      build\tools\into_code.exe --same <a text> [--dance <another>]
      build\tools\into_code.exe --whole --into dances\<name of the dance> [--dance <its text>]
      build\tools\into_code.exe --same-dance <a dance> [--dance <another>]
      build\tools\into_code.exe --compile <folder with a dance's code, or one file with wishes>
      build\tools\into_code.exe --tidy [--check] <folder with a dance's code, or one file with wishes>

These first three, `--names`, `--lines` and `--text`, turn the wishes of a dance that is a text into code. ReDreaming Angel no longer needs them; whoever puts another dance or an older result into code does, before `--whole`, and by them the tests hold text and code against each other.

`--lines` puts a stretch of a text into code, and leaves all else of it in the text. Nothing is written over.

`--text` writes the dance's text with a line `code dances/3_build_1.c` in the place of those that were translated. Every program that reads the text takes the wishes of the code in there, in its order, and goes on as if they stood in the text, once that file is compiled by `--compile dances\3_build_1.c`. `wish.exe` hands itself the calls that are only tried by such a line, too. Lines of another kind among them stay in the text, before that one. Where shapes of hands stood a comment names them, as they are constants in the header. A line that its kind could not carry out either has no call: it says which, and writes nothing.

A remark `# done: change 100-200 Ada body turn 1` in the text, a wish that was carried out once and is in the dance already, becomes `done(turn(ADA, BODY, frames(100, 200), about(UP, 1)));`. One that the programs would refuse today stays a remark, and so does each that `--whole` puts into `the_dance.c`, where no wishes stand.

`--names` writes that header from a text whose shapes still stand in it. Two things that would be called the same in code are refused, and so is by the compiler what would be called like one of its words, as a move `Down` would: give it another name.

`--same` is how to know that nothing was lost: it holds each change against the one in the same place, in all that the kinds go by, and a shape by how its fingers lie. A number counts by what it is worth, so 0.10 is 0.1, and a turn without an axis goes about `up`.

## A whole dance

`--whole` writes `the_dance.c`, `names.h` and beside them each file that a line `code` of the text names. That file becomes one stretch among others there: `THE_DANCE` in it becomes `WISHES(<its name>)`, without a number in front, and it goes by `names.h`, which takes over all names of the header `<name of the dance>.h` beside it. Lines `change` and `shape` that are still in the text go as they are into `still_as_text_1.txt` and so on, which `the_dance.c` has carried out in their place by `still_as_text(...)`: so a dance can be code before all its wishes are. Remarks go where the line below them goes. Files that are in the folder stay; nothing is written over. A text with lines `made`, `changed`, `changed-by` or `chest-done` is refused: the programs write those, and they belong into a record.

`--same-dance` holds two dances against each other in each field of all that they say, numbers bit by bit, and names what differs. Of a wish that stands as a call it leaves out how the line was worded; numbers in it count by what they are worth.

`--compile` makes the library anew: in the folder itself, as it lies beside a made dance; of a folder in `dances\` where `build.cmd` puts it; and of a single file with wishes, which only a line `code` of a text names, `build\dances\<file>.dll`.

### The words of `the_dance.c`

It says from top to bottom what the lines of a text say, by the same names with `_` for `-`. Who is meant is said in each call, and not by the line `dancer` above it.

| In the text | In code |
|---|---|
| `name ReDreaming`, `song a.wav`, `video`, `studio`, `stored-on`, `movement`, `stretches`, `clean-colors`, `big-screen`, `hands-read`, `maps` | `name("ReDreaming")`, `song("a.wav")`, `video`, `studio`, `stored_on`, `movement`, `stretches`, `clean_colors`, `big_screen`, `hands_read`, `maps` |
| `tempo 156`, `beats 4`, `first-bar 0.1`, `begins 0.011` | `tempo(156)`, `beats(4)`, `first_bar(0.1)`, `begins(0.011)` |
| `studio-floor 1.262 -0.12 3.53` | `studio_floor(1.262, -0.12, 3.53)` |
| `section 9-16 accepted Verse 1` | `section(VERSE_1, bars(9, 16), ACCEPTED)`; also `OPEN`, `OKAYISH`, `WAY_OUT_OPEN` |
| `open-again 7-9`, `better-than-read 7-9`, `hold-hands 7-9` | `open_again(frames(7, 9))`, `better_than_read(...)`, `hold_hands(...)` |
| `crowd-jumps 29-64` | `crowd_jumps(bars(29, 64))` |
| `reading 0-745 11.4 read/Verse 1 a.npz` | `reading(frames(0, 745), from_second(11.4), folder("read/Verse 1"), outlines("a.npz"))` |
| `owner-asked 5120-5175 all body the way into Drop 1` | `owner_asked(ALL, BODY, frames(5120, 5175), "the way into Drop 1")`; who and which part as in a wish, `dancers(ONE, OTHER)` and `parts(CHEST, HEAD)` too. A beat or a written move becomes its frames |
| `move 600-623 hips Step to the side`, and below it `tells calm`, `like Another`, `moving-hold 641` | `written_move(STEP_TO_THE_SIDE, frames(600, 623), LED_BY_HIPS, tells("calm"), goes_like(ANOTHER), held_until(641))`. One that nobody has named yet, `open`, is `NOT_YET_SAID` |
| `dancer Her` | `dancer(HER)` |
| `mark 1 -0.85`, `outline 3`, `shoulders 3.1`, `chest-gives 0.05` | `mark(HER, 1, -0.85)`, `outline(HER, 3)`, `shoulders(HER, 3.1)`, `chest_gives(HER, 0.05)` |
| `file a`, `dance`, `outfit`, `outfit-dance`, `further-outfit`, `clips`, `outfit-clips`, `takes-off` | `file(HER, "a")`, `dance`, `outfit`, `outfit_dance`, `further_outfit`, `clips`, `outfit_clips`, `takes_off` |
| `lost 7-9` | `lost(HER, frames(7, 9))` |
| `elsewhere 7-9 right 0.2 back 0.1` | `elsewhere(HER, frames(7, 9), moved(RIGHT, 0.2, BACK, 0.1))` |
| `foot 7-9 left stands`, `air`, `drags`, `lifted 0.05` | `foot(HER, LEFT_FOOT, frames(7, 9), STANDS)`, `IN_AIR`, `DRAGS`, `lifted(0.05)` |
| `reach 7-9 left cheek`, `hip`, `hand right Other` | `reach(HER, LEFT_HAND, frames(7, 9), HER_CHEEK)`, `HER_HIP`, `hand_of(OTHER, RIGHT_HAND)` |
| `hangs Her_Skirt ring 15 0.95 0.3 21 0.012` | `hangs(HER, settings("Her_Skirt"), RING, back(15), calmed(0.95), air(0.3), down(21), off(0.012))`; also `STRAND`, `LONG`, `TIGHT`, `ON_HER`. All five are needed, in any order |
| `hangs-too *_R_* Her_Hair Her_Skirt` | `hangs_too(HER, bones("*_R_*"), settings("Her_Hair"), kept_out_of(settings("Her_Skirt")))` |
| `turns-with Belt Skirt` | `turns_with(HER, bones("Belt"), bones("Skirt"))` |
| `lies-on *Spine* *Hand`, `lies-on-back-of` | `lies_on(HER, bones("*Spine* *Hand"))`, `lies_on_back_of` |
| `sways Idle 80 0-330 by 0.7 comes 0 goes 60` | `sways(HER, clip("Idle"), in_frame(80), frames(0, 330), by(0.7), ease(0, 60))` |
| `kept-off Her_Hair Hand 0 0 0 -0.2 0 0 0.04 0.03` | `kept_off(HER, settings("Her_Hair"), bones("Hand"), from(0, 0, 0), to(-0.2, 0, 0), thick(0.04, 0.03))` |
| `goes-together Her_Hair 8`, `turns-at-most *_01 20` | `goes_together(HER, settings("Her_Hair"), 8)`, `turns_at_most(HER, bones("*_01"), 20)` |
| `code dances/chorus.c` | `wishes(chorus)`, for the file in the folder that begins with `WISHES(chorus)` |

Dancers, sections and written moves are names of a type of their own, from `names.h`. Settings, bones and clips lie in the characters' files, which no compiler knows: these stay words, each in a type of its own, so that no bone stands where settings belong.

## The texts beside the dance's own

      build\tools\into_code.exe --faces dances\<name>.faces --into dances\<name>\faces.c [--dance <text of the dance>]
      build\tools\into_code.exe --faces dances\<name>.faces --same dances\<name>\faces.c [--dance <text of the dance>]

So do `--look`, `--sheet` and `--clothes`. The first writes the text as code: every line a call, every remark where it stood, and at the top each dancer, face, shape and texture that the text names, with a type of its own. The second opens both and holds against each other all that is read of them, byte by byte; the code has to be compiled in between, by `--compile dances\<name>` or `build.cmd`. Then the text goes: a dance that has both is refused.

The code of a dance's faces lies in the dance's folder, that of an outfit in `outfits/`. All `.c` files of a folder become one library. What each word says stands with the step that reads it: [faces](../4_join/README.md), [look](../9_clean/README.md), [sheet](../9_sheet/README.md), [clothes](../0_dress/README.md).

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
| `round-elbows`, `round-knees` | `round-elbows 0.09` | `round_elbows(...)`, `round_knees(...)`: `0.09` |
| `tame` | `tame 0.4 0.05` | `0.4, 0.05` |
| `tsume` | `tsume 1.45` | `1.45` |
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
| `sure-feet` | `sure-feet 0.015` | `sure_feet(...)`: `0.015` |
| `counter` | `counter hips 1.4 tilt 0.3 turn 1.6 lean -3` | `sway(HIPS_TILT, 1.4, TILT, 0.3, CHEST_TURNS, 1.6, LEAN, -3)` |
| `wave` | `wave 7 5` | `7, 5` |
| `hops` | `hops 0.09 60 138` | `0.09, 60, 138` |
| `drag` | `drag 10` | `10` |
| `soft-hands` | `soft-hands 11` | `soft_hands(...)`: `11` |
| `soft-elbows` | `soft-elbows 16` | `soft_elbows(...)`: `16` |
| `steady` | `steady 0.05 0 level` | `within(0.05, 0), level()` |
| `stand` | `stand MC_Idle_Loop at 10-280 sideways` | `clip("MC_Idle_Loop"), standing_in(frames(10, 280)), sideways()` |
| `step` | `step 315-341 up 0.03 left 0.02` | `frames(315, 341), halfway(UP, 0.03, LEFT, 0.02)` |
| `planted` | `planted 362` | `frame(362)` |
| `roll` | `roll inner 35 out 50 heel 10` | `over(INNER, 35, TOES_OUT, 50, HEEL_UP, 10)`; also `OUTER`, `TOES_IN`, `TOES_UP` |
| `held` | `held` | nothing |
| `look` | `look audience left 20 up 5` | `AUDIENCE, face_beside(LEFT, 20, UP, 5)`; also `HER_LEFT_HAND`, `HER_RIGHT_HAND`, `THE_FLOOR` for `down`, `AS_BEFORE` for `read`, or a dancer |
| `poke` | `poke x y z index x y z thumb x y z elbow x y z` | `spot(x, y, z), index_points(x, y, z), thumb_points(x, y, z), elbow_hangs(x, y, z)` |
| `through`, `footwork` | `through <table>` | `table("<table>")` |

**`done(<a wish>);`** around any of these calls says that the wish is in the dance already: it was carried out, and what came of it was accepted. It is kept to be read, and nobody carries it out again. The compiler does not look at what stands in the brackets, so a wrong name in there is not found.

What each means stands in [`src/2_change/`](../2_change/README.md). The words themselves are in `src/shared/dance_words.h` and the three files that it brings along. As it is C, a file may count and calculate. There may be six ways with a number each in one call, and twelve without.

**What has a name** stands in the header beside the files, and a new one goes in there by hand:

    static const struct dancer ELDREDA = { "Eldreda" };
    MOVE(STEP_TO_THE_SIDE, "Step to the side");
    SHAPE(FIST, "fist", four_fingers(80, 95), thumb(15, 40, 40, 65));

The words in quotes are those of the text: a move is looked for there by its name, and what a program says of a line calls a shape so.

**What is wrong, and who finds it.** Most of it the compiler, the rest a program, with file and line: [`dances/README.md`](../../dances/README.md) says which.

## In columns

Whoever writes a wish writes it as it comes, and `--tidy` lays all of them in columns, as a table: what, who, which part, when, and then the rest.

    done(place     (ELDREDA,   BODY,       frames(3200, 3329), to(FRONT, 0.05), ease(60, 30)));
         turn      (DRACAENE,  HEAD,       frames(2896, 2913), about(LEFT, -4), ease(6, 11));
         soft_knees(ALL,       LEGS,       frames(2961, 3349), 4.5);
         fingers   (dancers(ELDREDA, DRACAENE), HANDS, frames(3285, 3318), FIST37, ease(12, 13));

- The columns are the same in all of a file: as wide as its longest word, name of a dancer, part and `frames(...)`. What is wider, such as `dancers(...)` or `between(...)`, pushes only its own line, which goes back into the columns behind as soon as it can.
- A wish begins four blanks in for each brace that it stands in. If a file has wishes in `done( )`, the others begin as far right as those do behind `done(`: every word stands below every other, and `done(` in the margin. A file without any keeps no margin.
- Only a wish that is one line within the braces is touched. Remarks, empty lines, and whatever goes over several lines stay byte for byte.
- Nothing but blanks changes, and none in quotes or remarks. The program holds both against each other before it writes, and refuses otherwise.
- A file that is tidy is not written. One that is laid in columns anew is newer than its library then, and has to be compiled again.
- `--check` writes nothing, names each file that is not tidy, and ends with 1 if there is one. `tests/test_dance_is_tidy.sh` asks so of every dance in `dances/`.

## How it is compiled

`build.cmd` makes one library of each folder in `dances\` that has a file `the_dance.c`, `build\dances\<folder>.dll`. A program refuses a library that is older than its file or a header beside it. An open `wish.exe` compiles a changed file by itself, in 0.1 s for one with 66 wishes and 0.3 s for the largest, with 558, if nothing else runs, and of a folder only the files that were changed; while builds and tests keep the computer busy it may wait for seconds. What a call hands on is kept small for that: pointers, and no large structures. The compiler must not optimise: with `/O1` it took 14 s for all 888 wishes of the dance.

| File | What it does |
|---|---|
| `into_code.c` | the command: writes the code, the names and the text, and compares two texts |
| `as_call.c` | one line as one call: who, part, when and options |
| `kinds_as_calls.c` | what each kind is told, in the words of its call |
| `whole.c` | the commands for a whole dance |
| `whole_write.c` | writes a dance's folder from its text |
| `whole_same.c` | holds two dances against each other, field by field |
| `tidy.c` | the command `--tidy`: lays the wishes of a file in columns |
| `other_texts.c` | the commands for faces, look, sheet and clothes: writes the code, and says whether two say the same |
| `line_as_call.c` | one line of these as one call, by a table for each of the four, and the names that such calls use |
