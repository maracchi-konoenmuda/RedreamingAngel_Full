# 0_separate: the dance out of the characters

- **In:** the characters' files of the earlier project, which hold a character, all her clips and the dance together
- **Out:** for each character and outfit one file with her and one with her dance; and a list of the clips that are gone

This was needed once, to bring over what the earlier project had made. It stays, so that the same can be done again.

    build\separate.exe --dance <ending> [--keep <words>] --into <folder> <character> [<her other outfit>] [<character> [<her other outfit>]] ...

`<ending>` is what the name of the dance's clip ends in. `<words>` stand in the names of clips that stay although they are marked as fighting; if they stand in none, the tool stops. An outfit has to stand after the character it belongs to. The new files take their names from the earlier ones: `Name.form` becomes `Name.character` and `Name.dance`, `Name.Moonlit.outfit` becomes `Name.Moonlit.outfit` and `Name.Moonlit.dance`. All characters are named in one call, as the list tells of all of them. The call for the three is in [`docs/data-list.md`](../../docs/data-list.md).

## What goes and what stays

- **Clips that fight** go, as the earlier file marks them so; and so do clips that hold no movement, as it says why they do not.
- **Clips that are asked for by `--keep`** stay, though marked as fighting: the owner wanted to keep the poses of the story scenes, which are marked so too. The list says which they are. Some are made for one outfit alone; in the new files only their names tell that.
- **The dance** goes into its own file.
- **All other clips** stay, key by key: in town, in menus, moods, faces, and the game's own dance.
- **States and moves**, by which she is driven, stay if their clips do; a move also needs the state it leads into. How one dancer becomes another in combat, and the gauge, go.
- **Everything else** is taken over byte by byte. Only the numbers of clips and states are new. Of a clip's head, what nobody needs any more is left out.

## What it takes care of

- It writes over nothing, and deletes nothing that it did not make. If a file is there already and is the same, it says so; if it differs, it stops.
- It reads each new file back as the viewer does, and compares it with the earlier one: everything in it, and where every bone is and what the face does in each frame of the dance.
- Until all files are written and compared they are called `.part`. If anything is wrong until then they are deleted, nothing else has been written, and it ends with 1.
- Then they get their names, one after another. If Windows refuses one of them, it says so and ends with 1: the files before it have their names and are whole, the others are deleted, and another run adds them.
- A `.part` file that is there already stops it: it may belong to another run that is going on. After a power cut some may be left; if no run is going on, delete them, and run it again.
- The same earlier files always give the same bytes.
- The list, `clips-that-are-gone.txt`, holds the game's names, and stays in `data/`.

| File | What it does |
|---|---|
| `separate.c` | goes from file to file, and says what it does |
| `earlier.c` | reads the earlier form, and chooses what stays |
| `rest.c` | finds its way through what follows the clips: swinging, looking, driving, and in an earlier file combat |
| `write.c` | puts the new files together |
| `compare.c` | compares the new files with the earlier one |
| `output.c` | puts them on the disk |
| `list.c` | writes the list |

Only this folder reads the earlier form: `earlier.h` and `rest.c` say how it differs from the new one. `src/shared/` reads for it what is laid out alike in both, and knows the earlier mark, so that the viewer can say what such a file is.
