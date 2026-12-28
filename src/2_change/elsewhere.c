/* elsewhere.c: the kind of change in which she, or a part of her, is elsewhere: over the stage, along her path or beside it, higher or lower.
 * In:     which way, and how many metres
 * Out:    how she goes then: all of her, her hips over feet that stay, a hand with its arm, or a foot with its leg
 * Test:   tests/2_change/test_change.c */
#include "kinds.h"
#include "said_words.h"
#include <stdio.h>
#include <string.h>

static const double FARTHEST = 5;                    /* m; the stage is not larger */

/* The way that her hips go over the floor in these frames, or square to it, to the left of who goes there. */
static bool path_way(const struct change *c, struct posed *p, bool beside, struct vec *way, char *why)
{
    static const double GOES = 0.05;                 /* m; whoever goes less has no path */
    int hips = c->her->s.is[HIPS];
    posed_take(p, c->was, 0);
    struct vec from = p->at[hips];
    posed_take(p, c->was, c->count - 1);
    struct vec path = minus(p->at[hips], from);
    path.y = 0;
    if (long_is(path) < GOES) return refuse(why, "she goes only %.1f cm in these frames, and so there is no path; left, front or own-left would do.", long_is(path) * 100);
    *way = unit_vec(path);
    if (beside) *way = (struct vec){ -way->z, 0, way->x };
    return true;
}

static bool read_way(struct change *c, struct posed *p, const char *words, struct vec *by, char *why)
{
    char word[16];
    double far;
    int end = 0, said = 0;
    *by = (struct vec){ 0 };
    for (; sscanf(words, " %15s %lf%n", word, &far, &end) == 2 && end; words += end, end = 0, said++) {
        struct vec way = { 0 };
        if (!strcmp(word, "along") || !strcmp(word, "beside")) { if (!path_way(c, p, *word == 'b', &way, why)) return false; }
        else { change_pose_at(c, c->when.key != NO_FRAME ? c->when.key : c->when.whole.first, p); way = change_way(c, p, word); }
        if (long_is(way) == 0 || !(fabs(far) <= FARTHEST)) break;
        *by = plus_times(*by, way, far);
    }
    return (said && !words[strspn(words, " ")]) || refuse(why, "place needs %s", c->kind->needs);
}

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
    bool right = read_way(c, &p, words, &by, why), carried = change_asks(c, CHANGES_HIPS);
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
                                     "along her path or beside it; as in: place left 0.1 down 0.05", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_place };
