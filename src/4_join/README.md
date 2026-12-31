# 4_join: a section that was made anew, joined with what is around it, and faces

- **In:** the name of a section; the dance's text file, and the text of its faces beside it; from `data/` what they name: the three in both outfits, their dances, the words that are sung
- **Out:** in `data/8_carried_over/<section>, joined/` the whole dance in which hair, clothes and small bones go on where this section begins and ends, with the faces of the text; and a dance's text by which the review room shows it

      build\tools\join.exe [--inside] [--only borders|faces] [--faces <file>] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] "Build 1"

It takes about 1.5 s. It is the last step, once hair and clothes swing:

    carry  ->  change  ->  weigh  ->  clear --chest  ->  swing  ->  clear  ->  join

[`build\tools\make.exe`](../8_make/README.md) does all of them by one command.

| Option | What it changes |
|---|---|
| `--inside` | where the section ends it gives way itself, and what comes after it stays bit by bit. `make.exe` always says it |
| `--only borders`, `--only faces` | only the one half of the work |
| `--faces <file>` | another text of faces. Without it the one beside the dance's text counts that is called the same but ends in `.faces` |
| `--frames 1200-1440` | these frames of the timeline instead of the section's |

## Where two stretches meet

Every bone that is not of the body goes on in place and speed: hair, clothes and the small bones round the joints, how they are turned, where they are and how large, in both outfits. The body goes over in the steps that make it, [`2_carry`](../2_carry/README.md) and [`2_change`](../2_change/README.md), as feet have to step for that.

- **How.** From the last two frames before the border it is worked out where a bone would be in the next one. By how much it is elsewhere there is laid on the frames after it, and dies away in 45 frames, 0.75 s: `(1 - x)² (1 + 2x)`. By how much it was faster goes on for 18 frames.
- **Who gives way.** The later side, if 45 of its frames may change; otherwise the earlier one, by the same in a mirror. What may change is worked out once: no section that is `accepted`, and of one that is `way-out-open` only frames that a line `reading` covers. The rest of it is the game's own clip. `okayish` may give way. If neither side may, nothing is joined and that is said.
- **What was off by less** than 0.05 degrees or 0.05 mm stays as it is.

## Faces

All of it stands in the text of faces, such as [`dances/redreaming-angel.faces`](../../dances/redreaming-angel.faces): who has which face when, who blinks, smiles, winks and sings. Its remarks explain every word. **To change a face or a blink**, change or add one line there, and then

    .\build\tools\join.exe --only faces "Chorus 1"

- **A face** is one of the clips that the game made for that very character, where the corners of the mouth are highest and widest; or one that the text puts together of the mouth, brows and eyes of several, and of single shapes with how much there is of each.
- **A frame's face hangs on the text alone**, not on the frames before it. So a section can be made by itself, and twice gives the same.
- **A face that stays is no mask**: by a line `lives` mouth and brows go on as they do in a clip of hers, beside its middle face. A part that begins with the dance is there from its first frame on.
- **The words** come from the movement that the text names. A smile gives way to them as far as it says. By a number behind `words`, from 0 to 1, a part or one dancer in it sings with a smaller mouth, and more of the smile stays. `sings 4769-4860 0.3` below a dancer has her sing for a while only: whose lips are to stay closed otherwise has `words 0`.
- **If the face around the section is another one**, as the text was changed and only this section made anew, it goes over within 20 frames, and says so.
- **Eyes that look aside**, by a line `eyes-aside`, are turned from how they were in the dance before it had faces, so never twice. If a step turned them since, they stay, and that is said.
- **Accepted frames** keep their faces too.

## The files

| File | What it does |
|---|---|
| `join.c` | the program |
| `borders.c` | where two stretches meet: who gives way, and how |
| `faces_text.c` | reads the text of faces, and says what is wrong in which line |
| `face_book.c` | the faces that a dancer has |
| `words.c` | reads the words that are sung |
| `faces.c` | which face each has in any frame |
| `faces_put.c` | puts them into the dance, and turns eyes aside |

## How it was tried

Laid on the dance as it was before it had faces and joins, `data/9_before_faces_and_joins`, over the whole song and all 16 borders, it gives the rough cut in `data/6_characters_and_dance` again: of 73.7 million numbers for bones every one the same bit by bit, and of the faces none off by more than 0.00000006.
