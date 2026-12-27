/* drive.h: one dancer driven over the stage: she goes where she is asked to by the game's own in-town clips, and stops by them.
 * In:     her states and the moves between them; what she is asked for; how much time passes
 * Out:    her pose, on the stage
 * Test:   tests/5_play/test_drive.c */
#pragma once
#include "feet.h"
#include "pose.h"

struct asked { bool goes; float way; enum pace pace; };                 /* way: as the turn of a spot */

struct layer { int state; double at; float since, fades; };             /* s: in the state's clip; since it began to come in; until it is all there is */
enum { MOST_LAYERS = 8 };                                               /* more than ever come in at once: a fade takes at most a quarter of a second */
struct driven {
    bool is_on;
    struct asked asked;
    struct spot spot, was;           /* where she is; and where on her mark she was, in the dance */
    struct layer layers[MOST_LAYERS];    /* each covers those before it as it comes in; the last says what she does */
    int count;
    float turns;                     /* radians a second, that she is turned by beside what her clips turn */
    struct foot feet[FEET];
};

bool drive_can(const struct character *her);

/* Before each of these, now holds her pose by the dance, or as she stands in it, not placed on the stage yet; she goes over from that into being driven.
 * other: room for one more pose. stands: she stood in it, for so many seconds; or -1, and she was in the middle of the dance. */
void drive_begin(struct driven *d, const struct character *her, struct spot mark, double stands, const struct pose *now, struct pose *other);
void drive_pass(struct driven *d, const struct character *her, double seconds, struct pose *now, struct pose *other);
void drive_pose(const struct driven *d, const struct character *her, struct pose *now, struct pose *other);    /* places her too */

const char *drive_does(const struct driven *d, const struct character *her);    /* in one word */
