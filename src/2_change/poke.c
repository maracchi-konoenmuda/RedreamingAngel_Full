/* poke.c: the kind of change in which a fingertip stays on one spot of her face: the whole arm is worked out for it in every frame, from the shoulder to the tip.
 * In:     the spot, as her head sees it, in m; which ways the index finger and the thumb point, as her head sees them; and to where the elbow hangs from the shoulder, on the stage
 * Out:    that arm: hand and tip go with the head as one piece, and the elbow lies where it is said to; nothing of how the arm went before is left in it
 * Test:   tests/2_change/test_change_tables.c */
#include "kinds.h"
#include "memory.h"
#include "said_words.h"
#include "table.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const double LAST_JOINT = 0.8;                /* as long as the one before it, up to its tip */

static int last_of_finger(const struct skeleton *s, int side, int finger)
{
    int last = -1;
    for (int i = 0; i < s->count; i++) if (body_finger(s->names[i], side) == finger) last = i;
    return last;
}
/* Where a finger begins and where its tip is, as the hand sees it. */
static struct vec finger_as_hand(const struct posed *p, int hand, int last, struct vec *begins)
{
    struct vec where = { -LAST_JOINT * long_is(p->place[last]), 0, 0 };
    for (int bone = last; bone != hand; bone = p->s->parent[bone]) { where = plus(p->place[bone], turn_vec(p->turn[bone], where)); *begins = p->place[bone]; }
    return where;
}
static struct quat of_two_ways(struct vec first, struct vec second) { first = unit_vec(first); return turn_of_two(first, unit_vec(without(second, first))); }

/* The whole arm: the wrist where it is to be, the elbow on the side it is said to hang to, and the hand turned as it is to be. */
static void set_arm(struct posed *p, int side, struct vec to, struct vec elbow, struct quat hand)
{
    const struct skeleton *s = p->s;
    const struct limb arm = limb_of(s, UPPER_ARM, side);
    const double lifted = change_arm_lifted(p, side);
    limb_reach(p, arm, to);
    change_lift_shoulder(p, side, lifted);
    limb_reach(p, arm, to);
    /* the elbow turns about the line from shoulder to wrist until it hangs where it is to */
    const struct vec line = unit_vec(minus(p->at[arm.end], p->at[arm.upper])), is = unit_vec(without(minus(p->at[arm.lower], p->at[arm.upper]), line)), wants = unit_vec(without(elbow, line));
    p->turn[arm.upper] = unit_quat(both(back(p->round[s->parent[arm.upper]]), both(shortest(is, wants), p->round[arm.upper])));
    posed_follow(p);
    p->turn[arm.end] = unit_quat(both(back(p->round[arm.lower]), hand));
    posed_follow(p);
}

static bool make_poke(struct change *c, const char *words, char *why)
{
    static const double TOLD = 0.003;                /* m */
    const struct skeleton *s = &c->her->s;
    struct vec spot, index, thumb, elbow;
    int end = 0;
    const int side = change_asks(c, CHANGES_RIGHT_ARM) ? RIGHT : LEFT, head = s->is[HEAD];
    if (change_asks(c, CHANGES_LEFT_ARM) == change_asks(c, CHANGES_RIGHT_ARM) || sscanf(words, " %lf %lf %lf index %lf %lf %lf thumb %lf %lf %lf elbow %lf %lf %lf%n",
        &spot.x, &spot.y, &spot.z, &index.x, &index.y, &index.z, &thumb.x, &thumb.y, &thumb.z, &elbow.x, &elbow.y, &elbow.z, &end) != 12 || words[end + strspn(words + end, " ")]) return refuse(why, "poke needs %s", c->kind->needs);
    const struct limb arm = limb_of(s, UPPER_ARM, side);
    const int tips[2] = { last_of_finger(s, side, 1), last_of_finger(s, side, 0) };
    if (tips[0] < 0 || tips[1] < 0) return refuse(why, "she has no index finger or no thumb");
    struct posed p;
    double lacks = 0;
    posed_begin(&p, s);
    /* how the hand lies on the head is taken once, amid the hold: a thumb that opens as she lets go must not roll the hand with it */
    struct vec root, thumb_root;
    posed_take(&p, c->was, (c->when.whole.first + c->when.whole.last) / 2 - c->when.all.first);
    const struct vec tip_amid = finger_as_hand(&p, arm.end, tips[0], &root), thumb_tip = finger_as_hand(&p, arm.end, tips[1], &thumb_root);
    const struct quat in_head = both(of_two_ways(index, thumb), back(of_two_ways(minus(tip_amid, root), minus(thumb_tip, thumb_root))));
    for (int f = 0; f < c->count; f++) {
        posed_take(&p, c->was, f);
        const struct vec tip = finger_as_hand(&p, arm.end, tips[0], &root);
        const struct quat hand = unit_quat(both(p.round[head], in_head));
        const struct vec to = minus(plus(p.at[head], turn_vec(p.round[head], spot)), turn_vec(hand, tip));
        set_arm(&p, side, to, elbow, hand);
        if (f + c->when.all.first >= c->when.whole.first && f + c->when.all.first <= c->when.whole.last) lacks = fmax(lacks, long_is(minus(to, p.at[arm.end])));
        change_follow_arm(c, &p, side, f);
    }
    posed_end(&p);
    if (lacks > TOLD) change_tell(c, "THE FINGERTIP is up to %.1f cm off its spot; ", lacks * 100);
    return true;
}
const struct kind KIND_POKE = { "poke", "one arm, the spot as her head sees it in m, and then the ways: index x y z thumb x y z elbow x y z", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_poke };

/* ---- An arm that goes as a dancer's went ---- */

enum { WAYS = 4 };                                    /* upper arm, forearm, fingers and back of the hand */
struct through { int frame; struct vec ways[WAYS]; };

/* Between two keys, softly through all of them. */
static struct vec way_at(const struct through *k, int count, int way, double frame)
{
    int i = 0;
    while (i < count - 2 && frame >= k[i + 1].frame) i++;
    const double long_by = k[i + 1].frame - k[i].frame, t = limit((frame - k[i].frame) / long_by, 0, 1);
    const struct through *before = &k[i > 0 ? i - 1 : i], *after = &k[i + 2 < count ? i + 2 : i + 1];
    const struct vec from = k[i].ways[way], to = k[i + 1].ways[way];
    const struct vec leaves = times(minus(to, before->ways[way]), long_by / (k[i + 1].frame - before->frame)), comes = times(minus(after->ways[way], from), long_by / (after->frame - k[i].frame));
    const double t2 = t * t, t3 = t2 * t;
    return unit_vec(plus(plus(times(from, 2 * t3 - 3 * t2 + 1), times(leaves, t3 - 2 * t2 + t)), plus(times(to, 3 * t2 - 2 * t3), times(comes, t3 - t2))));
}
static bool make_through(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    const int side = change_asks(c, CHANGES_RIGHT_ARM) ? RIGHT : LEFT;
    int count;
    if (change_asks(c, CHANGES_LEFT_ARM) == change_asks(c, CHANGES_RIGHT_ARM)) return refuse(why, "through needs %s", c->kind->needs);
    double *table = table_open(c, words, WAYS * 3, &count, why);
    if (!table) return false;
    struct through *keys = room_for(count, sizeof *keys);
    for (int i = 0; i < count; i++) {
        const double *row = &table[i * (1 + WAYS * 3)];
        keys[i].frame = (int)row[0];
        for (int way = 0; way < WAYS; way++) keys[i].ways[way] = vec_is(row[1 + 3 * way], row[2 + 3 * way], row[3 + 3 * way]);
    }
    free(table);
    const struct limb arm = limb_of(s, UPPER_ARM, side);
    const int tips[2] = { last_of_finger(s, side, 1), last_of_finger(s, side, 4) };
    if (tips[0] < 0 || tips[1] < 0) { free(keys); return refuse(why, "she has no index or no little finger"); }
    struct posed p;
    posed_begin(&p, s);
    for (int f = 0; f < c->count; f++) {
        posed_take(&p, c->was, f);
        const double frame = c->when.all.first + f;
        const struct vec elbow = way_at(keys, count, 0, frame), fore = way_at(keys, count, 1, frame), fingers = way_at(keys, count, 2, frame), up = way_at(keys, count, 3, frame);
        struct vec index, little;
        finger_as_hand(&p, arm.end, tips[0], &index);
        finger_as_hand(&p, arm.end, tips[1], &little);
        const struct vec square = side == RIGHT ? across(index, little) : across(little, index);
        const struct quat hand = unit_quat(both(of_two_ways(fingers, up), back(of_two_ways(plus(index, little), square))));
        const double upper = long_is(minus(p.at[arm.lower], p.at[arm.upper])), lower = long_is(minus(p.at[arm.end], p.at[arm.lower]));
        set_arm(&p, side, plus(p.at[arm.upper], plus(times(elbow, upper), times(fore, lower))), elbow, hand);
        change_follow_arm(c, &p, side, f);
    }
    posed_end(&p);
    free(keys);
    return true;
}
const struct kind KIND_THROUGH = { "through", "one arm, and a table in data/ with a row for some frames or each: the frame, and the ways of upper arm, forearm, fingers and back of the hand, x y z each", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_through };
