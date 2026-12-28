/* returned.h: a picture that a model painted: whether it may be used, and laying it into the colors.
 * In:     a folder with what was sent (cloth.png), where it may paint (mask.png, white) and what came back (returned.png)
 * Out:    the colors with it laid in; or in plain words why it is refused. It is never pushed or stretched into place
 * Test:   tests/9_clean/test_painted.c */
#pragma once
#include "look_text.h"
#include "wardrobe.h"

/* asked: of each pixel, whether it may be painted. False if the second picture moved, brings shading or other colors, has softer lines, or is changed where nobody asked for it. */
bool returned_may_be_used(const struct painted *sent, const struct painted *returned, const uint8_t *asked, char why[REASON_ROOM]);
bool returned_judge(const wchar_t *folder, char why[REASON_ROOM]);    /* the same of what lies in such a folder */
/* If there is no answer, or it may not be used, that is said and the colors stay. False if the line is wrong: what was sent does not lie there. */
bool returned_lay_in(const struct cloth_table *t, const struct look_line *l, const wchar_t *data, rgba *colors, long long *asked, char why[REASON_ROOM]);
