# 1_read: a section of the rehearsal video, read

- **In:** the name of a section; the dance's text file; and from `data/` the video, the song, what the video's camera sees (`3_measures/camera.json`), where the AI models lie and who is who (`7_read_again/`)
- **Out:** in `data/7_read_again/<section>/`: how each dancer moves, where that is in doubt, and all of it laid over the video

      build\tools\read.exe [--around <frames>] [--into <folder>] [--data <folder>] [--dance <file>] "Build 1"

It reads the section and 60 frames on either side, unless `--around` says otherwise: the motion model goes by what comes before and after, so the edge of a reading is worth less than its middle. From a worktree it needs `--data`, like the viewer. Nothing is seen on the screen, and it leaves most of the computer to others, but it holds some 13 GB of the graphics card.

Nobody wears a reading before `over the video.mp4` was looked at. Then a line `reading` in the dance's text can name its folder and `dancers.outlines`: from there on `make.exe` and `check.exe` go by it.

A *reading* is where a dancer's joints are and how they are turned, as the models saw it in the video. Her *outline* here is all pixels within it. The three *ways* are the three times she is read, and a *doubt* is a moment at which the reading is not to be trusted.

## The steps

1. **Pictures.** ffmpeg takes them out of the video, all 60 a second.
2. **People.** SAM 3.1 looks for people in every second picture and follows each. It does not know who is who.
3. **Names.** Lines in `who-is-who.txt` say at a few moments where each dancer is. So the outlines get names.
4. **Bodies.** GEM-X reads each dancer three times: as filmed, mirrored, and with a wider crop. The others are painted over in her pictures.
5. **One of three.** What only one of them has wrong becomes a third as large. Where the hips are is taken from the middle one, in the picture and in depth: how far away somebody is, one camera sees worst.
6. **Doubts.** They are listed with their moments, and in the look over the video she is pale then, with a red mark over her.

ffmpeg and the two models are programs of others. `models.py` only starts the models: it hands over what C has decided, and refuses every connection to another computer that their Python would make. Everything else is C.

## Does the same come out as before?

    build\tools\read.exe --like <folder of an earlier reading> --from <the second it begins at> --order <its dancers, with commas between them>

An earlier reading is one of `data/2_readings/` with all three ways. Its files say neither when it begins nor whose outline comes first; [`docs/data-list.md`](../../docs/data-list.md) does. The same frames are read again by the same outlines, and then compared: each way, and the three made one. `compared.txt` has every number, and the program ends with 1 if they are not the same.

The owner accepted this limit on 2026-12-27:

| | 95 of 100 values within | all others within |
|---|---|---|
| joints, against the hips | 2 mm | 20 mm |
| place of the hips | 5 mm | 50 mm |
| turn of each joint | 0.5 degrees | 5 degrees |

Beyond the right column a value may be only at a moment that is in doubt, and each such moment is told. That is: in doubt in the earlier reading already, for by its own doubts a new one that went wrong would excuse itself. Fingers, eyes, jaw and the tips of the body are not compared, as GEM-X does not read them. The smallest mistakes that were tried, such as a frame too late or one of the three ways missing, are four times as large as the left column.

## What comes out

| File | What it is |
|---|---|
| `<dancer>.reading` | where her joints are and how they are turned, in each frame: the three made one, and each by itself; her doubts. `src/shared/reading_file.h` says how it is laid out, and `reading_file.c` reads it |
| `over the video.mp4` | the video with each dancer's outline and joints in her color |
| `doubts.txt` | from when until when somebody is hidden, was not found, or the three ways do not agree |
| `without-a-name.txt` | who was followed but is nobody by name: a reflection, or a dancer who was lost and found again. It is not there if there is nobody |
| `dancers.outlines` | which pixels are whose |
| `read-from.txt` | which frames of which video it is |
| `log.txt` | what ffmpeg and the models said |

## The two texts in `7_read_again/`

- `models.txt` has one line: the folder of the models. In it lie `env-sam3` and `env`, the Python that each model runs in, `models/sam3.1`, `weights` and `soma`.
- `who-is-who.txt`: a second of the song, a name, and two places on her in the picture of 1920 by 1080: `36.5 Name 684 588 690 760`. Nobody else may cover her there. Each dancer needs a line within each stretch that is read; more help when the model takes one for the other, for then it is told. `nobody` instead of a name is a reflection.

## What it takes care of

- Every file is called `.part` until it is whole, and ours have a checksum. What was broken off is not taken for finished: the same command goes on from there.
- A finished reading is not read again. To have it read anew, choose another folder by `--into`, or delete the one that is there.
- If a line of `who-is-who.txt` was mended meanwhile and the outlines change by it, the bodies are read again too.
- It writes only into a new folder, or one that holds the same reading.
- Two runs cannot read into the same folder. If the program is ended, so are the models.
- Pictures and all that was needed on the way lie in `work\` and are deleted at the end.

What it cannot see, and only a look over the video shows: two dancers whom SAM 3.1 took for each other between two lines of `who-is-who.txt`; a dancer who is half covered for longer than two seconds, as she is held against the most that was seen of her within a second; and who was followed for less than half a second is not told.

| File | What it does |
|---|---|
| `read.c` | goes from step to step, and says what it does |
| `plan.c` | which frames a section has, and who is named in them |
| `people.c` | which of the people is which dancer |
| `mask.c` | an outline as runs of pixels |
| `task.c` | what GEM-X is given: the box round her, and what is painted over |
| `models.py` | starts SAM 3.1 and GEM-X |
| `body.c` | what GEM-X has read, one way; turned back if it was mirrored |
| `reading.c` | makes one reading of the three, which is a `.reading` |
| `doubts.c` | where a reading is not to be trusted, and by which limits |
| `lists.c` | tells and writes down the doubts, and who has no name |
| `over.c` | lays it over the video |
| `like.c` | reads an earlier reading again by its outlines |
| `earlier.c` | the files of the earlier project |
| `compare.c` | how far two readings are apart, and the limit |
| `work.c` | the folder of a reading, and what of it is done |
| `files.h` | how the files are laid out |

The skeleton that GEM-X reads (`bones.c`), what a `.reading` looks like and how files are written stand in [`src/shared/`](../shared/README.md).
