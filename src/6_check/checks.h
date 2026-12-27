/* checks.h: the checks. Each looks for one kind of fault in the section that is chosen, at every dancer and in both outfits.
 * In:     the scene
 * Out:    what each found, and what it could not look at
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "scene.h"

struct check { const struct limit *limit; void (*look)(const struct scene *scene, struct found *found); };
extern const struct check CHECKS[];
extern const int CHECK_COUNT;

/* by_herself.c: what one dancer alone is enough for */
void look_for_arms_in_clothes(const struct scene *scene, struct found *found);
void look_for_soles_in_floor(const struct scene *scene, struct found *found);
void look_for_low_shoulders(const struct scene *scene, struct found *found);
void look_for_jumps_of_turn(const struct scene *scene, struct found *found);
void look_for_jumps_of_place(const struct scene *scene, struct found *found);

/* by_two.c: every two of them */
void look_for_room(const struct scene *scene, struct found *found);
void look_for_arms_in_another(const struct scene *scene, struct found *found);

/* by_video.c: she and her dancer in the rehearsal video */
void look_for_missing_steps(const struct scene *scene, struct found *found);
void look_for_sliding_feet(const struct scene *scene, struct found *found);
void look_for_swaying_heads(const struct scene *scene, struct found *found);

static const char NO_SHOE[] = "as nothing of her hangs on the bones of that foot";
