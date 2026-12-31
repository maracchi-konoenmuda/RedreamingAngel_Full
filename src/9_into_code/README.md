# 9_into_code: the dance's text as code

- **In:** a dance's text, all of it or some of its lines; or two dances, each a text, a folder with code or a record
- **Out:** the folder with the dance as code, or these lines as calls in C, with the comments between them; or whether two dances say the same

      build\tools\into_code.exe --names --into dances\<name of the dance>.h
      build\tools\into_code.exe --lines 3571-3630 --into dances\chorus_1_bars_33_to_36.c [--text <new text>]
      build\tools\into_code.exe --same <a text> [--dance <another>]
      build\tools\into_code.exe --whole --into dances\<name of the dance> [--dance <its text>]
      build\tools\into_code.exe --same-dance <a dance> [--dance <another>]
      build\tools\into_code.exe --compile <folder with a dance's code>

`--lines` puts a stretch of a text into code, and leaves all else of it in the text. Nothing is written over.

`--text` writes the dance's text with a line `code dances/chorus_1_bars_33_to_36.c` in the place of those that were translated. Lines of another kind among them, such as `shape`, stay in the text, before that one. Every program that reads the text takes the wishes of the code in there, in its order, and goes on as if they stood in the text.

`--same` is how to know that nothing was lost: it holds each change against the one in the same place, in all that the kinds go by.

## A whole dance

`--whole` writes `the_dance.c`, `names.h` and beside them each file that a line `code` of the text names. That file becomes one stretch among others there: `THE_DANCE` in it becomes `WISHES(<its name>)`, without a number in front, and it goes by `names.h`, which takes over all names of the header `<name of the dance>.h` beside it. Lines `change` and `shape` that are still in the text go as they are into `still_as_text_1.txt` and so on, which `the_dance.c` has carried out in their place by `still_as_text(...)`: so a dance can be code before all its wishes are. Remarks go where the line below them goes. Files that are in the folder stay; nothing is written over. A text with lines `made`, `changed`, `changed-by` or `chest-done` is refused: the programs write those, and they belong into a record.

`--same-dance` holds two dances against each other in each field of all that they say, numbers bit by bit, and names what differs. Of a wish that stands as a call it leaves out how the line was worded; numbers in it count by what they are worth.

`--compile` makes the library anew: in the folder itself, as it lies beside a made dance; of a folder in `dances\` where `build.cmd` puts it.

### The words of `the_dance.c`

It says from top to bottom what the lines of a text say, by the same names with `_` for `-`. Who is meant is said in each call, and not by the line `dancer` above it.

| In the text | In code |
|---|---|
| `name ReDreaming`, `song a.wav`, `video`, `studio`, `stored-on`, `movement`, `stretches`, `clean-colors`, `hands-read` | `name("ReDreaming")`, `song("a.wav")`, `video`, `studio`, `stored_on`, `movement`, `stretches`, `clean_colors`, `hands_read` |
| `tempo 156`, `beats 4`, `first-bar 0.1`, `begins 0.011` | `tempo(156)`, `beats(4)`, `first_bar(0.1)`, `begins(0.011)` |
| `studio-floor 1.262 -0.12 3.53` | `studio_floor(1.262, -0.12, 3.53)` |
| `section 9-16 accepted Verse 1` | `section(VERSE_1, bars(9, 16), ACCEPTED)`; also `OPEN`, `OKAYISH`, `WAY_OUT_OPEN` |
| `open-again 7-9`, `better-than-read 7-9`, `hold-hands 7-9` | `open_again(frames(7, 9))`, `better_than_read(...)`, `hold_hands(...)` |
| `reading 0-745 11.4 read/Verse 1 a.npz` | `reading(frames(0, 745), from_second(11.4), folder("read/Verse 1"), outlines("a.npz"))` |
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

| | In the text | In code |
|---|---|---|
| who | `all`, `Eldreda,Dracaene` | `ALL`, `dancers(ELDREDA, DRACAENE)` |
| part | `left-arm`, `chest,head` | `LEFT_ARM`, `parts(CHEST, HEAD)` |
| when | `2953-3003` | `frames(2953, 3003)` |
| | `33.1-34.2.5` | `between(beat(33, 1), beat(34, 2.5))` |
| | `600-57.3` | `between(frame(600), beat(57, 3))` |
| | `"Step to the side"` | `move("Step to the side")` |
| `turn` | `turn 14 left`, `turn 15` | `about(LEFT, 14)`, `about(UP, 15)` |
| | for hands `turn 20 palm` | `about(PALM, 20)`; also `THUMB`, `LITTLE`, `IN`, `OUT`, `BACK` |
| | `turn audience`, `turn tilts <table>` | `TO_AUDIENCE`, `tilts("<table>")` |
| `place` | `place left 0.1 along 0.2` | `to(LEFT, 0.1, ALONG, 0.2)`, up to five ways |
| options, in any order | `by 0.5`, `comes 15 goes 29` | `by(0.5)`, `ease(15, 29)`, or `comes(15)` and `goes(29)` alone |
| for `turn` | `about 640`, `about key`, `about before` | `path_round(frame(640))`, `path_round(KEY_POSE)`, `path_round(POSE_BEFORE)` |

What each means stands in [`src/2_change/`](../2_change/README.md). The words themselves are in `src/shared/dance_words.h`. As it is C, a file may count and calculate.

**`not_yet_code("...")`** carries a line of any other kind as the text has it. It is not translated, and only marked as such, so that a whole stretch can stand in its order.

**What is wrong, and who finds it.** The compiler refuses a wrong name, a wrong kind of thing in a place, and an option that the kind does not have. What takes the dance itself to know, such as a frame that is accepted, a beat that a bar has not, or a chest that is to be moved without its hips, is said when a program reads it, with file and line.

## How it is compiled

`build.cmd` makes one library of each folder in `dances\` that has a file `the_dance.c`, `build\dances\<folder>.dll`, and `build\dances\<file>.dll` of every `dances\*.c`. A program refuses a library that is older than its file or a header beside it. An open `wish.exe` compiles a changed file by itself, in about a tenth of a second, and of a folder only the files that were changed. The compiler must not optimise: with `/O1` a file with all 888 lines took it 14 s instead of 0.3.

| File | What it does |
|---|---|
| `into_code.c` | the command: writes the code, the names and the text, and compares two texts |
| `as_call.c` | one line `change` as one call |
| `whole.c` | the commands for a whole dance |
| `whole_write.c` | writes a dance's folder from its text |
| `whole_same.c` | holds two dances against each other, field by field |
| `other_texts.c` | the commands for faces, look, sheet and clothes: writes the code, and says whether two say the same |
| `line_as_call.c` | one line of these as one call, by a table for each of the four, and the names that such calls use |
