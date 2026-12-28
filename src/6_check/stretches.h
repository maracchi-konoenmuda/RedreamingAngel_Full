/* stretches.h: the stretches of a section that go by a reading of the rehearsal video.
 * In:     the scene
 * Out:    each dancer in each outfit in each of them, for a check that holds her against her dancer
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "scene.h"

/* One dancer in one of them, frame by frame; index 0 is the first frame of the stretch that she dances. */
struct stretch { int which; const struct reading *reading; int first, count; double picture; bool *seen; };    /* which: of the text's readings; picture: which one goes with frame 0; seen: not hidden */
static inline double picture_at(const struct stretch *t, int i) { return t->picture + i; }
double stretch_picture(const struct scene *s, const struct reading_text *of, int frame);    /* which picture of that reading goes with a frame of the dance */

/* Holds one of them against her dancer in one stretch. If there was nothing to compare, it says so. */
typedef void (*compares)(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found);

/* Goes over all stretches that go by a reading, and says of all others that they do not. */
void by_the_video(const struct scene *s, struct found *found, compares compare);
bool in_section(const struct scene *s, const struct stretch *t, int first, int after);    /* whether some of these frames are, counted in the stretch */
void nothing_to_compare(const struct stretch *t, struct found *found, int outfit, const char *who, const char *why);
