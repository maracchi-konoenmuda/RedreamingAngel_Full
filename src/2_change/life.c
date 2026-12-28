/* life.c: the kind of change that makes a moving hold: breath, small drifts and the eyes, as in a clip in which the game's animators have her stand.
 * In:     a clip of hers that goes round
 * Out:    what she does in that clip beside its middle pose, laid on the pose that she has: hips, back, neck, head, eyes, shoulders and fingers. Her feet stay
 * Test:   tests/2_change/test_change_alive.c */
#include "kinds.h"
#include "memory.h"
#include "warp.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Arms and legs are left out: they follow what carries them, and a hand that touches something goes on doing so. So are hair and clothes, which swing by themselves. */
static bool lives(const struct skeleton *s, int bone)
{
    static const int IN_THE_MIDDLE[] = { HIPS, SPINE, SPINE1, SPINE2, NECK, HEAD }, ON_SIDES[] = { CLAVICLE, EYE };
    for (int k = 0; k < _countof(IN_THE_MIDDLE); k++) if (s->is[IN_THE_MIDDLE[k]] == bone) return true;
    for (int side = 0; side < SIDES; side++) {
        for (int k = 0; k < _countof(ON_SIDES); k++) if (s->is[on_side(ON_SIDES[k], side)] == bone) return true;
        if (body_finger(s->names[bone], side) >= 0) return true;
    }
    return false;
}

static struct quat middle_turn(const struct quat *row, int count)
{
    struct quat sum = row[0];
    for (int f = 1; f < count; f++) { struct quat q = near_to(row[f], row[0]); sum = (struct quat){ sum.x + q.x, sum.y + q.y, sum.z + q.z, sum.w + q.w }; }
    return unit_quat(sum);
}

/* All of the clip with a frame more at both ends, as it goes round there: so no curve through its frames has a kink where the end is the beginning again. */
enum { BEFORE_IT = 1, AROUND_IT = 3 };
static void take_round(const struct body *there, int round, struct moves *all)
{
    struct moves once;
    body_take(there, 0, round, &once);
    moves_begin(all, &there->s, round + AROUND_IT);
    for (int i = 0; i < there->s.count; i++) {
        struct vec *places = once.places[i] ? moves_place(all, &there->s, i) : NULL;
        struct quat *turns = once.turns[i] ? moves_turn(all, &there->s, i) : NULL;
        for (int f = 0; f < round + AROUND_IT; f++) {
            int of = (f - BEFORE_IT + round) % round;
            if (places) places[f] = once.places[i][of];
            if (turns) turns[f] = once.turns[i][of];
        }
    }
    moves_free(&once);
}

/* The hips drift over the floor as she faces, and not as she did in the clip. */
static void drift(struct change *c, const struct skeleton *t, const struct moves *there, const double *moments, int round)
{
    const int hips = c->her->s.is[HIPS], other = t->is[HIPS];
    struct vec middle = { 0 };
    struct posed p, in_clip;
    if (!there->places[other] || !c->to->places[hips]) return;
    for (int f = 0; f < round; f++) middle = plus_times(middle, there->places[other][f], 1.0 / round);
    posed_begin(&p, &c->her->s);
    posed_begin(&in_clip, t);
    posed_take(&in_clip, there, BEFORE_IT);
    double faced = body_faces(t, in_clip.round[other], other);
    for (int f = 0; f < c->count; f++) {
        posed_take(&p, c->was, f);
        struct vec off = minus(place_seen(there->places[other], there->frames, moments[f]), middle);
        body_put_place(&p, hips, plus(p.at[hips], turn_vec(turn_up(body_faces(&c->her->s, p.round[hips], hips) - faced), off)));
        c->to->places[hips][f] = p.place[hips];
    }
    posed_end(&p);
    posed_end(&in_clip);
}

static bool make_life(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    char clip[TEXT_ROOM];
    int end = 0, begins = 0;
    struct body there;
    struct moves all;
    if (sscanf(words, " %63s %n%d %n", clip, &end, &begins, &end) < 1 || !end || words[end] || begins < 0) return refuse(why, "life needs %s", c->kind->needs);
    if (!change_clip(c, clip, &there, why)) return false;
    int round = (int)there.clip->frames - 1;                 /* the last key of a clip that goes round is its first */
    if (!there.clip->goes_round || round < 2) return refuse(why, "the clip %s does not go round, so she would jump at its end.", clip);
    take_round(&there, round, &all);
    double *moments = room_for(c->count, sizeof *moments);    /* counted from the dance's beginning, so that one line goes on where another ends */
    for (int f = 0; f < c->count; f++) moments[f] = BEFORE_IT + fmod(begins + (c->when.all.first + f - c->sources[c->dancer].begins) * (double)there.clip->rate / FRAMES_A_SECOND, round);
    if (change_asks(c, CHANGES_HIPS)) {
        drift(c, &there.s, &all, moments, round);
        for (int side = 0; side < SIDES; side++) change_ankles(c, side);    /* her feet are to be just where they were, also between two steps */
    }
    for (int i = 0; i < s->count; i++) {
        int other = lives(s, i) && c->to->turns[i] ? skeleton_find(&there.s, s->names[i]) : -1;
        if (other < 0 || !all.turns[other]) continue;
        struct quat middle = middle_turn(all.turns[other] + BEFORE_IT, round);
        for (int f = 0; f < c->count; f++) c->to->turns[i][f] = unit_quat(both(c->was->turns[i][f], both(back(middle), turn_seen(all.turns[other], all.frames, moments[f]))));
    }
    free(moments);
    moves_free(&all);
    return true;
}
const struct kind KIND_LIFE = { "life", "the end of the name of a clip that goes round, in which she stands, and the frame of it that she is in as the dance begins, 0 if it is not said, as in: body life Stand_Loop 80", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_life, .keeps_feet = true };
