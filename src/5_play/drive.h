/* drive.h: one dancer driven over the stage: she goes where she is asked to by the game's own in-town clips, and stops by them.
 * In:     her states and the moves between them; what she is asked for; how much time passes
 * Out:    her pose, on the stage
 * Test:   tests/5_play/test_drive.c */
#pragma once
#include "feet.h"
#include "swing.h"

struct asked { bool goes; float way; enum pace pace; };                 /* way: as the turn of a spot */

struct layer { int state; double at; float since, fades; };             /* s: in the state's clip; since it began to come in; until it is all there is */
enum { MOST_LAYERS = 8 };                                               /* more than ever come in at once: a clip is hardly left again before it has come in */
struct driven {
    bool is_on;
    struct asked asked;
    struct spot spot, was;           /* where she is; and where on her mark she was, in the dance */
    struct layer layers[MOST_LAYERS];    /* each covers those before it as it comes in; the last says what she does */
    int count;
    float turn_speed;                /* radians a second, that she is turned by beside what her clips turn */
    float round_x, round_z;          /* m/s, that this takes her round the planted foot */
    float leaves_dance;              /* s, in which she goes over from the dance; 0 if she stood */
    struct foot feet[FEET];
};

extern const double LONGEST_STEP;    /* s; after a halt she, and the camera, go on from where they are, without a leap */

bool drive_can(const struct character *her);

/* Before each of these, now holds her pose by the dance, or as she stands in it, not placed on the stage yet; she goes over from that into being driven.
 * other: room for one more pose. stood: for so many seconds, if she was not in the dance; leaves_dance is 0 then. */
void drive_begin(struct driven *d, const struct character *her, struct spot mark, float leaves_dance, double stood, struct pose *now, struct pose *other);
void drive_pass(struct driven *d, const struct character *her, double seconds, struct pose *now, struct pose *other);
void drive_pose(const struct driven *d, const struct character *her, struct pose *now, struct pose *other);    /* places her too */

/* As she is between two passes that follow each other, a share of the way from the one to the other: what is seen decides nothing that the next pass could decide otherwise. */
struct driven drive_between(const struct driven *before, const struct driven *after, float share);
void drive_clips_pose(const struct driven *d, const struct character *her, struct pose *now, struct pose *other);    /* her pose by the clips alone, seen from her spot: not placed, and no leg is bent */
void drive_pose_between(const struct driven *between, const struct character *her, float share, struct pose *now, const struct pose *after);    /* now: her pose by the clips before, and then the one between. Places her too */

/* Which clips she is in, and by how much, for what swings on her. in: has room for MOST_LAYERS more than the first count, which say it of the dance that she leaves, or of standing in it.
 * Gives back how many there are then. */
int drive_clips(const struct driven *d, const struct character *her, struct in_clip in[], int count);

float drive_in_dance(const struct driven *d);    /* by how much of 1 she is still in the dance that she leaves */

const char *drive_does(const struct driven *d, const struct character *her);    /* in one word */
