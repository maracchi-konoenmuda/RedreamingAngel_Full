# 3_clear: arms and hands, kept out of the clothes, and a chest that goes along with them

- **In:** the name of a section; the dance's text file; from `data/` what it names: the three in both outfits and their dances; for `--chest` also their files of the earlier project. No reading is needed: any dance will do, the rough cut too
- **Out:** in `data/8_carried_over/<section>, cleared/` the whole dance with the arms of this section out of clothes and body, with `--chest` as they are drawn, and a dance's text by which the review room shows it

      build\tools\clear.exe [--chest] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] "Build 1"

It takes about 1.5 s for a section, and 13 s for the whole song. To clear a section that was carried over, name the dance's text that came out of that:

    .\build\tools\clear.exe --dance "data\8_carried_over\Build 1\redreaming-angel.txt" "Build 1"

| Option | What it changes |
|---|---|
| `--chest` | once the arms are cleared, the chest goes along with the dance and hands come before the clothes, [as below](#the-chest). For a section that was just carried over, and once only |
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
- While two hold hands (`hold-hands`, or `reach` with another's hand) neither arm is changed, as both would have to go together. If lines `reach` say which hands are held, the other arms are free and give way as always, and so are these on their way to each other and back. The lines have to name all that are held then.

**What it leaves it says**, each with dancer, arm, outfit, depth and frames: `STILL TOO DEEP`. Mostly that is where a section begins or ends while the arm is in the clothes in the next section too: it would have to jump there. It is given 1 cm of way for each 4 frames. `--frames` with some frames on both sides, or the next section, cures it.

## The chest

A section that was carried over still has the chest of the dance before it. So the order is: carry over, [change](../2_change/README.md) what somebody wishes otherwise, `clear --chest`, then hair and clothes ([`src/3_swing/`](../3_swing/README.md)), which hang on the chest and need it as it stays, then `clear` once more without `--chest`. At the very end the section is [joined](../4_join/README.md) with what is around it. Without `--chest` no bone of the chest is touched, and no hand comes out of the clothes of the chest.

    .\build\tools\clear.exe --chest --dance "data\8_carried_over\Build 1\redreaming-angel.txt" "Build 1"

The rule of 1 to 3 is that of the earlier project, whose outcome the owner has accepted, and so are its numbers but for how deep an arm may stay. Each outfit is worked out for itself, by the skins as they are drawn; cuffs and wristbands count as part of the arm:

1. **It lags behind** her body, swings on and comes to rest. How far the four bones of each side go, and how they go together, is learned each time from all clips that the game's animators made for her, combat too. No bone goes further than in one of these. For this the dance's text names her files of the earlier project, by `clips` and `outfit-clips`; whoever has no such lines has no chest that goes along: of her only the arms keep clear, by 3 and 4.
2. **It gives way.** Where a forearm or a hand is more than 1 mm in her, that side is set back as one piece, by 2 cm at most and hardly sideways. For an upper arm it turns inwards, by 15 degrees at most. Both come and go over a few frames.
3. **The elbow goes out** where the arm is too deep even so, by 15 degrees at most about the line from shoulder to hand. The hand stays where and as it is.
4. **The hand comes out** where a forearm or a hand is more than 2 mm in her even so: ahead of her and up, by shoulder and elbow, and it stays turned as it was. In each frame 91 ways are tried, up to 12 cm ahead and 6 up, and the row of them that goes the least, from frame to frame, is taken; up counts as less than ahead, so that a hand is rather lifted along her than pushed away. A way that brings the arm out by less than 3 mm for each centimetre is none, and is not gone. Both hands go as one while they are together, and all outfits share it, as they share how an elbow is bent. A hand that is held, or stays at something by a line `reach`, does not come out.

At both ends of the section all this goes over into the dance as it is, within 12 frames, and a hand comes out by no more than 2.5 mm for each frame from there. So where the dance beyond the section has a hand in the clothes, the last frames of the section have it there too. It says so, `STILL IN HER`, with how deep and in which frames. Say `--frames` with the frames beyond, or clear the next section together with this one. What is deeper than in the dance by all this, as may happen where an arm passes her quickly, goes back to how it was there; and an arm that is in her for a few frames only is left so, and told. With the graphics card ([`src/card/`](../card/README.md)) it took some 40 s for the Intro, which has hands at the chest nearly all the time, while other programs were at work. Without it that is done in C on all cores and takes longer; the same comes out, bit by bit.

**A chest that gives way when she is drawn.** Whoever has a line `chest-gives` in the dance's text is drawn with her arms pressed into her chest: [`src/5_play/`](../5_play/README.md) works out how when it starts, and shows it. The number is for `clear` alone: a forearm or a hand may be that much deeper in her there than 2 and 4 say, the less the less her chest carries what it is in; an upper arm may not. What `clear` prints then is what is left besides that, and it says so. Of her chest only 1 is laid on the dance: 2 is worked out, so that elbows and hands keep the room they had by it, and is then left out, as the soft chest does the same by itself, in each frame by as much as the arm asks. With both, a side slid by 17 mm and back in the Intro while she held still, as her breathing took an arm over the depth at which 2 begins.

**Only once:** nothing tells an elbow that already went out from one that the dancer has there. A second time it might go out further, by up to 15 degrees again. So a line `chest-done` in the text that comes out names the frames, and `--chest` is refused wherever they are touched again. To do it anew, begin with the section as it was carried over, which takes that line out. The first rough cut has its chest too, but no such line.

## What it does not do

- look at a cape, at ribbons or hair, or at another dancer: whether an arm came into one of the other two, the check says
- put the arms into the `.motion`, the movement on the stored skeleton: that goes along as it was. A section carried over later on top of this dance does not bring uncleared arms back outside of its own frames
- know how the skirt will swing. It goes by the dance as it is; once the skirts swing by the new movement ([`src/3_swing/`](../3_swing/README.md)) the section is cleared once more

## The files here

| File | What it does |
|---|---|
| `clear.c` | takes the command, asks what each arm is to keep to, and says what was done and what is left |
| `arms.c` | finds the runs of frames in which an arm is too deep, has it give way, and lays that on her dance |
| `give_way.c` | works out how a stiff arm gives way over a run of frames: the least, the most even, and out of the clothes |
| `rounding.c` | the small bones round elbow and shoulder |
| `goes_along.c` | the order of all this for one dancer: the chest, the elbows, the hands; and how deep an arm is before and after |
| `presses.c` | the chest gives way to the arms, or its bones stay if it is soft |
| `hands.c` | the hands come out: tries the ways, and takes the best row of them |
| `set_arm.c` | one arm in one frame, with its elbow further out and its hand further ahead and up |
| `shots.c` | her body, chest and arms in each frame: how deep an arm is in her as she is drawn. It asks that of all frames at once, of the graphics card if there is one |
| `chest.c` | one side of her chest: how it lags behind, and how far it may go |
| `own_clips.c` | how the bones of her chest go in her own clips, from her file of the earlier project |
| `worn.c` | a dancer in one outfit: how deep her arms are, how far out her clothes |

The command, the files, the keys of a dance and what solves the equations (`anew.c`, `tracks.c`, `solve.c`) come from [`src/shared/`](../shared/README.md).

`give_way.c` minimises what the earlier project's Python did, with the same weights, by another method (Gauss-Newton): it takes a second and not a quarter of a minute on a graphics card, and gives the same bytes on one core as on all.
