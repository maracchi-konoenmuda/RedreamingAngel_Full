/* stretches.h: the stretches of a section that go by readings of the rehearsal video.
 * In:     the scene
 * Out:    each dancer in each outfit in each of them, for a check that holds her against her dancer
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "scene.h"

/* One dancer in one of them, frame by frame; index 0 is its first frame. Readings that follow each other without a gap are one stretch, so that a fault that lies across
 * where one ends is seen whole. It goes on beyond the section as far as the readings do that are opened for it. */
struct filmed { int which; const struct reading *reading; double picture; };    /* which of the text's readings a frame goes by, and which picture of it goes with the frame */
struct stretch { int first, count; struct filmed *filmed; bool *seen; };         /* seen: not hidden */
/* What the readings have of her dancer in each frame of the stretch. */
typedef const double *(*row_of)(const struct reading *reading, int side);
void theirs_along(const struct stretch *t, row_of of, int side, double *row);
/* The same of a place, m, for what only asks how it changes: two readings do not agree to the centimetre, so from the one to the other it is taken as still. */
void theirs_go_along(const struct stretch *t, row_of of, int side, double *row);
double stretch_picture(const struct scene *s, const struct reading_text *of, int frame);    /* which picture of that reading goes with a frame of the dance */

/* Holds one of them against her dancer in one stretch. If there was nothing to compare, it says so. */
typedef void (*compares)(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found);

/* Goes over all stretches that go by a reading, and says of all others that they do not. */
void by_the_video(const struct scene *s, struct found *found, compares compare);
bool in_section(const struct scene *s, const struct stretch *t, int first, int after);    /* whether some of these frames are, counted in the stretch */
void nothing_to_compare(const struct stretch *t, struct found *found, int outfit, const char *who, const char *why);
