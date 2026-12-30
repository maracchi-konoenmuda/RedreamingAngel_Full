/* held_against.h: one of the three held against her dancer in one frame: both in the studio, and she once more as if she had the dancer's body.
 * In:     the scene, with the readings of the chosen section open
 * Out:    where the joints of both are, what of it the picture shows, and how sure it is how far away the dancer stands
 * Test:   tests/6_check/test_place.c */
#pragma once
#include "scene.h"

struct held {
    const struct laid *laid;             /* her dancer */
    int picture;                         /* of the reading */
    struct vec theirs[JOINTS];           /* m, in the studio; only those that a reading has */
    struct vec hers[JOINTS];             /* on her own body, as large as she is beside the dancers */
    struct vec worn[JOINTS];             /* every bone points as hers does and is as long as the dancer's; else long legs and a small head would count as faults */
    bool knows_faces;                    /* whether both have a face to be compared */
    double her_face, their_face;         /* degrees; which way each looks, seen from above, as view_faces */
    double as_long;                      /* so many times as long as hers the dancer's legs are, both in the studio */
    double further;                      /* m; so much further away than the reading her dancer stands by the shoes in the picture: so unsure that is */
    double feet_further;                 /* m; the same of the left foot against the right one */
};

/* Why she cannot be held against her dancer in any frame of that reading; NULL if she can. */
const char *held_not(const struct scene *scene, int which, int dancer);
/* False if the reading has no picture of that frame, or she no such frame. Whether the dancer is hidden in it, the reading says. */
bool held_take(const struct scene *scene, int which, int dancer, const struct measured *measured, int frame, struct held *held);

/* The middle of a shoe, from ankle to ball: the ankle alone stands further forward on a high heel than on a flat one. */
struct vec held_foot(const struct vec joints[JOINTS], int side);
struct vec held_feet(const struct vec joints[JOINTS]);    /* the middle between both: there somebody stands */
double held_faces(const struct vec joints[JOINTS]);       /* which way the hips do, as view_faces */
/* Between which two her dancer may stand further away than the reading has it: from there to where the shoes in the picture say, and a little beyond both. */
struct unsure { double least, most; };
struct unsure held_unsure(const struct held *held);
struct unsure held_feet_unsure(const struct held *held);    /* the same of the left foot against the right one */
double held_nearest(double off, struct unsure further);     /* how far off she is to the back at least, m; less than 0: to the front. 0 if she may be right */
double held_bend(struct vec from, struct vec at, struct vec to);    /* the angle at the middle one of three joints, degrees; 180 is straight */
/* How far a joint of hers is from where the picture has the dancer's, m at the dancer's distance; she is moved to where the dancer stands first, as that is looked at by itself. */
struct vec held_joint_off(const struct held *held, int joint);
struct vec held_joint_moved(const struct held *held, int joint, struct vec by);    /* the same if she is moved over the floor by so much, m in the studio */
