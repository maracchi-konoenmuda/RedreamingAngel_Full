# 1_hands: how the dancers' fingers bend, read from the video

- **In:** the first and last frame, as the timeline counts them; the dance's text file; and from `data/` the video, the bodies that its lines `reading` name, and `7_read_again/hands-model.txt`
- **Out:** `hands-<first>-<last>.hands` in `data/7_read_again/`: of every dancer, hand and frame where its 21 joints are

SAM 3.1 and GEM-X, by which [`src/1_read/`](../1_read/README.md) reads the bodies, tell where a hand is, but nearly nothing about its fingers. A third model does: WiLoR. What it is trusted with, and what not, says [ADR 0012](../../docs/adr/0012-a-third-model-reads-the-fingers.md).

    .\build\tools\hands.exe 2560-5210

`--data <folder>`, `--dance <file>` and `--into <file>` are as everywhere. The bodies have to be read first, as they say where the hands are. ffmpeg has to be on the `PATH`.

1. `hands.c` finds the middle of each hand from the wrist and the root of the middle finger. Where the lines `reading` do not reach, a reading beside them is taken if it does, but for its first and last 30 frames.
2. It writes down what is to be cut out: each hand two and a half times as wide as it is long, and in every fourth frame also at 2 and at 3.1 times. Where these three answers do not agree, the model does not see how the hand is held.
3. `hands.py` cuts them out on the graphics card and has WiLoR read them. It decides nothing.
4. `hands.c` turns back what was shown mirrored, and turns each hand to the line of sight, as the model takes every hand for one straight ahead. [`hands_file.h`](../shared/hands_file.h) says how the file is laid out.

`hands-model.txt` has one line: the folder of the model, as seen from the data folder. In it lie `env`, its Python, `code/WiLoR-mini`, and `weights/pretrained_models` with `wilor_final.ckpt`, `MANO_RIGHT.pkl` and `mano_mean_params.npz`. Nothing of it may go into the repository or to anybody else.

Nothing is written over. If something goes wrong, what the model said stays beside the file, in `.log`.

The dance's text names the file in a line `hands-read 7_read_again/hands-2560-5210.hands`, and the change `read-fingers` of [`src/2_change/`](../2_change/README.md) goes by it.

| File | What it does |
|---|---|
| `hands.c` | goes from step to step |
| `hands.py` | starts WiLoR |
| `files.h` | what the two hand to each other |
