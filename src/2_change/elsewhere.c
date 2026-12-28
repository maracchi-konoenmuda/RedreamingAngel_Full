/* elsewhere.c: the kind of change in which she, or a part of her, is elsewhere: over the stage, along her path or beside it, higher or lower.
 * In:     which way, and how many metres
 * Out:    how she goes then: all of her, her hips over feet that stay, a hand with its arm, or a foot with its leg
 * Test:   tests/2_change/test_change.c */
#include "kinds.h"
#include "said_words.h"

static void move_arm(struct change *c, struct posed *p, int side, struct vec by)
{
    const struct skeleton *s = &c->her->s;
    struct limb arm = limb_of(s, UPPER_ARM, side);
    static const double TOLD = 0.01;                 /* m */
    double lacks = 0;
    for (int f = 0; f < c->count; f++) {
        posed_take(p, c->was, f);
        struct vec to = plus(p->at[arm.end], by);
        double lifted = change_arm_lifted(p, side);
        limb_reach(p, arm, to);
        change_lift_shoulder(p, side, lifted);
        limb_reach(p, arm, to);
        if (f + c->when.all.first >= c->when.whole.first && f + c->when.all.first <= c->when.whole.last) lacks = fmax(lacks, long_is(minus(to, p->at[arm.end])));
        change_follow_arm(c, p, side, f);
    }
    if (lacks > TOLD) change_tell(c, "HER %s HAND " SAYS_TOO_SHORT " by up to %.0f cm, as her arm is too short; ", side ? "RIGHT" : "LEFT", lacks * 100);
}

static bool make_place(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    struct posed p;
    struct vec by;
    int hips = s->is[HIPS];
    posed_begin(&p, s);
    bool right = change_ways(c, words, &by, why), carried = change_asks(c, CHANGES_HIPS);
    if (right && !carried && (change_asks(c, CHANGES_CHEST) || change_asks(c, CHANGES_HEAD))) right = refuse(why, "a chest or a head cannot be moved by itself, as bones keep their length; turn it, or move the hips.");
    for (int f = 0; right && carried && f < c->count && c->to->places[hips]; f++) {
        posed_take(&p, c->was, f);
        body_put_place(&p, hips, plus(p.at[hips], by));
        c->to->places[hips][f] = p.place[hips];
    }
    for (int side = 0; right && side < SIDES; side++) {
        if (change_asks(c, CHANGES_LEFT_LEG + side)) { struct vec *ankle = change_ankles(c, side); for (int f = 0; f < c->count; f++) ankle[f] = plus(ankle[f], by); }
        if (!carried && change_asks(c, CHANGES_LEFT_ARM + side)) move_arm(c, &p, side, by);
    }
    posed_end(&p);
    return right;
}
const struct kind KIND_PLACE = { "place", "ways, and how many metres each: left, right, front, back, up or down on the stage as the audience sees it; own-left, own-right, own-front or own-back as she faces; "
                                     "along her path or beside it; as in: place left 0.1 down 0.05", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_place, .moves_ends = true };
