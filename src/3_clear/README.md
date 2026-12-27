# 3_clear: arms and hands, kept out of the clothes

- **In:** the name of a section; the dance's text file; from `data/` what it names: the three in both outfits and their dances. No reading is needed: any dance will do, the rough cut too
- **Out:** in `data/8_carried_over/<section>, cleared/` the whole dance with the arms of this section out of clothes and body, and a dance's text by which the review room shows it

      build\clear.exe [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] "Build 1"

It takes about 1.5 s for a section, and 13 s for the whole song. To clear a section that was carried over, name the dance's text that came out of that:

    .\build\clear.exe --dance "data\8_carried_over\Build 1\redreaming-angel.txt" "Build 1"

| Option | What it changes |
|---|---|
| `--frames 1200-1440` | these frames of the timeline instead of the section's |
| `--into <folder>` | another folder for what comes out. One that is there already is refused: nothing is written over |

## What it does

An arm is too deep where the check finds it so: 97 % of it, from the elbow on, may be 3 cm deep in skirt, hips and thighs ([`src/6_check/`](../6_check/README.md)). Both ask the same `src/shared/clothes.c`. Where an arm is deeper, in either outfit,

1. shoulder, elbow and wrist give way together, from 0.4 s before to 0.4 s after, until it is no deeper than 2 cm. One answer is looked for that does for both outfits. It is the one that goes the shortest way and the most evenly; the elbow gives way sooner than the shoulder, and the wrist hardly,
2. it is laid on her own dance, and measured at the skin as it is drawn. If she is still in, it is worked out again and pushed more firmly,
3. the small bones round elbow and shoulder go along, as they go in the rest of her dance.

**What stays.**
- An arm that is not too deep is not touched, nor is anything but arms, nor any frame outside the section: all that is the same, bit by bit.
- Cleared again, a section gives the same files. An arm begins to give way at 3 cm and leaves at 2, so the second time there is nothing to do.
- No arm gives way by more than 2 degrees from one frame to the next, at shoulder or elbow.
- A hand that touches something by a line `reach` of the dance's text stays there within 1 mm. **At a hip it may go outwards**, straight away from her: with the skirt, which lies further out than her hip.
- While two hold hands (`hold-hands`, or `reach` with another's hand) neither arm is changed, as both would have to go together.

**What it leaves it says**, each with dancer, arm, outfit, depth and frames: `STILL TOO DEEP`. Mostly that is where a section begins or ends while the arm is in the clothes in the next section too: it would have to jump there. It is given 1 cm of way for each 4 frames. `--frames` with some frames on both sides, or the next section, cures it.

## What it does not do

- look at a cape, at ribbons or hair, or at another dancer: whether an arm came into one of the other two, the check says
- put the arms into the `.motion`, the movement on the stored skeleton: that goes along as it was. A section carried over later on top of this dance does not bring uncleared arms back outside of its own frames
- know how the skirt will swing. It goes by the dance as it is; once skirts swing by the new movement ([#21](https://github.com/maracchi-konoenmuda/RedreamingAngel_Full/issues/21)) the section is cleared once more

## The files here

| File | What it does |
|---|---|
| `clear.c` | takes the command, opens the three, asks what each arm is to keep to, and says what was done and what is left |
| `arms.c` | finds the runs of frames in which an arm is too deep, has it give way, and lays that on her dance |
| `give_way.c` | works out how a stiff arm gives way over a run of frames: the least, the most even, and out of the clothes |
| `solve.c` | solves the equations for that |
| `rounding.c` | the small bones round elbow and shoulder |
| `worn.c` | a dancer in one outfit: how deep her arms are, how far out her clothes |
| `tracks.c` | the keys of a dance, changed in place |

`give_way.c` minimises what the earlier project's Python did, with the same weights, by another method (Gauss-Newton): it takes a second and not a quarter of a minute on a graphics card, and gives the same bytes on one core as on all.
