# The film

Films the dance up to the end of Drop 1, with all three in their Moonlit outfits: 98.6 s, 1920 by 1080, 60 pictures a second, with the song. This lives on the branch `film-camera-drop-1` alone and is not meant for `main`: its scripts are Python, which the project's own code is not.

- **In:** the main folder with `data/`, the viewer of this branch in `build/`, `ffmpeg`, and Python with `numpy` and `Pillow`
- **Out:** a film. It is private like the dance, as is all in `build/film/`; neither is ever committed

| File | What it does |
|---|---|
| `score.txt` | what each move means, and how the camera answers it: the text to change |
| `shots.py` | makes of it where each of seven cameras is in every picture |
| `tiles.py` | puts two or three cameras into one picture, in panels |
| `cut.py` | films every picture and cuts it with the song; with two bars named, only that much |
| `board.py` | a storyboard, and what is wrong with a shot |
| `check.py` | looks for jumps, hidden cuts and frozen pictures in a finished film |
| `pace.py`, `along.py` | how the camera moves, and how much it goes with the dancers |
| `joints.py`, `plan.py`, `motion.py` | where the dancers are, and when they strike and rest |
| `song.py` | how loud each bar is |
| `fixed.py` | the film with a camera that never moves |

## Making it

From this branch's folder, after `build.cmd`:

    python film/joints.py
    build\RedreamingAngel.exe --hidden build\film\joints.txt --out build\film\joints --data "<main folder>\data"
    python film/plan.py
    python film/board.py "<main folder>"
    python film/cut.py "<main folder>" "<film.mp4>"
    python film/check.py "<film.mp4>"

Filming takes about 9 minutes, with five hidden viewers at once. The folder `build\film\joints` has to be there first. The words that the scripts give the viewer (`lens`, `stage`, `effects`, `only`, `joints`) are in `src/5_play/README.md`.

## The rules of the camera

- It cuts two pictures before the bar, at 156 beats a minute.
- It never looks up at a skirt by more than 10 degrees, and nobody hides whose face is shown.
- A camera has a place. It is found where it was left, or as far from there as its operator can walk while another one films.
- Long takes pass from one dancer to the next; close shots tilt, shots of all three stand level.
- In a long take it covers ground while they move and waits while they hold, and answers every strike of a hand with a small push that way.
- Two or three panels stand side by side where the dancers answer each other or move as one: bars 19, 29, 39, 47, 55 and 59, for about 2 to 2.7 seconds each. A panel slides in on the beat, and shows its own dancer alone: the others are off the stage for that picture.
- Where a new face comes just before a transition and is turned to us, it gets a short close-up. `dances/redreaming-angel.faces` says when each comes; its frames are the film's pictures.
- Each of the three has about as long to herself. Dracaene leads: she stands in the middle of the panels of three.
- Before the chorus whole bodies and close faces take turns.
- The chorus and the drop come back to one home view, where that camera stood when the chorus began.
- The versions before this one are in the history of this folder, one commit each.

## How others film

Learnt from what is written about MMD cameras:

- Curves begin and end softly. A rush holds on the feet, starts with the step and stops clean on the face.
- Tilt before a shot rather than during it. Close shots hardly move. About every 8 beats all are seen from the front again.
- 10 to 15 degrees of view for faces, 20 to 30 for whole bodies.

Measured in two videos of this song, from still pictures and how the picture as a whole moves:

| | A fan's MMD of one dancer, 53 s | The official video, 3:50 |
|---|---|---|
| Cuts | one, at a change of clothes, under a white flash | a new picture about every 1 to 1.5 s up to the first drop |
| Near and far | by turns, about 1.5 s each way: one bar; 1.5 times as large as a rule, at most nearly 3 times | very wide beside very close |
| Rest | about 4 of 100 pictures | far fewer cuts in the calm sections |
| Tilt | some 10 to 20 degrees around close faces, level when far | one low, tilted view of the stage that comes back |
| Comes back to | never far from the dancer | the same view of the stage, with another one in front |
