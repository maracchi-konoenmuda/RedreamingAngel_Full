/* bones.h: the skeleton that GEM-X reads: which joint hangs on which, and how each is turned in space.
 * In:     the joints' names, and how each is turned against its parent
 * Out:    how each is turned as the camera sees it
 * Test:   tests/1_read/test_read.c */
#pragma once
#include "form.h"
#include "reason.h"
#include <stdbool.h>

enum { MOST_JOINTS = 128 };                     /* GEM-X has 77 */

struct bones {
    int count;
    char names[MOST_JOINTS][NAME_ROOM];
    int parent[MOST_JOINTS];                    /* comes before its children; -1 for the hips */
    int other[MOST_JOINTS];                     /* the same joint of the other side, or itself: which it is in a mirror */
    bool of_body[MOST_JOINTS];                  /* not of a finger or the face, nor the tip of anything: what a dancer's pose is judged by */
};

bool bones_know(struct bones *b, const char (*names)[NAME_ROOM], int count, char why[REASON_ROOM]);
int bones_find(const struct bones *b, const char *name);    /* -1 if there is none */

void turn_by(const double a[4], const double b[4], double made[4]);          /* first b, then a */
void turn_place(const double turn[4], const double from[3], double to[3]);

/* against: axis times angle of each joint. turned: x, y, z, w. */
void bones_turn(const struct bones *b, const float (*against)[3], double (*turned)[4]);
