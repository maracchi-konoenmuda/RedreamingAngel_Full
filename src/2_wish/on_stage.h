/* on_stage.h: where the joints of one of the three are on the stage while somebody works on her dance, and which way her face looks.
 * In:     the dance as it now is, or before its weight
 * Out:    rows of joints in the order of beside.h; frame by frame the way to her left through her head, and how far her eyes are aside in it
 * Test:   tests/2_wish/test_numbers.c */
#pragma once
#include "at_work.h"
#include "beside.h"

int on_stage_bone(const struct skeleton *s, int joint);      /* which bone each of ALL_JOINTS is */
struct vec on_stage_mark(const struct at_work *w, int dancer);
void on_stage_built(const struct at_work *w, int dancer, struct vec built[ALL_JOINTS]);    /* as she was built, and not on her mark */
/* m: how she goes, w->goes[dancer] or w->before[dancer]; first is counted in that. joints: ALL_JOINTS rows of count. */
void on_stage_joints(const struct at_work *w, int dancer, const struct danced *m, int first, int count, struct vec *joints);
/* left, aside: count of each; aside in degrees, to her own left. */
void on_stage_face(const struct at_work *w, int dancer, const struct danced *m, int first, int count, struct vec *left, double *aside);
