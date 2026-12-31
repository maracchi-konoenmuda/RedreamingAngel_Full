# Held against the dancer, joint by joint, before the owner sees it

Whoever changes a movement holds it against the dancer in the video by numbers, joint by joint, and mends the cause, before the owner is shown anything. The owner judges the dance. That a knee trembles, an ankle is broken or a gaze goes the wrong way is ours to find. On 29 December 2026 the owner asked why they have to manage every small thing, and wished for this to be written down for those who come after.

**What went wrong.** The first 43 seconds took some 790 lines of `change`, up to nine at once on one limb. Each was right by itself, and together they fought. In Pre-chorus 1 the owner named, frame by frame: a foot bent by 110 degrees, knees that bent to and fro, a leg that jumped where it should rise. No tool had said a word. `check.exe` looked at where joints are, not at how they get there, and [ADR 0008](0008-every-body-its-weight-in-all-frames-at-once.md) keeps whatever a body can do; a trembling knee is something a body can do. Only the dancer's own knee shows that it is wrong.

Eldreda was the proof. Compared by number, five faults came out in one go: she stayed crouched where the dancer stands tall, her standing leg was bent some 25 degrees too far, she looked 75 degrees to the wrong side, her turn had no wind-up, and her knees trembled. All five were ours, and any of them could have been found before.

## The rule

1. **Compare first.** For each dancer and section: bend of knees and elbows, height of the hips over the standing foot, hips and chest before or behind the feet, where head, eyes and chest face, how far the feet are apart. Ours beside the dancer's, every few frames. Do it before the first line is written and again after the last.
2. **Know who is who, and which way is which.** Who stands in the middle changes. Left and right in a line are the audience's unless it says `own`. Try a line small and measure which way it goes; two of ours went the wrong way unseen.
3. **From the floor up.** Hips and the leg she stands on, then the free foot, then the hips again in one arc, then the gaze, and arms last. A place that is wrong at the knee is mended at the hips or the foot.
4. **Take away before you add.** Look at all lines that move the limb there. Alter or join them; a further short line on top is how the fights begin. One way of a limb is one line.
5. **Mind the order.** A later line can undo an earlier one: `steady` takes hips down again that were raised before it. If a line does nothing, look for that before making it stronger.
6. **Hips do not come down for a foot that is too far.** Bring the foot nearer or lift its heel. The knee that is left over is no answer.
7. **A foot stands, glides or is in the air,** as the dancer's does. A glide stays on the floor and goes one way.
8. **Steady is what the dancer does, not what is smooth.** No filter over the finished movement: it blunts accents and leaves the knee as it was. A still hold is still, a sharp stop is sharp.
9. **A fault found by the owner's eye becomes a measure,** seen to find that very place, so that nobody has to see it twice. What no program can measure becomes a line of [`docs/how-the-three-dance.md`](../how-the-three-dance.md), in the same commit as the mend.
10. **Then look,** once for each part of the body and dancer, from the front and from the side, and only then show it. Say what is still off.

## What it is built with

C, and CUDA as [ADR 0004](0004-cuda-for-very-many-questions.md) has it. The owner allows some C++ where a library saves much; today none is needed, as our own solver has the right form. No learned model stands in the chain. Whose code may be used, and what was read for this: [`docs/keeping-a-body-steady.md`](../keeping-a-body-steady.md).

Turned down: smoothing afterwards, for rule 8; a trained prior or a body in a physics engine, for the reasons of ADR 0008; and stretching her bones, which hides a snapping knee and makes her somebody else.

**What it costs.** The body estimate is a measure with faults of its own: whoever is hidden is guessed, and depth is seen badly. For distance and facing the maps come before it, where a part is in sight ([ADR 0013](0013-depth-and-facing-maps-outrank-the-body-estimate.md)). A difference is a question and not a verdict, and where the picture shows it otherwise, the picture wins. Until the tickets that belong to this are built, the numbers of rule 1 come from throw-away scripts, which takes some minutes for each dancer.

The tickets, in their order: #89 compares with the dancer, #90 has knees go by theirs, #91 keeps ankles and wrists in bounds, #92 tells the three states of a foot, #93 answers all lines at once.
