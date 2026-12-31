/* clothes_text.h: what an outfit is made of: whose it is, which files bring the new clothes, and which of hers go.
 * In:     a clothes.c in outfits/, by the library that was made of it; or a text, line by line. README.md explains the words
 * Out:    what it says, or in plain words what is wrong in it
 * Test:   tests/0_dress/test_dress.c */
#pragma once
#include "dance_text.h"
#include "form.h"

/* The files of the clothes, in the order in which they are asked for if one is missing. */
enum clothes_file { FILE_PLACES, FILE_WEIGHTS, FILE_UVS, FILE_TRIANGLES, FILE_COLORS, FILE_NORMALS, FILE_MADE_OF, FILE_FINISH, CLOTHES_FILES };

struct piece { uint32_t first, count; char what[TEXT_ROOM]; };    /* of the numbers in the file of triangles, three for each */
enum { MOST_PIECES = 64, MOST_LEFT_OFF = 16 };                    /* far more than any clothes have yet */

struct clothes_text {
    char outfit[NAME_ROOM], instead_of[NAME_ROOM];                /* what the outfit is called; the part of hers whose place the clothes take */
    wchar_t character[FILE_ROOM], folder[FILE_ROOM], into[FILE_ROOM];    /* as seen from the data folder: her file, the folder of the clothes, the outfit's file */
    wchar_t files[CLOTHES_FILES][FILE_ROOM];                      /* in that folder */
    struct piece pieces[MOST_PIECES];
    char leaves_off[MOST_LEFT_OFF][NAME_ROOM];                    /* parts of hers that this outfit has not */
    int piece_count, left_off_count;
};

const char *clothes_file_word(enum clothes_file which);    /* by which the text names that file */
bool clothes_text_open(const wchar_t *path, struct clothes_text *text, char why[REASON_ROOM]);
