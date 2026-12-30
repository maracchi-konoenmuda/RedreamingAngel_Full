/* hall_people.h: who stands in the hall: where, how large, how they keep time, and the color of their light stick.
 * In:     the places that the game has for its audience
 * Out:    one of struct hall_person for each; and the shapes that all of them share
 * Test:   tests/5_play/test_crowd.c */
#pragma once
#include "hall_rig.h"
#include "hall_set.h"

struct hall_person {
    struct matrix stands;                  /* from the shapes below into the hall, while they stand still */
    float late;                            /* beats behind the others; below 0 ahead of them */
    float keen;                            /* 1: they move as far as anyone does */
    float aside;                           /* radians; how the arm is held besides */
    int kind;                              /* of the light stick: HALL_STICK, or one of the HALL_STICKS from there on */
};

void hall_people_stand(struct hall_list *people, const struct hall_rig *rig);

/* Someone who stands in the middle of the hall and looks at its back. Each of the kinds HALL_BODY, HALL_ARM and HALL_STICK is a list of triangles by itself. */
void hall_people_body(struct hall_set *set, uint material);
void hall_people_arm(struct hall_set *set, uint material);
void hall_people_stick(struct hall_set *set, uint material);
extern const float3 HALL_STICK_COLORS[HALL_STICKS];
