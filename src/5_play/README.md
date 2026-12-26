# 5_play: the review room

- **In:** the private files in `data/` (so far only whether they are there), keys and mouse
- **Out:** the window; in a hidden run, text and pictures

All Direct3D 12 calls of the project stay in this folder ([ADR 0001](../../docs/adr/0001-direct3d-12-on-windows-first.md)).

| File | What it does |
|---|---|
| `main.c` | opens the window, takes keys and mouse, and runs picture after picture |
| `camera.c`, `camera.hlsli` | the free camera; also says which way the stage lies |
| `floor.c`, `floor.hlsl` | the floor and its dots; from below only the dots |
| `axes.c`, `axes.hlsl` | the axes x, y and z with their letters, in the upper right corner |
| `words.c`, `words.hlsl` | words over the picture |
| `private_files.c` | which private files are missing |
| `gpu.c` | Direct3D 12: device, pictures in the window, pictures as files |
| `script.c` | plays the script of a hidden run |
| `report.c` | writes down what is shown, or why the program stops |

## Hidden runs

    build\RedreamingAngel.exe --hidden script.txt --out folder

The window stays hidden. Each picture counts as 1/60 s however long it takes, so a run always gives the same result. The run ends after the script's last line. Direct3D's debug layer watches, if Windows has it.

Each line of a script is a moment in seconds, a word, and what the word needs. Moments never go back. Lines that begin with `#` are left out.

| Word | What it does |
|---|---|
| `press Up`, `release Up` | holds a key down, lets it go |
| `key Home` | presses a key and lets it go at once |
| `drag left 200 -50` | drags with the left or right button, so many pixels to the right and down |
| `wheel 3` | turns the wheel; above 0 comes closer |
| `size 800 600` | gives the window another size |
| `write` | writes down the moment and the camera |
| `picture above` | saves what is shown as `above.bmp` |

Keys: `Up`, `Down`, `Left`, `Right`, `PageUp`, `PageDown`, `Home`, `Alt`.

`shown.txt` in the folder then holds, line by line: `debug layer on`; `missing` with each file that is not there; `moment` and `camera` for each `write`; `picture` for each picture; what Direct3D's debug layer said, and how many messages that were. If the program had to stop, it ends with `stopped:` and the reason, and the exit code is not 0.
