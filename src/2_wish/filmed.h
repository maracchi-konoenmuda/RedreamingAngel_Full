/* filmed.h: frames of the rehearsal video, fetched while something else is worked out, and kept for the next time.
 * In:     the video, and which of its frames are wanted
 * Out:    each of them, as brightness and color
 * Test:   tests/2_wish/test_pictures.c */
#pragma once
#include "reason.h"
#include <stdint.h>

enum { MOST_FILMED = 160 };                  /* frames that are kept, of 3 MB each */
struct filmed { int first, count, each, wide, high; uint8_t *bytes; };    /* so many, each so-manieth from first on, of the timeline; one behind the other */

/* Begins to fetch them, if they are not there already; filmed_wait gives them, or says why not. Only one of both at a time. log: a file for what ffmpeg says, if it says anything. */
void filmed_begin(const wchar_t *video, const wchar_t *log, int first, int count, int each, int wide, int high);
const struct filmed *filmed_wait(char why[REASON_ROOM]);

/* What a pixel of such a size shows, red, green and blue: the mean of all that lies under it, around that spot. */
void filmed_color(const struct filmed *f, int nth, double x, double y, double size, uint8_t to[3]);
