# 9_clean: the colors of the clothes

- **In:** the dance's text file from `dances/`, and what it says of the colors of its clothes, `look.c` in the dance's folder; from `data/` the characters' files of all dancers in both outfits; and, if that says so, pictures that came back from a model
- **Out:** with `--survey` a page of the places in the clothes' colors that may be faults; without it a `.colors` file for each texture that is mended, with its colors in all sizes, for the review room

        build\tools\clean.exe --survey [--into <folder>]
        build\tools\clean.exe --ask
        build\tools\clean.exe --judge <folder>
        build\tools\clean.exe [--into <folder>] [--look <file>] [--dance <file>] [--data <folder>]

The game's textures are never written over. What is mended lies in files of its own, and `C` in the review room changes between the two. If a file was made from another texture than the one she wears, it is not shown, and that is said.

The survey takes about 7 s, and mending a second for each texture.

## How to mend something

1. `build\tools\clean.exe --survey` writes `build\survey\survey.html`: up to 48 places in all clothes, the worst first, with whose garment it is, at which bone it hangs, how large a pixel is on her, and a close-up as it is and as it would be. Everything grey in them is never touched.
2. **Look at them.** The survey finds what may be a fault: a thin faint line may be a scratch, and may be a pattern.
3. Those that are faults go into `dances/<name>/look.c`: a `look.c` in the survey's folder has the call for each, ready to copy.
4. `build.cmd`, and then `build\tools\clean.exe --into data\11_clean_colors` carries them out.
5. A line `clean-colors 11_clean_colors` in the dance's text shows them in the review room. A trial names a folder of its own there.

## The words of the look

Each is a call in C, by `src/shared/look_words.h`. A text by `--look`, for a quick trial that needs no compiling, says the same as in the right column.

| Call | What it says | In a text |
|---|---|---|
| `texture(SLEEVES)` | whose colors the next calls are about; at the top `static const struct texture SLEEVES = { "<its name in the game>" };` | `texture <name>` |
| `leave(ALL, "<why>")`, `leave(area(x, y, width, height), "<why>")` | this is never touched | `leave all <why>`, `leave <x> <y> <width> <height> <why>` |
| `leave(piece(x, y), "<why>")` | nor is the whole piece in which this pixel lies | `leave piece <x> <y> <why>` |
| `mend(ALONG, <where>, "<what>")` | the stairs go out of slanted edges | `mend along <where> <what>` |
| `mend(EVEN, <where>, "<what>")` | bands, and the noise of packed blocks, are evened out | `mend even <where> <what>` |
| `painted(area(x, y, width, height), "<folder>", "<what>")` | what a model painted for this place is laid in, if it may be used | `painted <x> <y> <width> <height> <folder> <what>` |

`<where>` is `ALL`, or a rectangle in pixels of the texture: left and upper edge, width, height. A name that nobody wears, a place beyond the texture and a piece where there is none are refused.

## What is never touched

- **Skin**, by the texture that says for each pixel what stuff it is, with one pixel round it; **hair**, by the marks in its vertices; **faces and eyes**, which have materials of their own. No line is needed for these.
- **What `look.c` says to leave**: what is worn on the hips, which nothing in the files tells from other cloth. These calls of the dances in `dances/` hold for every trial, with `--look` and with `--dance`.
- **What nobody wears**: pixels that no triangle lies on, further than 8 pixels from one. The nearer ones go along with their piece, as they show at its seams.

A change ends within 3 pixels round what was asked for, and stops there at lines and hard edges. Nothing goes over from one piece of cloth to the next. Every other pixel is the same as the game's, bit by bit, and the smaller sizes of the texture change only where a changed pixel goes into them.

## How the stairs go

Along a slanted edge each pixel becomes the mean of those that lie along it, up to 8 pixels both ways, and never of those across it. So the steps go and the edge stays as sharp. It stops at corners. It passes over whatever is drawn otherwise than here, or the stitches of a seam would run into one line.

It cannot bring back what the packing took away. Letters, emblems and weaves are not drawn anew by it.

## Having a model paint something

The card cannot work out a weave or a stitch that was never there. For that a model of Google's can be asked, for one piece at a time. **Nothing is sent before the owner's yes to that round**; what may be sent at all says [ADR 0007](../../docs/adr/0007-what-a-painting-model-may-be-sent.md).

1. A call `painted` says where, and what to paint, as in `painted(area(640, 896, 512, 512), "12_painted/denim", "a finer weave of the denim")`. The folder lies in `data/`.
2. `build\tools\clean.exe --ask` puts together what would be sent: `cloth.png`, the rectangle with all in grey but the piece that takes up most of it, and never more than a quarter of the texture; `mask.png`, white on that piece; `ask.txt`, the words. They are there to be looked at. It says if the place is used twice, as on gloves and boots, where a change is seen on both. A folder that is there already is held against what would be asked now, and refused if it is something else.
3. `python src/9_clean/paint.py data/12_painted/denim` says what it would cost, and sends nothing.
4. After the owner's yes, with the key in the environment as `GEMINI_API_KEY`: `python src/9_clean/paint.py --send --most 1 data/12_painted/denim`. It stops before more than so many dollars are spent on these places, whatever was sent for them before included. One place is sent three times at most, ever, whatever its folder is called. `sent.txt` beside the folders keeps what was sent, for how much, and what became of it; every answer stays in its folder. Before it sends, it has `clean.exe --ask` say that the text asks for the same now; for another one than the dance's own, put `--look <file>` there too.
5. `build\tools\clean.exe` lays the picture in with all the other lines.

The launcher was tried against a made-up server only (`tests/test_launcher.sh`); the real one was never asked.

## Pictures that come back from a model

Such a picture is laid in only if it lies where it was sent: it is never pushed or stretched into place. A folder holds `cloth.png` as it was sent, `mask.png` with white where something may be painted, and `returned.png`. Nothing from outside the mask is taken, and within its last 3 pixels the new colors go over into the old ones. It is refused, and it is said why, if any of this is so. Then the game's own colors stay there, and all else is mended. If the line does not lie where the picture was cut out, nothing is written at all.

| It | Limit |
|---|---|
| has another size | one pixel |
| has another palette | 5 levels in one tile of 32 pixels, 16 in one of 8, counted only where it was asked for; 40 where the mask's rim leaves only a little of such a tile |
| brings light or shadow | 7 levels in a tile of 32 pixels, 16 in one of 8, as a highlight on a strap |
| has moved | one tile where it was asked for, or a tenth of the others, is more alike when pushed by a pixel or more |
| has softer lines | they stand out by less than 80 % of what they did |
| is changed where nobody asked for it | 5 levels a pixel in one tile |

## The files

| File | What it does |
|---|---|
| `clean.c` | takes the command, and puts the result into a folder that gets its name once all is in it |
| `look_text.c` | reads the look of the clothes, from the code or a text, and says what is wrong in it |
| `wardrobe.c` | all textures of clothes that somebody wears; which pixels of one are cloth, in which piece, and where on her that is |
| `mend.c` | carries out the lines of one texture |
| `ask.c` | puts together what a model would be asked |
| `paint.py` | asks the model, if it is told to |
| `returned.c` | whether a picture that came back may be used, and lays it in |
| `survey.c`, `survey_page.c` | finds the places that may be faults; the page that shows them |

What is asked of each single pixel is in [`painted.h`, `on_texture.h`, `flaws.h` and `came_back.h`](../shared/README.md), and the graphics card does it ([`src/card/`](../card/README.md)). The colors of a texture as the game packs it are unpacked by `src/shared/unpack.c`.
