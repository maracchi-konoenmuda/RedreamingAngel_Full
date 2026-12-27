# RedreamingAngel_Full

The three Sunbringers, Eldreda, Lindverne and Dracaene, dance the whole of the song ReDreaming Angel. This repository holds the review room, in which the dance is watched and judged, and later the tools that make it. The whole plan is [issue 1](https://github.com/maracchi-konoenmuda/RedreamingAngel_Full/issues/1).

**So far** all three dance the rough cut to the whole song, each from her own mark, in their default outfits. Bodies, hair and clothes have the drawn look: light in steps, shine, light along the edges and outlines. Faces and eyes are still in the plain colors of their textures. The stage is a dark grey floor with a dot every 0.5 m and a brighter one every 1 m, seen by a free camera. The ball in the upper right corner turns with it and shows the axes: red X goes to the audience's left, green Y up, blue Z towards the audience. From below, the floor is see-through and only its dots are left.

## Build and test

You need 64-bit Windows 10 or 11, and Visual Studio 2022 or newer (or its Build Tools) with "Desktop development with C++", which brings a Windows SDK. In a command window, in this folder:

| Command | What it does |
|---|---|
| `.\build.cmd` | builds `build\RedreamingAngel.exe` and the tests |
| `.\test.cmd` | builds, then runs all tests side by side |

The tests also need Git for Windows, and Windows' optional feature "Graphics Tools", which holds Direct3D's debug layer.

The song, the video and the characters are private and not in this repository. Without them the program still starts, and lists what is missing or damaged. It looks for them in `data\`; `--data <folder>` names another place.

## Playing the dance

| Key | What it does |
|---|---|
| F6 | puts all three on their marks, and begins dance and song from the beginning, at any time |
| Space | stops both, and goes on with both |

If the file of one of them is missing or damaged, the program names it, and the others dance.

Without the song or a sound card they dance by a timer. When a sound card is there again, the song joins in within a second or so.

## Going about the stage

| Mouse or key | The camera |
|---|---|
| drag with the left button | turns round the point it looks at |
| drag with the right button | moves sideways, up and down |
| wheel | comes closer or goes away |
| arrow keys | goes forwards, back, left and right, level with the floor |
| Page Up, Page Down | goes up and down |
| Home | goes back to where it began |

## Where everything lies

The work flows from the rehearsal video to the stage. Folders in `src/` are numbered in that order, and each has a README that says what goes in and comes out.

| Step | What happens | Where |
|---|---|---|
| Reading | the dancers' movement is read from the video | not here yet: [#18](https://github.com/maracchi-konoenmuda/RedreamingAngel_Full/issues/18) |
| Carrying over | the movement is brought onto the Sunbringers | not here yet: [#19](https://github.com/maracchi-konoenmuda/RedreamingAngel_Full/issues/19) |
| Clothes and swing | arms are kept out of the clothes; hair and clothes swing | not here yet: [#20](https://github.com/maracchi-konoenmuda/RedreamingAngel_Full/issues/20), [#21](https://github.com/maracchi-konoenmuda/RedreamingAngel_Full/issues/21) |
| Joining | sections are put together, with faces | not here yet: [#22](https://github.com/maracchi-konoenmuda/RedreamingAngel_Full/issues/22) |
| Playing | the review room shows the dance | [`src/5_play/`](src/5_play/README.md) |
| Checking | faults of a section are found | not here yet: [#17](https://github.com/maracchi-konoenmuda/RedreamingAngel_Full/issues/17) |

| Also | |
|---|---|
| [`tests/`](tests/) | the tests, in folders named like those of `src/` |
| [`GLOSSARY.md`](GLOSSARY.md) | the words for making and judging the dance |
| [`docs/adr/`](docs/adr/) | decisions, and why they were made |
| [`docs/data-list.md`](docs/data-list.md) | what the private files are |
| `.githooks/` | the check that keeps private files out; switch it on with `git config core.hooksPath .githooks` |
