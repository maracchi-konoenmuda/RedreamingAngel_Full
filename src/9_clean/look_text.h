/* look_text.h: the text that says what is done with the colors of the clothes: what is never touched, and what is mended.
 * In:     the text beside the dance's own, called the same but for its ending .look; its remarks explain its words
 * Out:    its lines, or in plain words what is wrong in it
 * Test:   tests/9_clean/test_clean.c */
#pragma once
#include "dance_text.h"
#include "form.h"
#include "result.h"

enum look_does { LEAVE_AREA, LEAVE_PIECE, MEND_ALONG, MEND_EVEN, TAKE_PAINTED };
struct look_line {
    enum look_does does;
    char texture[NAME_ROOM];
    int x, y, wide, high;                    /* pixels of its largest size; the whole texture if wide is 0. Of a piece that is left, one of its pixels */
    wchar_t painted[FILE_ROOM];              /* the folder of the picture that is taken, as seen from the data folder */
    char what[FILE_ROOM];                    /* why, or what lies there */
};
enum { MOST_LOOK_LINES = 1024 };
struct look_text { struct look_line lines[MOST_LOOK_LINES]; int count; };

struct look_text *look_text_open(const wchar_t *path, char why[REASON_ROOM]);    /* NULL if something is wrong; free it */
bool look_text_leaves_too(struct look_text *t, const struct look_text *own, char why[REASON_ROOM]);    /* puts to it what the dance's own text leaves alone */
