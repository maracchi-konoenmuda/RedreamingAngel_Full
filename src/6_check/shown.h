/* shown.h: the two pictures of one moment: the floor of the studio from above, and our joints over the picture of the video.
 * In:     all dancers, each held against hers in that moment
 * Out:    two .png files
 * Test:   tests/6_check/test_place.c */
#pragma once
#include "held_against.h"

struct moment { int frame; bool there[MOST_DANCERS]; struct held held[MOST_DANCERS]; };    /* frame: of the timeline; there: false if she or her dancer cannot be shown */

/* How far a joint of hers, on the dancer's body, is in the picture from the dancer's: pixels to the right and down. */
void shown_off(const struct held *held, int joint, double off[2]);

bool shown_floor(const struct dance_text *text, const struct moment *moment, const wchar_t *path, char why[REASON_ROOM]);
bool shown_over(const struct scene *scene, const struct moment *moment, const wchar_t *folder, const wchar_t *path, char why[REASON_ROOM]);    /* folder: for what ffmpeg says, if it says anything */
