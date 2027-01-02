# Coding standards

What a review looks for. Each rule needs judgement; what `.githooks/pre-commit` and the compiler (`/W4 /WX`) stop is not repeated here.

## Code

- **Every number has a name and a reason.** A limit, size or weight is a named constant, with its unit and why it is that much beside it: `NEAR_PLANE = 0.05f; /* m; nearer than the camera ever comes to what it looks at */`.
- **Every value stands in one place.** What both C and HLSL use stands in `src/5_play/layout.h`, for the ray-traced stage in `hall_layout.h` and `hall_dancers_layout.h` beside it, or in `src/shared/vertex.h` if it lies in a character's file too; what C and CUDA both use stands in `src/shared/both_ways.h`, or in a header of its own beside it, such as `held_off.h`. What follows from another value is worked out from it, such as the area that the light sees from the size of the stage.
- **Every file has one job**, which its first line says in one sentence. A file that nears 400 lines is looked at for a second job.
- **Nothing of one dance stands in `src/`**, neither names of dancers nor of the song, its sections or clips: they come from the dance's own code, which lies in `dances/`, and from `outfits/` for what an outfit is made of. That code may count and calculate, but how a movement is worked out stays in `src/`.
- **What describes the code is true.** The lists in the code that say what a step reads and writes, and the READMEs, change in the same commit as what they describe.
- **Comments are in plain words**, and use those of `GLOSSARY.md`.

## Tests

- **A test says what would be seen or heard**, not how the code gets there. The viewer is tested from outside, by a hidden run with made-up files.
- **Made-up files hold the awkward cases of the real ones.** A section that begins in the middle of a frame, and a color with an alpha below 1, each hid a fault, because the made-up ones were all even.
- **The result is the same on a busy computer.** A test takes its times from the hidden run, where each picture counts as 1/60 s unless `rate` says otherwise. Where it has to use `card real`, it compares with the `clock` that the run writes down.
