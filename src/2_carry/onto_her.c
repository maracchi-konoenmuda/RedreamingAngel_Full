/* onto_her.c: step 3: the movement goes from the stored skeleton onto a dancer's own bones.
 * In:     the movement on the stored skeleton; her bones, and how she stands in the game
 * Out:    how her bones go: steps as long as her legs make them, feet on the floor, hands that meet or are at her face as they are there, wrists that do not go round
 * Test:   tests/2_carry/test_carry.c */
#include "onto_her.h"
#include "bend.h"
#include "heel.h"
#include "memory.h"
#include "wrists.h"
#include <stdlib.h>
#include <string.h>

static const double AS_LARGE = 0.01;                             /* of her size; whoever is so nearly as large counts as large as that */
static const double LIKE_PLACE = 0.08, LIKE_TURN = 25;           /* m, degrees; a small bone built more differently than that is another */
static const double FOOT_DOWN = 0.02, FOOT_UP = 0.12;            /* m; a sole so low is put where it is there, and one so high is left */
static const double LIES = 0.016, LIFTED = 0.032;                /* m; a foot no higher than the first lies flat, and one higher than the second does not */
static const double RESTS = 0.1, RISES = 0.35;                   /* m/s; the same of how fast it goes up or down */
static const double ON_TIP = 6;                                  /* degrees past what the heel has room for: from there on a shoe stands on its tip, and its toes do not lie on the floor */
enum { DOWN_EVENED = 3, LOWER_WIDE = 5, WHOLLY_DOWN = 6 };       /* frames, frames; and the power that has only a foot that is wholly down count for the hips */
static const double HANDS_MET = 0.15, HANDS_APART = 0.35;        /* m, between the wrists */
static const double AT_FACE = 0.11, OFF_FACE = 0.24;             /* m, from the knuckles to between the eyes */
enum { BEFORE = 150, AFTER = 20 };                               /* frames; a stretch stands still for so long before and after, and is evened out over that */

/* ---- What stays the same in all frames ---- */

static double bone_long(const struct skeleton *s, int part, int side) { return long_is(s->place[s->is[on_side(part, side)]]); }
static double palm(const struct skeleton *s) { return bone_long(s, FINGER, LEFT) + bone_long(s, KNUCKLE, LEFT); }
static double ankle_over_ball(const struct skeleton *s, int side) { return fabs(s->place[s->is[on_side(TOE, side)]].x); }    /* so a foot lies in every figure */

static bool of_body(const struct skeleton *s, int bone) { return strncmp(s->names[bone], "Skn_", 4) != 0; }

static bool goes_in(const struct clip *present, int bone, uint32_t moves)
{
    for (uint32_t i = 0; i < present->track_count; i++) if ((int)present->tracks[i].head.target == bone && present->tracks[i].head.moves == moves) return present->tracks[i].head.keys > 1;
    return false;
}

/* As many frames as asked for, with those in which it stands still before and after. */
static void take_window(const struct onto *o, const struct movement *movement, struct frames of, struct moves *m)
{
    struct moves cut;
    int count = of.last - of.first + 1;
    movement_take(movement, o->from, of.first, count, &cut);
    moves_begin(m, o->from, BEFORE + count + AFTER);
    for (int i = 0; i < o->from->count; i++) {
        if (!cut.places[i]) continue;
        struct vec *place = moves_place(m, o->from, i);
        struct quat *turn = moves_turn(m, o->from, i);
        for (int f = 0; f < m->frames; f++) { int at = max(0, min(f - BEFORE, count - 1)); place[f] = cut.places[i][at]; turn[f] = cut.turns[i][at]; }
    }
    moves_free(&cut);
}

static void find_same(struct onto *o, const struct clip *present, const struct movement *movement)
{
    const struct skeleton *from = o->from, *to = o->to;
    o->same = room_for(to->count, sizeof *o->same);
    for (int i = 0; i < to->count; i++) o->same[i] = -1;
    for (int part = 0; part < PARTS_OF_BODY; part++) o->same[to->is[part]] = from->is[part];
    for (int i = 0; i < to->count; i++) {
        int j = skeleton_find(from, to->names[i]), parent = to->parent[i];
        if (o->same[i] >= 0 || j < 0 || movement->bones[j] < 0 || of_body(to, i) || parent < 0 || o->same[parent] != from->parent[j]) continue;
        double apart = 2 * acos(limit(fabs(alike(from->turn[j], to->turn[i])), 0, 1)) * DEGREES;
        if (long_is(minus(from->place[j], to->place[i])) < LIKE_PLACE && apart < LIKE_TURN && (goes_in(present, i, TRACK_POSITION) || goes_in(present, i, TRACK_TURN))) o->same[i] = j;
    }
    for (int side = 0; side < SIDES; side++) for (int k = 0; k < PARTS_OF_WRIST; k++) {
        o->wrists[side][k] = wrist_part(to, side, k);
        if (o->wrists[side][k] >= 0 && o->same[o->wrists[side][k]] < 0) o->wrists[side][k] = -1;
    }
}

/* Which way is up as the toes see it when the foot is flat on the floor: the mean of all frames in which it is, those of standing still among them. The stored figure's are bent up even so. */
static void find_flat(struct onto *o, const struct movement *movement, struct frames as_flat)
{
    struct moves m;
    struct posed they;
    struct vec sums[SIDES] = { 0 };
    take_window(o, movement, as_flat, &m);
    posed_begin(&they, o->from);
    for (int f = 0; f < m.frames; f++) {
        posed_take(&they, &m, f);
        for (int side = 0; side < SIDES; side++) {
            int foot = o->from->is[on_side(FOOT, side)], ball = o->from->is[on_side(TOE, side)];
            if (they.at[ball].y < o->theirs[side].high + LIES && they.at[foot].y - they.at[ball].y < ankle_over_ball(o->from, side) + LIES)
                sums[side] = plus(sums[side], turn_vec(back(they.round[ball]), UPWARDS));
        }
    }
    for (int side = 0; side < SIDES; side++) o->flat[side] = long_is(sums[side]) > 0 ? unit_vec(sums[side]) : o->theirs[side].up;
    posed_end(&they);
    moves_free(&m);
}

void onto_begin(struct onto *o, const struct stored *stored, const struct on_stage *who, const struct clip *present, const struct movement *movement, struct frames as_flat)
{
    const struct skeleton *from = &stored->skeleton, *to = &who->skeleton;
    struct posed they, she;
    *o = (struct onto){ .from = from, .to = to, .larger_hands = palm(to) / palm(from) };
    find_same(o, present, movement);
    posed_begin(&they, from);
    posed_begin(&she, to);
    posed_take(&they, &stored->clips[0], 0);
    posed_take(&she, &who->stands, 0);
    for (int side = 0; side < SIDES; side++) {
        int their = from->is[on_side(TOE, side)], own = to->is[on_side(TOE, side)];
        o->theirs[side].high = they.at[their].y;
        o->theirs[side].up = turn_vec(back(they.round[their]), UPWARDS);
        o->own[side].high = she.at[own].y;
        o->own[side].up = turn_vec(back(she.round[own]), UPWARDS);
        o->larger += (bone_long(to, CALF, side) + bone_long(to, FOOT, side)) / (bone_long(from, CALF, side) + bone_long(from, FOOT, side)) / SIDES;
    }
    o->as_large = fabs(o->larger - 1) < AS_LARGE;
    for (int side = 0; side < SIDES; side++) {
        double their = o->theirs[side].high + (o->as_large ? 0 : ankle_over_ball(from, side)), own = o->own[side].high + (o->as_large ? 0 : ankle_over_ball(to, side));
        o->higher += (own - their * o->larger) / SIDES;
    }
    if (!o->as_large) {    /* hers are flat as she was built. One foot of hers may have sunk in a little as she stands; the other says how high the ball is */
        double high = fmax(o->own[LEFT].high, o->own[RIGHT].high);
        find_flat(o, movement, as_flat);
        for (int side = 0; side < SIDES; side++) {
            o->own[side].high = high;
            o->own[side].up = turn_vec(back(to->round[to->is[on_side(TOE, side)]]), UPWARDS);
        }
    }
    posed_end(&they);
    posed_end(&she);
}

void onto_end(struct onto *o) { free(o->same); *o = (struct onto){ 0 }; }

/* ---- Rows that go round: the last frame is the first again ---- */

static int on_round(int f, int count) { return ((f % count) + count) % count; }
static void evened(double *row, int frames, int reach)    /* by a bell that ends in 0 */
{
    int count = frames - 1;
    double *was = room_for(frames, sizeof *was);
    memcpy(was, row, frames * sizeof *was);
    for (int f = 0; f < count; f++) {
        double sum = 0;
        for (int k = -reach; k <= reach; k++) sum += was[on_round(f + k, count)] * (1 + cos(k * HALF_ROUND / (reach + 1)));
        row[f] = sum / (2 * reach + 2);
    }
    row[count] = row[0];
    free(was);
}
static void widest(double *row, int frames, int reach)
{
    int count = frames - 1;
    double *was = room_for(frames, sizeof *was);
    memcpy(was, row, frames * sizeof *was);
    for (int f = 0; f < count; f++) for (int k = -reach; k <= reach; k++) row[f] = fmax(row[f], was[on_round(f + k, count)]);
    row[count] = row[0];
    free(was);
}

/* ---- One frame ---- */

/* How much of 1 a foot is flat on the floor, in each frame. */
static double *foot_down(const struct onto *o, const struct moves *m, int side)
{
    struct posed they;
    int n = m->frames, ball = o->from->is[on_side(TOE, side)], foot = o->from->is[on_side(FOOT, side)];
    double *high = room_for(n, sizeof *high), *down = room_for(n, sizeof *down), *tip = room_for(n, sizeof *tip);
    posed_begin(&they, o->from);
    for (int f = 0; f < n; f++) {
        posed_take(&they, m, f);
        high[f] = they.at[ball].y - turn_vec(they.round[ball], o->flat[side]).y * o->theirs[side].high;
        tip[f] = (foot_tipped(both(they.round[foot], back(o->from->round[foot]))) - heel_room(o->from, side)) * DEGREES;
    }
    for (int f = 0; f < n; f++) {
        int at = f < n - 1 ? f : 0;
        double speed = fabs(high[on_round(at + 1, n - 1)] - high[on_round(at - 1, n - 1)]) * FRAMES_A_SECOND / 2;
        down[f] = fades(high[f], LIES, LIFTED) * fades(speed, RESTS, RISES) * fades(tip[f], 0, ON_TIP);
    }
    evened(down, n, DOWN_EVENED);
    posed_end(&they);
    free(high);
    free(tip);
    return down;
}

/* How a small bone goes: as far from how it was built as there. */
static struct quat small_turn(const struct onto *o, int bone, struct quat theirs) { return unit_quat(both(both(theirs, back(o->from->turn[o->same[bone]])), o->to->turn[bone])); }
static struct vec small_place(const struct onto *o, int bone, struct vec theirs) { return plus_times(o->to->place[bone], minus(theirs, o->from->place[o->same[bone]]), o->larger); }

static void turn_like_there(const struct onto *o, const struct posed *they, double lower, struct posed *she)
{
    const struct skeleton *from = o->from, *to = o->to;
    for (int i = 0; i < to->count; i++) { she->place[i] = to->place[i]; she->turn[i] = to->turn[i]; }
    for (int i = 0; i < to->count; i++) {
        int j = o->same[i];
        if (j < 0) continue;
        she->turn[i] = of_body(to, i) ? they->turn[j] : small_turn(o, i, they->turn[j]);    /* the bones of the body lie along themselves on everybody, so they turn alike */
        if (!of_body(to, i) && i != to->is[EYE] && i != to->is[on_side(EYE, RIGHT)]) she->place[i] = small_place(o, i, they->place[j]);
    }
    int hips = to->is[HIPS];
    she->place[hips] = plus_times(times(they->place[from->is[HIPS]], o->larger), UPWARDS, o->higher - lower);
    posed_follow(she);
    for (int side = 0; side < SIDES; side++) {                       /* her shoes may be higher than those of the stored figure */
        int foot = to->is[on_side(FOOT, side)];
        double high = they->at[from->is[on_side(TOE, side)]].y - o->theirs[side].high;
        struct quat was = she->round[foot], held = heel_held(to, side, was, heel_holds(high * o->larger), from);
        struct quat *toes = &she->turn[to->is[on_side(TOE, side)]];
        she->turn[foot] = unit_quat(both(back(she->round[to->parent[foot]]), held));
        *toes = unit_quat(both(both(back(held), was), *toes));       /* they stay as they were in the room */
    }
    for (int side = 0; side < SIDES && !o->as_large; side++) {
        struct quat *toes = &she->turn[to->is[on_side(TOE, side)]];
        *toes = unit_quat(both(*toes, shortest(o->own[side].up, o->flat[side])));
    }
    posed_follow(she);
}

static void turn_in_room(struct posed *p, int bone, struct quat by, double share)
{
    struct quat now = unit_quat(both(mix_quats(NO_TURN, by, share), p->round[bone]));
    p->turn[bone] = unit_quat(both(back(p->round[p->s->parent[bone]]), now));
    posed_follow(p);
}

/* A foot that is flat there is flat here: first the foot itself, then its toes. */
static void lay_foot(const struct onto *o, struct posed *she, int side, double down)
{
    int foot = o->to->is[on_side(FOOT, side)], ball = o->to->is[on_side(TOE, side)];
    if (down <= 0) return;
    struct vec top = turn_vec(she->round[foot], UPWARDS);
    if (top.y > 0) turn_in_room(she, foot, shortest(top, (struct vec){ top.x, 0, top.z }), down);
    turn_in_room(she, ball, shortest(turn_vec(she->round[ball], o->own[side].up), UPWARDS), down);
}

/* Gives back how much the leg is too short for it, in m, if the foot is down. */
static double set_foot(const struct onto *o, const struct posed *they, struct posed *she, int side, double down)
{
    int their = o->from->is[on_side(TOE, side)], ball = o->to->is[on_side(TOE, side)];
    struct limb leg = limb_of(o->to, THIGH, side);
    struct vec sole = plus_times(they->at[their], turn_vec(they->round[their], o->theirs[side].up), -o->theirs[side].high);
    if (!o->as_large) {
        sole.y = they->at[their].y - turn_vec(they->round[their], o->flat[side]).y * o->theirs[side].high;
        lay_foot(o, she, side, down);
        sole.y *= 1 - down;
    }
    struct vec ankle = plus(plus_times(times(sole, o->larger), turn_vec(she->round[ball], o->own[side].up), o->own[side].high), minus(she->at[leg.end], she->at[ball]));
    double goes = fades(sole.y, FOOT_DOWN, FOOT_UP);
    if (goes <= 0) return 0;
    struct vec to = mix_vecs(she->at[leg.end], ankle, goes);
    limb_bend(she, leg, to);
    return long_is(minus(to, she->at[leg.end])) * pow(down, WHOLLY_DOWN);
}

static struct vec between_eyes(const struct posed *p) { return mix_vecs(p->at[p->s->is[EYE]], p->at[p->s->is[on_side(EYE, RIGHT)]], 0.5); }

/* Hands that meet there meet here; and one that is at the face is at the same spot of hers. */
static void set_hands(const struct onto *o, const struct posed *they, struct posed *she)
{
    struct vec theirs[SIDES], hers[SIDES], goal[SIDES];
    for (int side = 0; side < SIDES; side++) { theirs[side] = they->at[o->from->is[on_side(HAND, side)]]; hers[side] = she->at[o->to->is[on_side(HAND, side)]]; }
    double met = fades(long_is(minus(theirs[LEFT], theirs[RIGHT])), HANDS_MET, HANDS_APART);
    struct vec their_middle = mix_vecs(theirs[LEFT], theirs[RIGHT], 0.5), middle = o->as_large ? plus_times(times(their_middle, o->larger), UPWARDS, o->higher) : mix_vecs(hers[LEFT], hers[RIGHT], 0.5);
    for (int side = 0; side < SIDES; side++) goal[side] = plus_times(middle, minus(theirs[side], their_middle), o->larger_hands);
    for (int side = 0; side < SIDES && met > 0; side++) limb_bend(she, limb_of(o->to, UPPER_ARM, side), mix_vecs(hers[side], goal[side], met));

    struct vec their_eyes = between_eyes(they), her_eyes = between_eyes(she);
    double larger_head = long_is(minus(her_eyes, she->at[o->to->is[HEAD]])) / long_is(minus(their_eyes, they->at[o->from->is[HEAD]]));
    for (int side = 0; side < SIDES; side++) {
        struct limb arm = limb_of(o->to, UPPER_ARM, side);
        struct vec off = minus(they->at[o->from->is[on_side(KNUCKLE, side)]], their_eyes);
        double at_face = fades(long_is(off), AT_FACE, OFF_FACE);
        if (at_face <= 0) continue;
        struct vec by = minus(plus_times(her_eyes, off, larger_head), she->at[o->to->is[on_side(KNUCKLE, side)]]);
        limb_bend(she, arm, plus_times(she->at[arm.end], by, at_face));
    }
}

/* ---- A stretch ---- */

static void put_frame(const struct onto *o, const struct posed *she, int f, struct moves *hers)
{
    for (int i = 0; i < o->to->count; i++) if (o->same[i] >= 0) { hers->places[i][f] = she->place[i]; hers->turns[i][f] = she->turn[i]; }
}

void onto_her(const struct onto *o, const struct movement *movement, struct frames of, struct moves *hers)
{
    struct moves window, all;
    struct posed they, she;
    take_window(o, movement, of, &window);
    int n = window.frames;
    double *down[SIDES] = { 0 }, *lower = room_for(n, sizeof *lower), *lacks = room_for(n, sizeof *lacks);
    moves_begin(&all, o->to, n);
    for (int i = 0; i < o->to->count; i++) if (o->same[i] >= 0) { moves_place(&all, o->to, i); moves_turn(&all, o->to, i); }
    posed_begin(&they, o->from);
    posed_begin(&she, o->to);
    for (int side = 0; side < SIDES && !o->as_large; side++) down[side] = foot_down(o, &window, side);

    /* Where a leg is straight and the foot still over the floor her hips have to come down. The first time round says how far. */
    for (int time = o->as_large ? 1 : 0; time < 2; time++) {
        for (int f = 0; f < n; f++) {
            posed_take(&they, &window, f);
            turn_like_there(o, &they, lower[f], &she);
            for (int side = 0; side < SIDES; side++) {
                double lack = set_foot(o, &they, &she, side, o->as_large ? 0 : down[side][f]);
                if (!time) lacks[f] = fmax(lacks[f], lack);
            }
            if (!time) continue;
            set_hands(o, &they, &she);
            put_frame(o, &she, f, &all);
        }
        if (time) break;
        widest(lacks, n, LOWER_WIDE);
        evened(lacks, n, LOWER_WIDE);
        memcpy(lower, lacks, n * sizeof *lower);
    }
    for (int side = 0; side < SIDES; side++) {
        int hand = o->to->is[on_side(HAND, side)];
        struct quat *along[PARTS_OF_WRIST];
        for (int k = 0; k < PARTS_OF_WRIST; k++) along[k] = o->wrists[side][k] < 0 ? NULL : all.turns[o->wrists[side][k]];
        wrist_calm(all.turns[hand], o->to->turn[hand], along, n);
    }

    moves_begin(hers, o->to, of.last - of.first + 1);
    for (int i = 0; i < o->to->count; i++) {
        if (o->same[i] < 0) continue;
        memcpy(moves_place(hers, o->to, i), all.places[i] + BEFORE, hers->frames * sizeof(struct vec));
        memcpy(moves_turn(hers, o->to, i), all.turns[i] + BEFORE, hers->frames * sizeof(struct quat));
    }
    for (int side = 0; side < SIDES; side++) free(down[side]);
    free(lower);
    free(lacks);
    posed_end(&they);
    posed_end(&she);
    moves_free(&window);
    moves_free(&all);
}

static bool hangs_on(const struct skeleton *s, int bone, int on)
{
    while (bone >= 0 && bone != on) bone = s->parent[bone];
    return bone == on;
}

void onto_her_beside(const struct onto *o, const struct beside *beside, int side, const double *share, struct moves *hers)
{
    struct moves there;
    moves_begin(&there, o->from, hers->frames);
    for (int i = 0; i < o->to->count; i++) if (o->same[i] >= 0 && of_body(o->to, i) && hers->turns[i]) memcpy(moves_turn(&there, o->from, o->same[i]), hers->turns[i], hers->frames * sizeof(struct quat));
    beside_follow(beside, o->from, &there);
    for (int i = 0; i < o->to->count; i++) {
        int j = o->same[i];
        if (j < 0 || of_body(o->to, i) || i == o->wrists[side][0] || i == o->wrists[side][1] || !beside_has(beside, j) || !hangs_on(o->to, i, o->to->is[on_side(CLAVICLE, side)])) continue;
        for (int f = 0; f < hers->frames; f++) {
            if (share[f] <= 0) continue;
            hers->places[i][f] = mix_vecs(hers->places[i][f], small_place(o, i, there.places[j][f]), share[f]);
            hers->turns[i][f] = mix_quats(hers->turns[i][f], small_turn(o, i, there.turns[j][f]), share[f]);
        }
    }
    moves_free(&there);
}
