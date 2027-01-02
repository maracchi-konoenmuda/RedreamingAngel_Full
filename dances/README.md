# dances: all that belongs to one dance alone

- **In:** nothing
- **Out:** for each dance a folder with its code, which the programs read as a small library

ReDreaming Angel is in `redreaming-angel/`. It was a text until 31 December 2026 ([ADR 0015](../docs/adr/0015-a-dance-is-code-and-its-bones-are-one-block.md)); how a text becomes such a folder, and which words each file has, stands in [`src/9_into_code/`](../src/9_into_code/README.md).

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

## Which file has what

In `redreaming-angel/` order decides the dance, so the files were cut only where no line had to be moved past another. So some hold more than their section, or less:

| File | What is in it |
|---|---|
| `1_intro_and_verse_1.c` | Intro and both halves of Verse 1, as their lines stand among each other's |
| `2_pre_chorus_1.c`, `4_chorus_1.c`, `5_post_chorus_1.c` | nothing is carried out any more; what was, stands there in `done( )`, to be read |
| `3_build_1.c` | bars 29 to 32, and 2 lines that lead over from Pre-chorus 1 |
| `6_bars_29_to_56.c` | what goes over Build 1 up to Post-chorus 1, such as calm, bounce, tables of arms and where feet point; some of its lines begin in the bar before |
| `7_chorus_1_once_more.c` | bars 33 to 44 of Chorus 1, by the depth and facing maps, with the nod before them and the hops: in `done( )` too, and at the end the steps by which it was made |
| `8_chorus_2.c` | Chorus 2, which is Chorus 1 once more |
| `9_no_knee_snaps.c` | hips in Build 1, so that no knee snaps; after all others that touch Build 1, so that none undoes it |
| `10_lindverne_on_cue.c` | Lindverne in Verse 1: her arms open wide once Dracaene points at her, and her head tilts and recovers |

## What is wrong, and who finds it

**The compiler**, as soon as the file is compiled, with its line:

- a name that nobody has, or a thing of another kind than belongs there: a dancer where a part belongs, metres where degrees do, `table("...")` where a clip does
- something that is missing, and an option that this kind of wish does not have
- a part that the kind has no use for, as a foot for anything but `roll`
- a hand's own word on what is no hand: `about(THUMB, 14)` for an arm
- numbers that cannot be right, if they stand there as numbers: a last frame before the first, a frame below 0, a bar or beat below 1, `by` outside of 0 to 3, `comes` and `goes` outside of 1 to 600. It says `cast truncates constant value` there
- an option that stands there twice, as `by(0.5), by(0.7)`: `stands_here_twice_by`; `ease` is `comes` and `goes` in one
- anything among the options that is none, such as a stray `0`: a syntax error

**Only a program**, when it reads the dance: `into_code.exe`, `wish.exe` or whichever comes first. It says file, line and the call, and does nothing:

- the same numbers, if the code works them out: `by(much)`, `frames(first, first + 50)`
- frames of which the last is the first; a beat that its bar does not have, or that is no whole tenth; a written move that the dance has not

**Only `change.exe` and `wish.exe`**, when they carry the wish out. They too say file and line, and make nothing; a program that only reads the dance goes on without a word:

- several parts that do not go together: `meet` on `parts(HEAD, CHEST)`, a hand's own word on parts without a hand, a chest that is to be moved without its hips
- a clip or a table that is not there: the words in quotes the compiler does not know
- a number beyond what the kind takes, such as a turn by 200 degrees; a frame that is accepted; what would be a jump

**Nobody**: whether it is what was meant; and whatever is wrong within `done( )`, which only people read.

## Beside a made dance

    <result>/<name>.made             the record of this one result, written by the programs: in which folder its dances lie, and what was changed and made anew in them
    <result>/<name>/                 the dance's code as it was when this was made, with its library

So a result says what made it when the code here has gone on, and the review room shows it without a compiler.
