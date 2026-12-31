/* on_stage.c: where the joints of one of the three are on the stage while somebody works on her dance, and which way her face looks.
 * In:     the dance as it now is, or before its weight
 * Out:    rows of joints in the order of beside.h; frame by frame the way to her left through her head, and how far her eyes are aside in it
 * Test:   tests/2_wish/test_numbers.c */
#include "on_stage.h"
#include "../6_check/face.h"
#include "bend.h"

static const int PART_OF_JOINT[MIDDLE_JOINTS + SIDE_JOINTS] = { PELVIS, SPINE1, SPINE2, NECK, HEAD, THIGH, CALF, FOOT, TOE, UPPER_ARM, FOREARM, HAND, FINGER };
int on_stage_bone(const struct skeleton *s, int joint) { return s->is[joint < MIDDLE_JOINTS + SIDE_JOINTS ? PART_OF_JOINT[joint] : on_side(PART_OF_JOINT[joint - SIDE_JOINTS], RIGHT)]; }

struct vec on_stage_mark(const struct at_work *w, int her) { return (struct vec){ w->all.text->dancers[her].mark_x, 0, w->all.text->dancers[her].mark_z }; }

void on_stage_built(const struct at_work *w, int her, struct vec built[ALL_JOINTS])
{
    const struct skeleton *s = &w->lines.works[her][0].body.s;
    for (int j = 0; j < ALL_JOINTS; j++) built[j] = s->at[on_stage_bone(s, j)];
}

void on_stage_joints(const struct at_work *w, int her, const struct danced *m, int first, int count, struct vec *joints)
{
    const struct skeleton *s = &w->lines.works[her][0].body.s;
    struct posed p;
    posed_begin(&p, s);
    for (int f = 0; f < count; f++) {
        posed_anew(&p, m, first + f);
        for (int j = 0; j < ALL_JOINTS; j++) joints[(size_t)j * count + f] = plus(p.at[on_stage_bone(s, j)], on_stage_mark(w, her));
    }
    posed_end(&p);
}

void on_stage_face(const struct at_work *w, int her, const struct danced *m, int first, int count, struct vec *left, double *aside)
{
    const struct skeleton *s = &w->lines.works[her][0].body.s;
    const int head = s->is[HEAD], eyes[SIDES] = { s->is[EYE], s->is[on_side(EYE, RIGHT)] };
    const struct vec to_left = minus(s->at[s->is[THIGH]], s->at[s->is[on_side(THIGH, RIGHT)]]), built_left = unit_vec((struct vec){ to_left.x, 0, to_left.z });
    struct posed p;
    posed_begin(&p, s);
    for (int f = 0; f < count; f++) {
        struct quat turned[SIDES];
        posed_anew(&p, m, first + f);
        for (int side = 0; side < SIDES; side++) turned[side] = both(p.round[eyes[side]], back(s->round[eyes[side]]));
        const struct face face = face_of(built_left, both(p.round[head], back(s->round[head])), turned);
        left[f] = face.left;
        aside[f] = face.eyes_aside;
    }
    posed_end(&p);
}
