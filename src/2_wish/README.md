# 2_wish: a wished change, seen a moment after it was written down

- **In:** the dance as [`src/2_carry`](../2_carry/README.md) made it; a dance's text in which somebody goes on writing lines `change`; calls of the same program while it is open
- **Out:** to each call which frames go otherwise now, or why a line cannot be. With `--pictures <file.png>` one sheet on which the dancer in the video and ours are seen side by side. With `--into <folder>` the whole dance as it now is, to be compared

      build\wish.exe --open --text <your text> --dance <the text of the dance that was carried over> [--data <folder>] [--frames <first>-<last>] "Verse 1"
      build\wish.exe --text <your text> [--line "change 1288-1350 Lindverne left-arm turn 34 left"]... [--into <folder>]
                      [--pictures <file.png> [--shown <first>-<last>] [--who <name>]... [--side front|left|right|back|top] [--each <n>]]
      build\wish.exe --text <your text> --close

The first one stays open. The second one asks it what the text makes of the dance by now; lines that are named by `--line` are tried behind all others, for this one time. Nothing is ever written into the text.

**The final dance is that of [`make.exe`](../8_make/README.md).** This program does what [`change.exe`](../2_change/README.md) and [`weigh.exe`](../2_weigh/README.md) do, by the same code, so that no joint is more than 3 mm elsewhere. It knows nothing of what comes after them: arms that get into clothes, hair and cloth that swing.

It is quick because it works out only what a new wording touches:

- **Of the lines** each keeps what it made, and which frames it looked at. Only those are carried out anew that have to do with it; what the others made is taken out and put in again.
- **Of the weight** only the frames are done that go otherwise, with 80 more on both sides. All others are held as they were when the whole stretch was weighed, and the work begins where it ended when the program was opened. By itself such a piece would come out up to 4 cm elsewhere. Whoever has no new line, and touches nobody who has, stays to the last bit: worked out again too, she ended 5 mm elsewhere, and what came out hung on what had been tried before.
- **Between them** numbers are rounded as they are in a file. Without that a foot may count as standing here and not there.

**The pictures** show of each frame the dancer in the video, ours seen by the video's camera, and ours from the front or the side that is named; left and right are as the audience has them. Frames and dancers that are not named are those that go otherwise by the call; from 161 frames on only each second one is shown, and so on. Things to know:

- The stage is larger than the studio's floor (`studio-floor`) and ours are not. Seen by the studio's camera each of them is enlarged by as much around the middle between her feet, so that she is as tall as the dancer whose steps she takes.
- The crop goes along with ours and not with the dancer. Whoever stands elsewhere is seen to do so.
- Hair, cloth, and arms in clothes are as they were in the dance that was carried over: they are only right in what `make.exe` makes. The outfit is the default one.
- They need the graphics card and ffmpeg.

If other lines than `change` and `shape` were changed since the dance was carried over, it says so and does not open.

| File | What it does |
|---|---|
| `wish.c` | the command: the one that stays open, and the one that is called |
| `pictures.c` | the sheet: which frames and who, the cameras, and what is put where |
| `drawn.c` | makes a dancer ready for the graphics card, which draws her |
| `filmed.c` | has ffmpeg fetch the frames of the video beside the other work, and keeps them |
| `at_work.c` | the stretch of the dance that is worked on, and what of it goes otherwise after the text was changed |

The lines are carried out by `lines.c` of [`src/2_change/`](../2_change/README.md), the weight by `weights.c` of [`src/2_weigh/`](../2_weigh/README.md).
