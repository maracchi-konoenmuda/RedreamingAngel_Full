# 7_ways: how single joints go

- **In:** a section, by its number or its name, or some frames; the dance's text from `dances/`, or the record `<name>.made` of a dance that was made; from `data/` the files of the three and of their dance, in the default outfit
- **Out:** a table of how elbows, wrists, knees and ankles go from one place to the next: how far each way bows, how evenly it is spaced, and its tame, tsume and settle. On asking, every way; and a file for other programs

      build\tools\ways.exe <section>|--frames <first>-<last> [--dance <file .made>] [--data <folder>] [--all] [--into <file>]

[`flow.exe`](../7_flow/README.md) measures whole moves, from key pose to key pose. This program looks at one joint at a time and needs no written moves: it shows where a knee or an elbow goes as if along a ruler, or at one speed. Its words are those of [`GLOSSARY.md`](../../GLOSSARY.md). **These are differences to look at, and never faults.** Hold a stretch against Drop 1, the game's own dance, and not against numbers from a book.

It works on the processor, on all cores: 8 joints of 3 dancers in some 500 to 1,700 frames are 0.4 to 0.7 s from start to end, most of it opening the files, so the graphics card would win nothing.

## What a way is

A way goes from where the joint all but stands, turns off or turns back to where it does so next. It is found as the kind of change `curve` finds the ways of a hand, by the same code (`src/shared/point_ways.c`; how it bows is measured by `way_bow.c` there): faster than 24 cm a second somewhere, 8 frames or longer, and turning by no more than 60 degrees within 8 frames. Frames at its ends in which the joint stands are left out. A way belongs to the section or the frames in which it is fastest.

| Joint | As seen by |
|---|---|
| elbow, wrist | her chest (`Spine2`) |
| knee | her pelvis |
| ankle | the stage |

So a body that travels or turns gives arms and knees no way of their own.

## The numbers

Lengths are in lengths of her own leg, times in frames.

| In the table | With `--all` | What it means |
|---|---|---|
| | `length`, `chord` | along the way, and straight from its first place to its last |
| `bow`, `flat` | `bow` | how far it is off that straight line at the most, as a share of the chord; 0 is dead straight. Flat: how many ways are below 0.10 |
| `over`, `shortest` | `over` | of elbows and knees: by how much the bow is more than that of the shortest turn round shoulder or hip that has the same straight line, with the mean length of upper arm or thigh over the way. A little below 0 is a joint whose shoulder goes along. The table has the mean of it, and how many ways are no more than 0.03 above that turn. Wrists and ankles hang on no one joint and have none |
| `pace`, `even` | `pace`, `at` | its fastest speed over its mean one, and after which share of its time that is. 1 is one speed all the way; one that only eases out and in has 1.6 to 1.8. Even: how many are below 1.3 |
| `tsume` | `tsume`, `time`, `way` | from its first until its last frame that is faster than half of the fastest, as in `flow.exe`; which share of the way's time that takes, and which share of its length is covered in it |
| `slow` | `slow`, `least` | how many frames right before the tsume the joint is slower than that but goes on; and how slow it gets there, as a share of its fastest |
| `tame` | `tame` | those that are a tame: a quarter of a beat of `slow`, or longer, as in `flow.exe`. In the table, how many ways have one |
| `settle` | `settle` | how many frames from the end of the tsume to where it is slowest |

The table counts ways longer than 0.15 legs, and for `bow`, `pace`, `slow`, `tsume` and `settle` tells the middle one of them all, for `over` the mean. Its last block does so over all of the dancers.

**A tame lies mostly before its way**, as a way begins where the joint is slowest. So `slow` counts back past the first frame: no further than the way before, than a beat, or than a frame in which the joint freezes, slower than 0.02 legs a second.

**An elbow is never quite straight.** It goes round the shoulder on a ball, and a knee round the hip. Turned the shortest way by 45 degrees it bows by 0.10, by 90 degrees by 0.21. So `flat` finds short ways first, and only `over` tells how straight an elbow goes: 0 is as straight as it can. In Drop 1 elbows bow by 0.089 above that turn and 47 % of their ways go by it; knees by 0.105, and 28 %. What bows such ways is the wish `round-elbows` of [`2_change`](../2_change/README.md).

`--into` writes every way, tabs between the columns, with a first line that names them. A share is from 0 to 1 there.

## How it ends

0 if all was measured, 2 if somebody or some frames could not be, and it says which; 3 if it could not begin. What comes out is the same on any number of cores.

| File | What it does |
|---|---|
| `ways.c` | takes the section or the frames, and goes through the dancers |
| `goes.c` | goes over the frames on all cores: where each joint is and how fast |
| `joint_ways.c` | takes each way, and measures it |
| `tell.c` | the table, the list, and the file for other programs |

A dancer is opened by `dancer.c` of `7_flow`, and a tsume is found by its `tsume.c`.
