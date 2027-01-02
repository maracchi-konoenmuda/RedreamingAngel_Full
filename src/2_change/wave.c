/* wave.c: the kind of change by which each bounce of her hips runs on into her shoulders and arms, as her trunk carries them: what hangs loosely on it lags behind when it is thrown up, and goes on when it is let go.
 * In:     how high her hips are in the frames of the line, each against its own middle over a beat; by how many degrees the shoulders go up and down for it, and by how many the elbows give
 * Out:    on each beat, as she lands and the hips sink, the shoulders settle and the elbows give; as she is thrown up the shoulders lift and then the arms get long again, and it is held for a moment at the top. Hips, back, neck, head,
 *         legs and feet stay as they are: the whole trunk goes up and down with the hips. Each hand stays turned as it was and lies the same way from its shoulder, a little nearer where the elbow gives; its fingers stay
 * Test:   tests/2_change/test_change_wave.c
 *
 * It bent the back as well, so that the head stayed calm. But a back that curls and opens on each beat swallows the hop before it comes to the shoulders, and its chest rocks back by 8 to 12 degrees while the hips are low: then only the lower
 * half of her hopped. */
#include "bounced.h"
#include "memory.h"
#include "said_words.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/* When each has its turn, in frames after the hips. */
enum { SHOULDERS_LATE = 2, ARMS_LATE = 4 };
static const double LIFTS = 0.4;                     /* of their way, how much the shoulders go up over where she has them; the rest they settle below it */
static const double HOLDS = 0.6;                       /* how level both ends of the way are, against the hips': at 2 they were held for 8 frames instead of 6, and the way jumped by half as much again */
static const double NO_BOUNCE = 0.002;               /* m; hips that go by less than that send nothing up */
static const double MOST_SHOULDER = 20, MOST_ELBOW = 20;    /* degrees */

/* ---- What the hips send up ---- */

static double *sent_up(const struct change *c)       /* of each frame: 0 where the hips are lowest, 1 where they are highest */
{
    double *off = hips_off(c), *rule = as_a_rule(off, c->count);
    for (int f = 0; f < c->count; f++) off[f] = (1 + tanh(HOLDS * off[f] / hypot(rule[f], NO_BOUNCE)) / tanh(HOLDS)) / 2;
    free(rule);
    return off;
}
static double late(const double *sent, int count, int f, int by) { return sent[max(0, min(f - by, count - 1))]; }

/* ---- The line ---- */

static void turn_to(struct posed *p, int bone, struct quat round) { body_turn(p, bone, both(round, back(p->round[bone]))); }

/* An elbow gives about its hinge: a straight one by all that is said, and the less the further it is folded, as a folded one has nothing left to give. */
static double left_to_give(struct quat elbow) { return (1 + cos(2 * atan2(elbow.z, elbow.w))) / 2; }    /* in all figures it bends about z */

/* Gives back by how much the hand is nearer to its shoulder. */
static double move_arm(struct change *c, struct posed *p, const struct posed *was, int side, double lifts, double gives, int f)
{
    const int *is = p->s->is, collar = is[on_side(CLAVICLE, side)], shoulder = is[on_side(UPPER_ARM, side)], elbow = is[on_side(FOREARM, side)], hand = is[on_side(HAND, side)];
    const struct vec out = minus(was->at[shoulder], was->at[collar]), reach = minus(was->at[hand], was->at[shoulder]);
    const double wide = fmax(hypot(out.x, out.z), 1e-6);
    turn_to(p, collar, both(turn_of((struct vec){ -out.z / wide * lifts, 0, out.x / wide * lifts }), was->round[collar]));    /* about the level line across it: the shoulder goes up, and not to the front */
    turn_to(p, shoulder, was->round[shoulder]);
    turn_to(p, elbow, both(was->round[elbow], turn_of((struct vec){ 0, 0, gives * left_to_give(was->turn[elbow]) })));
    const struct vec is_now = minus(p->at[hand], p->at[shoulder]);
    body_turn(p, shoulder, shortest(unit_vec(is_now), unit_vec(reach)));
    turn_to(p, hand, was->round[hand]);
    change_follow_arm(c, p, side, f);
    return long_is(reach) - long_is(is_now);
}

static bool make_wave(struct change *c, const char *words, char *why)
{
    double shoulder = 0, elbow = 0;                  /* degrees */
    int end = 0;
    if (sscanf(words, " %lf %lf %n", &shoulder, &elbow, &end) != 2 || !end || words[end] || !(shoulder > 0 && shoulder <= MOST_SHOULDER) || !(elbow >= 0 && elbow <= MOST_ELBOW)
        || !change_asks(c, CHANGES_LEFT_ARM) || !change_asks(c, CHANGES_RIGHT_ARM) || change_asks(c, CHANGES_CHEST) || change_asks(c, CHANGES_HEAD)) return refuse(why, "wave needs %s", c->kind->needs);
    struct posed p, was;
    double goes[2] = { 0 }, nearest = 0, *sent = sent_up(c);    /* m: down, up */
    posed_begin(&p, &c->her->s);
    posed_begin(&was, &c->her->s);
    for (int f = 0; f < c->count; f++) {
        posed_of(&was, c->was, f);
        posed_of(&p, c->was, f);
        const double lifts = shoulder * (late(sent, c->count, f, SHOULDERS_LATE) - (1 - LIFTS)) / DEGREES, gives = elbow * (1 - late(sent, c->count, f, ARMS_LATE)) / DEGREES;
        for (int side = 0; side < SIDES; side++) {
            const int at = p.s->is[on_side(UPPER_ARM, side)];
            nearest = fmax(nearest, move_arm(c, &p, &was, side, lifts, gives, f));
            goes[0] = fmax(goes[0], was.at[at].y - p.at[at].y), goes[1] = fmax(goes[1], p.at[at].y - was.at[at].y);
        }
    }
    posed_end(&p);
    posed_end(&was);
    free(sent);
    change_tell(c, "each bounce of her hips runs on into her shoulders: they settle by up to %.1f cm and lift by up to %.1f, and a hand is nearer its shoulder by up to %.1f; ", goes[0] * 100, goes[1] * 100, nearest * 100);
    return true;
}
const struct kind KIND_WAVE = { "wave", "arms, by how many degrees the shoulders go up and down on each bounce of the hips, up to 20, and by how many the elbows give, 0 to 20, as in: arms wave 6 6",
                                AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_wave };
