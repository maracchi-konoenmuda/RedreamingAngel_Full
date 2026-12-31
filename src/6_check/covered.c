/* covered.c: tells what of the dancers' bodies may stand before a spot of the picture.
 * In:     the dancers as the AI models read them, each at the same moment
 * Out:    their joints as the camera saw them; and whether anybody's trunk, head or limb may be nearer to it there
 * Test:   tests/6_check/test_maps_told.c */
#include "covered.h"
#include <math.h>
#include <stdlib.h>

/* The parts of a body. m; thick: from the middle to the skin. Those of a limb are told by the joint they begin at. */
enum { WITHOUT_SIDE = -1, TRUNK = PELVIS };
static const struct stick { int is, side, from, to; double thick; } STICKS[] = {
#define OF(side) \
    { TRUNK, WITHOUT_SIDE, UPPER_ARM + (side) * (OF_ONE_SIDE - THIGH), THIGH + (side) * (OF_ONE_SIDE - THIGH), 0.10 }, \
    { UPPER_ARM, side, UPPER_ARM + (side) * (OF_ONE_SIDE - THIGH), FOREARM + (side) * (OF_ONE_SIDE - THIGH), 0.05 }, \
    { FOREARM, side, FOREARM + (side) * (OF_ONE_SIDE - THIGH), HAND + (side) * (OF_ONE_SIDE - THIGH), 0.045 }, \
    { HAND, side, HAND + (side) * (OF_ONE_SIDE - THIGH), TIPS_OF_HANDS + (side), 0.06 }, \
    { THIGH, side, THIGH + (side) * (OF_ONE_SIDE - THIGH), CALF + (side) * (OF_ONE_SIDE - THIGH), 0.08 }, \
    { CALF, side, CALF + (side) * (OF_ONE_SIDE - THIGH), FOOT + (side) * (OF_ONE_SIDE - THIGH), 0.065 }
    { TRUNK, WITHOUT_SIDE, NECK, HIPS_MIDDLE, 0.10 }, { HEAD, WITHOUT_SIDE, NECK, CROWN, 0.10 }, OF(0), OF(1),
};
static const double HAND_LONG = 0.8, CROWN_OVER = 0.09;      /* of the forearm; m over the joint of the head */
static const double WIDER = 0.02, OTHERS_WIDER = 0.05;       /* m; so much wider each part counts, as the reading is not sure to the centimetre. The camera sees somebody else from elsewhere on */
static const double UNSURE_BY = 0.04;                        /* m; what is by the reading only so little behind the spot may be before it: how far away things are the reading knows least */

struct in_view in_view_of(const struct view *v, struct vec place)
{
    const struct vec way = minus(place, vec_is(v->at.x, v->studio.height, v->at.z));
    const struct vec seen = { inner(way, vec_of(v->studio.turn[0])), inner(way, vec_of(v->studio.turn[1])), inner(way, vec_of(v->studio.turn[2])) };
    return (struct in_view){ seen, v->studio.focal * seen.x / seen.z + v->studio.middle[0], v->studio.focal * seen.y / seen.z + v->studio.middle[1] };
}

struct on_view on_view_of(const struct laid *l, int picture)
{
    struct on_view on = { true, l->studio.focal };
    const struct view *v = &l->views[picture];
    for (int j = 0; j < JOINTS; j++) if (l->joints[j]) on.at[j] = in_view_of(v, l->joints[j][picture]);
    for (int side = 0; side < SIDES; side++) {
        const struct vec wrist = l->joints[joint_of(HAND, side)][picture], elbow = l->joints[joint_of(FOREARM, side)][picture];
        on.at[TIPS_OF_HANDS + side] = in_view_of(v, plus_times(wrist, minus(wrist, elbow), HAND_LONG));
    }
    on.at[CROWN] = in_view_of(v, plus_times(l->joints[HEAD][picture], UPWARDS, CROWN_OVER));
    on.at[HIPS_MIDDLE] = in_view_of(v, mix_vecs(l->joints[joint_of(THIGH, LEFT)][picture], l->joints[joint_of(THIGH, RIGHT)][picture], 0.5));
    return on;
}

/* Whether that part is seen at this spot, and if so how far away its skin is, m, and at which share of its length. */
static bool lies_there(const struct on_view *on, const struct stick *p, double wider, double x, double y, double *z, double *along)
{
    const struct in_view *a = &on->at[p->from], *b = &on->at[p->to];
    const double to_x = b->x - a->x, to_y = b->y - a->y, share = limit(((x - a->x) * to_x + (y - a->y) * to_y) / (to_x * to_x + to_y * to_y + 1e-9), 0, 1);
    *along = share;
    *z = a->seen.z + (b->seen.z - a->seen.z) * share - p->thick;
    return *z > 0 && hypot(x - a->x - to_x * share, y - a->y - to_y * share) < on->focal * (p->thick + wider) / *z;
}

static bool meets(const struct stick *p, int joint, int side)
{
    if (p->is == TRUNK) return joint == UPPER_ARM || joint == THIGH;
    if (p->side != side) return false;
    switch (joint) {
    case HAND: return p->is == HAND || p->is == FOREARM;
    case FOREARM: return p->is == FOREARM || p->is == UPPER_ARM;
    case FOOT: case TOE: return p->is == CALF;
    case CALF: return p->is == CALF || p->is == THIGH;
    default: return p->is == joint;
    }
}

static bool others_before(const struct on_view all[MOST_DANCERS], int dancers, int who, double x, double y, double z)
{
    double there, along;
    for (int d = 0; d < dancers; d++) for (int k = 0; d != who && all[d].is_there && k < _countof(STICKS); k++) if (lies_there(&all[d], &STICKS[k], OTHERS_WIDER, x, y, &there, &along) && there < z + UNSURE_BY) return true;
    return false;
}

bool is_covered(const struct on_view all[MOST_DANCERS], int dancers, int who, int joint, int side, double x, double y, double z)
{
    double there, along;
    for (int k = 0; k < _countof(STICKS); k++) if (!meets(&STICKS[k], joint, side) && lies_there(&all[who], &STICKS[k], WIDER, x, y, &there, &along) && there < z + UNSURE_BY) return true;
    return others_before(all, dancers, who, x, y, z);
}

bool is_on_trunk(const struct on_view *own, double x, double y)
{
    double there, along;
    for (int k = 0; k < _countof(STICKS); k++) if ((STICKS[k].is == TRUNK || STICKS[k].is == HEAD) && lies_there(own, &STICKS[k], WIDER, x, y, &there, &along)) return true;
    return false;
}
