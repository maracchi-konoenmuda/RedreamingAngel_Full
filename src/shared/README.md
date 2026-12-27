# shared: what more than one step needs

- **In:** the files of a character, of her other outfit and of her dance, and a moment; a dance's text file
- **Out:** what is in them, or in plain words why they cannot be used; her pose at that moment, and its section, bar and beat

Nothing in here includes anything of another folder of `src/`, nor of Direct3D.

| File | What it does |
|---|---|
| `form.h` | **the form of the files, written down number by number**: what lies where, and what of it is not known yet |
| `character.c` | reads a character's file or an outfit's, and checks it |
| `outfit.c` | puts an outfit together with the default one, with which it shares most |
| `dance_file.c` | reads the dance of one character in one outfit |
| `clip.c` | reads what moves her in a clip or a dance |
| `reader.c` | opens a file of any of these kinds and checks that it is whole; gives out its things one after another |
| `character_inside.h` | what those share who read a character or her dance |
| `rest.c` | finds its way through what follows the clips: what is stored for swinging, looking and driving |
| `reason.c` | says in plain words why a file cannot be used |
| `dance_text.c` | reads a dance's text file, says what is wrong in it, and tells section, bar and beat of a moment |
| `place.c` | where the project's folders and the dance's text file lie, wherever a program is started from |
| `pose.c`, `space.h` | where a character's bones are at a moment of a clip or a dance |
| `vertex.h` | how vertices and stuffs lie in the file and in the graphics card's memory: both C and HLSL read it |

## The files

| Kind | What it holds | What it hangs on |
|---|---|---|
| `.character` | one character in her default outfit: bones, textures, materials, parts, face shapes, the game's clips in town, in menus, of moods and faces, and poses of the story; and settings for swinging, looking and driving | nothing |
| `.outfit` | what is different in another outfit | the character's file that it was made with |
| `.dance` | what moves her, frame by frame, in one outfit. That of another outfit holds only what the default one's does not move | the character's or outfit's file that it was made for |

Each says in its first bytes which kind and which version it is, and carries a checksum. A dance knows the checksum of the file it was made for, and is refused with any other. The dance of another outfit has to be as long as that of the default outfit, but does not say which one that is: so a new try at a section changes only the `.dance` file.

The settings for swinging, looking and driving are taken over from the earlier project as they are. Nothing reads those for swinging and looking yet; [#16](https://github.com/maracchi-konoenmuda/RedreamingAngel_Full/issues/16) will.

## How a character is driven

- **A state** is one clip and what it is for: she stands, sets out, goes on, stops, turns back or turns on the spot; walking, running or sprinting. For each of its frames it says which feet stand.
- **A move** leads from one state into another. It says in which frames of the clip it may, what she has to be asked for, where the other clip begins, and how long the one goes over into the other. Many a move may be made in one single frame only, such as when a foot lands.
- **Both outfits** of a character have the same states, by number and name. An outfit with others is refused, as she can change while she is driven.
- What the numbers say was worked out from the files of the three; `form.h` names those that are known, and those that are not.
