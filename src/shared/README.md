# shared: what more than one step needs

- **In:** the files of a character, of her other outfit and of her dance
- **Out:** what is in them, or in plain words why they cannot be used; and her pose at a moment

Nothing in here includes anything of another folder of `src/`, nor of Direct3D.

| File | What it does |
|---|---|
| `character.c` | reads a character's file of the earlier project, or an outfit's; says what is wrong with it |
| `outfit.c` | what an outfit's file borrows from its character's, as it does not hold it itself |
| `character_inside.h` | what these two share |
| `reason.c` | says in plain words why a file cannot be used |
| `pose.c`, `space.h` | where a character's bones are at a moment of a clip |
| `vertex.h` | how vertices and stuffs lie in the file and in the graphics card's memory: both C and HLSL read it |
