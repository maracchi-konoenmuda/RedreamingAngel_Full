# dances: all that belongs to one dance alone

- **In:** nothing
- **Out:** for each dance a folder with its code, which the programs read as a small library

ReDreaming Angel still is a text, `redreaming-angel.txt`, until all its wishes are code. Then `build\tools\into_code.exe --whole` makes this folder of it ([`src/9_into_code/`](../src/9_into_code/README.md)).

## Where a dance's files lie

    dances/<name>/the_dance.c        all that the dance is, from top to bottom: song, sections, moves, dancers, what swings; it calls the files of its wishes in their order
    dances/<name>/names.h            the names of its dancers, sections and written moves, each a word of its own type
    dances/<name>/<stretch>.c        the wishes for a stretch of it
    build/dances/<name>.dll          all of the folder's .c files compiled into one library, by build.cmd

A program is given a dance by `--dance`: the folder, its `the_dance.c`, or the record that lies beside a made dance, `<name>.made`. Without `--dance` it takes the one dance that is in here.

Whatever else belongs to a dance goes by the same way: a further `.c` file in the folder is compiled into the same library, and gives out what it says by a function of its own. `src/shared/dance_folder.h` tells for whatever `--dance` named which folder and which library that is. Until then `<name>.faces`, `<name>.look` and `<name>.sheet` lie beside the folder, as they lay beside the text.

## Beside a made dance

    <result>/<name>.made             the record of this one result, written by the programs: in which folder its dances lie, and what was changed and made anew in them
    <result>/<name>/                 the dance's code as it was when this was made, with its library

So a result says what made it when the code here has gone on, and the review room shows it without a compiler.
