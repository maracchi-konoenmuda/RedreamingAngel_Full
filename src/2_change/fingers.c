/* fingers.c: the kind of change in which fingers and thumb are bent by so many degrees each, for the shape of a hand that no clip has: a heart, or a fist with the thumb laid over it.
 * In:     how far each finger is bent at its root and further out, and spread; how the thumb lies; or the name of a line "shape" that says so
 * Out:    her fingers so; the hand itself and all else stay where they were. One finger comes after another, as in hand.c
 * Test:   tests/2_change/test_change_fingers.c */
#include "kinds.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { THUMB, INDEX, MIDDLE, RING, LITTLE, FINGERS, ALL_FOUR = FINGERS };
enum { ROOT, FURTHER, TIP, JOINTS };
/* Degrees. A finger: how far each joint is bent, 0 is straight on and below 0 back; and how far it is spread, to the thumb's side. The thumb: aside is how far it stands off the side of the hand, across how far it lies before the palm;
 * rolls is how far it is turned about its own length, NOT_KNOWN if it is not said. */
struct bent { bool is_said; double joints[JOINTS], spread, aside, across, rolls; };
static const double NOT_KNOWN = 1000;
static const double TIP_GOES = 0.65;                 /* of the joint before it; nobody can bend the last one alone */
static const double MOST = 110, MOST_BACK = -40;     /* degrees; no finger can do more */

static bool read_numbers(const char **at, double *to, int most, int *count)
{
    int end = 0;
    for (*count = 0; *count < most && sscanf(*at, " %lf%n", &to[*count], &end) == 1; *at += end, (*count)++) if (!(to[*count] >= MOST_BACK && to[*count] <= MOST)) return false;
    return true;
}

static bool read_shape(const char *words, struct bent of[FINGERS])
{
    static const char *const CALLED[] = { "thumb", "index", "middle", "ring", "little", "fingers" };
    static const double FANS[] = { 0, 1, 0, -1, -2 };    /* of spread: the middle finger stays */
    char word[16];
    int end = 0, said = 0;
    for (; sscanf(words, " %15s%n", word, &end) == 1; said++) {
        double numbers[5] = { 0 };
        int k = 0, count;
        words += end;
        while (k < _countof(CALLED) && strcmp(word, CALLED[k])) k++;
        if (!read_numbers(&words, numbers, 5, &count)) return false;
        if (!strcmp(word, "spread")) {
            if (count != 1) return false;
            for (int i = INDEX; i <= LITTLE; i++) of[i].spread = FANS[i] * numbers[0];
            continue;
        }
        if (k == _countof(CALLED) || (k == THUMB ? count < 4 : count < 2 || count > 3)) return false;
        if (k == THUMB) of[THUMB] = (struct bent){ true, { 0, numbers[2], numbers[3] }, 0, numbers[0], numbers[1], count > 4 ? numbers[4] : NOT_KNOWN };
        for (int i = INDEX; i <= LITTLE; i++) if (k == i || k == ALL_FOUR) {
            of[i].is_said = true;
            of[i].joints[ROOT] = numbers[0];
            of[i].joints[FURTHER] = numbers[1];
            of[i].joints[TIP] = count > 2 ? numbers[2] : numbers[1] * TIP_GOES;
        }
    }
    for (int i = INDEX; i <= LITTLE; i++) if (of[i].spread != 0 && !of[i].is_said) return false;
    return said > 0;
}

/* ---- As bones have it ---- */

static struct quat about(double x, double y, double z) { return turn_of((struct vec){ x / DEGREES, y / DEGREES, z / DEGREES }); }
static struct quat as_left(struct quat q, int side) { return side == LEFT ? q : (struct quat){ -q.x, -q.y, q.z, q.w }; }    /* the right hand is the left one's mirror picture */

/* How a finger lies as she was built: aside in the hand, bent, and rolled about its own length, in this order from the hand on. In all hands x runs back along a finger, and it is bent about z. */
struct finger_lies { double aside, back, rolls; };
static struct finger_lies lies_so(struct quat q)
{
    const struct vec x = turn_vec(q, (struct vec){ 1, 0, 0 });
    struct finger_lies l = { .aside = atan2(-x.z, x.x) * DEGREES, .back = asin(limit(x.y, -1, 1)) * DEGREES };
    const struct quat rest = both(back(both(about(0, l.aside, 0), about(0, 0, l.back))), q);
    l.rolls = same_round(2 * atan2(rest.x, rest.w)) * DEGREES;
    return l;
}

static struct quat finger_turn(const struct skeleton *s, int bone, int side, int finger, int joint, const struct bent *b)
{
    /* How far a thumb is rolled goes with where it lies: measured in the dance of the three, in which their hands are those of the game's clips. */
    static const double ROLLS = 104, ROLLS_ASIDE = -0.6, ROLLS_ACROSS = -0.4;
    const struct finger_lies built = lies_so(as_left(s->turn[bone], side));
    if (joint != ROOT) return as_left(about(0, 0, -b->joints[joint]), side);
    if (finger != THUMB) return as_left(both(both(about(0, built.aside - b->spread, 0), about(0, 0, -b->joints[ROOT])), about(built.rolls, 0, 0)), side);
    const double rolls = b->rolls == NOT_KNOWN ? ROLLS + ROLLS_ASIDE * b->aside + ROLLS_ACROSS * b->across : b->rolls;
    return as_left(both(both(about(0, -b->aside, 0), about(0, 0, -b->across)), about(rolls, 0, 0)), side);
}

static const char *shape_called(const struct dance_text *t, const char *name)
{
    for (int i = 0; i < t->shape_count; i++) if (!strcmp(t->shapes[i].name, name)) return t->shapes[i].words;
    return NULL;
}

static bool make_fingers(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    struct bent of[FINGERS] = { 0 };
    char name[TEXT_ROOM] = "";
    int end = 0, bent = 0;
    const char *shape = sscanf(words, " %63s %n", name, &end) == 1 && !words[end] ? shape_called(c->text, name) : NULL;
    if (end && !words[end] && !shape) return refuse(why, "no line \"shape\" of the dance's text is called %s.", name);
    if ((!change_asks(c, CHANGES_LEFT_HAND) && !change_asks(c, CHANGES_RIGHT_HAND)) || !read_shape(shape ? shape : words, of)) return refuse(why, "%s%s%s needs %s", shape ? "the shape " : "", shape ? name : "fingers", shape ? "" : ":", c->kind->needs);
    for (int i = 0; i < s->count; i++) for (int side = 0; side < SIDES; side++) {
        const int finger = change_asks(c, CHANGES_LEFT_HAND + side) ? body_finger(s->names[i], side) : -1;
        if (finger < 0 || !of[finger].is_said) continue;
        const char last = s->names[i][strlen("L Finger0")];    /* L Finger1, L Finger11 and L Finger12 */
        const int joint = last ? last - '0' : ROOT;
        if (joint < ROOT || joint > TIP) continue;
        c->waits[i] = finger_waits(finger);
        if (!c->to->turns[i]) continue;
        const struct quat turn = finger_turn(s, i, side, finger, joint, &of[finger]);
        for (int f = 0; f < c->count; f++) c->to->turns[i][f] = turn;
        bent++;
    }
    return bent || refuse(why, "the dance moves no such finger of that hand.");
}
const struct kind KIND_FINGERS = { "fingers", "left-hand, right-hand or hands, and the name of a line \"shape\", or degrees: index, middle, ring, little, or fingers for all four, each with how far it is bent at its root, further out, and at its tip if that is not to go along; "
                                              "spread; and thumb with how far aside, how far across the palm, and how far its two joints are bent, as in: hands fingers fingers 70 85 thumb 20 40 30 40", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_fingers };
