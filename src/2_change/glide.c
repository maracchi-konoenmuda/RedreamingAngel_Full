/* glide.c: the kind of change by which her head glides over her steps: her back and neck take up a share of what the hips go up and down on the beat, as a spring does, and the head keeps the rest.
 * In:     how high her hips are in the frames of the line, each against its own middle over a beat; which share of that the back takes up, and by how many degrees the chest may tip for it at most
 * Out:    back and neck folded a little as the hips come up, and long again as they go down: the chest tips back, the low back to the front against it, and the neck to the front. So the head comes down straight and stays turned as it was; no bone gets
 *         longer or shorter. Hips, legs and feet stay. Arms, hands and fingers stay turned as they were, and go along with the shoulders
 * Test:   tests/2_change/test_change_glide.c */
#include "bounced.h"
#include "bend.h"
#include "memory.h"
#include "said_words.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static const double MOST_TIP = 20;                   /* degrees; beyond that the back is a hinge */
static const double ALWAYS = 4;                      /* degrees that the chest is tipped where the hips are lowest: a back that is quite straight has to fold by a start before it gets shorter at all */
static const double NECK_GOES = 0.8;                 /* of the chest's tip, the other way */
static const double LOWEST_GOES = 0.5;               /* of the low back's tip, for its lowest bone, as a back bends in a curve and not at the belt */
static const double CLAVICLE_GOES = 0.5;             /* of the chest's tip, as a collarbone lies between the chest that tips and the arm that does not */

/* ---- A back that folds ---- */

enum { PIECES = HEAD - SPINE };                      /* from each bone of the back to the next one, the neck the last */
struct back { struct vec piece[PIECES], ahead, aside; };    /* as she is; to where her chest faces along the floor, and about what she tips to there */
struct fold { double tip, low; };                    /* radians: the chest to the back, and the low back to the front so that the head stays over its spot */

static struct back back_of(const struct posed *p)
{
    const int *is = p->s->is;
    const double faces = body_faces(p->s, p->round[is[SPINE2]], is[SPINE2]);
    struct back b = { .ahead = { sin(faces), 0, cos(faces) }, .aside = { cos(faces), 0, -sin(faces) } };
    for (int k = 0; k < PIECES; k++) b.piece[k] = minus(p->at[is[SPINE + k + 1]], p->at[is[SPINE + k]]);
    return b;
}
static double leans(struct fold a, int piece) { return piece == SPINE2 - SPINE ? -a.tip : piece == NECK - SPINE ? a.tip * NECK_GOES : piece ? a.low : a.low * LOWEST_GOES; }    /* to the front */
static struct vec goes(const struct back *b, struct fold a)    /* by how much the head does */
{
    struct vec sum = { 0 };
    for (int k = 0; k < PIECES; k++) sum = plus_times(sum, minus(turn_vec(turn_of(times(b->aside, leans(a, k))), b->piece[k]), b->piece[k]), 1);
    return sum;
}

enum { HALVINGS = 30 };                              /* of a room of less than a turn: to a millionth of a degree */
static struct fold folded(const struct back *b, double tip)
{
    double least = -1, most = 1;                     /* radians; the low back is as long as what it has to make good, and so leans about as far */
    for (int k = 0; k < HALVINGS; k++) {
        const double low = (least + most) / 2;
        if (inner(goes(b, (struct fold){ tip, low }), b->ahead) < 0) least = low; else most = low;
    }
    return (struct fold){ tip, (least + most) / 2 };
}
static double lower(const struct back *b, double tip) { return -goes(b, folded(b, tip)).y; }    /* m */
static double tip_for(const struct back *b, double down)    /* radians, up to MOST_TIP */
{
    double least = 0, most = MOST_TIP / DEGREES;
    for (int k = 0; k < HALVINGS; k++) {
        const double tip = (least + most) / 2;
        if (lower(b, tip) < down) least = tip; else most = tip;
    }
    return (least + most) / 2;
}

/* Of each frame, how many m the back takes up: so great a share of how far the hips are above the lowest that they come to there as a rule. The share is the greatest one, up to that which is asked for, for which no chest tips further
 * than it may in any frame of two beats around. So it goes by what her back can do there, but never changes within a bounce: a fold that is cut off at the top of each would leave a jolt there. */
static double *takes_up(const struct change *c, const struct back *backs, const double *there, double asked, double most)
{
    enum { AROUND = 2 * A_BEAT, SOFT = AROUND / 3 };    /* frames; a bell that reaches as far as the least is looked for stays below it */
    double *off = hips_off(c), *rule = as_a_rule(off, c->count), *goes_here = room_for(c->count, sizeof *goes_here), *least = room_for(c->count, sizeof *least);
    for (int f = 0; f < c->count; f++) {
        const double room = lower(&backs[f], most / DEGREES) - lower(&backs[f], ALWAYS / DEGREES), up = (off[f] += rule[f]) * there[f];    /* a wave goes as far below its middle as above it */
        goes_here[f] = up * asked > room ? room / up : asked;
    }
    for (int f = 0; f < c->count; f++) {
        least[f] = asked;
        for (int k = max(0, f - AROUND); k <= min(c->count - 1, f + AROUND); k++) least[f] = fmin(least[f], goes_here[k]);
    }
    double *share = evened(least, c->count, SOFT);
    for (int f = 0; f < c->count; f++) off[f] *= share[f];
    free(rule);
    free(goes_here);
    free(least);
    free(share);
    return off;
}

/* ---- The line ---- */

static void turn_to(struct posed *p, int bone, struct quat round) { body_turn(p, bone, both(round, back(p->round[bone]))); }

static void fold_her(struct change *c, struct posed *p, const struct posed *was, const struct back *b, struct fold a, int f)
{
    const int *is = p->s->is;
    for (int k = 0; k < PIECES; k++) turn_to(p, is[SPINE + k], both(turn_of(times(b->aside, leans(a, k))), was->round[is[SPINE + k]]));
    turn_to(p, is[HEAD], was->round[is[HEAD]]);
    for (int part = SPINE; part <= HEAD; part++) other_store(p, is[part], c->to, f);
    for (int side = 0; side < SIDES; side++) {
        const int collar = is[on_side(CLAVICLE, side)], arm = is[on_side(UPPER_ARM, side)];
        turn_to(p, collar, both(turn_of(times(b->aside, -a.tip * CLAVICLE_GOES)), was->round[collar]));
        turn_to(p, arm, was->round[arm]);
        change_follow_arm(c, p, side, f);
    }
}

static bool make_glide(struct change *c, const char *words, char *why)
{
    double asked = 0, most = 0, furthest = 0, deepest = 0;
    int end = 0;
    if (sscanf(words, " %lf %lf %n", &asked, &most, &end) != 2 || !end || words[end] || !(asked > 0 && asked <= 1) || !(most > ALWAYS && most <= MOST_TIP)
        || !change_asks(c, CHANGES_CHEST) || !change_asks(c, CHANGES_HEAD) || !change_asks(c, CHANGES_LEFT_ARM) || !change_asks(c, CHANGES_RIGHT_ARM)) return refuse(why, "glide needs %s", c->kind->needs);
    struct posed p, was;
    struct back *backs = room_for(c->count, sizeof *backs);
    double *there = room_for(c->count, sizeof *there);
    when_share(&c->when, c->line->by, 0, there);
    posed_begin(&p, &c->her->s);
    posed_begin(&was, &c->her->s);
    for (int f = 0; f < c->count; f++) { posed_of(&was, c->was, f); backs[f] = back_of(&was); }
    double *takes = takes_up(c, backs, there, asked, most);
    for (int f = 0; f < c->count; f++) {
        const struct back *b = &backs[f];
        const struct fold a = folded(b, tip_for(b, lower(b, ALWAYS / DEGREES) + takes[f]));
        posed_of(&was, c->was, f);
        posed_of(&p, c->was, f);
        fold_her(c, &p, &was, b, a, f);
        furthest = fmax(furthest, a.tip * there[f]);
        deepest = fmax(deepest, takes[f] * there[f]);
    }
    posed_end(&p);
    posed_end(&was);
    free(backs);
    free(takes);
    free(there);
    change_tell(c, "her back takes up up to %.1f cm of each bounce, and her chest tips by up to %.1f degrees for it; ", deepest * 100, furthest * DEGREES);
    return true;
}
const struct kind KIND_GLIDE = { "glide", "chest,head,arms, which share of each bounce of the hips the back takes up, up to 1, and by how many degrees at most the chest may tip for it, from 5 to 20, as in: chest,head,arms glide 0.5 14",
                                 AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_glide };
