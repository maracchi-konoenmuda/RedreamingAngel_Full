# 9_into_code: the dance's text as code

- **In:** a dance's text, and which of its lines; or two such texts
- **Out:** these lines as calls in C, with the comments between them; or whether two texts ask for the same changes, one by one

      build\tools\into_code.exe --names --into dances\<name of the dance>.h
      build\tools\into_code.exe --lines 3571-3630 --into dances\chorus_1_bars_33_to_36.c [--text <new text>]
      build\tools\into_code.exe --same <a text> [--dance <another>]

This is a trial for ticket #122: a stretch of Chorus 1 stands in code, all else of the dance in its text. Nothing is written over.

`--text` writes the dance's text with a line `code dances/chorus_1_bars_33_to_36.c` in the place of those that were translated. Lines of another kind among them, such as `shape`, stay in the text, before that one. Every program that reads the text takes the wishes of the code in there, in its order, and goes on as if they stood in the text.

`--same` is how to know that nothing was lost: it holds each change against the one in the same place, in all that the kinds go by.

## The texts beside the dance's own

      build\tools\into_code.exe --faces dances\<name>.faces --into dances\<name>\faces.c [--dance <text of the dance>]
      build\tools\into_code.exe --faces dances\<name>.faces --same dances\<name>\faces.c [--dance <text of the dance>]

So do `--look`, `--sheet` and `--clothes`. The first writes the text as code: every line a call, every remark where it stood, and at the top each dancer, face, shape and texture that the text names, with a type of its own. The second opens both and holds against each other all that is read of them, byte by byte; `build.cmd` has to compile the code in between. Then the text goes: a dance that has both is refused.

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

`build.cmd` makes `build\dances\<file>.dll` of every `dances\*.c`. A program refuses a library that is older than its file or a header beside it. An open `wish.exe` compiles a changed file by itself, in about a tenth of a second. The compiler must not optimise: with `/O1` a file with all 888 lines took it 14 s instead of 0.3.

| File | What it does |
|---|---|
| `into_code.c` | the command: writes the code, the names and the text, and compares two texts |
| `as_call.c` | one line as one call |
| `other_texts.c` | the same for faces, look, sheet and clothes: writes the code, and says whether two say the same |
| `line_as_call.c` | one line of these as one call, by a table for each of the four, and the names that such calls use |
