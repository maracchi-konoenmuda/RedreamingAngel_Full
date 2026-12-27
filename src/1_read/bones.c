/* bones.c: the skeleton that GEM-X reads: which joint hangs on which, and how each is turned in space.
 * In:     the joints' names, and how each is turned against its parent
 * Out:    how each is turned as the camera sees it
 * Test:   tests/1_read/test_read.c */
#include "bones.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static const char LEFT[] = "Left", RIGHT[] = "Right", HIPS[] = "Hips";

/* What hangs on what. # stands for Left and for Right. Fingers are not here: each of their joints hangs on the one before it. */
static const struct { const char *name, *parent; bool of_body; } HANGS[] = {
    { "Spine1", HIPS, true }, { "Spine2", "Spine1", true }, { "Chest", "Spine2", true }, { "Neck1", "Chest", true }, { "Neck2", "Neck1", true },
    { "Head", "Neck2", true }, { "HeadEnd", "Head", false }, { "Jaw", "Head", false }, { "LeftEye", "Head", false }, { "RightEye", "Head", false },
    { "#Shoulder", "Chest", true }, { "#Arm", "#Shoulder", true }, { "#ForeArm", "#Arm", true }, { "#Hand", "#ForeArm", true },
    { "#Leg", HIPS, true }, { "#Shin", "#Leg", true }, { "#Foot", "#Shin", true }, { "#ToeBase", "#Foot", true }, { "#ToeEnd", "#ToeBase", false },
};

static const char *side_of(const char *name)
{
    return !strncmp(name, LEFT, strlen(LEFT)) ? LEFT : !strncmp(name, RIGHT, strlen(RIGHT)) ? RIGHT : "";
}

/* #Hand and Left: LeftHand */
static void on_side(const char *pattern, const char *side, char name[NAME_ROOM])
{
    sprintf_s(name, NAME_ROOM, "%s%s", *pattern == '#' ? side : "", pattern + (*pattern == '#'));
}

int bones_find(const struct bones *b, const char *name)
{
    for (int i = 0; i < b->count; i++) if (!strcmp(b->names[i], name)) return i;
    return -1;
}

static int parent_of(const struct bones *b, int joint, bool *of_body)
{
    const char *name = b->names[joint], *side = side_of(name);
    char pattern[NAME_ROOM], hand[NAME_ROOM], parent[NAME_ROOM];
    for (int i = 0; i < _countof(HANGS); i++) {
        on_side(HANGS[i].name, side, pattern);
        if (strcmp(pattern, name)) continue;
        *of_body = HANGS[i].of_body;
        on_side(HANGS[i].parent, side, parent);
        return bones_find(b, parent);
    }
    on_side("#Hand", side, hand);
    if (!*side || strncmp(name, hand, strlen(hand))) return -1;
    return strchr(name, '1') ? bones_find(b, hand) : joint - 1;    /* a finger begins at the hand */
}

bool bones_know(struct bones *b, const char (*names)[NAME_ROOM], int count, char why[REASON_ROOM])
{
    if (count < 1 || count > MOST_JOINTS) return refuse(why, "it has %d joints.", count);
    memset(b, 0, sizeof *b);
    b->count = count;
    for (int i = 0; i < count; i++) {
        if (!memchr(names[i], 0, NAME_ROOM)) return refuse(why, "the name of a joint has no end.");
        strcpy_s(b->names[i], NAME_ROOM, names[i]);
    }
    if (strcmp(b->names[0], HIPS)) return refuse(why, "its first joint is not %s.", HIPS);
    b->parent[0] = -1;
    b->of_body[0] = true;
    for (int i = 0; i < count; i++) {
        char other[NAME_ROOM];
        const char *side = side_of(b->names[i]);
        if (i && ((b->parent[i] = parent_of(b, i, &b->of_body[i])) < 0 || b->parent[i] >= i)) return refuse(why, "joint %s hangs on nothing that comes before it.", b->names[i]);
        strcpy_s(other, NAME_ROOM, b->names[i]);
        if (*side && _snprintf_s(other, NAME_ROOM, _TRUNCATE, "%s%s", side == LEFT ? RIGHT : LEFT, b->names[i] + strlen(side)) < 0) return refuse(why, "a joint's name is too long.");
        if ((b->other[i] = bones_find(b, other)) < 0) return refuse(why, "joint %s has none on the other side.", b->names[i]);
    }
    return true;
}

void turn_by(const double a[4], const double b[4], double made[4])
{
    double c[4] = { a[3] * b[0] + a[0] * b[3] + a[1] * b[2] - a[2] * b[1], a[3] * b[1] - a[0] * b[2] + a[1] * b[3] + a[2] * b[0],
                    a[3] * b[2] + a[0] * b[1] - a[1] * b[0] + a[2] * b[3], a[3] * b[3] - a[0] * b[0] - a[1] * b[1] - a[2] * b[2] };
    memcpy(made, c, sizeof c);
}

void turn_place(const double t[4], const double from[3], double to[3])
{
    const double back[4] = { -t[0], -t[1], -t[2], t[3] }, place[4] = { from[0], from[1], from[2], 0 };
    double turned[4];
    turn_by(t, place, turned);
    turn_by(turned, back, turned);
    memcpy(to, turned, 3 * sizeof *to);
}

static void of_axis(const float axis[3], double turn[4])
{
    double angle = sqrt((double)axis[0] * axis[0] + (double)axis[1] * axis[1] + (double)axis[2] * axis[2]);
    double scale = angle > 1e-9 ? sin(angle / 2) / angle : 0.5;    /* below that the angle cannot be divided by, and a half is right to the last digit */
    for (int i = 0; i < 3; i++) turn[i] = axis[i] * scale;
    turn[3] = cos(angle / 2);
}

void bones_turn(const struct bones *b, const float (*against)[3], double (*turned)[4])
{
    for (int i = 0; i < b->count; i++) {
        double own[4];
        of_axis(against[i], own);
        if (b->parent[i] < 0) memcpy(turned[i], own, sizeof own);
        else turn_by(turned[b->parent[i]], own, turned[i]);
    }
}
