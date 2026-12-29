/* cage.h: the cage round a dancer's chest that her flesh is worked out in, frame after frame (src/shared/soft_cage.h lays it); and what of her arms presses.
 * In:     her file, with one outfit; where her bones are in a frame
 * Out:    the cage as she was built and in that frame; each drawn point that goes with it, and where in it; the triangles of her arms and their places
 * Test:   tests/4_press/test_cage.c */
#pragma once
#include "character.h"
#include "pose.h"
#include "pressed_file.h"
#include "pressed_flesh.h"

struct cage {
    const struct character *her;
    int trunk;                                               /* the bone that all places here are seen from; -1 if she has no such chest */
    struct flesh_of flesh;                                   /* its pointers lead into the cage */
    struct pressed_point *points; int point_count;           /* what goes with it, sorted by part and vertex */
    struct cage_inside *inside;
};

bool cage_begin(struct cage *c, const struct character *her);    /* false if she has no chest that gives way: nothing to free then */
void cage_free(struct cage *c);
/* places: of each bone, as pose_place gives them. rest: room for all nodes; arms: for all arm points. As seen from the trunk bone. */
void cage_place(const struct cage *c, const struct matrix *places, float (*rest)[3], float (*arms)[3]);
/* Whether any arm is so near to the cage in that frame that it could press. */
bool cage_is_touched(const struct cage *c, const float (*rest)[3], const float (*arms)[3]);
struct soft_cage;
const struct soft_cage *cage_laid(const struct cage *c);     /* as src/shared/soft_cage.h knows it */
const char *cage_arm_bone(const struct cage *c, int arm_point);    /* the bone that an arm point goes with most, by its name in her file */
