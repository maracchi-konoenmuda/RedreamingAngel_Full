# 2_weigh: every body gets its weight

- **In:** the name of a section, or some frames; a dance's text file; from `data/` what it names: the three in both outfits, with their clips, and their dances
- **Out:** in `data/8_carried_over/<section>, weighed/` the whole dance with these frames put right, the movement as it is stored, and a dance's text that names them

      build\tools\weigh.exe [--measure] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] "Verse 1"

What is read from one camera has nobody in it who weighs anything: a jump is pulled back in the air, a foot leaps from spot to spot, a body hangs behind its feet. This step says what of that is wrong, and puts it right, for all dancers and all frames at once. Its place is after the wishes and before all that is worked out from the body:

    carry  ->  change  ->  weigh  ->  clear --chest  ->  swing  ->  clear  ->  join  ->  press

[`build\tools\make.exe`](../8_make/README.md) does all of them by one command. `--measure` only says what is wrong, where and by how much, and writes nothing; it does so for any draft, and for what the game's animators made.

Why it is done so, and what else was thought of: [ADR 0008](../../docs/adr/0008-every-body-its-weight-in-all-frames-at-once.md).

## What is wrong, and what is not

| It says | when |
|---|---|
| a standing foot is off its spot | its ball is more than 2 cm from the middle of where it is while it stands |
| a sole is in the floor | by more than 1 cm, of the shoes of both outfits: the flat of it, and the tip, the heel and the sides, which come down first when a foot tilts |
| a limb changes its way too suddenly, or goes too fast | by more than in Drop 1, which the game's animators made; each of 16 places on her has its own limit, told in the length of her leg. In the air hips, chest and head may do so only a third as much |
| she would fall | the middle of her weight is further out than her feet can carry it. Whoever stands is a pendulum the wrong way up; so what counts is where her feet are now, and less and less where they were before and will be: a single step, or a fall that the other foot catches, is none |
| her weight goes as nothing pushes it | in the air it does not fall as a stone does, by more than 7 m/s2; or on the floor it is pushed aside harder than feet can push |
| she floats over the floor | neither sole is on it, by more than 1.5 cm, and her height does not go as in a jump: she was read too high, and comes down |
| one thing is in another | hands, arms, trunk, head, legs or shoes of hers or of two dancers, by more than skin gives way, or than in her own clips |
| a joint is bent too far | further than in any of her clips, and in the frames of the dance that are accepted, and a little more |

Only the frames within 40 of such a fault may change. Everything else stays as it is to the last bit, and so does all that is accepted. Within them the pulls begin a little before the limits named here, so that what is put right does not end just at the edge; so there, sound frames may change a little too.

## How it puts it right

Around a fault all of her may give: her hips may go elsewhere, and each of 22 bones may be turned further. Each of the faults pulls as a spring does, and so do these:

- **her pose stays.** Her hips stay firmly across the picture and in height, which one camera sees well, and weakly towards it and away; back and head stay firmly, arms and legs follow;
- **what is put right comes and goes evenly**, over some ten frames; only where she jerked it may be as sudden as the jerk;
- **feet that stand stay on their spot**, and one that has too little time from spot to spot gets some, and is lifted;
- **hands that are held, on a cheek or hip, or folded stay so**, folded ones to each other as if they were one, and her face looks where it did.

When somebody leaves the floor and lands is told by the middle of the weight, not by the soles: it is the longest stretch that goes along one parabola. How high a jump goes follows from how long it takes, whatever her size; but none is made more than a quarter higher than it was read, as that would be another jump. It is told then as too low.

Then it looks for the least that all springs together can pull. Once she goes otherwise, her feet, flights and reach are seen anew, and what is still wrong is worked at a second time. What it says in the end is what `--measure` finds in the dance that came out. If a forearm dips through the other one and comes back, it stays on its side of it. What only slips past in under six frames, or goes from one side to the other, takes the shortest way.

It is worked out for the default outfit; the other one gets the same.

## On the graphics card

For three sections there are about half a million numbers to find, and each has to do with the others. The card does all frames at the same time, in stretches of 128 frames of which each overlaps the next by half. Without it all cores do the same, to the last bit, and take longer.

## The files

| File | What it does |
|---|---|
| `weigh.c` | the command |
| `figure.c` | how a dancer is built: weight, soles and edges of her shoes, thickness, and which parts may not go through each other |
| `learned.c` | how far her joints bend in what the animators made |
| `known.c` | where each foot stands, how far her feet can carry her, when she is in the air, what she holds |
| `passes.c` | on which side of the other a limb passes |
| `body_limits.h` | every limit, how firmly each thing holds, and why |
| `weights.c` | which frames may change, and the two times. Once a whole dance was weighed it does some frames of it again, from where it ended there |
| `rounds.c` | the order of the work, on the card or in C. What each stage does is in `src/shared/weighed*.h` |
| `told.c` | says what is wrong |
| `put_on.c` | puts what was found into her dance, with the small bones round her joints |

`body.c` and `small_bones.c` are those of [`src/2_change/`](../2_change/README.md).
