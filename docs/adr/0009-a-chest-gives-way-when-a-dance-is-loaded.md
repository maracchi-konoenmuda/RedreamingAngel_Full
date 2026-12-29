# A chest that gives way is worked out when a dance is loaded, for all frames at once

Where a dancer's arms lie on her chest, the chest gives way and not the arm. The review room works out how when it loads the dance, for all frames at once ([ADR 0010](0010-all-frames-at-once-as-matrices.md)), and nothing of it is stored. On 28 December 2026 the owner wished for arms that are tucked in, with flesh that gives way like flesh; on 29 December the owner accepted the look of this way, and wanted it in place of the solver before it.

**A cage of columns.** What is drawn of her is a thin skin with clothes over it, in triangles of very different size. So columns of nodes stand from her ribs to over her clothes, and skin and clothes go along with the same cells: they cannot change places. The cage hangs on the outfit alone. In a frame each column gives way by one number: so far it goes down along itself.

**A skin that spreads.** Each column goes as deep as it takes to free the arm in that frame, but never through her ribs. The skin draws the columns beside it along: 5 cm beside the arm a dent is down to a third of its depth. Then each drawn triangle is held against the arm, and what still shows through is let down a little more. At last time is looked at: nothing goes faster than 7 mm a frame, so a dent begins before the arm is there. There is one exception: how far she can give way in a spot changes a little with each pose, and where a dent is as deep as she can give way it follows that. In the whole song that comes to 9.4 mm a frame at most.

**Why so.** No frame asks for the one before. So the same arms always lie in the same dent, whichever way they came, and all frames can go to the graphics card together. It is quick enough to be done anew at each start. So a dance that was changed always has the right dents, no file can be left over from an older one, and `make.exe` has no step for it.

**What it costs.** Some seconds after the start in which she is drawn as without; the measured times are in ADR 0010. About 740 MB of memory, and for each picture some 1 ms of the processor. Flesh that an arm drags along as it slides over her is left out. And an arm that lies too deep for any chest to make room stays in her: that pose has to be changed, and `check.exe` names the place.

**A known fault.** As the cage is laid, a strip along one edge of each drawn triangle is not looked at, and a spot beside the columns gives its softness to another. To mend it would lay the cage up to 18 mm further out at its lower edge, and 1 to 10 mm where she is soft. So every dent would come out a little otherwise than the owner accepted it: that waits for the owner's word. The place is marked `NOT RIGHT` in `soft_wrap.c`.

**Floats.** Unlike the steps that make a dance it is worked out in floats, and the card and C are not held against each other; the owner trusts the card. The same arms give the same bytes on the card.

## What was tried and turned down

- **The skin itself, anew for each picture in the review room.** The owner called it a dud: the clothes were dragged along, crushed beside the arm and torn under the fist, and the skin jumped from frame to frame.
- **A solver that goes from frame to frame**, in a step of its own that wrote files: VBD (Vertex Block Descent), which moves one node after another to where it pushes back the least, with DAT (Divide and Truncate, arXiv 2604.15513), by which nothing goes further than half the way to what is near it. It kept arm and skin apart within a frame. But it took 250 s for 1,701 frames on the same card. From one frame to the next an arm could still swing through a corner of her, and flesh was then stuck behind it. And the same arms lay in different dents, up to 5 cm apart, by the way they had come: so no stretch could be worked on beside another, and it trembled until it was evened over time. What it taught: the cage, which stayed; that what is drawn has to be looked at and not only the cage; and that a memory of the frame before was the trouble, and not the arithmetic.
- **NeDO** (arXiv 2612.31513), a small neural network that learns how a cloth moves, as nobody can say why it does what it does. It is left for later, perhaps for skirts and coats.
- **Finer triangles for all of her**, for their look.

How it is done: `soft_chest.c` in [`src/shared/`](../../src/shared/README.md), and "Chests that give way" in [`src/5_play/README.md`](../../src/5_play/README.md).
