/* wave.c: the kind of change by which each bounce of her hips runs on through her whole body: the back first, then the neck, the shoulders, the arms, and the head last.
 * In:     how high her hips are in the frames of the line, each against its own middle over a beat; by how many degrees the chest goes to and fro for it, and by how many the elbows give
 * Out:    on each beat, as the hips sink, the back curls, the shoulders settle and the elbows give; as they come up it opens from the waist to the neck, the shoulders rise and the arms get long again, each some frames after the one
 *         before, and all of it is held for a moment at the top. So the head goes less far up and down than the hips, over its spot and turned as it was; no bone gets longer or shorter. Hips, legs and feet stay. Each hand stays turned
 *         as it was and lies the same way from its shoulder, a little nearer where the elbow gives; its fingers stay
 * Test:   tests/2_change/test_change_wave.c */
#include "bounced.h"
#include "memory.h"
#include "said_words.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

enum { PIECES = HEAD - SPINE };                      /* from each bone of the back to the next one, the neck the last */

/* How the back bends: of the chest's way, how far each piece leans to the front. Worked out for all four at once from the three dancers' backs, so that the head comes down by the most for joints that bend by the least: a low back that
 * made it good alone bent by 34 degrees on each beat against the chest, and this way by 23. */
static const double LEANS[PIECES] = { 1.5, 2.4, -1, 1.35 };
static const double ALWAYS = 10;  /* degrees that the chest is tipped back where the hips are lowest: a quite straight back has to bend by a start before it gets shorter at all */

/* When each has its turn, in frames after the hips. A back that is late would throw the head up before the hips are, so it goes before them, as the animators' does in Drop 1, by 2.5 to 2.9 frames. */
static const int BACK_LATE[PIECES] = { -3, -2, -1, 1 };
enum { SHOULDERS_LATE = 2, ARMS_LATE = 4 };
static const double HOLDS = 1.1;                       /* how level both ends of the way are, against the hips': at 2 they were held for 8 frames instead of 6, and the back jumped by half as much again */
static const double SHOULDERS_GO = 4.5;              /* degrees: 0.8 cm, as in Drop 1 */
static const double COLLAR_TIPS = 0.5;               /* of the chest's lean, as a collarbone lies between the chest that leans and the arm that does not */
static const double NO_BOUNCE = 0.002;               /* m; hips that go by less than that send nothing up */
static const double MOST_CHEST = 20, MOST_ELBOW = 20;    /* degrees */

/* ---- What the hips send up ---- */

static double *sent_up(const struct change *c)       /* of each frame: 0 where the hips are lowest, 1 where they are highest */
{
    double *off = hips_off(c), *rule = as_a_rule(off, c->count);
    for (int f = 0; f < c->count; f++) off[f] = (1 + tanh(HOLDS * off[f] / hypot(rule[f], NO_BOUNCE)) / tanh(HOLDS)) / 2;
    free(rule);
    return off;
}
static double late(const double *sent, int count, int f, int by) { return sent[max(0, min(f - by, count - 1))]; }

/* ---- A back that bends ---- */

struct back { double ahead[PIECES], up[PIECES]; struct vec aside; };    /* m, of each piece as she is, to where her chest faces; and about what she leans there */
static struct back back_of(const struct posed *p)
{
    const int *is = p->s->is;
    const double faces = body_faces(p->s, p->round[is[SPINE2]], is[SPINE2]);
    struct back b = { .aside = { cos(faces), 0, -sin(faces) } };
    for (int k = 0; k < PIECES; k++) {
        const struct vec piece = minus(p->at[is[SPINE + k + 1]], p->at[is[SPINE + k]]);
        b.ahead[k] = piece.x * sin(faces) + piece.z * cos(faces);
        b.up[k] = piece.y;
    }
    return b;
}

/* Puts the head over its spot again, by the least squares of all bends: joint k bends by the lean of the piece above it less that of the piece below, and hips and head lean by nothing. What then counts for what is known beforehand:
 * the leans that a pull at piece j gives go up evenly to j and down evenly behind it. */
static double eases(int piece, int pulled) { return (double)(min(piece, pulled) + 1) * (PIECES - max(piece, pulled)) / (PIECES + 1); }
static void over_its_spot(const struct back *b, double leans[PIECES])
{
    enum { ROUNDS = 6 };                             /* each leaves about a hundredth of what was off */
    for (int round = 0; round < ROUNDS; round++) {
        double off = 0, pull[PIECES], gives[PIECES] = { 0 }, all = 0;
        for (int k = 0; k < PIECES; k++) {
            off += b->ahead[k] * (cos(leans[k]) - 1) + b->up[k] * sin(leans[k]);
            pull[k] = b->up[k] * cos(leans[k]) - b->ahead[k] * sin(leans[k]);
        }
        for (int k = 0; k < PIECES; k++) {
            for (int j = 0; j < PIECES; j++) gives[k] += eases(k, j) * pull[j];
            all += gives[k] * pull[k];
        }
        for (int k = 0; k < PIECES; k++) leans[k] -= gives[k] * off / all;
    }
}

/* ---- The line ---- */

struct asked { double chest, elbow; };               /* degrees */
static void turn_to(struct posed *p, int bone, struct quat round) { body_turn(p, bone, both(round, back(p->round[bone]))); }

static void bend_back(struct change *c, struct posed *p, const struct posed *was, const struct back *b, const double leans[PIECES], int f)
{
    const int *is = p->s->is;
    for (int k = 0; k < PIECES; k++) turn_to(p, is[SPINE + k], both(turn_of(times(b->aside, leans[k])), was->round[is[SPINE + k]]));
    turn_to(p, is[HEAD], was->round[is[HEAD]]);
    for (int part = SPINE; part <= HEAD; part++) other_store(p, is[part], c->to, f);
}

/* An elbow gives about its hinge: a straight one by all that is said, and the less the further it is folded, as a folded one has nothing left to give. */
static double left_to_give(struct quat elbow) { return (1 + cos(2 * atan2(elbow.z, elbow.w))) / 2; }    /* in all figures it bends about z */

/* Gives back by how much the hand is nearer to its shoulder. */
static double move_arm(struct change *c, struct posed *p, const struct posed *was, const struct back *b, int side, double tips, double settles, double gives, int f)
{
    const int *is = p->s->is, collar = is[on_side(CLAVICLE, side)], shoulder = is[on_side(UPPER_ARM, side)], elbow = is[on_side(FOREARM, side)], hand = is[on_side(HAND, side)];
    const struct vec ahead = { -b->aside.z, 0, b->aside.x }, out = minus(was->at[shoulder], was->at[collar]), reach = minus(was->at[hand], was->at[shoulder]);
    const double down = inner(out, b->aside) > 0 ? -settles : settles;    /* about ahead: her left shoulder comes down one way round, and her right one the other */
    turn_to(p, collar, both(turn_of(times(ahead, down)), both(turn_of(times(b->aside, tips * COLLAR_TIPS)), was->round[collar])));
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
    struct asked a = { 0 };
    int end = 0;
    if (sscanf(words, " %lf %lf %n", &a.chest, &a.elbow, &end) != 2 || !end || words[end] || !(a.chest > 0 && a.chest <= MOST_CHEST) || !(a.elbow >= 0 && a.elbow <= MOST_ELBOW)
        || !change_asks(c, CHANGES_CHEST) || !change_asks(c, CHANGES_HEAD) || !change_asks(c, CHANGES_LEFT_ARM) || !change_asks(c, CHANGES_RIGHT_ARM)) return refuse(why, "wave needs %s", c->kind->needs);
    struct posed p, was;
    double lowest = 0, nearest = 0, *sent = sent_up(c);
    posed_begin(&p, &c->her->s);
    posed_begin(&was, &c->her->s);
    for (int f = 0; f < c->count; f++) {
        double leans[PIECES];
        posed_of(&was, c->was, f);
        posed_of(&p, c->was, f);
        const struct back b = back_of(&was);
        for (int k = 0; k < PIECES; k++) leans[k] = LEANS[k] * (ALWAYS + a.chest * late(sent, c->count, f, BACK_LATE[k])) / DEGREES;
        over_its_spot(&b, leans);
        bend_back(c, &p, &was, &b, leans, f);
        const double settles = SHOULDERS_GO * (1 - late(sent, c->count, f, SHOULDERS_LATE)) / DEGREES, gives = a.elbow * (1 - late(sent, c->count, f, ARMS_LATE)) / DEGREES;
        for (int side = 0; side < SIDES; side++) nearest = fmax(nearest, move_arm(c, &p, &was, &b, side, leans[SPINE2 - SPINE], settles, gives, f));
        lowest = fmax(lowest, was.at[was.s->is[HEAD]].y - p.at[p.s->is[HEAD]].y);
    }
    posed_end(&p);
    posed_end(&was);
    free(sent);
    change_tell(c, "each bounce of her hips runs up through her: her head is lower by up to %.1f cm, and a hand nearer its shoulder by up to %.1f; ", lowest * 100, nearest * 100);
    return true;
}
const struct kind KIND_WAVE = { "wave", "chest,head,arms, by how many degrees the chest goes to and fro on each bounce of the hips, up to 20, and by how many the elbows give, 0 to 20, as in: chest,head,arms wave 6.5 6",
                                AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_wave };
