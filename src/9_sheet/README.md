# 9_sheet: the reference sheet in layers

- **In:** the dance's text file from `dances/`, and the words of the sheet, `sheet.c` in the dance's folder; from `data/` the characters' files; and the review room, which draws the figures
- **Out:** a folder for each outfit with `sheet.svg`, its layers as `.png`, and `together.png`, all layers over each other

        build\tools\sheet.exe [--into <folder>] [--sheet <file>] [--dance <file>] [--data <folder>]

Without `--into` it goes to `build\reference-sheet`. Both outfits take about 8 s. What is written on it, and in which order they stand, says `dances/<name>/sheet.c`. Names, heights and colors are not typed: the names are those of the dance's text, the heights are measured in the drawing, and the colors in the textures.

## The words of the sheet

Each is a call in C, by `src/shared/sheet_words.h`. What stands below `outfit` is for that sheet, and what stands below `dancer` for her. `--sheet` takes another such file, or a text, with a line for each as in the right column.

| Call | What it says | In a text |
|---|---|---|
| `title("<words>")` | stands at the top of each sheet | `title <words>` |
| `outfit(DEFAULT)`, `outfit(MOONLIT)` | begins a sheet of its own | `outfit default` |
| `about("<words>")` | stands below the title | `about <words>` |
| `dancer(SHE)` | as in the dance's text; the first stands at the left | `dancer <name>` |
| `height("<words>")` | up to where her height is measured | `height <words>` |
| `color(TEXTURE, 649, 986, "<words>")` | a color sample: a pixel of that texture, and what has this color | `color <texture> 649 986 <words>` |
| `point(0.03, 1.78, "<words>")` | a mark on her from the front, in metres to the reader's right of her middle, and above the floor | `point 0.03 1.78 <words>` |

Dancers and textures are declared at the top, such as `static const struct texture TEXTURE = { "<its name in the game>" };`, so a slip in a name is found by the compiler.

## The layers

| Layer | File | What is on it |
|---|---|---|
| 0 | `0-backdrop.png` | the ground with its lines, one each half metre, and the floor. Nobody ever stood before it, so nothing is missing where they stand |
| 1 to 3 | `1-….png` | one of them each, from the left: from the front, the side and behind, and what is not she can be seen through |
| 4 | in `sheet.svg` | the callouts: names, heights, sides, marks, color samples and the scale, as real text in named groups |

`sheet.svg` shows the pictures from their files, so it has to stay beside them. Drawing programs open it with one layer for each of the five. All pictures are as large as the sheet, 6336 by 3114 pixels: whoever lays them over each other has nothing to shift. A metre is 960 pixels from the front, and 480 from the side and behind.

## How a layer is cut out

She is not cut out of a picture: the review room draws her alone, twice, on black and on white. Where both are the same she covers the pixel, and where they differ by all she is not there. So the card knows for each pixel how much of it she covers, and her color without anything of the ground, and there is no rim round her on any other ground.

The camera stands 200 m away with a lens that is narrow enough, and never moves: for the side and from behind they turn where they stand. So nobody is seen from aside, the heights can be compared, and everyone is at the same place in each picture. There is no floor, no glow and no shadow on the ground, and they stand far enough from each other that none falls on somebody else.

**The program checks this itself.** It makes no sheet if the review room misses or cannot use any file but the song and the video: it would show a figure in her default outfit if her Moonlit dance were gone. It has all three drawn in one go, too, lays the layers over the same ground, and refuses the sheet if a pixel is off by more than one of 255 levels, which is what rounding can do. The number is said for each outfit.

It draws our own figures only. A finished sheet from elsewhere is not taken apart: that would need a model to paint what is hidden behind them ([ticket #76](https://github.com/maracchi-konoenmuda/RedreamingAngel_Full/issues/76)), and none has been given so far.

## The files

| File | What it does |
|---|---|
| `sheet.c` | takes the command, measures the colors, and puts all into a folder that gets its name once it is whole |
| `sheet_text.c` | reads the words of the sheet, from the code or a text, and says what is wrong in it |
| `rows.c` | has the review room draw the figures, by a hidden run and its word `sheet` |
| `layers.c` | makes the layers, measures heights, and holds the layers against the one drawing of all |
| `callouts.c` | writes the `.svg` |
| `layout.h` | where on the sheet everything lies |

How a row is laid out in metres is in [`src/shared/sheet_measures.h`](../shared/sheet_measures.h), which the review room reads too.
