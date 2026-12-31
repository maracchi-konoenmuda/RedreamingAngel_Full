# Depth and facing maps outrank the body estimate

The body estimate guesses from one camera how far a hand reaches towards the audience and which way a foot points, and guesses it badly. Since 31 December 2026 there are a depth map and a facing map of every second frame of the rehearsal video, for the whole song. Where they and the body estimate disagree on distance or facing, the maps are believed.

## Who wins

1. What the owner asked for.
2. The video, looked at by eye.
3. The maps, for distance and facing alone, and only where the part is in sight and sharp.
4. The body estimate.

A difference is a question. The body estimate may be corrected by the maps without asking, into a new file beside the old one; the dance may not. Accepted sections are not opened again for it.

## Which model does what

All run on the owner's computer. Each has one job, and a new one joins only for a job that none of them does.

| Model | Trusted with |
|---|---|
| SAM 3.1, GEM-X | the body estimate; SAM also with outlines |
| WiLoR | how fingers bend and spread, and a second opinion on palms ([ADR 0012](0012-a-third-model-reads-the-fingers.md)) |
| Marigold V2 | depth and facing maps |

## What the maps are good for

| Use | How far it is known |
|---|---|
| Reach of hands, feet and shoulders | used by hand for Build 1, which the owner accepted: a joint comes out to some 4 to 9 cm |
| Which way feet point | not known yet |
| Angle of a palm | not known yet; whether it is palm or back comes from the eye or from WiLoR |
| Tilt and turn of chest and hips | not known yet |

There is no trial of its own: the owner finds out while working on Chorus 1 (#28). What they say goes into this table, and until then a use names places to look at and is no limit in a check.

**Not to be believed:** fingers of a blurred hand and small faces, which the model partly makes up; whatever is hidden behind somebody, as only what is in front has a distance; a hand seen edge-on; the floor nearest to the camera and the farthest corner, where the range ends.

**Raw values of two depth maps cannot be compared.** Each has a scale and shift of its own. The floor and the walls, which stand still, tie them to one scale in the stage's metres. That is a fit and not a measurement.

## Where they are

On the owner's computer, on another drive than `data/`, as they take up several GB and the project's drive is nearly full. `docs/data-list.md` lists them. They show real people, so no commit, issue or pull request ever holds one.

Turned down: MoGe-2 and Sapiens2, which were tried for the same job; and taking the room out of the picture before the model sees it, as the owner did not like what came out and the real room is what ties the scales together.
