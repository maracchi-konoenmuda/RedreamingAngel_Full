/* body.c: a dancer in one outfit as the changes see her: which bone belongs to which part of her, and how all of them go in some frames.
 * In:     her character and her dance in that outfit
 * Out:    her bones by part; their places and turns in doubles, frame by frame; poses, and which way she faces
 * Test:   tests/2_change/test_change.c */
#include "body.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

/* ---- Her bones ---- */

static void find_parts(struct body *b)
{
    static const struct { int bone; enum changed_part part; } BEGINS[] = {
        { HIPS, CHANGES_HIPS }, { SPINE, CHANGES_CHEST }, { NECK, CHANGES_HEAD }, { CLAVICLE, CHANGES_LEFT_ARM }, { THIGH, CHANGES_LEFT_LEG }, { HAND, CHANGES_LEFT_HAND }, { FOOT, CHANGES_LEFT_FOOT },
    };
    const struct skeleton *s = &b->s;
    b->part = room_for(s->count, sizeof *b->part);
    for (int i = 0; i < s->count; i++) {             /* a parent before its children */
        b->part[i] = s->parent[i] < 0 ? OF_NO_PART : b->part[s->parent[i]];
        for (int k = 0; k < _countof(BEGINS); k++) for (int side = 0; side < (BEGINS[k].bone < THIGH ? 1 : SIDES); side++)
            if (i == s->is[BEGINS[k].bone < THIGH ? BEGINS[k].bone : on_side(BEGINS[k].bone, side)]) b->part[i] = BEGINS[k].part + side;
    }
}

/* L Hand is R Hand on the other side, and Skn_L_Eye is Skn_R_Eye. */
static bool name_beside(const char *name, char other[NAME_ROOM])
{
    strcpy_s(other, NAME_ROOM, name);
    char *side = NULL;
    if (!strncmp(name, "L ", 2) || !strncmp(name, "R ", 2)) side = other;
    else if ((side = strstr(other, "_L_")) != NULL || (side = strstr(other, "_R_")) != NULL) side++;
    if (side) *side = *side == 'L' ? 'R' : 'L';
    return side != NULL;
}
static void find_partners(struct body *b)
{
    static const double ALIKE = 0.01;                /* m; both sides of a body are built alike to a tenth of that, and hair and what she wears often is not */
    const struct skeleton *s = &b->s;
    b->partner = room_for(s->count, sizeof *b->partner);
    for (int i = 0; i < s->count; i++) {
        char other[NAME_ROOM];
        int k = name_beside(s->names[i], other) ? skeleton_find(s, other) : i;
        struct vec there = k < 0 ? s->at[i] : (struct vec){ -s->at[k].x, s->at[k].y, s->at[k].z };
        b->partner[i] = k < 0 || long_is(minus(there, s->at[i])) > ALIKE ? -1 : k;
    }
}

bool body_open(struct body *b, const struct character *her, const struct clip *clip, const struct skeleton *like, char why[REASON_ROOM])
{
    *b = (struct body){ .her = her, .clip = clip };
    if (!skeleton_open(her, like, &b->s, why)) return false;
    find_parts(b);
    find_partners(b);
    return true;
}

void body_close(struct body *b)
{
    skeleton_free(&b->s);
    free(b->part);
    free(b->partner);
    *b = (struct body){ 0 };
}

int body_finger(const char *name, int side)
{
    static const char *const FINGERS[SIDES] = { "L Finger", "R Finger" };
    size_t length = strlen(FINGERS[side]);
    int nth = strncmp(name, FINGERS[side], length) ? -1 : name[length] - '0';
    return nth >= 0 && nth < 5 ? nth : -1;
}

/* ---- How they go ---- */

void body_take(const struct body *b, int first, int count, struct moves *m)
{
    moves_begin(m, &b->s, count);
    for (uint32_t i = 0; i < b->clip->track_count; i++) {
        const struct track *t = &b->clip->tracks[i];
        struct vec *place = t->head.moves == TRACK_POSITION ? moves_place(m, &b->s, (int)t->head.target) : NULL;
        struct quat *turn = t->head.moves == TRACK_TURN ? moves_turn(m, &b->s, (int)t->head.target) : NULL;
        for (int f = 0; (place || turn) && f < count; f++) {
            int at = t->head.keys == 1 ? 0 : max(0, min(first + f, (int)b->clip->frames - 1));
            const float *k = t->keys + (size_t)at * track_numbers(t->head.moves);
            if (place) place[f] = (struct vec){ k[0], k[1], k[2] };
            else turn[f] = unit_quat((struct quat){ k[0], k[1], k[2], k[3] });
        }
    }
}

void moves_copy(const struct moves *from, int first, int count, struct moves *to)
{
    *to = (struct moves){ count, from->bones, room_for(from->bones, sizeof *to->places), room_for(from->bones, sizeof *to->turns) };
    for (int i = 0; i < from->bones; i++) {
        if (from->places[i]) memcpy(to->places[i] = room_for(count, sizeof **to->places), from->places[i] + first, count * sizeof **to->places);
        if (from->turns[i]) memcpy(to->turns[i] = room_for(count, sizeof **to->turns), from->turns[i] + first, count * sizeof **to->turns);
    }
}

/* ---- A pose ---- */

void body_put_place(struct posed *p, int bone, struct vec at)
{
    int on = p->s->parent[bone];
    p->place[bone] = on < 0 ? at : turn_vec(back(p->round[on]), minus(at, p->at[on]));
}

void body_turn(struct posed *p, int bone, struct quat by)
{
    int on = p->s->parent[bone];
    struct quat round = unit_quat(both(by, p->round[bone]));
    p->turn[bone] = on < 0 ? round : unit_quat(both(back(p->round[on]), round));
    posed_follow(p);
}

void body_store(const struct posed *p, int bone, struct moves *m, int f)
{
    if (m->places[bone]) m->places[bone][f] = p->place[bone];
    if (m->turns[bone]) m->turns[bone][f] = p->turn[bone];
}

double body_faces(const struct skeleton *s, struct quat round, int bone)
{
    struct vec ahead = turn_vec(both(round, back(s->round[bone])), (struct vec){ 0, 0, 1 });
    return atan2(ahead.x, ahead.z);
}

struct quat body_share(struct quat by, double share)
{
    struct vec about = { by.x, by.y, by.z };
    double sine = long_is(about), half = atan2(sine, by.w);
    if (sine < 1e-9) return NO_TURN;
    about = times(about, sin(half * share) / sine);
    return (struct quat){ about.x, about.y, about.z, cos(half * share) };
}
