/* reach.h: puts a hand where the dance's text says that it is: at a cheek, at a hip, or in the hand of another dancer.
 * In:     how the dancers' own bones go in a stretch, where each stands, and the lines "reach" of the dance's text
 * Out:    the same with those arms bent for it: first the shoulder girdle helps a little, then the elbow bends, one way only. It comes and goes softly
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "dance_text.h"
#include "skeleton.h"

struct spot_on_her { struct vec at, out; };              /* on her skin, and which way is out there, as the bone sees it that carries it */
struct reaching {
    const struct skeleton *skeleton;
    struct moves *moves;
    struct vec mark;                                     /* m, on the stage */
    struct spot_on_her spots[REACHES_HAND][SIDES];       /* her cheeks, as her head sees them, and her hips */
    double *share[SIDES];                                /* what comes out: of 1, how much of each frame's arm is bent for it; NULL if it never is */
};

/* The skin is asked for once for each outfit; a hand at her hip is to be outside of both. */
void reach_spots(const struct character *c, struct reaching *her);

/* lines: of the text, in frames of the stretch. share: how much of each frame may be changed. off: of each line, by how much the arm is too short, m. */
void reach_put(struct reaching *all, int count, const struct reach_text *lines, int line_count, const double *share, int frames, double *off);
void reach_free(struct reaching *all, int count);
