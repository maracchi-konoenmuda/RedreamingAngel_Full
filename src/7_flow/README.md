# 7_flow: how the moves of a section flow

- **In:** a section, by its number or its name; the dance's text from `dances/`, with what it says of the moves; from `data/` the files of the three and of their dance, in both outfits
- **Out:** the moves of the section as one matrix on a screen or two: a row for each move, a column for each word. On asking, all of one move: a column for each dancer, and rows for the way from one key pose to the next, for each part of her body and for each thing that hangs on her. Both say where the text and the dance differ

    build\tools\flow.exe <section>|all [--move "<what she does>"|--whole] [--dance <file>] [--data <folder>] [--against <another dance's text>] [--into <file>]

Without a section it lists them all. A name with a blank in it goes in quotes: `build\tools\flow.exe "Drop 1"`. It takes about 1 s for one section, 1.5 s for two versions of one, and 3 s for the whole song.

All its words are those of [`GLOSSARY.md`](../../GLOSSARY.md). Each move has two halves. **What is meant** stands in the dance's text, as lines that hold for all three, and holds only what a person has to say. **What is there** is measured in the dance itself, anew each time: so a changed dance has a new matrix, and the text still says what it was to be.

**These are differences to look at, and never faults.** Nothing is optimised for these numbers: that takes the snap out of a dance. The owner judges by eye, in the review room. So the program ends with 0 whatever the differences are.

## The lines in the dance's text

    move         5199-5220 hips Left knee up, palm to the other side
    tells        the answer to the first
    like         Right knee up, open palm out

| Word | What stands behind it |
|---|---|
| `move` | from the frame of the key pose before it to that of its own, as the timeline counts them; its lead: `hips`, `chest`, `head`, `arms`, `hands` or `feet`; and what she does |
| `tells` | what the key pose at its end tells |
| `moving-hold` | until which frame she keeps that pose alive, if she does |
| `like` | what she does in another move that this one is meant to go like. That one may stand further down |

Moves stand in the order of the dance. No two are called the same. `open` in place of what she does, or of what the key pose tells, means that nobody has filled it in yet, and the program names it. A line that cannot be read stops every program that reads the text, with the line's number and what is wrong. A move belongs to the section in which its key pose lies; one for the section's first beat may lie up to a quarter of a beat before that.

`carry.exe` and `clear.exe` copy these lines as they are.

## The matrix

One row for each move, no wider than a console of 160 letters. Lead and key pose are those of the text, all else is measured:

| Column | What it holds |
|---|---|
| frames, key pose | from the key pose before to its own, and in which bar and at which beat that one lies |
| what she does | cut between two words if it is long |
| lead | the part that is to be seen first |
| last to begin | the last part of all, and how many frames after the lead |
| wind-back, breakdown | the part, `l`eft or `r`ight, and how much of its way it goes back, or how many legs it is from the straight way |
| tame, settle | how many frames |
| tsume, moving hold | from which frame until which. `none clear`: she is about as fast all through the move |

A word stands for all of the dancers. `~` behind it: somebody goes otherwise by more than 3 frames, and who and how stands below. The word is then the one that most of them agree with. Only frames count for that: a wind-back at the same time by another part has no `~`. `*` behind it: it is measured otherwise than the text says, on somebody at least.

Below the matrix stand, in this order: who goes otherwise; what the key poses tell; **swing over the whole section**, for each thing on each dancer how late it is, how far from hanging straight down on average and at most, and how many frames it takes to rest after the tsume that ends in the longest moving hold; what text and measurement disagree about; patterns to look at; and of a move that is `like` another, or with `--against`, what is more than 3 frames apart, `here | there (difference)`, counted in the frames of this dance's tempo. Of the other dance's swing it tells what is late otherwise over the whole section. Of Moonlit it only tells what differs from the default outfit.

`--move "<what she does>"` tells all of that one move, as below. Its frames as they stand in the first column do too: `--move 5155-5175`. `--whole` tells all of every move, and names what the dance does not move. If no move is called so, it ends with 3.

## All of one move

| Row | What it means |
|---|---|
| lead, and when it begins | the part that is seen to move first, and the frame. Of parts that begin within one frame of each other, which the eye cannot tell apart, the first in the list is named; all of them have a `*` below, and the text is right with any |
| last to begin | the last part of all, and how many frames (beats) after the lead: how far the overlap goes |
| wind-back | which part first goes the other way, by how much of its way, and when it is furthest back |
| tame | how many frames she is slow before the tsume |
| tsume | from when until when the whole body is fast, and how fast at most. `none clear`: she is about as fast all through the move |
| breakdown | the part that is furthest from the straight way between both key poses, by how much of her own leg, and when |
| settle | how many frames from the end of the tsume to where she is slowest |
| key pose | where she is slowest |
| moving hold | from when until when the whole body is quiet round that key pose, long enough to be more than a settle |
| left foot, right foot | whether it is planted, all through or from or until when |
| `hips` ... `feet` | how many frames (beats) after the lead the part begins; how fast it gets; and whether her left or right one began |
| swing: late | how much later a thing turns than the bone that carries it. `?`: it does not turn as that bone does, so nobody can say. The one for the whole section, at the end, is surer than that of a single move |
| swing: from hanging | how far it is from hanging straight down, on average and at most. What is built to stand out sideways is always far from it |
| swing: at rest | how many frames after the tsume it comes to rest. `-`: there is no moving hold, so the next move takes it from where it is. `goes on`: it does not come to rest in the moving hold |

Speeds and ways are in lengths of her own leg, so that size makes no difference, and times in frames and in beats of the dance's own tempo. Moonlit has a column of its own only if the body goes otherwise in it, by more than a frame. Of what hangs, Moonlit's rows are those that the default outfit does not have or in which they differ. Things are named by the cloth settings in the character's file; those that the dance does not move are named at the end by `--whole`, and counted without it.

`DIFFERENT lead`, `DIFFERENT key pose` and `DIFFERENT moving hold` say where text and dance do not say the same. A key pose agrees anywhere between the end of the tsume and where she is slowest, as she settles into it all that time; it is told from an eighth of a beat outside of that on, 3 frames at 156 beats a minute. Most moves of Drop 1 settle within 5 frames, but two of them take 14 and 17: in such a long settle a key pose that is 10 frames off is not told.

A move that is `like` another is shown beside that one, `here | there (difference)`. With `--against` each move stands beside the one of the same name in the other dance, by that dance's own frames and tempo; if there is none, beside the same frames.

Where no moves are written, it **proposes lines** from key pose to key pose, with lead and moving hold as measured, and the words `open`. They can be put into the text as they are. On Drop 1, where the moves are known, it finds 15 of the 19 key poses inside the section to a quarter of a beat, sets two half a beat too early or too late, misses two small ones, and takes the settle of the largest move for a moving hold. Its lines are to begin with, not to be believed. None is shorter than 0.7 beats: where she is quiet sooner, the key pose is set later in her moving hold.

## What may be a fault

`To look at:` names a move with the pattern of a fault of the glossary, with its numbers. It is a question and not a finding. The moves of Drop 1, the guide, have none of these patterns.

| Pattern | When |
|---|---|
| Cardboard | four parts or more, and both hands, arms and feet, begin within a frame of each other, and slow down so too |
| Dominoes | five parts or more, each beginning the same wait after the one before, to a frame, and that more than one frame |
| Statue | in a written moving hold no part of the body and nothing that hangs moves |

What it does not look for, as it cannot be measured soundly:

- **Underwater:** the tsume of Drop 1's own moves takes up as large a share of a move as one that only eases out and in, so this share does not tell them apart
- **Floating:** that needs the center of mass, and the hips alone do not tell where it is
- **Turntable:** a foot may swivel on its ball, and how much of a turn comes from that is not to be seen in the bones
- **Skating:** that is [`check.exe`](../6_check/README.md)'s

## What the numbers hang on

The owner has not been asked about any of these. They were chosen on Drop 1, the game's own dance, by numbers and pictures.

| What | How much | Why | Where |
|---|---|---|---|
| a part begins | when it has come a quarter of the way from its slowest to its fastest; whether it leads, two of three have to say: 15, 25 and 35 % | nobody can say how soon an eye sees it | `phases.c` |
| what counts for hips, chest and head | going or turning, whichever begins first | a chest often leads by turning alone | `phases.c` |
| hardly moves | below 0.25 legs, or 60 degrees, a second | breath | `phases.c` |
| only goes on | speeds up by less than a quarter of its fastest | a ripple in a turn that began in the move before is no beginning | `phases.c` |
| begins together | 1 frame | nearer the eye does not part them | `phases.c` |
| the whole body | hips and chest count three times as much as one arm or one hand, and twice as much as the head; one leg one and a half times as much as an arm | or the hands, which are fastest, would drown the rest | `rows.c` |
| tsume | faster than half of the fastest in the move | | `tsume.c` |
| tame | a quarter of a beat or longer | what is shorter is how a tsume begins | `tsume.c` |
| moving hold | the whole body below 0.5 legs a second, for two thirds of a beat | after the largest move of Drop 1 she is slow for half a beat and goes on | `phases.c` |
| wind-back | 10 to 50 % of a way of 0.12 legs or more, before she is fastest | what goes back further swings round in an arc | `phases.c` |
| breakdown | 0.1 legs or more | else it goes straight | `phases.c` |
| planted | the ball below 0.17 legs a second, and less than 0.08 legs above where that of a standing foot is | | `src/shared/agreed.h` |
| the same key pose, the same end of a moving hold | an eighth and a quarter of a beat | the eye sees more | `phases.c` |
| the latest answer of what hangs | 1 beat | later it answers to another move | `hangs.c` |
| turns as its carrier does | from 0.5 on, 1 being best | below it the lateness is chance | `hangs.c` |
| at rest | within 5 degrees of where it is in the last quarter of the moving hold | | `hangs.c` |
| told in the matrix as going otherwise | more than 3 frames, a twentieth of a second; for Moonlit's swing also more than 5 degrees | three of different size are up to that far apart all the time in one and the same clip | `apart.h`, `swing_table.c` |
| told once, as Moonlit goes as the default outfit does | within a frame; ways within 0.05 legs, speeds within 0.1 legs a second, what hangs within half a degree | nobody sees less | `alike.c` |
| a proposed move | 0.7 beats or longer | what is shorter is a part of a move | `propose.c` |

## `--into`: for other programs

Always all of the section, whatever is shown of it. A text file in UTF-8, tabs between the columns, one value a line, and a first line with the names of the columns:

    section  move  beside  first  last  dancer  outfit  part  measure  value

| Column | What it holds |
|---|---|
| `section`, `move` | the section's name, and what she does. An empty move means all frames of the section, and only swing |
| `beside` | empty for the move itself, `like` for the one it is like, `against` for that of the other dance |
| `first`, `last` | the frames that were measured |
| `dancer`, `outfit` | her name, and `default` or `Moonlit`. `text` as a dancer: what is meant |
| `part` | `move` for what holds for the whole body, one of the six parts, or the name of a thing that hangs |
| `measure`, `value` | below. `none`: there is no such value. Numbers have a point, and no unit behind them, as the measure names it |

| Of | Measures |
|---|---|
| `text`, `move` | `lead`; `key pose, frame`; `moving hold until, frame`; `what she does`; `key pose tells`; `like` |
| a dancer, `move` | `lead`; `lead begins, frame`; `last to begin`; `last to begin, side`; `last to begin, frames after lead`; `wind-back, part`, `side`, `frame` and `share of its way`; `tame, frames`; `tsume from, frame`; `tsume until, frame`; `tsume is clear`: yes or no; `fastest, legs a second`; `breakdown, part`, `side`, `frame` and `legs from the straight way`; `settle, frames`; `key pose, frame`; `moving hold from, frame`; `moving hold until, frame`; `left foot planted`, `right foot planted`: never, all through, from or until a frame; `looks like` |
| a part of the body | `after lead, frames`; `after lead, beats`; `begins with the lead`: yes or no; `fastest, legs a second`; `side` for arms, hands and feet |
| a thing that hangs | `late, frames`; `late, beats`; `from hanging, degrees, mean`; `from hanging, degrees, most`; `at rest after tsume, frames`; `at rest after tsume, beats` |

Of wind-back and breakdown each measure begins with that word, as in `breakdown, frame`. Here every outfit has all of its values, also where they are the same.

## How it ends

0 if all was measured, 2 if somebody or some frames could not be, and it says which; 3 if it could not begin. What comes out is the same on any number of cores.

| File | What it does |
|---|---|
| `flow.c` | takes the section, and goes through its moves |
| `dancer.c` | opens a dancer in one outfit, finds the bones that are followed, and what hangs on which bone |
| `rows.c` | goes over the frames on all cores: where each part is and how fast, and how each thing hangs and turns |
| `phases.c` | finds lead, overlap, wind-back, tame, tsume, breakdown, settle, key pose and moving hold in those rows |
| `tsume.c` | finds the tsume by how fast something goes; [`7_ways`](../7_ways/README.md) goes by it too |
| `hangs.c` | finds in them how late things swing, how far, and when they rest |
| `matrix.c` | puts both together for each dancer in each outfit |
| `propose.c` | proposes moves where none are written |
| `overview.c` | tells all moves as one matrix, and what stands below it |
| `swing_table.c` | the small table of how all that hangs swings |
| `apart.c` | what is more than a few frames apart in two moves; wraps long lines |
| `say.c` | tells all of one move, and the differences between two |
| `differs.c` | where text and dance differ, and patterns to look at |
| `alike.c` | what is the same in two columns, so that it is told once |
| `into.c` | writes it for other programs |

The lines are read by `dance_moves.c` of [`src/shared/`](../shared/README.md); where bones are at a moment is worked out by `pose.c` there, as in the review room.
