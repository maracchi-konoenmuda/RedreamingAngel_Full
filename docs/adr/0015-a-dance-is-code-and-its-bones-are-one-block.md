# A dance is code, and its bones are one block

What the three dance is written as code in C, and all their bones in all frames lie in one block of matrices, on the graphics card as in C. The owner decided it on 31 December 2026 (#122): "we shall turn all text into executable codes", "those codes better and must do matrix and vector calculation/transformations. Consider UNION matrix". And that night: "use my rtx 5090 greatly, don't offload everything on CPU. use CUDA to compute whenever possible since we will have most codes in matrix and vectors, Linear Algebra and group theory".

## The dance

**What it is now.** A folder of C under `dances/`: `the_dance.c`, which says all from top to bottom, one file of wishes for each stretch, and `faces.c`, `look.c` and `sheet.c`. `build.cmd` makes one small library of them, which every program opens. A wrong name, a wrong kind of thing in a place, an option that a wish does not have or that stands there twice, and a number that cannot be right are refused by the compiler; what only a program finds, [`dances/README.md`](../../dances/README.md) says. A program translated the text, with the owner's words between the lines, and held both against each other; the text is gone.

**What stays text, and why.**

- The record that the programs write beside a made dance, `<name>.made`. No hand writes it. The code as it was then lies beside it, with its library.
- For now, the made-up dances of the tests, older results in `data/`, and dances on other branches, until they are translated. For these the part of the reader that takes lines lives on: `src/shared/dance_text.c`, `dance_changes.c`, `dance_hangs.c` and `dance_moves.c`, and `faces_text.c`, `look_text.c`, `sheet_text.c` and `clothes_text.c` with the steps they belong to. Whether the tests are to be code too is for the owner to say.
- What the compiler hands over is taken by the same functions as a line. So what may be said stands once.

**What a wish costs now.** From saving the file to seeing the sheet, in the trial of 31 December 2026, median of 15: 817 ms as a line of the text; 793 ms in code, in a file with one stretch; 912 ms with all 888 lines in one file. Compiling was 100 to 223 ms of that. With the whole dance as a folder, a number changed in the file for Chorus 1 once more, and 51 frames of one dancer on the sheet: 490 ms, median of five, 189 of them compiling; the first one after opening took 1.3 s. That is a smaller sheet than in the trial, so the two do not say that code is quicker. The compiler must never optimise these files: with `/O1` it took 14 s for all 888. While builds and tests run beside it, a wish may take seconds.

## The bones

**One type.** `union bone_matrix` ([`bone.h`](../../src/shared/bone.h)) is 96 bytes that are at once twelve numbers, three rows and three registers of the processor, and its header draws the matrix and lists the laws; the card reads the same bytes. Turns and moves of bones form a group, and the type is laid out as one: two after one another are one again, each has its way back, and it carries a point along.

**One block.** All bones of a dancer in all frames lie side by side ([`danced.h`](../../src/shared/danced.h)), with where they are in the room. One launch on the card works that out for all dancers, outfits and frames before the first line. Each kind of wish takes a pose from there, and a line has room only for the bones that it changes, some ten of 200 to 300. A dense dance, 2,846 lines over the whole song, takes 8.0 s to change where it took 13.1.

**What the trial got wrong.** It let products of matrices carry the places of the bones. In Chorus 1 one single number came out otherwise, by 9e-10 mm, and every test passed. On a made-up dance of 2,846 lines it grew to 2.66 mm and 0.82 degrees: each line works on what the one above it made, and `steady`, which looks for its way step by step, makes a last digit larger each time. Once `weigh.exe` had given that result its weight, it was 464 mm and 36.5 degrees, at Eldreda's left toes about frame 4150. So turns go on being combined as quaternions, the turn carries the place by the same sums as before, and the matrix is made from that. The dance is bit for bit that of before: Chorus 1, made from the code, is the same in all nine files, and so is the dense dance in all six of its dances.

**The test at 99.5 %.** The owner asked for a "P-test with greater than 99.5 % confidence". `same.exe` makes it, twice for places and twice for turns: a t-test, and one without any distribution, which needs 528 samples, a sample being the largest difference of a dancer in 30 frames. What it says of the dance as it is worked out now, against that of before:

| | Samples | t-test | Without any distribution | It says |
|---|---|---|---|---|
| Chorus 1 alone | 300 | passes, p below 0.005 | too few: at most 1.75 % of all pieces lie above the bound, and 1 % may | it cannot be said with that confidence |
| The dense dance of 2,846 wishes, the whole song | 2,292 | passes, p below 0.005 | passes: at most 0.23 % | the same, all four tests pass |

In both, every number is the same bit by bit: 22,435,630 in Chorus 1 and 173,834,360 in the dense dance. That says more than any test at 99.5 %, which is why bit by bit is what is asked for.

What was learned: **a proof needs a dance that is dense in lines.** One section alone is too thin, however good its numbers are. If the owner accepts such a difference for sections that are not accepted yet, matrices can carry the places there. That is theirs to say.

## The card, as it was measured

From start to end, with the way there and back, against all 24 cores:

| | Cores | Card |
|---|---|---|
| Two dances held against each other, with only the answer coming back | 34.1 ms | 12.4 ms |
| Where all bones are, Chorus 1 | 1.2 ms | 2.5 ms |
| Whether any line of Chorus 1 jumps | 1.9 ms | 2.9 ms |
| The same for all such lines of a whole song | 98 ms | 125 ms |

So it wins where much goes in once and only an answer comes back, and not yet on the way of the changes, where each line waits for the one above it and the rows go to and fro. What would give it enough to do: very many tries of a wish side by side, with the rows kept on the card. That is not built yet.

## What it costs

- To play or make the dance from `dances/` takes a build. A made dance has its library with it, and needs no compiler.
- Whoever writes a wish has to write C, if only calls. What is wrong is said with file and line.
- The largest file of wishes compiles in 0.3 s, so stretches stay files of their own.

## What was turned down

- To leave the text and only calculate otherwise: a wrong name was then found only when a program ran.
- One file for the whole dance: it is slower to compile with each wish.
- To let the compiler optimise the code of a dance: it is run once, and compiled again with each wish.
- To take matrices for the places all the same, as the difference cannot be seen in Chorus 1: see above.

## Not done yet

- All wishes for a dancer solved together, instead of line after line (#93), and its trial for the owner.
- `src/2_carry` still goes by the type from before, `struct moves`.
