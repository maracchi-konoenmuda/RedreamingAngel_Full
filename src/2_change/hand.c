/* hand.c: the kind of change in which a hand takes the shape that the game's animators gave it in a clip: a fist, a flat hand, or whatever that clip has.
 * In:     a clip of hers, one of its frames, and which hand of it
 * Out:    her fingers so; the hand itself and all else stay where they were. One finger comes after another
 * Test:   tests/2_change/test_change_alive.c */
#include "kinds.h"
#include "memory.h"
#include "warp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* What share of its way each finger waits, from the thumb on: a hand closes from the little finger to the index, and the thumb lays itself over them last. */
static const double WAITS[] = { 0.4, 0.3, 0.2, 0.1, 0 };

static int finger_of(const char *name, int side)    /* 0 the thumb, 4 the little finger; -1 if the bone is no finger of that hand */
{
    static const char *const FINGERS[SIDES] = { "L Finger", "R Finger" };
    size_t length = strlen(FINGERS[side]);
    int nth = strncmp(name, FINGERS[side], length) ? -1 : name[length] - '0';
    return nth >= 0 && nth < _countof(WAITS) ? nth : -1;
}

/* The bones of both hands need not have their axes alike: so what is mirrored is how each is turned from how she was built, as in mirror.c. */
static struct quat turned_beside(struct quat q) { return (struct quat){ q.x, -q.y, -q.z, q.w }; }

static bool shape_hand(struct change *c, const struct body *there, const struct moves *pose, int side, int from, char *why)
{
    const struct skeleton *s = &c->her->s, *t = &there->s;
    struct quat *round = room_for(t->count, sizeof *round), *mirrored = room_for(s->count, sizeof *mirrored);
    int fingers = 0;
    memcpy(round, t->round, t->count * sizeof *round);       /* the hand as she is built; only what hangs on it is asked for */
    memcpy(mirrored, s->round, s->count * sizeof *mirrored);
    for (int i = 0; i < t->count; i++) if (finger_of(t->names[i], from) >= 0) round[i] = both(round[t->parent[i]], turn_in(t, pose, i, 0));    /* a parent before its children */
    for (int i = 0; i < s->count; i++) {
        char name[NAME_ROOM];
        int nth = finger_of(s->names[i], side);
        if (nth < 0) continue;
        strcpy_s(name, sizeof name, s->names[i]);
        name[0] = from == LEFT ? 'L' : 'R';
        int other = skeleton_find(t, name);
        if (other < 0) continue;
        struct quat turn = turn_in(t, pose, other, 0);
        if (side != from) {
            mirrored[i] = both(turned_beside(both(round[other], back(t->round[other]))), s->round[i]);
            turn = unit_quat(both(back(mirrored[s->parent[i]]), mirrored[i]));
        }
        c->waits[i] = WAITS[nth];
        if (!c->to->turns[i]) continue;
        for (int f = 0; f < c->count; f++) c->to->turns[i][f] = turn;
        fingers++;
    }
    free(round);
    free(mirrored);
    return fingers || refuse(why, "the dance moves no finger of that hand.");
}

static bool make_hand(struct change *c, const char *words, char *why)
{
    char clip[TEXT_ROOM], which[8] = "";
    int frame = 0, end = 0, from = -1;
    struct body there;
    struct moves pose;
    bool right = sscanf(words, " %63s %d %n%7s %n", clip, &frame, &end, which, &end) >= 2 && end && !words[end];
    if (right && which[0]) { from = !strcmp(which, "left") ? LEFT : !strcmp(which, "right") ? RIGHT : -1; right = from >= 0; }
    if (!right || (!change_asks(c, CHANGES_LEFT_ARM) && !change_asks(c, CHANGES_RIGHT_ARM))) return refuse(why, "hand needs %s", c->kind->needs);
    if (!change_clip(c, clip, &there, why)) return false;
    if (frame < 0 || frame >= (int)there.clip->frames) return refuse(why, "the clip %s has only the frames 0 to %d.", clip, (int)there.clip->frames - 1);
    body_take(&there, frame, 1, &pose);
    for (int side = 0; right && side < SIDES; side++) if (change_asks(c, CHANGES_LEFT_ARM + side)) right = shape_hand(c, &there, &pose, side, from < 0 ? side : from, why);
    moves_free(&pose);
    return right;
}
const struct kind KIND_HAND = { "hand", "the end of a clip's name, one of its frames, and left or right if both hands are to be as that one of it, for left-arm, right-arm or arms, as in: arms hand Fist_Loop 20 left",
                                AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_hand };
