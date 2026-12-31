# 8_make: a section made anew, by one command

- **In:** the name of a section, or `all`; the dance's text file, and the text of its faces beside it; from `data/` what they name. The programs of all steps, beside this one in `build\tools\`
- **Out:** in `data/8_carried_over/<section>, made anew/` the whole dance with this section made anew, a dance's text by which the review room shows it, and `said.log` with all that the steps said. For `all` the folder is `made anew`

      build\tools\make.exe [--read | --by-reading] [--into <folder>] [--data <folder>] [--dance <file>] "Build 1"

It starts the steps one after another, and gives each what came out of the one before it:

    carry  ->  change  ->  weigh  ->  clear --chest  ->  swing  ->  clear  ->  join  ->  check

It prints what each said in short, how long it took and how much of that it waited for the graphics card, what the check found that is new, how long all steps of a kind took together, and where the result lies. The dance as it is does not change.

| Option | What it changes |
|---|---|
| `--read` | reads the video anew first ([`1_read`](../1_read/README.md)), which takes minutes for a section, into a folder of its own beside the result, and carries that over, also where the dance is better than its reading. Without it the readings count that the dance's text names |
| `--by-reading` | carries the readings over where a line `better-than-read` has the bodies stay, too |
| `--into <folder>` | another folder for what comes out. One that is there already is refused: nothing is written over |
| `--dance <file>` | another dance to begin with, such as what came out before |

For Build 1, 6 s of the dance, it takes 14 s: 7 the swing, most of it Eldreda's long hair, 3 the check, and 1 or 2 each other step. (The check looks at two dances since, which takes it up to twice as long.) For the Intro, 12 s of the dance, it takes 38 s with `--by-reading`, 14 of them for the arms and the chest. The whole dance with `--by-reading` takes 8.6 minutes, 4 of them clearing arms and 3.5 the swing; before the graphics card was asked, and while a game was running, it took 26. Most depends on that hair, and on how deep arms go into clothes.

## What it takes care of

- **What cannot be carried over stays as it is**, and is told: where they hold hands, the game's clip in the drops, and frames that no reading is of or that are too few by themselves. Their arms, hair, clothes and faces are made anew all the same, if they are not accepted.
- **Every stretch that can be carried over is.** Frames that are better than their reading, or that no reading is of, may leave several stretches of a section, or of sections that are made together. Each of them that has at least 100 frames is carried over, one `carry` after the other from the first to the last, before anything is changed; the bodies between them stay. Each keeps to its frames, also one that is all of a section. The chest is set back, and weight given if nothing is changed, in each of these stretches and not between them; all other steps go over the whole as ever.
- **Where the dance is better than its reading the bodies stay.** Many tries by hand went into some sections after they were read, and carrying the reading over would throw them away. The text's lines `better-than-read` name these frames. All the rest is done there: changes, arms, swing, join, faces and check. It says so. `--by-reading` carries over all the same.
- **Making a section again is like making it once.** Lines `made` in the text that comes out name the dance and the movement from which its frames were made, each with a checksum. If the section is made on top of that result, it is first put back as it was there, bodies, faces and stored movement, and with it all that was changed since. So a line `change` can be altered, added or taken out, and nothing is laid on twice. If that dance before is gone, or is another by now, it is refused. If a result as it is shall count as the beginning, take its lines `made` out.
- **What is accepted is never touched**: a section that is `accepted` is refused, with `all` left out; of one that is `way-out-open` only the way out is worked on. If the owner opens frames of an accepted section again, a line `open-again 2196-2221` in the text names them: these are worked on, and all else of it stays. A line `change` that reaches into them from the section beside it ties the two together.
- **The other sections stay bit by bit.** Where this one ends it gives way itself.
- **The chest** is set back once only, right where something was carried over just before. Frames that were not carried over have it already.
- **Changes** are carried out if the text has a line `change` for the section. As they are always worked out from the dance before them, that one, with all that was carried over, is kept beside the result, in `<section>, made anew, before the changes`. Delete both together.
- **Weight** is given to the bodies ([`2_weigh`](../2_weigh/README.md)) where they were carried over, or if anything was changed. Where they stay as they are, as they are better than their reading, nobody weighs them either.
- **Sections that a line ties together are made together.** A line `change` that reaches over the border of two sections can be carried out only if both are made anew. So these are carried over, changed and dressed together, whichever of them is asked for, and each is checked; it says so, and by which line. The first three sections are tied so. One that is accepted is tied to nothing. With `--read` each is read once and carried over by itself. To begin with those before as they are now, take their lines `change`, `changed` and `changed-by` out of the text that came out.
- **The check tells what is new** against the dance that it began with, the one whose text it was given ([`6_check`](../6_check/README.md), "Only what is new"), and says so. Known faults are only counted. The full list is told by `check.exe` with `--dance` and the text that came out.
- **If a step fails**, or could not be started, it stops, says which and why, and deletes all that was on the way. If only the check could not look, the result stays, and it says so. It deletes only what this run has made, and begins only if every folder that it will need is free.
- **`all`** goes through the sections in the order of the song, and at last once more over the arms where two sections meet, as one section alone cannot get an arm out of clothes that is in them on both sides of its border. So chorus 2, which takes its movement from chorus 1 by a line `change`, gets the new one. To make one section alone out of such a result takes the arms at its borders back, but not those of its neighbours.
- **One section after another**, also with `all`. Two that do not touch are done sooner side by side, 27 and 30 s instead of 42 for pre-chorus 2 and the ending. But a section begins with what the one before it became, where they meet; and a change learns from the whole dance. Only what lies between accepted frames could go side by side, and its frames would have to be put together again.
- **The dance is handed on in memory**, and written once, by the last step. A step that only passes it on puts the dances and the movement, up to 260 MB, into memory that belongs to `make.exe`, under the names that they would have as files; only the texts, some kB, lie in the folder `on the way`. The next step finds them there, and `make.exe` gives them back once nobody needs them. What is kept for the changes is written too, once for each section that has any. The steps know nothing of all that: [`src/shared/in_memory.c`](../shared/in_memory.c) does it where files are opened and written. If there is no memory for it, a file goes by the disk as before. So Build 1 costs the SSD 0.27 GB and the whole dance 0.55, half of that the dance before the changes of chorus 2; by way of the disk it was 1.05 and 17.5.
- **The steps stay programs of their own.** So one that breaks off takes neither `make.exe` nor the dance down with it, each begins with nothing left over from the one before, and started by itself it does the same.
- **Looked over once.** Whether a character's file is whole, 720 MB with the outfits, only the first step looks; the others know it, unless the file was written since.

## What lies beside a made dance

- For a dance that is code, `<name>.made`: the record of this one result. It says where its dances and its movement lie, and holds the lines `made`, `changed`, `changed-by` and `chest-done`. Where this README speaks of lines in the text that comes out, these are meant.
- Beside it the folder `<name>` with the dance's code as it was when this was made, and its library. So the result says what made it when the code in `dances/` has gone on, `--dance <the .made>` begins with it, and the review room shows it, without a compiler. Lines `made` are taken out in the record, a wish is altered in the folder's code: then `build\tools\into_code.exe --compile <that folder>` makes its library anew.
- For a dance that is a text, that text with these lines in it.

[`src/shared/dance_record.h`](../shared/dance_record.h) has the words of a record.

## The files

| File | What it does |
|---|---|
| `make.c` | the program |
| `plan.c` | which steps a section needs, and which frames each is given |
| `afresh.c` | what a run begins with: the dance as it was before these sections were made the last time |
| `work.c` | starts a step, hands on what came out, and clears away |
| `said.c` | what a step said, in short |

## What the rough cut came from

Not all of it can be made again from the video by these programs. Build 1, chorus 1, hand in hand and the drops can honestly begin only with the movement as it is stored in `data/4_movement/3_shoes_on_floor`, which older tools and hands made; everything else can begin with the readings. Carrying over chorus 1 or Build 1 from their readings gives another dance than the rough cut has.
