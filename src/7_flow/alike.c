/* alike.c: says what is the same in two columns of a matrix, so that it is told once, and how her name and her sides are written.
 * In:     columns of one matrix or of two
 * Out:    whether they are the same to the eye, and which column stands beside which
 * Test:   tests/7_flow/test_flow.c */
#include "alike.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* What is nearer to each other than this nobody tells apart, so it is told once. */
enum { SAME_FRAME = 1 };
static const double SAME_WAY = 0.05, SAME_SPEED = 0.1, SAME_HANGING = 0.5;    /* legs, legs a second, degrees */
static bool near_by(int a, int b) { return a == b || (a != NO_FRAME && b != NO_FRAME && abs(a - b) <= SAME_FRAME); }
static bool same_way(const struct way_off *a, const struct way_off *b) { return near_by(a->frame, b->frame) && (a->frame == NO_FRAME || (a->part == b->part && a->side == b->side && fabs(a->much - b->much) < SAME_WAY)); }
static bool same_cell(const struct cell *a, const struct cell *b) { return near_by(a->begins, b->begins) && (a->begins == NO_FRAME || fabs(a->fast - b->fast) < SAME_SPEED); }
bool same_body(const struct column *a, const struct column *b)
{
    const struct phases *p = &a->body, *q = &b->body;
    if (!a->is_there || !b->is_there || a->is_statue != b->is_statue) return false;
    for (int part = 0; part < BODY_PARTS; part++) if (!same_cell(&p->parts[part], &q->parts[part])) return false;
    for (int side = 0; side < SIDES; side++) if (p->feet[side].is != q->feet[side].is || !near_by(p->feet[side].frame, q->feet[side].frame)) return false;
    return p->is_tsume_clear == q->is_tsume_clear && near_by(p->tsume.first, q->tsume.first) && near_by(p->tsume.last, q->tsume.last) && fabs(p->fast - q->fast) < SAME_SPEED && near_by(p->key_pose, q->key_pose)
        && near_by(p->last_at, q->last_at) && near_by(p->quiet.first, q->quiet.first) && near_by(p->quiet.last, q->quiet.last) && same_way(&p->wind_back, &q->wind_back) && same_way(&p->breakdown, &q->breakdown);
}

const struct hang_cell *thing_called(const struct column *c, const char *name)
{
    for (int i = 0; i < c->hang_count; i++) if (c->hangs[i].name && !strcmp(c->hangs[i].name, name)) return &c->hangs[i];
    return NULL;
}
bool same_hanging(const struct column *c, const struct column *defaults, int i)
{
    const struct hang_cell *a = &c->hangs[i], *b = thing_called(defaults, a->name);
    return b && a->is_late_known == b->is_late_known && a->late == b->late && a->rests == b->rests && a->rest == b->rest && fabs(a->mean - b->mean) < SAME_HANGING && fabs(a->most - b->most) < SAME_HANGING;
}

const struct column *same_dancer(const struct cast *cast, int dancer, int outfit, const struct cast *other, const struct flow_matrix *that)
{
    for (int i = 0; i < other->text->dancer_count; i++)
        if (!strcmp(cast->text->dancers[dancer].name, other->text->dancers[i].name)) return that->columns[i][outfit].is_there ? &that->columns[i][outfit] : NULL;
    return NULL;
}

bool is_told(const struct cast *cast, const struct flow_matrix *m, int dancer, int outfit)
{
    const struct column *c = &m->columns[dancer][outfit];
    return dancer < cast->text->dancer_count && c->is_there && (outfit == OUTFIT_DEFAULT || !same_body(c, &m->columns[dancer][OUTFIT_DEFAULT]));
}
void name_her(const struct cast *cast, int dancer, int outfit, char name[HER_NAME_ROOM])
{
    sprintf_s(name, HER_NAME_ROOM, "%s%s", cast->text->dancers[dancer].name, outfit == OUTFIT_MOONLIT ? ", Moonlit" : "");
}

const char *side_of(int part, int side) { return part < PART_ARMS ? "" : side == LEFT ? " l" : " r"; }
