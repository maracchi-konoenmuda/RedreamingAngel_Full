/* checks.h: the checks. Each looks for one kind of fault in the section that is chosen, at every dancer and in both outfits.
 * In:     the scene
 * Out:    what each found, and what it could not look at
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "scene.h"
#include <stdbool.h>

struct check { const struct limit *limit; void (*look)(const struct scene *scene, struct found *found); bool (*is_for)(const struct scene *scene); };    /* is_for: NULL for any section of any dance; of one that it is not for, nothing is said */
extern const struct check CHECKS[];
extern const int CHECK_COUNT;

/* by_herself.c: what one dancer alone is enough for */
void look_for_arms_in_clothes(const struct scene *scene, struct found *found);
void look_for_arms_in_chest(const struct scene *scene, struct found *found);
void look_for_soles_in_floor(const struct scene *scene, struct found *found);
void look_for_bent_feet(const struct scene *scene, struct found *found);
void look_for_eyes_aside(const struct scene *scene, struct found *found);
void look_for_high_chins(const struct scene *scene, struct found *found);
void look_for_low_shoulders(const struct scene *scene, struct found *found);
void look_for_jumps_of_turn(const struct scene *scene, struct found *found);
void look_for_jumps_of_place(const struct scene *scene, struct found *found);
void look_for_jumps_of_feet(const struct scene *scene, struct found *found);

/* by_two.c: every two of them */
void look_for_room(const struct scene *scene, struct found *found);
void look_for_arms_in_another(const struct scene *scene, struct found *found);

/* by_video.c: she and her dancer in the rehearsal video */
void look_for_missing_steps(const struct scene *scene, struct found *found);
void look_for_sliding_feet(const struct scene *scene, struct found *found);
void look_for_swaying_heads(const struct scene *scene, struct found *found);

/* by_place.c: where she stands and how, against her dancer */
void look_for_places(const struct scene *scene, struct found *found);
void look_for_facing(const struct scene *scene, struct found *found);
void look_for_sides(const struct scene *scene, struct found *found);
void look_for_wrong_legs(const struct scene *scene, struct found *found);
void look_for_stances(const struct scene *scene, struct found *found);
void look_for_short_steps(const struct scene *scene, struct found *found);
void look_for_joints(const struct scene *scene, struct found *found);

/* by_steadiness.c: how she gets from one place to the next, against her dancer */
void look_for_trembling_joints(const struct scene *scene, struct found *found);
void look_for_twitches(const struct scene *scene, struct found *found);
void look_for_braking_hips(const struct scene *scene, struct found *found);

/* by_bearing.c: how she holds herself, against her dancer */
void look_for_standing_knees(const struct scene *scene, struct found *found);
void look_for_height_of_hips(const struct scene *scene, struct found *found);
void look_for_body_over_feet(const struct scene *scene, struct found *found);
void look_for_legs_apart(const struct scene *scene, struct found *found);
void look_for_faces_turned(const struct scene *scene, struct found *found);

/* by_bounce.c: how far her hips go up and down on the beat, against her dancer */
void look_for_little_bounce(const struct scene *scene, struct found *found);

/* by_hops.c: hops and leaps that only she or only her dancer makes */
void look_for_missing_hops(const struct scene *scene, struct found *found);

/* by_feet.c: where a foot points while the dancer's stands; and whether the table of that has anything of the section */
void look_for_marked_feet(const struct scene *scene, struct found *found);
void look_for_feet_by_eye(const struct scene *scene, struct found *found);
bool feet_are_marked(const struct scene *scene);
bool feet_told_by_eye(const struct scene *scene);

/* by_hands.c: how quickly a hand opens or closes */
void look_for_quick_hands(const struct scene *scene, struct found *found);

static const char NO_SHOE[] = "as nothing of her hangs on the bones of that foot";
