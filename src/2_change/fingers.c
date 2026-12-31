/* fingers.c: the kind of change in which fingers and thumb are bent by so many degrees each, for the shape of a hand that no clip has: a heart, or a fist with the thumb laid over it.
 * In:     how far each finger is bent at its root and further out, and spread; how the thumb lies; or the name of a line "shape" that says so
 * Out:    her fingers so; the hand itself and all else stay where they were. One finger comes after another, as in hand.c
 * Test:   tests/2_change/test_change_fingers.c */
#include "finger_turn.h"
#include "kinds.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { ALL_FOUR = FINGERS };
static const double TIP_GOES = 0.65;                 /* of the joint before it; nobody can bend the last one alone */

static bool read_numbers(const char **at, double *to, int most, int *count)
{
    int end = 0;
    for (*count = 0; *count < most && sscanf(*at, " %lf%n", &to[*count], &end) == 1; *at += end, (*count)++) if (!(to[*count] >= FINGER_BACK && to[*count] <= FINGER_BENDS)) return false;
    return true;
}

static bool read_shape(const char *words, struct finger_bent of[FINGERS])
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
        if (k == THUMB) of[THUMB] = (struct finger_bent){ true, { 0, numbers[2], numbers[3] }, 0, numbers[0], numbers[1], count > 4 ? numbers[4] : ROLLS_BY_ITSELF };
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

static const char *shape_called(const struct dance_text *t, const char *name)
{
    for (int i = 0; i < t->shape_count; i++) if (!strcmp(t->shapes[i].name, name)) return t->shapes[i].words;
    return NULL;
}

static bool make_fingers(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    struct finger_bent of[FINGERS] = { 0 };
    char name[TEXT_ROOM] = "";
    int end = 0, bent = 0;
    const char *shape = sscanf(words, " %63s %n", name, &end) == 1 && !words[end] ? shape_called(c->text, name) : NULL;
    if (end && !words[end] && !shape) return refuse(why, "no line \"shape\" of the dance's text is called %s.", name);
    if ((!change_asks(c, CHANGES_LEFT_HAND) && !change_asks(c, CHANGES_RIGHT_HAND)) || !read_shape(shape ? shape : words, of)) return refuse(why, "%s%s%s needs %s", shape ? "the shape " : "", shape ? name : "fingers", shape ? "" : ":", c->kind->needs);
    for (int i = 0; i < s->count; i++) for (int side = 0; side < SIDES; side++) {
        const int finger = change_asks(c, CHANGES_LEFT_HAND + side) ? body_finger(s->names[i], side) : -1;
        if (finger < 0 || !of[finger].is_said) continue;
        const int joint = finger_joint(s->names[i]);
        if (joint < 0) continue;
        c->waits[i] = finger_waits(finger);
        if (!c->was->turned[i]) continue;
        const struct quat turn = finger_turn(s, i, side, finger, joint, &of[finger]);
        for (int f = 0; f < c->count; f++) other_rows(c->to, i)[f].turn = turn;
        bent++;
    }
    return bent || refuse(why, "the dance moves no such finger of that hand.");
}
const struct kind KIND_FINGERS = { "fingers", "left-hand, right-hand or hands, and the name of a line \"shape\", or degrees: index, middle, ring, little, or fingers for all four, each with how far it is bent at its root, further out, and at its tip if that is not to go along; "
                                              "spread; and thumb with how far aside, how far across the palm, and how far its two joints are bent, as in: hands fingers fingers 70 85 thumb 20 40 30 40", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_fingers };
