# All frames at once, as matrices on the card

Whatever is worked out for what is drawn goes to the graphics card as matrices for all frames at once, and not frame after frame. This holds for every step that makes a dance and for whatever the review room prepares before it draws. The owner decided it on 29 December 2026: "don't solve by the picture, you have the geometric 3D coordinates in matrix! Solve the matrix with CUDA".

**What showed it.** A dancer's chest gives way to her arms ([ADR 0009](0009-flesh-is-worked-out-once.md)). The solver for that goes on from the frame before, so nothing of one outfit could be done side by side. A trial asks the same of all frames at once. Measured on 29 December 2026 with an RTX 5090, for two dancers in five outfits:

| | Frame after frame | All frames at once |
|---|---|---|
| Solving Intro and Verse 1, 1,701 frames | some 250 s | 0.8 to 1.1 s |
| The program from start to end | 252 s | 20 to 23 s |
| Solving the whole song, 11,444 frames | not run, some 28 minutes at that speed | 4.3 s |
| Farthest that she gives way from one frame to the next, Intro and Verse 1 | 9.6 mm | 7.4 mm |

Of those 20 seconds some 14 go for laying the cages. These hang on the outfit and not on the dance, so once is enough.

**It is not the card alone.** The slow solver ran on the same card. What made the difference is another question: how deep an arm wants to be in each spot now, and how the skin spreads that, with no word of how the arm came there. So it is not the same answer either. Both differ by 2 to 3 mm on average and by up to 35 mm in single spots; arms are left in her in about the same frames.

## The rule

1. **Look first for a form in which no frame asks for the one before.** "It has always gone on from the last frame" is no reason.
2. **Time comes afterwards, or into the same question.** All frames are known, so what is to go smoothly is evened over all of them at the end: nothing goes faster than so much a frame, and begins earlier for that. If the frames truly hang together, all of them are one system of equations, as in [ADR 0008](0008-every-body-its-weight-in-all-frames-at-once.md).
3. **Send what is small and work out there what is large.** The matrices of the bones go over once; points, surfaces and contacts are made from them on the card and never leave it. Only the answer comes back.
4. **Few large launches.** One launch does one stage for all frames; loops within a frame run on the card. Each stays far below the two seconds after which Windows resets a card.
5. **What does not hang on the dance is done once** and kept: cages, neighbours, which bone carries what.
6. **Measure from start to end,** and not the card alone, or the slowest part is not seen.
7. **A quicker way is another way until it is shown not to be.** Hold both results against each other in numbers, and show the owner both before the slow one goes.

**Where it does not fit.** Hair and clothes that swing are where they are because of where they were, and a dancer who is driven by hand has no frames to come. There, first ask whether rule 2 helps; if not, dancers, outfits and stretches that do not touch go side by side. What a few hundred sums settle stays in C ([ADR 0004](0004-cuda-for-very-many-questions.md)), and drawing itself stays in Direct3D ([ADR 0001](0001-direct3d-12-on-windows-first.md)).

**What it costs.** A form without memory leaves something out: here, that flesh is dragged along by an arm that slides over it. All frames of an outfit have to find room on the card together. And it takes NVIDIA's cards to be this quick.

**What it does not decide.** The trial is not in the project yet, and ADR 0009 stays as it is until the owner has accepted the look of the new way.
