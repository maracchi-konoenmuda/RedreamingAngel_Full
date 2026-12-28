# 9_clean: the colors of the clothes

- **In:** the dance's text file from `dances/`, and beside it the text of its clothes, `.look`; from `data/` the characters' files of all dancers in both outfits; and, if the text says so, pictures that came back from a model
- **Out:** with `--survey` a page of the places in the clothes' colors that may be faults; without it a `.colors` file for each texture that is mended, with its colors in all sizes, for the review room

        build\clean.exe --survey [--into <folder>]
        build\clean.exe [--into <folder>] [--look <file>] [--dance <file>] [--data <folder>]

The game's textures are never written over. What is mended lies in files of its own, and `C` in the review room changes between the two. If a file was made from another texture than the one she wears, it is not shown, and that is said.

The survey takes about 7 s, and mending a second for each texture.

## How to mend something

1. `build\clean.exe --survey` writes `build\survey\survey.html`: up to 48 places in all clothes, the worst first, with whose garment it is, at which bone it hangs, how large a pixel is on her, and a close-up as it is and as it would be. Everything grey in them is never touched.
2. **Look at them.** The survey finds what may be a fault: a thin faint line may be a scratch, and may be a pattern.
3. Those that are faults go into `dances/<name>.look`: `survey.look` in the same folder has the line for each, ready to copy.
4. `build\clean.exe --into data\11_clean_colors` carries the lines out.
5. A line `clean-colors 11_clean_colors` in the dance's text shows them in the review room. A trial names a folder of its own there.

## The text of the clothes

| Line | What it says |
|---|---|
| `texture <name>` | whose colors the next lines are about, by its name in the game |
| `leave all <why>`, `leave <x> <y> <width> <height> <why>` | this is never touched |
| `leave piece <x> <y> <why>` | nor is the whole piece in which this pixel lies |
| `mend along <where> <what>` | the stairs go out of slanted edges |
| `mend even <where> <what>` | bands, and the noise of packed blocks, are evened out |
| `painted <x> <y> <width> <height> <folder> <what>` | what a model painted for this place is laid in, if it may be used |

`<where>` is `all`, or a rectangle in pixels: left and upper edge, width, height. A name that nobody wears, a place beyond the texture and a piece where there is none are refused.

## What is never touched

- **Skin**, by the texture that says for each pixel what stuff it is, with one pixel round it; **hair**, by the marks in its vertices; **faces and eyes**, which have materials of their own. No line is needed for these.
- **What the text says to leave**: what is worn on the hips, which nothing in the files tells from other cloth.
- **What nobody wears**: pixels that no triangle lies on, further than 8 pixels from one. The nearer ones go along with their piece, as they show at its seams.

A change ends within 3 pixels round what was asked for, and stops there at lines and hard edges. Nothing goes over from one piece of cloth to the next. Every other pixel is the same as the game's, bit by bit, and the smaller sizes of the texture change only where a changed pixel goes into them.

## How the stairs go

Along a slanted edge each pixel becomes the mean of those that lie along it, up to 8 pixels both ways, and never of those across it. So the steps go and the edge stays as sharp. It stops at corners. It passes over whatever is drawn otherwise than here, or the stitches of a seam would run into one line.

It cannot bring back what the packing took away. Letters, emblems and weaves are not drawn anew by it.

## Pictures that come back from a model

Such a picture is laid in only if it lies where it was sent: it is never pushed or stretched into place. A folder holds `piece.png` as it was sent, `mask.png` with white where something may be painted, and `returned.png`. It is refused, and it is said why, if

| It | Limit |
|---|---|
| has another size | one pixel |
| has moved | more than a tenth of the tiles that have a drawing are more alike when pushed by a pixel or more |
| has another palette | 5 levels, over all or in one tile of 32 pixels |
| brings light or shadow | one tile is brighter or darker by 7 levels |
| is changed where nobody asked for it | 5 levels a pixel in one tile |

## The files

| File | What it does |
|---|---|
| `clean.c` | takes the command, and puts the result into a folder that gets its name once all is in it |
| `look_text.c` | reads the text of the clothes, and says what is wrong in it |
| `wardrobe.c` | all textures of clothes that somebody wears; which pixels of one are cloth, in which piece, and where on her that is |
| `mend.c` | carries out the lines of one texture |
| `returned.c` | whether a picture that came back may be used, and lays it in |
| `survey.c`, `survey_page.c` | finds the places that may be faults; the page that shows them |

What is asked of each single pixel is in [`src/shared/painted.h`](../shared/painted.h), and the graphics card does it ([`src/card/`](../card/README.md)). The colors of a texture as the game packs it are unpacked by `src/shared/unpack.c`.
