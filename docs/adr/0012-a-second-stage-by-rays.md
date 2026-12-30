# A second stage, whose light is traced by rays, beside the plain floor

The review room has a second stage since 29 December 2026: a concert hall, drawn by tracing rays of light, to which F8 goes from the plain floor and back. The owner had accepted its look in a trial of its own. The plain floor stays as it was, to the last byte.

**Why a second way of drawing, and not the one there is.** What makes the hall is light that goes several ways: beams seen in haze, a floor that mirrors screens and strips, a glow on whatever stands beside them, soft shadows of some sixty lamps. Drawn the way of the plain floor each of these is a trick of its own, with faults of its own. By rays they are one thing. The plain floor stays because a dance is judged better there: it is bright and even, has its lines and numbers, and draws a picture in a fraction of the time.

**One window for both.** Song, camera, timeline and video are the same, so the two can be changed at any moment of the dance. The hall has its own list of steps in `picture.c` and its own files, `hall*` and `gpu_rays.c`. Nothing of it is read or made before the first F8.

**A second shader compiler.** Rays need shader model 6.5, and finding a texture by its number needs 6.6; `fxc` ends at 5.1. So the hall's shaders alone go through `dxc`, which comes with the same Windows SDK. All others stay with `fxc`: another compiler would round some of their numbers otherwise, and the plain floor would not be the same any more.

**Rays asked for in a compute shader** (`RayQuery`), and not a pipeline for ray tracing with its tables of shaders: everything in the hall is solid and all of it follows one rule, so there is nothing to choose between for each thing that a ray meets.

**The dancers are those of the plain floor.** Joints, vertices, materials and the formulas of the drawn look are the same code for both stages, so whatever comes to be changed in a dance or an outfit is there on both. They are lit by the drawn light and not by the hall, as the owner accepted it: a drawn look has no answer to sixty lamps. An instance has 8 bits by which a ray looks for it, and a shadow that a dancer throws on herself alone takes one for each; so the stage holds three.

**NVIDIA only, and no second version in C.** Here this departs from [ADR 0004](0004-cuda-for-very-many-questions.md), by which each question to the card is answered in C too. That is for making a dance, which has to work on any computer and come out the same. The hall is only for looking. In C a picture would take minutes, and nobody would look at that. The owner has an NVIDIA RTX card. So without such a card, or with the card left out by `WITHOUT_CARD`, F8 says why there is no ray-traced stage, and the plain floor goes on. The tests of its pictures are left out there, and say so.

**What it costs.** A grainy picture that becomes clean while nothing changes: 4 samples a picture, up to 4096. A second compiler in the build. Some 0.7 GB more of the graphics card's memory from the first F8 on, nearly all of it textures, which are not packed.
