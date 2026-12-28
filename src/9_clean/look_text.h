/* look_text.h: the text that says what is done with the colors of the clothes: what is never touched, and what is mended.
 * In:     the text beside the dance's own, called the same but for its ending .look; its remarks explain its words
 * Out:    its lines, or in plain words what is wrong in it
 * Test:   tests/9_clean/test_clean.c */
#pragma once
#include "dance_text.h"
#include "form.h"
#include "result.h"

enum look_does { LOOK_LEAVES, LOOK_LEAVES_PIECE, LOOK_MENDS_ALONG, LOOK_MENDS_EVEN, LOOK_TAKES_PAINTED };
struct look_line {
    enum look_does does;
    char texture[NAME_ROOM];
    int x, y, wide, high;                    /* pixels of its largest size; the whole texture if wide is 0. Of a piece that is left, one of its pixels */
    wchar_t painted[FILE_ROOM];              /* the folder of the picture that is taken, as seen from the data folder */
    char what[FILE_ROOM];                    /* why, or what lies there */
};
enum { MOST_LOOK_LINES = 1024 };
struct look_text { struct look_line lines[MOST_LOOK_LINES]; int count; };

void look_name(wchar_t name[PATH_ROOM], const wchar_t *dance);    /* where it lies, beside the dance's text */
const struct look_text *look_text_open(const wchar_t *path, char why[REASON_ROOM]);    /* NULL if something is wrong; free it */
