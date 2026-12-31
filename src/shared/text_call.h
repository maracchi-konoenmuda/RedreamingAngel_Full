/* text_call.h: one line of a text beside the dance's own that stands in code, as it goes from the library with that code to the program that reads it: faces, look, sheet, clothes.
 * In:     what a call such as face(262, BASHFUL) was given
 * Out:    how that is laid out, and how a program asks for it. Both sides are compiled with this file, and FORM_OF_TEXT_CALLS tells whether it was the same
 * Test:   tests/shared/test_text_code.c */
#pragma once

/* What a word is told, piece by piece, as the text would have them one after another. */
enum call_piece_is {
    PIECE_NAME,                                                  /* a name or a file, without a blank in it */
    PIECE_WORDS,                                                 /* the rest of the line, blanks and all */
    PIECE_NUMBER,
    PIECE_TIMELINE,                                              /* a frame of the timeline, however else moments are counted there; the text has @ before it */
    PIECE_UNTIL,                                                 /* a number behind the one before it, as in 700-743 */
    PIECE_UNTIL_TIMELINE,
};
struct call_piece { enum call_piece_is is; const char *words; double number; };

struct text_call {
    const char *file, *called;                                   /* where it stands, and how it is worded there */
    int line;
    const char *word;                                            /* with which the line of a text begins */
    int count;
    const struct call_piece *pieces;                             /* they stay only until the call is taken */
};

typedef void takes_text_call(void *to, const struct text_call *call);
typedef int text_says(takes_text_call *take, void *to);          /* gives out all calls, from top to bottom, and then FORM_OF_TEXT_CALLS */
enum { FORM_OF_TEXT_CALLS = 1 << 16 | sizeof(struct text_call) << 8 | sizeof(struct call_piece) };    /* the first half goes up if something here means another thing than before */

/* What this function is called in the library of each: so nobody takes a sheet for faces. */
#define FACES_SAY "the_faces_say"
#define LOOK_SAYS "the_look_says"
#define SHEET_SAYS "the_sheet_says"
#define CLOTHES_SAY "the_clothes_say"
