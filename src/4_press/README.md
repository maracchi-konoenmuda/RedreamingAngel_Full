# 4_press: flesh that gives way where a dancer's own arms press into it

- **In:** the dance's text file; from `data/` what it names: each dancer whose lines have `chest-gives` above 0, in all her outfits, and her dances
- **Out:** beside each of these dances a file that is called the same with `.pressed` behind it. The review room plays it back; without it nothing gives way

      build\press.exe [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] [<section>|all]

[`build\make.exe`](../8_make/README.md) does it after `join`, and only if some dancer's text says `chest-gives`. All dancers and outfits are worked on side by side, on the graphics card. Without a card it works too, but takes very long.

## How it goes

1. **A cage.** Columns of nodes stand round her chest, from her ribs to right over her clothes, about a centimetre apart and 6 deep. They are laid once, as she was built, and her bones carry them. What is drawn of her there goes along with the cell that it lies in.
2. **Flesh.** Each cell is cut into six pieces that push back when they are bent or lose volume, and more than in proportion the deeper they are pressed. The outermost layer hardly stretches, as cloth and skin do. Nodes are held to their places round her and up her: her clothes stay where they are, and flesh gives way inwards.
3. **Arms.** Hands, arms and sleeves go to their places in small steps. After each step nothing may go further than half the way to what is near it (Divide and Truncate). So nothing ever goes through anything, and nothing has to be taken out again.
4. **What is drawn.** Some drawn triangles are 3 cm wide and go straight across a dent. Where an arm would still show through one, the columns under it are let down a little more. In flesh that is flat already some cells would turn over by that: they are opened again, and what is drawn stays where it is.
5. **Over time.** Flesh that is worked out from one frame to the next does not know what comes: it trembles as an arm rubs along her, and leaps where one slips off a fold. But the whole dance is known. So each node takes the middle of six frames before and after, and columns go down softly before an arm comes. With `--frames`, a dent at the first or last frame comes and goes within 0.4 s beyond it.

Each frame goes on from the one before, so where a dent lies hangs on how the arm came there. That is why a stretch cannot be cut into pieces that are worked on side by side: a piece that begins in the middle finds another dent. Why it is done this way at all: [ADR 0009](../../docs/adr/0009-flesh-is-worked-out-once.md).

## What it says

For each dancer in each outfit: in how many frames something gives way, how far a node goes from one frame to the next, how much volume is kept and of the smallest cell, and whether an arm is `STILL IN HER`, how deep, when and where. All of it is of what lies in the file. That is no fault of the file: then the arm is held so deep that no flesh can make room, and the pose has to be changed.

## The files

| File | What it does |
|---|---|
| `press.c` | the program: dancers and outfits side by side, frame after frame |
| `cage.c` | the cage, and where it is in a frame |
| `wrap.c` | where each column begins and ends, and how soft she is there |
| `goes_with.c` | which bones carry each node |
| `goes_in.c` | which drawn points go along with it |
| `whose.c` | what is trunk, chest and arm, by the bones |
| `arms.c` | what of her arms presses |
| `unfold.c` | opens cells that her bones, or columns that are let down, have turned inside out |
| `flesh.c` | asks the card for the flesh, or works it out on all cores |
| `flesh_lists.c` | lists cells, surface and edges before the first frame |
| `drawn.c` | lets columns down where a drawn triangle is too wide for a dent |
| `follows.c` | follows the arms frame after frame, and begins afresh beside one that is stuck |
| `evened.c` | evens all of it over time |

What decides stands in `src/shared/pressed_*.h`, for the card and for C.
