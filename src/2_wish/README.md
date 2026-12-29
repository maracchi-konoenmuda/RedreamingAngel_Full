# 2_wish: a wished change, seen a moment after it was written down

- **In:** the dance as [`src/2_carry`](../2_carry/README.md) made it; a dance's text in which somebody goes on writing lines `change`; calls of the same program while it is open
- **Out:** to each call which frames go otherwise now, or why a line cannot be. With `--into <folder>` the whole dance as it now is, to be compared

      build\wish.exe --open --text <your text> --dance <the text of the dance that was carried over> [--data <folder>] [--frames <first>-<last>] "Verse 1"
      build\wish.exe --text <your text> [--line "change 1288-1350 Lindverne left-arm turn 34 left"]... [--into <folder>]
      build\wish.exe --text <your text> --close

The first one stays open. The second one asks it what the text makes of the dance by now; lines that are named by `--line` are tried behind all others, for this one time. Nothing is ever written into the text.

**The final dance is that of [`make.exe`](../8_make/README.md).** This program does what [`change.exe`](../2_change/README.md) and [`weigh.exe`](../2_weigh/README.md) do, by the same code, so that no joint is more than 3 mm elsewhere. It knows nothing of what comes after them: arms that get into clothes, hair and cloth that swing.

It is quick because it works out only what a new wording touches:

- **Of the lines** each keeps what it made, and which frames it looked at. Only those are carried out anew that have to do with it; what the others made is taken out and put in again.
- **Of the weight** only the frames are done that go otherwise, with 80 more on both sides. All others are held as they were when the whole stretch was weighed, and the work begins where it ended then. By itself such a piece would come out up to 4 cm elsewhere.
- **Between them** numbers are rounded as they are in a file. Without that a foot may count as standing here and not there.

If other lines than `change` and `shape` were changed since the dance was carried over, it says so and does not open.

| File | What it does |
|---|---|
| `wish.c` | the command: the one that stays open, and the one that is called |
| `at_work.c` | the stretch of the dance that is worked on, and what of it goes otherwise after the text was changed |

The lines are carried out by `lines.c` of [`src/2_change/`](../2_change/README.md), the weight by `weights.c` of [`src/2_weigh/`](../2_weigh/README.md).
