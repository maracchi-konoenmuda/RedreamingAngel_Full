/* ask.h: puts together what a model would be asked to paint: a rectangle cut out of one piece of clothing, where it may paint, and the words.
 * In:     the lines "painted" of the text, and the garments they lie on
 * Out:    for each a folder with cloth.png, mask.png and ask.txt. Nothing is sent by this: paint.py does that, and only if it is told to
 * Test:   tests/9_clean/test_painted.c */
#pragma once
#include "look_text.h"
#include "wardrobe.h"

enum { ASKED_SMALL = 1024, ASKED_LARGE = 2048 };    /* pixels, both ways: the two sizes in which the model gives a picture back; above it a mask may not be used */
bool ask_all(const struct look_text *text, const struct wardrobe *w, const wchar_t *data, char why[REASON_ROOM]);    /* those whose folder is there already are passed over */
