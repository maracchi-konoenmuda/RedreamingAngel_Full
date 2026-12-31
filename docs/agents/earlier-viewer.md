# The same view in the earlier viewer

How to get the same moment and the same camera in both viewers, to compare look or swing. The earlier viewer belongs to another project of the owner: use it only for a ticket for which the owner allows it. Read and run it, and write nothing into its folder.

## Running it

    build\sunna_viewer.exe --script s.txt --character Sunbringer --assets <rough cut> --choices <own file> --pictures <own folder>

- It lies in `C:\Users\zhipe\Desktop\Claude\12-20-2026 Sunna in C`. `--script` keeps it hidden; `--window` would show it.
- `<rough cut>` is `.claude\worktrees\trio-dances-the-whole-song\build\rough-cut\assets` in that folder. Its characters are those of our `5_characters/`, byte for byte. The `assets\` of the main folder there hold an older dance.
- `--choices` is a file in which it remembers the outfit: a fresh one for each run. Without `--choices` and `--pictures` it writes into its own folder.
- `--without-glow` leaves the glow out.
- Paths of pictures and reports are relative to the folder in which it is started. Runs side by side each need a folder of their own.

| Word in the script | What it does |
|---|---|
| `resize 1600 1600` | gives the window another size |
| `press F6` | begins the dance of three at 0 |
| `press V` | changes the outfit of all three |
| `press H` | hides the buttons |
| `wait 1.5` | lets so many seconds pass, exactly |
| `drag 0 -160` | turns the camera: 180 degrees for as many pixels as the picture is high |
| `drag right 0 106` | shifts what the camera looks at |
| `scroll 1.5` | multiplies the camera's distance by 0.88 to that power; fractions are allowed |
| `report x.txt` | writes down `song:`, `camera:`, `camera looks at:`, and the place of every bone (`beside 1` is Lindverne, `beside 2` Eldreda, neither Dracaene) |
| `picture x.png` | saves what is shown |

## The same moment

- **Ours:** `key F5` and `key F6` at 0, then `write` and `picture` at a whole number of 1/60 s. F5 hides the rehearsal video, which else takes the left half of the window and changes the camera's angle. The line `song` tells the moment that is shown.
- **Earlier:** wait until 2 s before the moment in one step, then in steps of 1/60 s, so that what swings there has come to where it belongs.
- They agree if `song` and `song:` differ by less than 2 ms.

## The same camera

The earlier one sees 35 degrees from top to bottom. Ours saw as much until 31 December 2026; since then it has the owner's lens of 45 mm, 29.9 degrees, and stands farther away. A picture of the same moment can have her as large in both, but not the same perspective. To compare them point by point, build ours in a worktree of its own with `CAMERA_VIEW_DEGREES` at 35 and `STANDS_BACK` at 8 in `src/5_play/camera.c`: with F5 `camera` then ends with `view 35.0000`. That build is for the comparison only. Use a square picture, and cut it afterwards.

- **Ours** follows from `src/5_play/camera.c`: 0.005 rad a pixel, 0.9 a notch of the wheel. `wheel` takes whole notches only, so set ours first and bring the other to it.
- **Earlier:** after F6 the camera glides to its place. Set it 1.8 s later or more; after that it stays there, so one run can take many moments. In a square picture it then stands 7.46 m from the point (0, 0.95, -0.5), 4 degrees above it.

To bring it to a point, a turn, a tilt and a distance:

1. `resize 7200 7200`: one pixel now turns by 0.025 degrees.
2. `drag 0 -160`: level with the point.
3. `drag right <x> <y>` to the wanted x and y. A metre is 7200 / (2 · 7.46 · tan 17.5°) pixels.
4. `drag 3600 0`: a quarter turn, to look from the side. `drag right <-z> 0` to the wanted z; the distance is now 7.46 m and what x was changed by.
5. `drag <turn - 90°> <tilt>`, `scroll <ln(wanted / 7.46) / ln 0.88>`, and `resize` back.
6. They agree if `camera:` and our `camera eye` are less than 3 mm apart. It keeps some 0.7 m away from a head: if they are not, look from further away.

## What differs without being a fault

- The stage: compare the dancers only.
- In the dance, small parts for which no movement is stored swing live in both; pull request #41 lists those of Moonlit. Hair, skirts, capes and tails have stored movement, and look the same in both, until a section is worked out anew by `swing.exe` (`src/3_swing/README.md`).
- In her default outfit Eldreda dances here without her cape, by `takes-off` in the dance's text, and her long hair was worked out anew for the whole dance. In Moonlit both are as before.
- While somebody stands or is driven, they swing in both. Standing, at the same moment of the clip and after 20 s in it, the places are the same to 0.2 mm (`swing` here, `report` there). Driven, the steps fall differently, so what hangs loosely lies some millimetres apart, and up to 5 cm at its fastest.
