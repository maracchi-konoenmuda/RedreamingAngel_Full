# CUDA where very many questions do not wait for one another

Making a dance anew asks the graphics card, in CUDA, wherever very many questions do not wait for one another: first which points of the arms are in a dancer's body and where on her they are nearest to. The owner decided it on 27 December 2026. ADR 0003 had turned CUDA down, before it was measured. This takes its place in that one point; all else in it stays.

Slowness hides faults: a section that takes minutes is looked at once, and not ten times. The Intro took between two and four minutes for arms and chest alone, by how busy the computer was, and nearly all of that went for looking for the nearest triangle, tens of millions of times. A trial with 203,166 real questions took 94 ms in C on all 24 cores with a grid, and 9 ms on the card with every triangle looked at.

**Why CUDA and not a compute shader in HLSL**, which ADR 0003 had in mind: a dance has to be the same bit by bit wherever it is made. NVIDIA says which operations in doubles are rounded as on the processor, and has a switch against putting a product and a sum into one step. And what decides can be written once, in a header that C and CUDA both read, so that it cannot come apart.

**What it costs.** It runs on NVIDIA's cards only, and is a third language of our own. So each question is answered in C too, on all cores, with the same bytes; without the card or the toolkit everything builds and works, and says that it goes on without. That was also how the card was checked, until the owner's word below.

**Since 28 December 2026 the card is trusted.** By the owner's word nothing new has to be compared with the processor any more: no second run of the tests without the card, no test that holds the two against each other, no timing of both. The answers in C stay for a computer without a card. Whether a result is right is tested as before.

**What stays in C:** all that decides what is asked and what follows from it, all that goes step by step, each waiting for the one before, and whatever needs `sin`, `atan2` or the like, which the card rounds otherwise.

How it is made to be the same, and how a question is added: [`src/card/README.md`](../../src/card/README.md).
