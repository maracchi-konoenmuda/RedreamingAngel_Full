# 0_dress: another outfit from clothes that somebody made

- **In:** a `clothes.c` that says what is taken, in a folder of [`outfits/`](../../outfits/README.md), such as [`outfits/eldreda-black/`](../../outfits/eldreda-black/clothes.c); in `data/` the character's file, and the files of a mod of the game that gives her other clothes
- **Out:** an `.outfit` file, which the dance's text names by `further-outfit`

        build.cmd
        build\tools\dress.exe [--data <folder>] outfits\eldreda-black

It is needed once for each such outfit, and stays so that the same can be made again.

## The words of the clothes

Each is a call in C, by `src/shared/clothes_words.h`. All of them have to be said once, but for `leaves_off` and `piece`, of which there may be several. In a text, by which the tests give their made-up clothes, a line has the same word, with a - for a _, and then what stands in brackets here.

| Call | What it says |
|---|---|
| `outfit("Black")` | what the outfit is called; the review room writes it down so |
| `character("<file>")` | her file with her default outfit, as seen from the data folder |
| `folder("<folder>")` | where the files of the clothes lie, as seen from there too |
| `into("<file>.outfit")` | the file that comes out |
| `instead_of("<part>")` | the part of hers whose place the clothes take, by its name in her file |
| `leaves_off("<part>")` | a part of hers that this outfit has not |
| `places`, `weights`, `uvs`, `triangles`, `colors`, `normals`, `made_of`, `finish` | the files in the folder, see below |
| `piece(43230, 1356, "belt 1")` | of the numbers in the file of triangles, from which on, how many, and what it is. Only what is named so is taken |

| File | What it does |
|---|---|
| `dress.c` | takes the command, goes from step to step, and opens what came out as the viewer does before it gets its name |
| `clothes_text.c` | reads what the clothes are made of, from the code or a text, and says what is wrong in it |
| `mesh.c` | turns places, weights, uvs and triangles of the mod into corners and triangles of ours |
| `pictures.c` | reads the four textures, and makes the smaller sizes of the normals |
| `put_on.c` | finds in her file what is named there, and puts the outfit's file together |
| `whole_file.c` | says where a file of the mod lies, and reads it as a whole |

## What is taken, and what stays hers

- **The clothes take the place of one part of hers.** They hang on that part's joints, by the same numbers, and are drawn by its material, which gets the four new textures. So they have to be made for that part, as the mods of the game are.
- **Only the pieces that are named** are taken out of the triangles, and only the corners that these have.
- **Parts that are left off** are not in this outfit, such as a cape.
- **All else is hers as it is**: bones, hair, face and its shapes, swinging and driving byte by byte, and what the outfit shares with her default one is only named, as in every `.outfit` file. Its clips move nothing of their own.
- **No dance is made.** In the review room she dances in it as in her default outfit.

## The files of a mod

As the tools of this game's mods write them for a body, without gaps and without a head:

| Word | Bytes for each corner | What they are |
|---|---|---|
| `places` | 40 | place, normal and tangent, 10 numbers of 32 bits |
| `weights` | 32 | four weights, and the four joints that they belong to, as whole numbers of 32 bits |
| `uvs` | 20 | four marks of a byte; the uv from the front, two numbers of 16 bits; the way the outline is pushed, two of 32; the uv from behind, two of 16 |

Only this form can be read. Other parts of a mod may have more for each corner in the file of `uvs`, such as 24 bytes for a cape or 28 for ear rings; the mod's `.ini` says it as `stride`. The tool then says that the file is of a wrong size, though it is whole.

`triangles` holds whole numbers of 32 bits, three for each triangle. `colors` (BC7, sRGB), `made-of` and `finish` (BC6H or BC7) are `.dds` files with all their sizes, and go into the outfit as they are. The normals are a picture that Windows can read. They stay unpacked, so they are halved until they are no larger than 2048 pixels each way; every smaller size is the mean of the picture as it came.

## What it refuses

A file that is not there or of a wrong size, a joint, a corner or a piece beyond what there is, a number that is none, a texture of another format, a part that she has not, a part that a shape of her face moves or whose material others are drawn by too, and a name for what comes out under which something else lies, be it an outfit of the same name that is another character's. It says which, and nothing is written.
