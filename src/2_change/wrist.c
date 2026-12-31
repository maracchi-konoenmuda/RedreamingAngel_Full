/* wrist.c: the two kinds of change that set a hand on its arm, which goes on as before: bent at the wrist by so many degrees, or held so that its palm and its fingers look where somebody wants.
 * In:     how far it is bent back, towards the palm, to the thumb or to the little finger, or twisted; or which way the palm looks and the fingers point
 * Out:    how the hand is turned then, frame by frame; its fingers stay as they are bent. How far a wrist goes joints.c knows
 * Test:   tests/2_change/test_change_hands.c */
#include "kinds.h"
#include "joints.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* Either hand that is asked for; one that hangs on an arm that is asked for too is meant as well. */
static bool any_hand(const struct change *c) { return change_asks(c, CHANGES_LEFT_HAND) || change_asks(c, CHANGES_RIGHT_HAND); }
static bool only_hands(const struct change *c) { return any_hand(c) && !(c->line->parts & ~(1u << CHANGES_LEFT_HAND | 1u << CHANGES_RIGHT_HAND)); }

/* ---- bend ---- */

static bool make_bend(struct change *c, const char *words, char *why)
{
    static const double MOST = 120;                  /* degrees; more is surely a slip of the pen */
    enum { BACK, LITTLE, IN, WAYS };
    static const struct { const char *word; int way, sign; } SAID[] = { { "back", BACK, 1 }, { "palm", BACK, -1 }, { "little", LITTLE, 1 }, { "thumb", LITTLE, -1 }, { "in", IN, 1 }, { "out", IN, -1 } };
    const struct skeleton *s = &c->her->s;
    double wanted[WAYS] = { 0 }, much;
    bool is_said[WAYS] = { false };
    char word[16];
    int end = 0, said = 0;
    for (; sscanf(words, " %15s %lf%n", word, &much, &end) == 2 && end; words += end, end = 0, said++) {
        int k = 0;
        while (k < _countof(SAID) && strcmp(word, SAID[k].word)) k++;
        if (k == _countof(SAID) || is_said[SAID[k].way] || !(fabs(much) <= MOST)) break;
        wanted[SAID[k].way] = much * SAID[k].sign;
        is_said[SAID[k].way] = true;
    }
    if (!only_hands(c) || !said || words[strspn(words, " ")]) return refuse(why, "bend needs %s", c->kind->needs);
    for (int side = 0; side < SIDES; side++) {
        const int hand = s->is[on_side(HAND, side)];
        if (!change_asks(c, CHANGES_LEFT_HAND + side)) continue;
        if (!c->was->turned[hand]) return refuse(why, "the dance does not move that hand.");
        for (int f = 0; f < c->count; f++) {
            struct wrist w = wrist_of(s, side, danced_at(c->was, f)[hand].turn);
            if (is_said[BACK]) w.back = wanted[BACK];
            if (is_said[LITTLE]) w.little = wanted[LITTLE];
            if (is_said[IN]) w.in = wanted[IN];
            other_rows(c->to, hand)[f].turn = wrist_turn(s, side, w);
        }
    }
    return true;
}
const struct kind KIND_BEND = { "bend", "left-hand, right-hand or hands, and how many degrees the hand is bent on its forearm then, up to 120: back or palm, thumb or little, in or out, "
                                        "the last two as a palm turns down or up; what is not said stays as it goes, as in: right-hand bend back 70 thumb 5", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_bend };

/* ---- palm ---- */

/* One way, or some with a + between them for what lies between: up, or own-front+up. */
static struct vec way_said(const struct change *c, const struct posed *p, const char *words)
{
    char each[64], *rest = NULL;
    struct vec sum = { 0 };
    strcpy_s(each, sizeof each, words);
    for (char *word = strtok_s(each, "+", &rest); word; word = strtok_s(NULL, "+", &rest)) {
        const struct vec way = change_way(c, p, word);
        if (long_is(way) == 0) return way;
        sum = plus(sum, way);
    }
    return unit_vec(sum);
}

static bool make_palm(struct change *c, const char *words, char *why)
{
    static const double LEAST_ASIDE = 0.2;                /* the sine of 12 degrees: whoever wants fingers to point where the palm looks wants what no hand can be */
    const struct skeleton *s = &c->her->s;
    char looks[48], point[48];
    struct posed p, key;
    int end = 0;
    if (!only_hands(c) || sscanf(words, " %47s fingers %47s %n", looks, point, &end) != 2 || !end || words[end]) return refuse(why, "palm needs %s", c->kind->needs);
    const bool by_a_pose = c->when.key != NO_FRAME;
    bool right = true;
    posed_begin(&p, s);
    posed_begin(&key, s);
    if (by_a_pose) change_pose_at(c, c->when.key, &key);
    for (int f = 0; right && f < c->count; f++) {
        posed_of(&p, c->was, f);
        const struct vec palm = way_said(c, by_a_pose ? &key : &p, looks), fingers = way_said(c, by_a_pose ? &key : &p, point), ahead = without(fingers, palm);
        if (long_is(palm) == 0 || long_is(fingers) == 0) right = refuse(why, "palm needs %s", c->kind->needs);
        else if (long_is(ahead) < LEAST_ASIDE) right = refuse(why, "fingers cannot point where the palm looks, nor away from there.");
        const struct quat round = turn_of_two(times(unit_vec(ahead), -1), palm);    /* x runs back from the fingers, and y out of the palm */
        for (int side = 0; right && side < SIDES; side++) {
            const int hand = s->is[on_side(HAND, side)];
            if (change_asks(c, CHANGES_LEFT_HAND + side) && c->was->turned[hand]) other_rows(c->to, hand)[f].turn = unit_quat(both(back(p.round[s->parent[hand]]), round));
        }
    }
    posed_end(&p);
    posed_end(&key);
    return right;
}
const struct kind KIND_PALM = { "palm", "left-hand, right-hand or hands, where the palm looks, the word fingers, and where they point: up, down, left, right, front or back of the stage, or own-left and so on, "
                                        "with a + for what lies between two, as in: right-hand palm up fingers own-back or palm up fingers back+left", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_palm };
