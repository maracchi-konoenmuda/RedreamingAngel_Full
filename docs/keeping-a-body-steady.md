# Keeping a body steady: what others do, and what we take from it

Read on 29 December 2026, for #26, after the owner had to name flickering knees, bent ankles and stalling hips one by one. What follows from it is decided in [ADR 0011](adr/0011-held-against-the-dancer-before-the-owner-sees-it.md). *Read* means that the source itself was opened, *abstract* that only its summary was, *ours* that it is our own sum or conclusion and stands in no source.

## Why knees flicker

A leg that is almost straight turns a small error of length into a large one of angle. Kovar and others give the formula ([Footskate Cleanup, 2002](https://research.cs.wisc.edu/graphics/Papers/Gleicher/Mocap/cleanup.pdf), read). For a leg of 80 cm (ours):

| Hip and ankle nearer than the whole leg by | Bend of the knee | The knee stands out by |
|---|---|---|
| 1 mm | 6 degrees | 2 cm |
| 5 mm | 13 degrees | 4.5 cm |
| 10 mm | 18 degrees | 6 cm |

So whoever sets hips and foot, and takes the knee that is left over, gets one that flickers, however smoothly both go. Gleicher named the second half in 1998: solved frame by frame, "the solver will use a different combination of straightening the leg and lowering the pelvis" ([Retargetting Motion to New Characters](https://research.cs.wisc.edu/graphics/Courses/cs-838-1999/Papers/retarget-preprint.pdf), read).

## What MMD's tracers do

- **Few keys, in a fixed order:** hips and trunk roughly over a whole phrase; feet where the whole sole is down; hips again, fitted to the feet, in one arc; the knee's direction by the thigh; ankles; arms last ([order of tracing](https://site.nicovideo.jp/ch/userblomaga_thanks/archive/ar329731), [a second tracer](https://site.nicovideo.jp/ch/userblomaga_thanks/archive/ar818345), read through a summary).
- **No key on a knee.** If a knee wobbles, what drives it is changed.
- **A jittery way is mended by taking keys out**, not by adding some ([the same author's third](https://site.nicovideo.jp/ch/userblomaga_thanks/archive/ar986571)).
- **A foot stands between two equal keys**, so nothing can slide between them ([moving foot IK](https://site.nicovideo.jp/ch/userblomaga_thanks/archive/ar275071)).
- **Hips and foot do not start together.** They come some frames apart, or the body floats.
- After each stage the whole phrase is watched once, for one part of the body at a time.

## What tools do

| Tool | What it does | For us |
|---|---|---|
| [motion_supporter](https://github.com/miu200521358/motion_supporter), MIT, read | tells a foot that stands whole from one that stands on its ball, and holds that point | states of a foot |
| [smoothvmd](https://github.com/errno-mmd/smoothvmd), MIT, C++, read | keeps only the keys without which the way would be off by more than so much | few keys, in some 60 lines |
| [motion-audit](https://github.com/khrtz/motion-audit), MIT, read in part | numbers for sliding, knees that flip, joints beyond their range | nothing on flicker, nothing against a dancer |
| MotionBuilder's [Knee Max Extension](https://help.autodesk.com/cloudhelp/2024/ENU/MotionBuilder/files/GUID-4DA73497-8E1A-4504-86AD-3891958B6EBE.htm), closed | softens a leg as it gets straight | the same idea as soft IK, below |
| Cascadeur's [unbaking](https://cascadeur.com/help/category/221), closed | first keys where what carries her changes, others only where needed | a model for a way of writing moves |
| Unreal's [foot placement](https://dev.epicgames.com/documentation/en-us/unreal-engine/python-api/class/FootPlacementPelvisSettings), closed | lifts the heel before it lowers the hips; two limits, so that a foot's state does not flutter | both rules |
| Blender's [curve filters](https://docs.blender.org/manual/en/latest/editors/graph_editor/fcurves/editing.html), GPL | even out a curve, both ways, without delay | not on the dance: they take accents along |

**Whose code may be used:** MIT, BSD and Apache with their notice. Not Blender, Rigify and mmd_tools (GPL), vmd_sizing_t4 (no commercial use), Unreal, and what has no licence. A formula from an article is free to be written anew.

## What papers and models offer

- **Soft IK.** With `a = L - s`, for a leg `L`, a soft part `s` and a target `d` further than `a`: `d' = a + s * (1 - exp(-(d - a) / s))`. The leg never gets quite straight, and nothing snaps. It leaves the foot short, so it is for a free foot only. [Holden](https://theorangeduck.com/page/inverse-kinematics-foot-locking) (read) takes for `L` how long the leg is in the movement it came from, not how long its bones are.
- **The change is solved, not the movement.** What is asked for is a change laid on the body estimate, small and quiet over time, for all frames and wishes at once. Accents stay in the estimate. It is Gleicher's form, and that of [ADR 0008](adr/0008-every-body-its-weight-in-all-frames-at-once.md).
- **What a joint can do.** Toes down, women from 20 to 44: 62 degrees on average ([CDC](https://archive.cdc.gov/www_cdc_gov/ncbddd/jointrom/index.html), read), dancers on their toes 83, and with the toes up 30 under weight ([Russell 2010](https://doi.org/10.1177/1938640010374981), abstract). All are measured from a foot at a right angle to the shin, and not from how a figure in heels was built.
- **A foot has three states.** Nearly all models know standing and not standing, and take a glide for one of them. [BeyondRetarget, 2026](https://arxiv.org/pdf/2609.29850) (read) asks twice: does it touch, and does it move.
- **[HTD-Refine, 2026](https://arxiv.org/pdf/2605.26879)** (read; its code is AGPL, for Linux, and needs body files under a licence of their own) reads from the video how fast each joint goes, and has the movement follow. It could be a second reader for one section some day.
- **Learned filters and priors** such as SmoothNet, VPoser and RoHM, and **followers in a physics engine** such as PHC and MaskedMimic, pull what is bold towards the ordinary, know no heels, and cannot say why. Many may not be used commercially. ADR 0008 turned them down already; nothing that was read speaks against that.

## The measure: turning back that the dancer does not do

Averages over a clip drown one bad knee, and jerk against a video measures its noise. So (ours; nobody was found who does it):

1. The same angle on both, ours and the dancer's, for the knee, elbow, ankle and wrist.
2. Over 24 frames, about a beat, all turning less what is left of it at the end: `waste = sum of |turns| - |end - start|`.
3. Less the dancer's, the most of theirs within 4 frames, so that being early or late is no fault. Above some 8 degrees it is told, with the frames and the lines at work there.

A quick accent one way wastes nothing, however sharp. 152, 127, 157, 150 degrees wastes 60. For hips, which stall and go on without turning back, the dips of their speed are counted instead.

Tried by throw-away scripts on Pre-chorus 1, a simpler form of it named the owner's own finds beforehand, and fell from 9 places to 3 when the causes were mended. It is not yet a number to pass or fail by: in the accepted second half of Verse 1 a looser form names 97 places.
