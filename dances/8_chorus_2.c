/* 8_chorus_2.c: a stretch of the dance in code: wishes, carried out from top to bottom, each on what those above it made.
 * In:     the dancers, moves and shapes of hands by name, redreaming-angel.h, and the words of src/shared/dance_words.h
 * Out:    these wishes, for all programs that read the dance's text, in the place where a line "code" of it names this file
 * Test:   tests/shared/test_dance_code.c */
#include "redreaming-angel.h"

THE_DANCE
{
    /* Chorus 2, bars 93 to 103, goes like bars 37 to 47: the choreography is the same, and chorus 1 was read more surely. Only its last bar goes another way. */
    /* `take` copies what stands at chorus 1 in the dance that make.exe is given. So make chorus 1 first, and chorus 2 in a second run on top of it: then what */
    /* is wished for chorus 1 is in it, and is not said here again. Its faces are said to be the same in the file beside this one that ends in .faces. */
    take(ALL, BODY, frames(8499, 9514), done_in(frames(3330, 4345)), comes(40));
}
