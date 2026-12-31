# 1_poses: every pose of a section, to be read once before the section is made

- **In:** the name of a section; the dance's text; from `data/` the readings that its lines `reading` name, the camera (`studio`) and the rehearsal video. The second time also `poses.txt`, filled in
- **Out:** in a folder that you name: `cut 1.png` and so on, and `poses.txt` with empty lines. The second time `poses 1.png` and so on, numbered pages for the owner

What a hand means is asked once, with all poses of a section side by side, and not one correction at a time when the dance is already made. It takes two calls and somebody who looks:

    .\build\tools\poses.exe "Build 1" --into "build\pictures\issue-<number>\Build 1"
    .\build\tools\poses.exe "Build 1" --into "build\pictures\issue-<number>\Build 1" --words "build\pictures\issue-<number>\Build 1\poses.txt"

`--data <folder>`, `--dance <file>` and `--frames <first>-<last>` are as everywhere; from a worktree it needs `--data`. ffmpeg has to be on the `PATH`. A section takes some ten seconds each time.

1. **The first call** finds the poses, cuts them out and says how many each dancer holds.
2. **Fill in `poses.txt`** from the cuts alone: which way each palm looks, where fingers and thumb point, whether the fingers are spread, where she looks, and what the gesture says. Left and right are the dancer's own. What cannot be told is written down as that, and not guessed.
3. **The second call** lays out the pages, made to be read on a telephone. It says how many lines are not filled in. The owner answers by number.

The pictures show the rehearsal video, so they stay in `build\` and never go into the repository. A `poses.txt` that is there already is never written over by the first call.

## What is a pose

- **A moving hold** begins when both wrists are slower than 1 m/s against her neck, and ends when one is faster than 1.2 m/s. It lasts at least a fifth of a second. Against the neck, so that whoever walks with her arms held still holds a pose too.
- **Two in one** are parted where the hands set off softly between them, at 0.7 m/s or more, and come to rest again: an arm that is held up, and then bent.
- **A move that goes on for longer than a second** has a pose for each full second of it, called `moving`, so that no gesture is left out.
- The frame that is **shown** is the calmest one in which both hands are seen best.
- **Hidden** is a hand that the reading is less than 0.6 sure of, and a dancer who was not read, or of whom most is covered and both hands too. The program writes `hidden` then. The reading can be wrong in both directions: look at the cut, where the hand is always shown, and take the word out or put it in.

## The text `poses.txt`

    pose 3 Dracaene held 2592-2670 shown 2632    # 0:43.87, bar 29, beat 2
    # by the reading her face is turned 18 degrees to her own left of the camera
    left hand: the finger points at her cheek, the thumb up
    right hand: hidden behind her back
    gaze: to the audience
    means: "look how sweet I am"

Each of the four has one line of at most 399 letters. A line that begins with `hidden` has no picture on the page. Above them the program writes as a remark which way her face is turned by the reading, in degrees to her own left or right of the camera, or that she is seen from behind; hold the gaze against it. The side is right even at a few degrees, but with the chin up the face can be turned further than the number says. Without eyes in the reading there is no such line. A pose can be taken out or put in, and `shown` can name another of its frames: the second call cuts all pictures anew.

## The files

| File | What it does |
|---|---|
| `poses.c` | the command: one call after the other |
| `follow.c` | where in the picture each dancer and her hands are, and how fast the hands go; from both kinds of reading |
| `find.c` | which frames are a pose, and which of them is shown |
| `words.c` | writes `poses.txt`, and reads it again |
| `cut.c` | a piece of the video, larger and brighter |
| `page.c` | the cuts, and the pages |

It only looks at pictures, and moves nobody. The test is [`tests/1_poses/test_poses.c`](../../tests/1_poses/test_poses.c); it brings a dancer, a video and a stand-in for ffmpeg of its own.
