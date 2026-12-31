# 6_same: whether two made dances are the same

- **In:** a section, or a stretch of frames; the texts of two dances; from `data/` the files of the three and of both dances, in both outfits
- **Out:** how many of the stored numbers differ; how far any bone is from where the other dance has it, and how far it is turned otherwise; and two tests with 99.5 % confidence

      build\tools\same.exe <section>|all|<first>-<last> --against <dance text> [--dance <file>] [--data <folder>]
      build\tools\same.exe accepted --dance <file> [--against <the accepted dance>] [--data <folder>]

It is for a new way of working something out that is to give the same dance as the one before: make the dance both ways, and hold one against the other. Whether a dance is good it does not know: that is [`6_check`](../6_check/README.md).

Every bone of every dancer in both outfits is looked at in every frame, hair and clothes too, from the hips to the last bone, with its size. All frames of both dances are worked out by one launch on the graphics card for each 1,500 frames, and only one short answer for each frame comes back. A bone is where its matrix ([`bone.h`](../shared/bone.h)) has it, in doubles: seen from where she stands on the stage, as the spot itself is the text's.

## What was accepted

`accepted` asks another question: whether a dance that was made anew has left alone what the owner accepted. Which frames these are, the accepted dance says itself, by its sections and what of them is open again; without `--against` that is the one in `dances\`. Each stretch of them is held bit by bit, bones, sizes and faces, and where each of the three stands. There is no bound and no test: such frames are copied and never worked out anew. It names whoever is another, in how many frames and from which on, and ends with 0 if nobody is, 1 if anybody is, and 3 if nothing is accepted there or it could not begin. What else a dance says, such as how something hangs, it does not look at: `build\tools\into_code.exe --same-dance` does.

## What it says

- **Bit by bit**: how many of the ten numbers that place, turn and size a bone differ, in all bones and frames, and how many of the faces'.
- **The largest distance** between a bone's two places in mm, and between its two turns in degrees, with bone, dancer, outfit and frame; and the mean of all.
- **The test at 99.5 %**, once for places and once for turns. The frames of each dancer in each outfit are cut into pieces of 30; the largest of any bone in a piece is a sample. The bounds are 0.1 mm and 0.01 degrees: a tenth of a pixel when a dancer fills a 4K picture.
  - **The t-test** to one side: that the mean of the samples lies at the bound or above it has to have p below 0.005. If all samples are alike, it passes if they lie below.
  - **Without any distribution**: if none of `n` samples lies at the bound or above it, then with 99.5 % confidence at most the share `1 - 0.005^(1/n)` of all such pieces does. That may be 1 % at the most.

The second one takes 528 samples, however alike the dances are: 88 pieces for each of the six, 44 s of the dance. No section is so long. So ask for `all`, or for the stretch that was made; of a shorter one it says that it cannot be said. The t-test alone would let one bad frame in a long stretch pass: that is what the second is for.

| It ends with | |
|---|---|
| 0 | all four tests pass |
| 1 | one of them fails: the dances are not the same |
| 2 | nothing speaks against it, but the stretch is too short to be so sure |
| 3 | it could not begin |

## The files

| File | What it does |
|---|---|
| `same.c` | the program: which frames, and what it says |
| `accepted.c` | every frame that is accepted, bit by bit |
| `dances.c` | opens both dances, and has all their bones worked out and held against each other |
| `p_test.c` | the two tests |
