# dances: all that belongs to one dance alone

- **In:** nothing
- **Out:** for each dance a folder with its code, which the programs read as a small library

ReDreaming Angel is in `redreaming-angel/`. It was a text until 31 December 2026 ([ADR 0014](../docs/adr/0014-a-dance-is-code-and-its-bones-are-one-block.md)); how a text becomes such a folder, and which words each file has, stands in [`src/9_into_code/`](../src/9_into_code/README.md).

## Where a dance's files lie

    dances/<name>/the_dance.c        all that the dance is, from top to bottom: song, sections, moves, dancers, what swings; it calls the files of its wishes in their order
    dances/<name>/names.h            the names of its dancers, sections and written moves, each a word of its own type
    dances/<name>/<stretch>.c        the wishes for a stretch of it
    dances/<name>/faces.c            who has which face when, who blinks, smiles and sings: src/4_join/README.md
    dances/<name>/look.c             what is never touched in the colors of the clothes, and what is mended: src/9_clean/README.md
    dances/<name>/sheet.c            the words of its reference sheet: src/9_sheet/README.md
    build/dances/<name>.dll          all of the folder's .c files compiled into one library, by build.cmd

A program is given a dance by `--dance`: the folder, its `the_dance.c`, or the record that lies beside a made dance, `<name>.made`. Without `--dance` it takes the one dance that is in here.

Whatever else belongs to a dance goes by the same way: a further `.c` file in the folder is compiled into the same library, and gives out what it says by a function of its own. `src/shared/dance_folder.h` tells for whatever `--dance` named which folder and which library that is. So do faces, look and sheet, also of a dance that is a text itself: then its folder has nothing but these. `src/shared/text_code.h` finds and reads them. A dance that was made before they were code has a text `<name>.faces` beside its own, and goes on with that; one that has both is refused.

What an outfit is made of is no dance's, and lies in [`outfits/`](../outfits/README.md).

## Beside a made dance

    <result>/<name>.made             the record of this one result, written by the programs: in which folder its dances lie, and what was changed and made anew in them
    <result>/<name>/                 the dance's code as it was when this was made, with its library

So a result says what made it when the code here has gone on, and the review room shows it without a compiler.
