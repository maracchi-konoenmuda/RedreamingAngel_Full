/* pose.h: how a character is at one moment: where her bones are, and what her face does.
 * In:     a character, one of her clips or her dance, and a moment of it
 * Out:    the place of each bone, and how much there is of each face shape
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include "character.h"

struct pose {
    struct placement *placed;    /* of each bone, as seen from its parent */
    struct matrix *places;       /* of each bone on the stage: what placed comes to */
    float *shapes;               /* of each shape, from 0 to 1 */
};

bool pose_create(const struct character *character, struct pose *pose);    /* false if there is no memory for it */
void pose_free(struct pose *pose);

/* Between two frames she is in between. What the clip does not move stays as it was built. */
void pose_take(const struct character *character, const struct clip *clip, double seconds, struct pose *pose);
void pose_mix(const struct character *character, struct pose *pose, const struct pose *to, float share);
void pose_place(const struct character *character, struct spot spot, struct pose *pose);    /* fills places */

/* Places again those bones, and what hangs on them. first: the first one that is marked; the marks are used up. NULL: all from there on. */
void pose_place_moved(const struct character *character, struct spot spot, uint32_t first, bool *moved, struct pose *pose);
struct turn pose_turned_on_stage(const struct character *character, struct spot spot, const struct pose *pose, int32_t bone);    /* bone: -1 for the stage at that spot */

uint32_t pose_hips(const struct character *character);    /* the bone that carries all others: the one that hangs on the first */

/* How far a clip has taken her from where it began, and turned her: the travel is in her pose too, at her hips. */
struct spot clip_went(const struct clip *clip, double seconds);
