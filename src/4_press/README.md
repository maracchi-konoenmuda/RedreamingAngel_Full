# 4_press: flesh that gives way where a dancer's own arms press into it

- **In:** the dance's text file; from `data/` what it names: each dancer whose lines have `chest-gives` above 0, in all her outfits, and her dances
- **Out:** beside each of these dances a file that is called the same with `.pressed` behind it. The review room no longer reads it: it works out by itself how a chest gives way, by [`src/shared/soft_chest.c`](../shared/README.md). Her further outfit has no dance: its file is called after the outfit, `Eldreda.Black.outfit.pressed`

      build\press.exe [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] [<section>|all]

[`build\make.exe`](../8_make/README.md) does it after `join`, and only if some dancer's text says `chest-gives`. All dancers and outfits are worked on side by side, on the graphics card. Without a card it works too, but takes very long. If the card fails on the way, all begin again without it.

**A file counts for one dance.** It holds the checksum of the dance that it was worked out for; for Moonlit those of two, as her arms go there by the dance of her default outfit; for a further outfit that of the default one. If any of them is made anew, be it for a face alone, the review room says so and goes on without the file, and this step has to be done again. How the file is laid out: `src/shared/pressed_file.c`.

## How it goes

1. **A cage.** Columns of nodes stand round her chest, from her ribs to right over her clothes, about a centimetre apart and 6 deep. They are laid once, as she was built, and her bones carry them. What is drawn of her there goes along with the cell that it lies in.
2. **Flesh.** Each cell is cut into six pieces that push back when they are bent or lose volume, and more than in proportion the deeper they are pressed. The outermost layer hardly stretches, as cloth and skin do. Nodes are held to their places round her and up her: her clothes stay where they are, and flesh gives way inwards.
3. **Arms.** Hands, arms and sleeves go to their places in small steps. After each step nothing may go further than half the way to what is near it (Divide and Truncate). So nothing goes through anything on the way.
4. **Beginning afresh.** But from one frame to the next an arm may swing through a corner of her chest. Then it is stuck on the wrong side, and flesh stays behind that should be free. So as long as one is stuck, it is tried now and then beside it to begin in that very frame, knowing nothing of those before; what leaves less of an arm in her goes on.
5. **What is drawn.** Some drawn triangles are 3 cm wide and go straight across a dent. Where an arm would still show through one, the columns under it are let down a little more. In flesh that is flat already some cells would turn over by that: they are opened again, and what is drawn stays where it is.
6. **Over time.** Flesh that is worked out from one frame to the next does not know what comes: it trembles as an arm rubs along her, and leaps where one slips off a fold. But the whole dance is known. So each node takes the middle of six frames before and after, and columns go down softly before an arm comes. With `--frames`, a dent at the first or last frame comes and goes within 0.4 s beyond it.

Each frame goes on from the one before, so where a dent lies hangs on how the arm came there. That is why a stretch cannot be cut into pieces that are worked on side by side: a piece that begins in the middle finds another dent. Why it is done this way at all: [ADR 0009](../../docs/adr/0009-flesh-is-worked-out-once.md).

## What it says

For each dancer in each outfit: in how many frames something gives way, how far a node goes from one frame to the next, how much volume is kept and how small a cell gets, how often it began afresh, and whether an arm is `STILL IN HER`, how deep, when and where. All of it is of what lies in the file. An arm that is still in her is no fault of the file: it is held so deep that no flesh can make room, and the pose has to be changed.

## The files

| File | What it does |
|---|---|
| `press.c` | the program: dancers and outfits side by side, frame after frame |
| `cage.c` | where the cage is in a frame, and whether an arm is near it |
| `unfold.c` | opens cells that her bones, or columns that are let down, have turned inside out |
| `flesh.c` | asks the card for the flesh, or works it out on all cores |
| `flesh_lists.c` | lists cells, surface and edges before the first frame |
| `drawn.c` | lets columns down where a drawn triangle is too wide for a dent |
| `follows.c` | follows the arms frame after frame, and begins afresh beside one that is stuck |
| `evened.c` | evens all of it over time |

What decides stands in `src/shared/pressed_*.h`, for the card and for C. The cage is laid by [`src/shared/soft_cage.c`](../shared/README.md) and what belongs to it, as `soft_chest.c` there goes by the same one: that works out all frames at once, in a second, and is to take the place of this step.
