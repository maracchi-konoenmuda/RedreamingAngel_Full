/* chest.h: one side of a dancer's chest: four bones side by side, which lag behind her body, swing on and come to rest, and go no further than in any clip of hers.
 * In:     her own clips; how what they hang on goes in a dance
 * Out:    where the four are and how they are turned, by how far they lag behind and how far they give way
 * Test:   tests/3_clear/test_chest.c */
#pragma once
#include "exact.h"
#include "own_clips.h"
#include "pose.h"

struct chest {
    int parent, hangs_on, bones[CHEST_BONES];        /* parent: what the four hang on; hangs_on: what that does, in her spine */
    struct vec base, place[CHEST_BONES];             /* as she was built: of the parent, and of the four */
    struct quat base_turn, turn[CHEST_BONES];
    struct quat rest, leans;                         /* how the first is turned as she stands, and how the parent then is in the room */
    struct vec places_by[CHEST_BONES][2], turns_by[CHEST_BONES][2];    /* how far each goes for each radian that the first is turned about its y and about its z */
    struct vec least_place[CHEST_BONES], most_place[CHEST_BONES], least_turn[CHEST_BONES], most_turn[CHEST_BONES];    /* in any clip of hers, from how she was built */
};
struct lag { double y, z; };                         /* rad; how far the first is turned about its y and its z */
struct hung { struct vec at; struct quat round; };   /* where the parent is in the room, and how it is turned */

/* False if she has no such bones, or no clip moves them. but: clips of so many frames are left out: a dance that was worked out, and not made by an animator. */
bool chest_learn(const struct character *her, const struct own_clips *own, uint32_t but, int side, struct chest *chest);
/* How it lags behind in frames of a dance that follow one another; it begins at rest in the first. */
void chest_lags(const struct chest *chest, const struct hung *frames, int count, double rate, struct lag *lags);

/* How far a side gives way: set back, m, as the parent sees it; and turned inwards with the parent, rad. */
struct giving { struct vec set_back; double turned; };
enum { CHEST_TURNS = 15 };                           /* degrees that a side turns inwards at most. The owner has accepted it */
/* Lays all of it on a pose, whose bones are to be placed again after it. up: about which line it turns inwards, as hangs_on sees it. giving: made as far as that may go. */
void chest_set(const struct chest *chest, struct lag lag, struct vec up_inwards, struct giving *giving, struct pose *pose);
