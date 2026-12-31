# 1_camera: how the camera of the rehearsal video moved

- **In:** the dance's text file, which names the video and the studio's camera; beside that camera's file `room-points.json`, which says where the walls stand; `ffmpeg`
- **Out:** `<camera>-moves.txt` beside the camera's file: for every fifth picture where the camera was and how it was turned

      build\tools\camera.exe [--data <folder>] [--dance <file>] [--into <file>]

It is done once for a video, and takes some five minutes. Nothing is written over. `build\tools\carry.exe` takes the file from there; without it the camera is taken as still. The first lines of the file say what its numbers are.

## How it goes

1. In the picture on which the room was measured it chooses some hundred spots that can be known again, all over the picture. Of each it is known how far away it is, as it lies on the floor, on a wall or on the board under the mirror. What is seen in the mirror is left out.
2. In every fifth picture it looks for them, and finds where the camera has to have been and how it was turned, so that they lie there. Of an edge only what goes across it counts, and the floor, the board and each wall count about alike, however much of the picture they fill.
3. Spots that seldom agree with the others are no part of the room, but a shadow or a dancer. They are left out, and all pictures are done again.
4. Each picture is held softly to the ones beside it. A slip stays as sudden as it was.
5. It says when a spot on the floor 3 m ahead is not known to 2 cm, and how sure each picture is stands in its line. A picture in which the camera seems to tremble away and back by more than that was found wrongly: it gets no line, and the camera goes evenly from the line before to the one after.

## What it cannot do

- It takes the lens as one that neither zooms nor bends.
- If the camera is carried about, so that the room of the first picture is no longer seen, it finds too few spots.
- It makes nothing of the mirror. Its plane was fitted anew for #67, to have the shoes of the dancer at the left seen a second time; no place came out better by it, as the floor already says where a shoe stands.

## The files here

| File | What it does |
|---|---|
| `camera.c` | takes the command, goes through the pictures, and writes what it found |
| `room.c` | the room as planes, and how far away what is seen in a pixel is |
| `corners.c` | chooses the spots, and finds them again |
| `lies.c` | where the camera was, by where the spots lie |
