/* text_words.h: what the four vocabularies for texts in code have in common: faces_words.h, look_words.h, sheet_words.h and clothes_words.h.
 * In:     one of these, which a file such as dances/<dance>/faces.c includes
 * Out:    how a call goes to the program that opens the library with that file (text_call.h)
 * Test:   tests/shared/test_text_code.c
 *
 * Nothing of C's own library is in here: so such a file is compiled and linked in a tenth of a second.
 * Names of things, such as a dancer or a face, are types of their own, so that none can stand where another belongs. Each file declares at its top those that it uses. */
#pragma once
#include "text_call.h"

int _fltused;                                                    /* the compiler asks for it wherever there are numbers with a point; C's own library, which is left out, would have it */

static takes_text_call *takes;
static void *takes_to;

static __inline void say(const char *file, int line, const char *called, const char *word, int count, const struct call_piece *pieces)
{
    const struct text_call c = { .file = file, .called = called, .line = line, .word = word, .count = count, .pieces = pieces };
    takes(takes_to, &c);
}
static __inline struct call_piece a_name(const char *is) { return (struct call_piece){ PIECE_NAME, is, 0 }; }
static __inline struct call_piece some_words(const char *are) { return (struct call_piece){ PIECE_WORDS, are, 0 }; }
static __inline struct call_piece a_number(double is) { return (struct call_piece){ PIECE_NUMBER, 0, is }; }
static __inline struct call_piece until(double is) { return (struct call_piece){ PIECE_UNTIL, 0, is }; }

#define COUNT_OF(those) (int)(sizeof(those) / sizeof *(those))
#define SAY(called_, word_, ...) say(file, line, called_, word_, COUNT_OF(((struct call_piece[]){ __VA_ARGS__ })), (struct call_piece[]){ __VA_ARGS__ })
#define FROM_HERE __FILE__, __LINE__
#define FROM const char *file, int line, const char *called

/* What stands behind it in braces is the text. */
#define THE_TEXT(says) static void the_text(void); \
    __declspec(dllexport) int says(takes_text_call *take, void *whom) { takes = take; takes_to = whom; the_text(); return FORM_OF_TEXT_CALLS; } \
    static void the_text(void)
