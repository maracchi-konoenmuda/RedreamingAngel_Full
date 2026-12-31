# 2_wish: a wished change, seen a moment after it was written down

- **In:** the dance as [`src/2_carry`](../2_carry/README.md) made it; a dance's text whose wishes somebody goes on writing, in the files with code that it names or as lines `change`; calls of the same program while it is open
- **Out:** to each call which frames go otherwise now, or why a line cannot be. With `--pictures <file.png>` one sheet on which the dancer in the video and ours are seen side by side. With `--into <folder>` the whole dance as it now is, to be compared

      build\tools\wish.exe --open --text <your text> --dance <the text of the dance that was carried over> [--data <folder>] [--frames <first>-<last>] "Verse 1"
      build\tools\wish.exe --text <your text> [--line "turn(LINDVERNE, LEFT_ARM, frames(1288, 1350), about(LEFT, 34));"]... [--into <folder>]
                      [--solve "turn(LINDVERNE, LEFT_ARM, frames(1288, 1350), about(LEFT, ?), ease(16, 14));"]...
                      [--pictures <file.png> [--shown <first>-<last>] [--who <name>]... [--side front|left|right|back|top] [--each <n>]]
      build\tools\wish.exe --text <your text> --close

The first one stays open. The second one asks it what the text makes of the dance by now; calls that are named by `--line` are tried behind all others, for this one time. Nothing is ever written into the text.

**The final dance is that of [`make.exe`](../8_make/README.md).** This program does what [`change.exe`](../2_change/README.md) and [`weigh.exe`](../2_weigh/README.md) do, by the same code, so that no joint is more than 3 mm elsewhere. It knows nothing of what comes after them: arms that get into clothes, hair and cloth that swing.

It is quick because it works out only what a new wording touches:

- **Of the lines** each keeps what it made, and which frames it looked at. Only those are carried out anew that have to do with it; what the others made is taken out and put in again.
- **Of the weight** only the frames are done that go otherwise, with 80 more on both sides. All others are held as they were when the whole stretch was weighed, and the work begins where it ended when the program was opened. By itself such a piece would come out up to 4 cm elsewhere. Whoever has no new line, and touches nobody who has, stays to the last bit: worked out again too, she ended 5 mm elsewhere, and what came out hung on what had been tried before.
- **Between them** numbers are rounded as they are in a file. Without that a foot may count as standing here and not there.

**A wish in code** ([`src/9_into_code/`](../9_into_code/README.md)) shows as quickly: `--text` may name the folder of a dance that is code. If one of its files was changed, or one that a line `code` of a text names, the open one compiles that one first and says how long it took. What the compiler finds wrong comes back as the answer. The number of a table or of a shape of a hand that is altered under its old name is not seen (`src/2_change/README.md`, "A table"): give it another one, or open anew.

`--line` and `--solve` take a call as it would stand in such a file. They are put into a small file of their own in `build\dances\wished\`, which includes what the first file with code that the text names includes, so dancers, moves and shapes are called as there; and that is compiled like any other. A name in quotes, as of a clip, may stand in `'` instead, as shells take `"` away. A line `change` of the text will do too, but not both in one call, as their order counts; and only it for a text that names no file with code.

**The numbers** of a wish can be found instead of guessed: with `--solve` a `?` stands wherever one is looked for, for `turn`, `place` and `roll`, and in `by`, `comes`, `goes` and `ease`; by itself, and not calculated with. It answers with the finished calls, with how far off the dancer in the video she is with them and was without them, and with how deep an arm is in a body; the pictures and `--into` then show her with them. Whoever works puts them into the file. All that are named at once are for one dancer, and are solved together. One without a `?` is only judged. Things to know:

- Each try carries the lines out by the code that carries them out later. So no joint bends further than it can, feet stand, and what it says is what the line does. Some hundred tries are made, side by side on all cores, over all asked frames at once. The graphics card is asked how deep her arms are in her as she is drawn, for all tries together (ADR 0010). They ask that of 24 frames at most, evenly spread; what is said at the end goes by every frame, so an arm that is in her between them is told.
- How far off she is said to be is before the weight is worked out again with the new lines. The pictures are after it, so they may differ a little.
- Head, shoulders, hips and legs count by how they go otherwise than usual, and not by where they are: that she stands elsewhere, or leans a little all the time, is for other lines. The dancers in the video wander off slowly while ours may stand; that is taken out too. What is usual is learned from the asked frames and 60 beside them on both sides. So what she is to hold through nearly all of a long stretch would count as usual: ask for shorter ones.
- How far away from the camera something is counts a fifth, as nobody sees it well in one picture.
- It brings her to where the dancer's joints were read, and no further. A move that was meant larger than it is in the video has to be said in numbers.
- Which kinds of lines, which frames, and how fast they come and go is for whoever asks. Fingers and palms were not read; they are said in words as before.

**The pictures** show of each frame the dancer in the video, ours seen by the video's camera, and ours from the front or the side that is named; left and right are as the audience has them. Frames and dancers that are not named are those that go otherwise by the call; from 161 frames on only each second one is shown, and so on. Things to know:

- The stage is larger than the studio's floor (`studio-floor`) and ours are not. Seen by the studio's camera each of them is enlarged by as much around the middle between her feet, so that she is as tall as the dancer whose steps she takes.
- The crop goes along with ours and not with the dancer. Whoever stands elsewhere is seen to do so.
- Hair, cloth, and arms in clothes are as they were in the dance that was carried over: they are only right in what `make.exe` makes. The outfit is the default one.
- They need the graphics card and ffmpeg.

**What is new of how they move** it says at each call, by eleven of the checks of [`src/6_check/`](../6_check/README.md): joints that tremble, hands and heads that go to and fro, hips that brake, knees on which she stands, how high her hips are, her body over her feet, legs apart, how far her hips go up and down, hops, and where face and eyes go.

- It compares with how it was when it was opened. `NEW` is what was not there then, or is clearly worse; `gone` is what was; the rest is only counted. So whatever a line does wrong is said with that line, before anybody looks.
- Where the dancer in the video is hidden nothing can be said. These frames are told when it is opened.
- All else that `check.exe` finds needs skin and clothes, and comes with `make.exe`.

If other lines than `change` and `shape` were changed since the dance was carried over, it says so and does not open; changed while it is open, the call is refused. What the text says is accepted stays as it is, and if that is changed meanwhile, it has to be opened again.

| File | What it does |
|---|---|
| `wish.c` | the command: the one that stays open, and the one that is called |
| `pictures.c` | the sheet: which frames and who, the cameras, and what is put where |
| `drawn.c` | makes a dancer ready for the graphics card, which draws her |
| `numbers.c` | finds the numbers of lines that bring her nearest to the dancer in the video |
| `beside.c` | how far each joint of hers is off the dancer's, by the yardstick of [`src/6_check/`](../6_check/README.md) |
| `news.c` | what is new of how they move and hold themselves, by the checks of [`src/6_check/`](../6_check/README.md) |
| `tried.c` | puts the calls of `--line` and `--solve` into a small file with code, and the numbers that were found into the calls |
| `compiled.c` | compiles a stretch of the dance that stands in code when somebody has changed it |
| `on_stage.c` | where the joints of one of the three are on the stage, and which way her face looks |
| `arms_in.c` | how deep her arms are in her as she is drawn, in very many poses at once |
| `at_work.c` | the stretch of the dance that is worked on, and what of it goes otherwise after the text was changed |

The lines are carried out by `lines.c` of [`src/2_change/`](../2_change/README.md), the weight by `weights.c` of [`src/2_weigh/`](../2_weigh/README.md).
