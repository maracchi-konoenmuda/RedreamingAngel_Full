/* skeleton.c: somebody's bones in doubles: on which each hangs and how it was built, by names that are the same for everybody.
 * In:     a character
 * Out:    her bones; and where they are in a frame of a movement
 * Test:   tests/2_carry/test_carry.c */
#include "skeleton.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *const NAMES[OF_ONE_SIDE] = { OF_ALL, "Pelvis", "Spine", "Spine1", "Spine2", "Neck", "Head", "Thigh", "Calf", "Foot", "Toe0", "Clavicle", "UpperArm", "Forearm",
                                                "Hand", "Finger2", "Finger21", "Skn_%c_Eye" };

double leg_long(const struct skeleton *s, int side) { return long_is(s->place[s->is[on_side(CALF, side)]]) + long_is(s->place[s->is[on_side(FOOT, side)]]); }

int skeleton_find(const struct skeleton *s, const char *name)
{
    for (int i = 0; i < s->count; i++) if (!strcmp(s->names[i], name)) return i;
    return -1;
}

/* What hangs on somebody's body is called Skn_L_Eye with one and Skn_Abc_L_Eye with another. */
static void name_it(const char *bone, const struct skeleton *like, char name[NAME_ROOM])
{
    const char *body = name_on_body(bone), *mark = strchr(bone, '_'), *rest = mark ? strchr(mark + 1, '_') : NULL;
    strcpy_s(name, NAME_ROOM, carries_all_of_her(bone) ? OF_ALL : body ? body : bone);
    if (body || !like || !rest || skeleton_find(like, name) >= 0) return;
    char without_mark[NAME_ROOM];
    sprintf_s(without_mark, NAME_ROOM, "%.*s%s", (int)(mark - bone), bone, rest);
    if (skeleton_find(like, without_mark) >= 0) strcpy_s(name, NAME_ROOM, without_mark);
}

static bool find_parts(struct skeleton *s, char *why)
{
    for (int part = 0; part < PARTS_OF_BODY; part++) {
        bool right = part >= OF_ONE_SIDE;
        const char *of = NAMES[right ? part - OF_ONE_SIDE + THIGH : part];
        char name[NAME_ROOM];
        if (part < THIGH) strcpy_s(name, NAME_ROOM, of);
        else if (strchr(of, '%')) sprintf_s(name, NAME_ROOM, of, right ? 'R' : 'L');
        else sprintf_s(name, NAME_ROOM, "%c %s", right ? 'R' : 'L', of);
        if ((s->is[part] = skeleton_find(s, name)) < 0) return refuse(why, "it has no bone \"%s\".", name);
    }
    return true;
}

static void find_needed(struct skeleton *s)
{
    bool *is_needed = room_for(s->count, sizeof *is_needed);
    for (int part = 0; part < PARTS_OF_BODY; part++) for (int i = s->is[part]; i >= 0; i = s->parent[i]) is_needed[i] = true;
    s->needed = room_for(s->count, sizeof *s->needed);
    s->nth = room_for(s->count, sizeof *s->nth);
    s->on = room_for(s->count, sizeof *s->on);
    for (int i = 0; i < s->count; i++) {
        s->nth[i] = is_needed[i] ? s->needed_count : -1;
        if (!is_needed[i]) continue;
        s->on[s->needed_count] = s->parent[i] < 0 ? -1 : s->nth[s->parent[i]];
        s->needed[s->needed_count++] = i;
    }
    free(is_needed);
}

bool skeleton_open(const struct character *c, const struct skeleton *like, struct skeleton *s, char why[REASON_ROOM])
{
    int count = (int)c->bone_count;
    *s = (struct skeleton){ .count = count, .names = room_for(count, sizeof *s->names), .parent = room_for(count, sizeof *s->parent), .place = room_for(count, sizeof *s->place),
                            .at = room_for(count, sizeof *s->at), .turn = room_for(count, sizeof *s->turn), .round = room_for(count, sizeof *s->round) };
    for (int i = 0; i < count; i++) {
        const struct file_bone *b = &c->bones[i];
        int parent = s->parent[i] = b->parent;
        name_it(b->name, like, s->names[i]);
        s->place[i] = (struct vec){ b->built.position.x, b->built.position.y, b->built.position.z };
        s->turn[i] = unit_quat((struct quat){ b->built.turn.x, b->built.turn.y, b->built.turn.z, b->built.turn.w });
        s->at[i] = parent < 0 ? s->place[i] : plus(s->at[parent], turn_vec(s->round[parent], s->place[i]));
        s->round[i] = parent < 0 ? s->turn[i] : unit_quat(both(s->round[parent], s->turn[i]));
    }
    if (!find_parts(s, why)) { skeleton_free(s); return false; }
    find_needed(s);
    for (int side = 0; side < SIDES; side++) s->leg += leg_long(s, side) / SIDES;
    return true;
}

void skeleton_free(struct skeleton *s)
{
    free(s->names);
    free(s->parent);
    free(s->place);
    free(s->at);
    free(s->turn);
    free(s->round);
    free(s->needed);
    free(s->nth);
    free(s->on);
    *s = (struct skeleton){ 0 };
}

void moves_begin(struct moves *m, const struct skeleton *s, int frames)
{
    *m = (struct moves){ frames, s->count, room_for(s->count, sizeof *m->places), room_for(s->count, sizeof *m->turns) };
}

struct vec *moves_place(struct moves *m, const struct skeleton *s, int bone)
{
    if (!m->places[bone]) {
        m->places[bone] = room_for(m->frames, sizeof **m->places);
        for (int f = 0; f < m->frames; f++) m->places[bone][f] = s->place[bone];
    }
    return m->places[bone];
}

struct quat *moves_turn(struct moves *m, const struct skeleton *s, int bone)
{
    if (!m->turns[bone]) {
        m->turns[bone] = room_for(m->frames, sizeof **m->turns);
        for (int f = 0; f < m->frames; f++) m->turns[bone][f] = s->turn[bone];
    }
    return m->turns[bone];
}

void moves_free(struct moves *m)
{
    for (int i = 0; i < m->bones; i++) { free(m->places[i]); free(m->turns[i]); }
    free(m->places);
    free(m->turns);
    *m = (struct moves){ 0 };
}

struct vec place_of(const struct skeleton *s, const struct moves *m, int bone, int f) { return m->places[bone] ? m->places[bone][f] : s->place[bone]; }
struct quat turn_in(const struct skeleton *s, const struct moves *m, int bone, int f) { return m->turns[bone] ? m->turns[bone][f] : s->turn[bone]; }

static void follow_one(const struct skeleton *s, int i, struct vec place, struct quat turn, struct vec *at, struct quat *round)
{
    int parent = s->parent[i];
    at[i] = parent < 0 ? place : plus(at[parent], turn_vec(round[parent], place));
    round[i] = parent < 0 ? turn : unit_quat(both(round[parent], turn));
}

void skeleton_pose(const struct skeleton *s, const struct moves *m, int f, struct vec *at, struct quat *round)
{
    for (int k = 0; k < s->needed_count; k++) {
        int i = s->needed[k];
        follow_one(s, i, place_of(s, m, i, f), turn_in(s, m, i, f), at, round);
    }
}

void skeleton_follow(const struct skeleton *s, const struct vec *places, const struct quat *turns, struct vec *at, struct quat *round)
{
    for (int k = 0; k < s->needed_count; k++) follow_one(s, s->needed[k], places[s->needed[k]], turns[s->needed[k]], at, round);
}
