/* moments.h: single moments of a section held against the video: a table, and two pictures of each.
 * In:     the scene with its section, and frames of the timeline; or none, and then it chooses four
 * Out:    the table in words; the floor of the studio from above and our joints over the picture of the video, each a .png
 * Test:   tests/6_check/test_place.c */
#pragma once
#include "held_against.h"

enum { MOST_MOMENTS = 64 };
struct moments { int frames[MOST_MOMENTS], count; };    /* of the timeline */

bool moments_read(const wchar_t *words, struct moments *moments);    /* such as 120,300,0:06.5; false if that is not understood */
/* folder: for the pictures; NULL if there are to be none. False if one of them could not be made; then it said why. */
bool moments_show(const struct scene *scene, const struct moments *asked, const wchar_t *folder);
