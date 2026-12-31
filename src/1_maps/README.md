# 1_maps: how far away everything is in the video, and which way it faces

- **In:** the rehearsal video; the outlines of the dancers; the AI model Marigold V2; and for the common scale the studio's camera, how it moved and where the walls stand, all three from `data/3_measures/`
- **Out:** of every second frame a depth map and a facing map; and one scale in metres for all depth maps

What the maps are trusted with, and what not, says [ADR 0013](../../docs/adr/0013-depth-and-facing-maps-outrank-the-body-estimate.md). Whoever wants to know something from them asks [`src/shared/maps_file.h`](../shared/maps_file.h).

    .\build\tools\maps.exe depth  --model <folder> --outlines <folder> --into <folder> 2264-11444
    .\build\tools\maps.exe facing --model <folder> --outlines <folder> --into <folder> 2264-11444
    .\build\tools\maps.exe scale  --depth <folder>\depth --outlines <folder> --into <folder>\level.npz 0-11444

`--data <folder>` and `--dance <file>` are as everywhere. `--only 2664,8000` makes these alone, for a trial, with the cuts that they have among all. ffmpeg has to be on the `PATH`. Nothing is written over.

## Making the maps

1. `outlines.c` takes the box round all dancers in each frame.
2. `cuts.c` chooses what the model is shown of a picture: all three with some room round them, as few pixels as can be, and the same cut for 1 to 5 s, as a cut that moves makes the maps flicker. It hangs on the whole stretch that is asked for. So give the same first and last frame each time.
3. `make.c` leaves out what is there already, and writes down the rest: facing maps in order; of the depth maps every second one first, so that the whole stretch can be looked at halfway.
4. `maps.py` shows each cut to the model and puts the answer back in its place in the picture. It decides nothing.

**It can be stopped at any time**, and the same command goes on where it was: a map gets its name only when it is whole. For the whole song each kind takes some 1.5 to 2 hours.

**The graphics card.** `maps.py` looks at its memory twice a second, already while the model loads, and ends itself when all programs together hold more than 30.5 GB, or when nobody tells how much it is. The model takes 17 to 18 GB. After each picture it rests for half a second.

**The same again.** The same picture gives the same map, bit by bit. That holds only if the graphics card decodes the video, as ffmpeg makes slightly other colors of what the processor decodes, by up to 11 of 255 levels. So `maps.py` lets nothing else stand in.

## The common scale

Every depth map has a scale and shift of its own: `log(metres) = a v + b`, with another `a` and `b` in each. The room stands still and ties them together.

1. The dancers are left out, and so is what lies at the end of the range.
2. Each map is laid on the floor, of which the distance is known at every spot, as the camera is.
3. At each spot of the room, walls too, the middle of what 500 maps say is taken as the room, and each map is laid on that. This is done twice.
4. Where the camera slips, by more than 5 cm between two lines of its file, what is before and after is tied apart.
5. A map that shows no room, such as that of a black picture, gets a line from those beside it, and `off` 1: `maps_file.h` then says that there is no map.

It says by how much the room still moves from one map to the next. The whole song takes some 20 s, nearly all of it for opening the pictures. The fitting is done for all frames at once on the graphics card, or without one on six cores with the same result.

## What it needs

- **The model's folder** has `env`, its Python; and `code`, [Marigold V2](https://github.com/huawei-bayerlab/marigold-v2) as it was in October 2026, commit `9926d93`, unchanged, with Qwen-Image-Edit-2509 and Marigold's own weights under `assets/checkpoints`. Nothing goes out: the launcher refuses it any connection.
- **The outlines** are those that SAM 2.1 drew before, following each dancer from an outline of [`src/1_read/`](../1_read/README.md). [`outlines.h`](outlines.h) says how they are laid out. They are not made from here.

| File | What it does |
|---|---|
| `maps.c` | takes the command and finds what is needed |
| `make.c` | says what the model is to make, and goes on after a stop |
| `maps.py` | starts Marigold V2 |
| `files.h` | what the two hand to each other |
| `outlines.c` | where the dancers are in each picture |
| `cuts.c` | which part of each picture the model is shown |
| `scale.c` | goes from step to step for the common scale |
| `floor.c` | how far away the floor is in each picture, and when the camera slipped |
| `rounds.c` | fits all maps at once: asks the graphics card, or does it on some cores |
| `steps.h` | the two things that this step can do |
