# 4_join: a section that was made anew, joined with what is around it, and faces

- **In:** the name of a section; the dance's text file, and its faces, `faces.c` in the dance's folder; from `data/` what they name: the three in both outfits, their dances, the words that are sung
- **Out:** in `data/8_carried_over/<section>, joined/` the whole dance in which hair, clothes and small bones go on where this section begins and ends, with the faces of the text; and a dance's text by which the review room shows it

      build\tools\join.exe [--inside] [--only borders|faces] [--faces <file>] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] "Build 1"

It takes about 1.5 s. It is the last step, once hair and clothes swing:

    carry  ->  change  ->  weigh  ->  clear --chest  ->  swing  ->  clear  ->  join

[`build\tools\make.exe`](../8_make/README.md) does all of them by one command.

| Option | What it changes |
|---|---|
| `--inside` | where the section ends it gives way itself, and what comes after it stays bit by bit. `make.exe` always says it |
| `--only borders`, `--only faces` | only the one half of the work |
| `--faces <file>` | other faces: a `faces.c` in a folder of its own, or a text. Without it those of the dance count: `faces.c` in its folder, or for a dance that was made before they were code, the text `<name>.faces` beside its own. If both are there it refuses |
| `--frames 1200-1440` | these frames of the timeline instead of the section's |

## Where two stretches meet

Every bone that is not of the body goes on in place and speed: hair, clothes and the small bones round the joints, how they are turned, where they are and how large, in both outfits. The body goes over in the steps that make it, [`2_carry`](../2_carry/README.md) and [`2_change`](../2_change/README.md), as feet have to step for that.

- **How.** From the last two frames before the border it is worked out where a bone would be in the next one. By how much it is elsewhere there is laid on the frames after it, and dies away in 45 frames, 0.75 s: `(1 - x)² (1 + 2x)`. By how much it was faster goes on for 18 frames.
- **Who gives way.** The later side, if 45 of its frames may change; otherwise the earlier one, by the same in a mirror. What may change is worked out once: no section that is `accepted`, and of one that is `way-out-open` only frames that a line `reading` covers. The rest of it is the game's own clip. `okayish` may give way. If neither side may, nothing is joined and that is said.
- **What was off by less** than 0.05 degrees or 0.05 mm stays as it is.

## Faces

All of it stands in the dance's `faces.c`: who has which face when, who blinks, smiles, winks and sings. **To change a face or a blink**, change or add one call there, and then

    .\build\tools\into_code.exe --compile dances\redreaming-angel
    .\build\tools\join.exe --only faces "Chorus 1"

The code goes along with a dance that is made, with the library that was compiled of it, so its faces can be made again from there.

- **A face** is one of the clips that the game made for that very character, where the corners of the mouth are highest and widest; or one that `made` puts together of the mouth, brows and eyes of several, and of single shapes with how much there is of each.
- **A frame's face hangs on `faces.c` alone**, not on the frames before it. So a section can be made by itself, and twice gives the same.
- **A face that stays is no mask**: by `lives` mouth and brows go on as they do in a clip of hers, beside its middle face. A part that begins with the dance is there from its first frame on.
- **The words** come from the movement that `words_from` names. A smile gives way to them as far as `corners_left` says. By `words(0.5)` a part or one dancer in it sings with a smaller mouth, and more of the smile stays. `sings(4769, 4860, 0.3)` below a dancer has her sing for a while only: whose lips are to stay closed otherwise has `words(0)`.
- **If the face around the section is another one**, as they were changed and only this section made anew, it goes over within 20 frames, and says so.
- **Eyes that look aside**, by `eyes_aside`, are turned from how they were in the dance before it had faces, so never twice. If a step turned them since, they stay, and that is said.
- **Accepted frames** keep their faces too.

## The words of the faces

Each is a call in C, by `src/shared/faces_words.h`; the right column has it as a line of a text, which a dance has that was made before. The calls are carried out from top to bottom: what stands below `part` is of this part, and what stands below `dancer` of her in it.

| For the whole dance | What it says | In a text |
|---|---|---|
| `before("<folder>")` | the dance as it was before it had faces, as seen from the data folder | `before <folder>` |
| `words_from("<folder>", 2886)` | the words that are sung, and the frame of the timeline in which that begins | `words-from <folder> 2886` |
| `vowels(AA, II, ...)` | the shapes of a face that are the vowels | `vowels Aa Ii` |
| `corners_left(0.6)` | so much of a smile's corners is left while a word has the mouth wide open | `corners-left 0.6` |
| `blink_by(CLIP)`, `smile_by(SHUTS, SHUT, OPENS)` | the clips by which eyes blink; by which they shut in a smile, are shut, and open | `blink-by`, `smile-by` |
| `clip(SHE, CLIP, "<file>")` | a clip that lies in another file than her own | `clip She Clip <file>` |
| `made(FACE, WHOLE, mouth(CLIP), brows(CLIP), eyes(CLIP), NEVER_ANGRY, shape(SHAPE, 0.7))` | a face that is put together: a whole one, and what it has from others, as much of it as is wanted. A single shape goes over whatever the clips say | `made face Whole mouth Clip never-angry shape Shape 0.7` |
| `part(0, 745)` | begins a part of the song, by its first and last frame. The first goes on all the time, the others lie over it | `part 0-745` |
| `over(0, 5724, 20)` | where the other parts lie over the first, and in how many frames they come and go | `over 0-5724 20` |
| `again(8499, 9514, 3330)` | what is danced again: these frames have the faces from another one on | `again 8499-9514 3330` |

| For a part | What it says | In a text |
|---|---|---|
| `counts(IN_FRAMES)`, `counts(IN_BEATS, 100)`, `counts(IN_SECONDS, 2886)` | how moments are written in it: in frames, or since a frame | `counts beats 100` |
| `lids(0.35)` | no face shuts the eyes further | `lids 0.35` |
| `lives(CLIP, 0)` | a clip that goes round, and since when: what mouth and brows do in it beside its middle face is laid on her faces | `lives Clip 0` |
| `under(CLIP, 2221)` | a clip that goes round below the faces | `under Clip 2221` |
| `from_before(27)`, `into_after(22)` | in so many frames it comes out of the face before the part, or goes into the one after it. Of two parts side by side only one can | `from-before`, `into-after` |
| `around(4)` | the eyes go over so many frames before and after a blink or a smile, and not within it | `around 4` |
| `game(37.88, 30)` | from this moment on, in so many frames, the face goes over into the one that the dance had before | `game 37.88 30` |
| `words()`, `words(0.5)` | all sing, or with smaller mouths; below a dancer, she alone | `words`, `words 0.5` |
| `dancer(SHE)` | what follows is hers | `dancer She` |

| For a dancer | What it says | In a text |
|---|---|---|
| `face(262, BASHFUL)` | when she begins to go over into which face; it stays until the next one. In the order of time | `face 262 bashful` |
| `comes(16)` | in how many frames she goes over into the faces below it; 27 if it is not said | `comes 16` |
| `in_turn(2, 0.6, FACE, FACE)` | every so many bars the next of these, over and over, so many bars after bar 1 | `in-turn 2 0.6 Face Face` |
| `blink(390, 560)` | when her eyes are furthest shut, up to 64 in one call | `blink 390 560` |
| `smile(3042, 3093)`, `wink(3768, 3804)` | from when until when both eyes are shut in a smile, or the left one alone | `smile 3042-3093` |
| `shut(700, 743, early(10), ease(10, 9))`, `shut_left(...)` | the same, slower: how much earlier it begins, and in how many frames the eyes shut and open | `shut 700-743 10 10 9`, `shut-left` |
| `shut_calm(0, 270, early(12), ease(12, 14))` | the same without a smile, as in the middle of a blink | `shut-calm` |
| `sings(4769, 4860, 0.3)` | when she sings, and how much | `sings 4769-4860 0.3` |
| `eyes_aside(300, 360, ease(20, 10), 5, about(0, 1, 0), LEFT_EYE, RIGHT_EYE)` | both eyes turned by so many degrees about a line, as her head sees it: from when until when, how it comes and goes, and the bones of the eyes | `eyes-aside 300-360 20 10 5 0 1 0 Left Right` |
| `eyes_as_before()` | her eyes are as they were before the dance had faces; a blink or a smile still counts | `eyes-as-before` |

**A moment** is a number as the part counts it, or wherever it stands `timeline(3000)`, a frame of the timeline; a text has `@3000`.

**A new name** of a clip, a shape or a face gets a line among the names at the top, such as `static const struct face BASHFUL = { "bashful" };`. A clip is known by how its name ends. So the compiler refuses a slip in a name, or a dancer where a face belongs. What takes the dance itself to know, such as faces that do not stand in the order of time, is said by `join.exe` with the line and the call.

## The files

| File | What it does |
|---|---|
| `join.c` | the program |
| `borders.c` | where two stretches meet: who gives way, and how |
| `faces_text.c` | reads the faces, from the code or a text, and says what is wrong in which line |
| `face_book.c` | the faces that a dancer has |
| `words.c` | reads the words that are sung |
| `faces.c` | which face each has in any frame |
| `faces_put.c` | puts them into the dance, and turns eyes aside |

## How it was tried

Laid on the dance as it was before it had faces and joins, `data/9_before_faces_and_joins`, over the whole song and all 16 borders, it gives the rough cut in `data/6_characters_and_dance` again: of 73.7 million numbers for bones every one the same bit by bit, and of the faces none off by more than 0.00000006.
