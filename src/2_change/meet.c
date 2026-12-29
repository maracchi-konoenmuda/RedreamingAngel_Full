/* meet.c: the kind of change in which both hands belong together: a place on the one stays at a place on the other, however her chest breathes, and both arms bend for it.
 * In:     which places of the left and of the right hand, such as the tips of both index fingers; and how far the right one's lies from the left one's
 * Out:    both arms, going half of the way each. Hands stay turned as they are, and fingers bent: set these first, by palm, bend and fingers
 * Test:   tests/2_change/test_change_meet.c */
#include "kinds.h"
#include "said_words.h"
#include "touch.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Places of a hand. x runs back along it and y out of its palm. */
static const double LAST_JOINT = 0.8;                /* as long as the one before it, up to its tip */
enum { NO_FINGER = -1, IN_PALM = 5, ON_BACK, AT_KNUCKLES, AT_WRIST };
static const struct { const char *word; int at; } PLACES[] = { { "thumb", 0 }, { "index", 1 }, { "middle", 2 }, { "ring", 3 }, { "little", 4 }, { "palm", IN_PALM }, { "back", ON_BACK }, { "knuckles", AT_KNUCKLES }, { "wrist", AT_WRIST } };

static int last_of_finger(const struct skeleton *s, int side, int finger)    /* bones have their children behind them; -1 if she has no such finger */
{
    int last = -1;
    for (int i = 0; i < s->count; i++) if (body_finger(s->names[i], side) == finger) last = i;
    return last;
}
/* The bones of a finger are followed here, as posed_follow leaves them out. */
static struct vec place_on_hand(const struct posed *p, int side, int at, int last)
{
    const struct skeleton *s = p->s;
    const int hand = s->is[on_side(HAND, side)], knuckle = s->is[on_side(FINGER, side)];
    if (at >= IN_PALM) {
        const struct vec root = p->place[knuckle], palm = touch_palm(root), at_hand = at == IN_PALM ? palm : at == ON_BACK ? plus_times(palm, PALM_LOOKS, -2 * PALM_DEEP) : at == AT_KNUCKLES ? root : (struct vec){ 0 };
        return plus(p->at[hand], turn_vec(p->round[hand], at_hand));
    }
    struct vec where = { -LAST_JOINT * long_is(p->place[last]), 0, 0 };    /* as the last bone sees it, then as each before it does */
    for (int bone = last; bone != hand; bone = s->parent[bone]) where = plus(p->place[bone], turn_vec(p->turn[bone], where));
    return plus(p->at[hand], turn_vec(p->round[hand], where));
}

static bool make_meet(struct change *c, const char *words, char *why)
{
    static const double TOLD = 0.01;                 /* m */
    const struct skeleton *s = &c->her->s;
    char said[SIDES][12];
    int end = 0, at[SIDES] = { NO_FINGER, NO_FINGER }, last[SIDES] = { -1, -1 };
    double lacks = 0;
    struct vec apart = { 0 };
    struct posed p;
    bool right = change_asks(c, CHANGES_LEFT_ARM) && change_asks(c, CHANGES_RIGHT_ARM) && !change_asks(c, CHANGES_HIPS) && !change_asks(c, CHANGES_CHEST) && sscanf(words, " %11s %11s%n", said[LEFT], said[RIGHT], &end) == 2 && end;
    for (int side = 0; right && side < SIDES; side++) {
        for (int k = 0; k < _countof(PLACES); k++) if (!strcmp(said[side], PLACES[k].word)) at[side] = PLACES[k].at;
        right = at[side] != NO_FINGER;
        if (right && at[side] < IN_PALM && (last[side] = last_of_finger(s, side, at[side])) < 0) return refuse(why, "she has no such finger as %s.", said[side]);
    }
    if (!right) return refuse(why, "meet needs %s", c->kind->needs);
    const char *ways = words + end;
    const bool are_apart = ways[strspn(ways, " ")] != 0;
    if (are_apart && !change_ways(c, ways, &apart, why)) return false;
    posed_begin(&p, s);
    for (int f = 0; f < c->count; f++) {
        struct vec are[SIDES];
        posed_take(&p, c->was, f);
        for (int side = 0; side < SIDES; side++) are[side] = place_on_hand(&p, side, at[side], last[side]);
        if (are_apart) apart = change_ways_in(c, ways, &p);    /* her own right goes round with her */
        const struct vec half = times(minus(plus(are[LEFT], apart), are[RIGHT]), 0.5);    /* so far the right one goes, and the left one as far to it */
        for (int side = 0; side < SIDES; side++) {
            const struct vec to = plus(p.at[s->is[on_side(HAND, side)]], times(half, side == RIGHT ? 1 : -1));
            const double lack = change_reach(&p, side, to);
            if (f + c->when.all.first >= c->when.whole.first && f + c->when.all.first <= c->when.whole.last) lacks = fmax(lacks, lack);
            change_follow_arm(c, &p, side, f);
        }
    }
    posed_end(&p);
    if (lacks > TOLD) change_tell(c, "HER HANDS " SAYS_TOO_SHORT " by up to %.0f cm, as an arm is too short; ", lacks * 100);
    return true;
}
const struct kind KIND_MEET = { "meet", "arms, a place on the left hand and one on the right: thumb, index, middle, ring or little for the tip of that finger, palm, back, knuckles or wrist; and if they are not to be in one spot, "
                                        "ways and how many metres the right one's lies from the left one's, as in: arms meet index index own-right 0.01", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_meet };
