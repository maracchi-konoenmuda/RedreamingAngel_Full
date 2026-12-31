/* life.c: the kind of change that makes a moving hold: breath, small drifts and the eyes, as in a clip in which the game's animators have her stand.
 * In:     a clip of hers that goes round
 * Out:    what she does in that clip beside its middle pose, laid on the pose that she has: hips, back, neck, head, eyes, shoulders and fingers. Her feet stay.
 *         If it is asked for, her elbows too go out and back with each breath, about hands that stay
 * Test:   tests/2_change/test_change_alive.c */
#include "kinds.h"
#include "memory.h"
#include "warp.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Arms and legs are left out: they follow what carries them, and a hand that touches something goes on doing so; her arms hang in the clip, so what they do there fits no arm that is held. So are hair and clothes, which swing by themselves. */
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

/* A clip that goes round is taken with a frame more at both ends, as it goes round there: so no curve through its frames has a kink where the end is the beginning again. */
enum { BEFORE_IT = 1, AROUND_IT = 3 };

static struct quat middle_turn(const struct danced *d, int bone, int count)
{
    const struct quat first = danced_at(d, BEFORE_IT)[bone].turn;
    struct quat sum = first;
    for (int f = 1; f < count; f++) { struct quat q = near_to(danced_at(d, BEFORE_IT + f)[bone].turn, first); sum = (struct quat){ sum.x + q.x, sum.y + q.y, sum.z + q.z, sum.w + q.w }; }
    return unit_quat(sum);
}

/* All of the clip with a frame more at both ends. */
static void take_round(const struct body *there, int round, struct danced *all)
{
    struct danced once;
    body_take(there, 0, round, &once);
    danced_begin(all, &there->s, round + AROUND_IT);
    for (int f = 0; f < round + AROUND_IT; f++) memcpy(danced_at(all, f), danced_at(&once, (f - BEFORE_IT + round) % round), there->s.count * sizeof *once.hung);
    memcpy(all->placed, once.placed, there->s.count * sizeof *once.placed);
    memcpy(all->turned, once.turned, there->s.count * sizeof *once.turned);
    danced_free(&once);
}

/* The hips drift over the floor as she faces, and not as she did in the clip. */
static void drift(struct change *c, const struct skeleton *t, const struct danced *there, const double *moments, int round)
{
    const int hips = c->her->s.is[HIPS], other = t->is[HIPS];
    struct vec middle = { 0 };
    struct posed p, in_clip;
    if (!there->placed[other] || !c->was->placed[hips]) return;
    for (int f = 0; f < round; f++) middle = plus_times(middle, danced_at(there, f)[other].place, 1.0 / round);
    posed_begin(&p, &c->her->s);
    posed_begin(&in_clip, t);
    posed_anew(&in_clip, there, BEFORE_IT);
    double faced = body_faces(t, in_clip.round[other], other);
    for (int f = 0; f < c->count; f++) {
        posed_of(&p, c->was, f);
        struct vec off = minus(place_seen(there, other, moments[f]), middle);
        body_put_place(&p, hips, plus(p.at[hips], turn_vec(turn_up(body_faces(&c->her->s, p.round[hips], hips) - faced), off)));
        other_rows(c->to, hips)[f].place = p.place[hips];
    }
    posed_end(&p);
    posed_end(&in_clip);
}

/* An arm that is held is never quite still: with each breath its elbow goes out and in about the line from shoulder to hand, one a little after the other. It goes the way that is outwards for an elbow that hangs, as one that hangs may lie against her. An arm that is all but straight has no elbow to show. */
static void elbows_breathe(struct change *c, double by, const double *moments, int round)
{
    static const double BREATH = 120, OTHER_LATER = 0.2, STRAIGHT = 0.985, BENT = 0.93;    /* frames of the clip, as in nearly all in which the three stand; of a breath; and how far the hand is, of the arm's length */
    const struct skeleton *s = &c->her->s;
    const double breaths = fmax(floor(round / BREATH + 0.5), 1);    /* whole ones, or it would jump where the clip goes round */
    struct posed p;
    posed_begin(&p, s);
    for (int side = 0; side < SIDES; side++) {
        const struct limb arm = limb_of(s, UPPER_ARM, side);
        for (int f = 0; change_asks(c, CHANGES_LEFT_ARM + side) && f < c->count; f++) {
            other_pose(&p, c->to, f);
            const struct vec reach = minus(p.at[arm.end], p.at[arm.upper]);
            const double is_long = long_is(minus(p.at[arm.lower], p.at[arm.upper])) + long_is(minus(p.at[arm.end], p.at[arm.lower]));
            const double now = by / 2 * fades(long_is(reach) / is_long, BENT, STRAIGHT) * (1 + sin(2 * HALF_ROUND * (breaths * (moments[f] - BEFORE_IT) / round - OTHER_LATER * side)));
            const struct quat hand = p.round[arm.end];
            body_turn(&p, arm.upper, turn_of(times(unit_vec(reach), now / DEGREES * (side ? 1 : -1))));
            p.turn[arm.end] = unit_quat(both(back(p.round[arm.lower]), hand));
            posed_follow(&p);
            change_follow_arm(c, &p, side, f);
        }
    }
    posed_end(&p);
}

static bool make_life(struct change *c, const char *words, char *why)
{
    static const double MOST = 15;                   /* degrees out and back; in the clips it is 1 to 6 */
    const struct skeleton *s = &c->her->s;
    char clip[TEXT_ROOM];
    int end = 0, begins = 0, more = 0;
    double elbows = 0;
    struct body there;
    struct danced all;
    bool right = sscanf(words, " %63s %n%d %n", clip, &end, &begins, &end) >= 1 && end && begins >= 0;
    if (right && sscanf(words + end, "elbows %lf %n", &elbows, &more) == 1 && more) { end += more; right = elbows > 0 && elbows <= MOST && (change_asks(c, CHANGES_LEFT_ARM) || change_asks(c, CHANGES_RIGHT_ARM)); }
    if (!right || words[end]) return refuse(why, "life needs %s", c->kind->needs);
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
        int other = lives(s, i) && c->was->turned[i] ? skeleton_find(&there.s, s->names[i]) : -1;
        if (other < 0 || !all.turned[other]) continue;
        struct quat middle = middle_turn(&all, other, round);
        for (int f = 0; f < c->count; f++) other_rows(c->to, i)[f].turn = unit_quat(both(danced_at(c->was, f)[i].turn, both(back(middle), turn_seen(&all, other, moments[f]))));
    }
    if (elbows > 0) elbows_breathe(c, elbows, moments, round);
    free(moments);
    danced_free(&all);
    return true;
}
const struct kind KIND_LIFE = { "life", "the end of the name of a clip that goes round, in which she stands, and the frame of it that she is in as the dance begins, 0 if it is not said; and for arms, if they are to, "
                                        "by how many degrees up to 15 their elbows go out and back with each breath, as in: body life Stand_Loop 80 or body life Stand_Loop 80 elbows 3", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_life };
