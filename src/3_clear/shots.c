/* shots.c: a dancer's body, chest and arms in each frame of a section, one shot for each frame: how deep an arm is in her as she is drawn, clothes and all.
 * In:     a dancer in one outfit, her own clips, and some frames of her dance
 * Out:    where the points of her body and arms are, which of the arms' are in her and where the way out is; and her chest and arms laid on her dance again
 * Test:   tests/3_clear/test_chest.c */
#include "shots.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const double NEAR_ENOUGH = 0.07;                      /* m; further from her surface nothing is taken for in her */
enum { RUN_IN = 90 };                                        /* frames before; after them nothing is left of how the lagging began */
enum { EDGE = 12 };                                          /* frames in which the section goes over into what is there, as in carrying over */

/* ---- What of her it is ---- */

static bool ends_in(const char *name, const char *end)
{
    size_t a = strlen(name), b = strlen(end);
    return a >= b && !strcmp(name + a - b, end);
}
static bool moves_torso(const char *bone) { return strstr(bone, "_Chest") || strstr(bone, "Spine") || ends_in(bone, "Neck") || strstr(bone, "_Pelvis") || ends_in(bone, "Pelvis"); }
static bool moves_chest(const char *bone) { return strstr(bone, "_Chest_Cj_") != NULL; }
static bool moves_left(const char *bone) { return moves_chest(bone) && strstr(bone, "_L_"); }
static bool moves_right(const char *bone) { return moves_chest(bone) && strstr(bone, "_R_"); }
static bool moves_upper(const char *bone) { return ends_in(bone, "UpperArm") || strstr(bone, "_UpArm"); }
static bool moves_arm(const char *bone)
{
    static const char *const ON_BODY[] = { "UpperArm", "Forearm", "Hand", "Finger" }, *const HANGS_ON_IT[] = { "_UpArm", "_ForeArm", "_Forearm", "_Elbow" };
    const char *name = name_on_body(bone);
    for (int i = 0; i < _countof(ON_BODY); i++) {
        if (name && strlen(name) > 2 && !strncmp(name + 2, ON_BODY[i], strlen(ON_BODY[i]))) return true;    /* behind L or R */
        const char *at = strstr(bone, HANGS_ON_IT[i]);
        if (at && at - bone >= 2 && at[-2] == '_' && (at[-1] == 'L' || at[-1] == 'R')) return true;
    }
    return false;
}

struct vec bone_in(const struct pose *pose, int bone) { const struct matrix *m = &pose->places[bone]; return (struct vec){ m->row[0][3], m->row[1][3], m->row[2][3] }; }

static int bone_called(const struct character *her, const char *name)
{
    for (uint32_t i = 0; i < her->bone_count; i++) { const char *is = name_on_body(her->bones[i].name); if (is && !strcmp(is, name)) return (int)i; }
    return -1;
}

/* Which way she looks as she was built: from her feet to her toes. */
static bool find_ways(struct shots *s)
{
    static const struct clip NOTHING_MOVES = { .rate = 1, .length = 1 };
    static const char *const FEET[SIDES] = { "L Foot", "R Foot" }, *const TOES[SIDES] = { "L Toe0", "R Toe0" };
    struct pose built;
    struct vec ahead = { 0 };
    if (!pose_create(s->her, &built)) stop_for_memory();
    pose_take(s->her, &NOTHING_MOVES, 0, &built);
    pose_place(s->her, (struct spot){ 0 }, &built);
    bool whole = true;
    for (int side = 0; side < SIDES; side++) {
        int foot = bone_called(s->her, FEET[side]), toe = bone_called(s->her, TOES[side]);
        if (foot < 0 || toe < 0) { whole = false; break; }
        ahead = plus(ahead, minus(bone_in(&built, toe), bone_in(&built, foot)));
    }
    ahead.y = 0;
    ahead = unit_vec(ahead);
    struct quat sees = back(worn_round(s->her, &built, s->spine));
    s->ahead = turn_vec(sees, ahead);
    s->aside = turn_vec(sees, across(UPWARDS, ahead));
    s->up = turn_vec(sees, UPWARDS);
    for (int side = 0; side < SIDES; side++) s->inwards[side] = times(s->up, inner(s->chests[side].base, s->aside) < 0 ? 1 : -1);
    pose_free(&built);
    return whole;
}

static void choose_points(struct shots *s)
{
    static const double WHOLLY = 0.98, SAME = 1e-5;          /* of 1: an arm's point goes with nothing else; m: points of different parts at one place are one */
    drawn_body_choose(s->her, moves_torso, &s->body);
    skin_choose_carried(s->her, moves_arm, WHOLLY, &s->arms, NULL);
    skin_one_of_each(s->her, SAME, &s->arms);
    int points = s->body.skin.count;
    s->of_chest = room_for(s->body.count, sizeof *s->of_chest);
    s->by_side = room_for(points, sizeof *s->by_side);
    s->loose = room_for(points, sizeof *s->loose);
    s->is_upper = room_for(s->arms.count, sizeof *s->is_upper);
    for (int i = 0; i < points; i++) {
        s->by_side[i][LEFT] = point_carried(s->her, &s->body.skin, i, moves_left);
        s->by_side[i][RIGHT] = point_carried(s->her, &s->body.skin, i, moves_right);
        bool goes = false;                                   /* with the bones that the four hang on too */
        for (int k = 0; k < 4 && !goes; k++) {
            int bone = (int)s->body.skin.joints[s->body.skin.points[i].joints[k]].bone;
            while (s->body.skin.points[i].weights[k] > 0 && bone >= 0 && !goes) { goes = bone == s->chests[LEFT].parent || bone == s->chests[RIGHT].parent; bone = s->her->bones[bone].parent; }
        }
        if (goes) s->loose[s->loose_count++] = i;
    }
    for (int t = 0; t < s->body.count; t++) for (int n = 0; n < 3; n++) for (int side = 0; side < SIDES; side++) s->of_chest[t] += s->by_side[s->body.corners[t][n]][side] / 3;
    for (int i = 0; i < s->arms.count; i++) s->is_upper[i] = point_carried(s->her, &s->arms, i, moves_upper) > 0.5;
}

/* ---- One frame ---- */

struct at_work work_begin(const struct shots *s)
{
    return (struct at_work){ look_ahead_begin(&s->body), room_for((size_t)s->body.skin.joint_count + s->arms.joint_count, sizeof(struct matrix)), room_for(s->her->bone_count, sizeof(bool)),
                             room_for(s->arms.count, sizeof(struct within)) };
}
void work_end(struct at_work *k)
{
    look_ahead_end(k->look);
    free(k->moved);
    free(k->marked);
    free(k->found);
}

void shot_place_again(const struct shots *s, struct shot *shot, struct at_work *k, int first)    /* first: of the bones that are marked */
{
    pose_place_moved(s->her, (struct spot){ 0 }, (uint32_t)first, k->marked, &shot->pose);
    memset(k->marked, 0, s->her->bone_count * sizeof *k->marked);
}

void shot_set_chest(const struct shots *s, struct shot *shot, struct at_work *k)
{
    for (int side = 0; side < SIDES; side++) {
        chest_set(&s->chests[side], shot->lag[side], s->inwards[side], &shot->giving[side], &shot->pose);
        k->marked[s->chests[side].parent] = true;
    }
    shot_place_again(s, shot, k, min(s->chests[LEFT].parent, s->chests[RIGHT].parent));
    skin_place_these(&s->body.skin, shot->pose.places, s->loose, s->loose_count, k->moved, shot->body);
}

struct ahead_of shot_seen(const struct shots *s, const struct pose *pose)
{
    struct quat spine = worn_round(s->her, pose, s->spine);
    return (struct ahead_of){ bone_in(pose, s->spine), turn_vec(spine, s->aside), turn_vec(spine, s->up), turn_vec(spine, s->ahead) };
}

/* All points of her arms that are in her. */
int shot_find_within(const struct shots *s, const struct shot *shot, const struct ahead_of *of, struct at_work *k)
{
    static const double ON_IT = 1e-5;                        /* m; there it has no way out */
    int count = 0;
    look_ahead_from(k->look, shot->body, of);
    for (int i = 0; i < s->arms.count; i++) {
        struct within p = { point_is_of(&s->arms.points[i], LEFT) ? LEFT : RIGHT, i, { shot->arms[i].x, shot->arms[i].y, shot->arms[i].z } };
        if (look_ahead_is_in(k->look, p.place) && drawn_body_nearest(&s->body, shot->body, p.place, NEAR_ENOUGH, &p.near_by) && p.near_by.far >= ON_IT) k->found[count++] = p;
    }
    return count;
}
/* ---- From her dance and back into it ---- */

static struct quat quat_of(struct turn t) { return unit_quat((struct quat){ t.x, t.y, t.z, t.w }); }

static void take_shots(struct shots *s)
{
    int first = s->first;
    const struct clip *clip = &s->w->tracks.dance->clip;
    int f, from = max(first - RUN_IN, 0), all = min(first + s->count + 1, (int)clip->frames) - from;
    struct hung *hung[SIDES];
    struct lag *lags = room_for(all, sizeof *lags);
    for (int side = 0; side < SIDES; side++) hung[side] = room_for(all, sizeof *hung[side]);
#pragma omp parallel
    {
        struct at_work k = work_begin(s);
        struct pose pose;
        if (!pose_create(s->her, &pose)) stop_for_memory();
#pragma omp for schedule(static)
        for (f = 0; f < all; f++) {
            pose_take(s->her, clip, (from + f) / (double)clip->rate, &pose);
            pose_place(s->her, (struct spot){ 0 }, &pose);
            for (int side = 0; side < SIDES; side++) {
                const struct chest *c = &s->chests[side];
                struct quat round = worn_round(s->her, &pose, c->hangs_on);
                hung[side][f] = (struct hung){ plus(bone_in(&pose, c->hangs_on), turn_vec(round, c->base)), unit_quat(both(round, c->base_turn)) };
            }
        }
        pose_free(&pose);
#pragma omp for schedule(static)
        for (f = 0; f < s->count; f++) {
            struct shot *shot = &s->of[f];
            if (!pose_create(s->her, &shot->pose)) stop_for_memory();
            shot->body = room_for(s->body.skin.count, sizeof *shot->body);
            shot->arms = room_for(s->arms.count, sizeof *shot->arms);
            pose_take(s->her, clip, (first + f) / (double)clip->rate, &shot->pose);
            pose_place(s->her, (struct spot){ 0 }, &shot->pose);
            skin_place(&s->body.skin, shot->pose.places, k.moved, shot->body);
            skin_place(&s->arms, shot->pose.places, k.moved, shot->arms);
            for (int side = 0; side < SIDES; side++) for (int i = 0; i < ARM_PARTS; i++)
                shot->arm_was[side][i] = s->arm_bones[side][i] < 0 ? NO_TURN : quat_of(shot->pose.placed[s->arm_bones[side][i]].turn);
        }
        work_end(&k);
    }
    for (int side = 0; side < SIDES; side++) {
        chest_lags(&s->chests[side], hung[side], all, clip->rate, lags);
        for (f = 0; f < s->count; f++) s->of[f].lag[side] = lags[first - from + f];
        free(hung[side]);
    }
    free(lags);
}

static void lay_place(float *keys, int frame, struct vector place, double share)
{
    float *key = keys ? keys + (size_t)frame * 3 : NULL;
    for (int axis = 0; key && axis < 3; axis++) key[axis] = (float)(key[axis] + ((&place.x)[axis] - (double)key[axis]) * share);
}
static void lay_turn(float *keys, int frame, struct turn turn, double share)
{
    if (!keys) return;
    float *key = keys + (size_t)frame * 4;
    struct quat was = { key[0], key[1], key[2], key[3] }, q = near_to(share < 1 ? mix_quats(was, quat_of(turn), share) : quat_of(turn), was);
    key[0] = (float)q.x, key[1] = (float)q.y, key[2] = (float)q.z, key[3] = (float)q.w;
}

void shots_lay_on_dance(struct shots *s, double *goes_out[SIDES])
{
    int first = s->first;
    struct tracks *t = &s->w->tracks;
    int last = (int)t->dance->clip.frames - 1;
    for (int side = 0; side < SIDES; side++) {
        const struct chest *c = &s->chests[side];
        float *arm[ARM_PARTS], *parent = tracks_keys(t, c->parent, TRACK_TURN), *place[CHEST_BONES], *turn[CHEST_BONES];
        for (int i = 0; i < ARM_PARTS; i++) arm[i] = s->elbow_can[side] ? tracks_keys(t, s->arm_bones[side][i], TRACK_TURN) : NULL;
        for (int k = 0; k < CHEST_BONES; k++) { place[k] = tracks_keys(t, c->bones[k], TRACK_POSITION); turn[k] = tracks_keys(t, c->bones[k], TRACK_TURN); }
        for (int f = 0; f < s->count; f++) {
            const struct placement *placed = s->of[f].pose.placed;
            int from_first = first ? f + 1 : EDGE + 1, from_last = first + s->count - 1 == last ? EDGE + 1 : s->count - f;
            double share = eased(min(from_first, from_last) / (EDGE + 1.0));
            lay_turn(parent, first + f, placed[c->parent].turn, share);
            for (int k = 0; k < CHEST_BONES; k++) { lay_place(place[k], first + f, placed[c->bones[k]].position, share); lay_turn(turn[k], first + f, placed[c->bones[k]].turn, share); }
            for (int i = 0; i < ARM_PARTS && goes_out[side][f] >= 1e-5; i++) if (s->arm_bones[side][i] >= 0) lay_turn(arm[i], first + f, placed[s->arm_bones[side][i]].turn, share);
        }
    }
}

/* How far she gives way is another matter in each outfit, so it needs these of its own. How the four are turned goes by how they lag behind alone, and that may be borrowed. */
static bool has_keys(struct tracks *t, const struct chest *c)
{
    bool all = tracks_keys(t, c->parent, TRACK_TURN) != NULL;
    for (int k = 0; k < CHEST_BONES; k++) all = all && tracks_keys(t, c->bones[k], TRACK_POSITION);
    return all;
}

bool shots_begin(struct shots *s, struct worn *w, const struct own_clips *own, int first, int count, char why[REASON_ROOM])
{
    *s = (struct shots){ .w = w, .her = w->her, .first = w->first + first, .count = count };
    for (int side = 0; side < SIDES; side++) {
        if (!chest_learn(w->her, own, w->tracks.dance->clip.frames, side, &s->chests[side])) return refuse(why, "she has no bones for her chest to go along, or none of her clips moves them.");
        if (!has_keys(&w->tracks, &s->chests[side])) return refuse(why, "her dance has no movement of its own for the bones of her chest.");
        const struct arm_bones *b = &w->arms[side];
        const int bones[ARM_PARTS] = { b->upper, b->hand, b->wrist[0], b->wrist[1] };
        memcpy(s->arm_bones[side], bones, sizeof bones);
        s->elbow_can[side] = tracks_keys(&w->tracks, b->upper, TRACK_TURN) && tracks_keys(&w->tracks, b->hand, TRACK_TURN);
    }
    s->spine = s->chests[LEFT].hangs_on;
    if (s->chests[RIGHT].hangs_on != s->spine || !find_ways(s)) return refuse(why, "both sides of her chest have to hang on one bone, and she needs feet and toes, by which it is seen where ahead is.");
    choose_points(s);
    s->of = room_for(count, sizeof *s->of);
    take_shots(s);
    return true;
}

void shots_end(struct shots *s)
{
    for (int f = 0; f < s->count; f++) { pose_free(&s->of[f].pose); free(s->of[f].body); free(s->of[f].arms); }
    free(s->of);
    drawn_body_free(&s->body);
    skin_free(&s->arms);
    free(s->of_chest);
    free(s->by_side);
    free(s->loose);
    free(s->is_upper);
}
