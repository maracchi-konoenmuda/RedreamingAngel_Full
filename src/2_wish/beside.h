/* beside.h: how far a dancer of ours is from the one in the rehearsal video whose steps she takes, by the same yardstick as the check.
 * In:     the readings of the video, and where her joints are on the stage
 * Out:    for each joint that is held against the dancer's, how far off it is
 * Test:   tests/2_wish/test_numbers.c */
#pragma once
#include "dance_text.h"
#include "exact.h"

enum { MIDDLE_JOINTS = 5, SIDE_JOINTS = 8, ALL_JOINTS = MIDDLE_JOINTS + 2 * SIDE_JOINTS };    /* in this order: pelvis, two of the spine, neck and head; then of the left side and of the right one: hip, knee, ankle, ball of the foot, shoulder, elbow, wrist, fingers */
enum { BESIDE_JOINTS = 16 };                                 /* those that are held against the dancer's */
extern const char *const BESIDE_NAMES[BESIDE_JOINTS];

struct off_by { bool is_shown; double right, down, back; };  /* m, at the dancer's distance; back: by how much she is further from the camera, which the picture hardly shows */

struct beside;                                               /* one dancer in some frames of the timeline */
/* around: some frames more on both sides, by which it is told how she stands usually. built: her joints as she was built. NULL, and why, if nothing was read of her in one of the frames of. */
struct beside *beside_open(const struct dance_text *text, const wchar_t *data, int dancer, struct frames of, struct frames around, const struct vec built[ALL_JOINTS], char why[REASON_ROOM]);
void beside_close(struct beside *b);
/* How high her feet are while they stand, by so many frames. joints: ALL_JOINTS rows of so many. */
void beside_stands(struct beside *b, const struct vec *joints, int count);
/* How she goes without what is looked for, joints as for beside_off, but in all frames around: from here on, of her body and her legs only what goes otherwise counts, and not that she stands elsewhere, wanders
 * off slowly, or leans a little all the time. Hips, head and shoulders count as they are seen from the middle of head and shoulders, as the dancer in the video steps along as she sways, and ours may stand; where
 * that middle is itself is the last of the joints. Toes count where they stand; a knee as it is seen from its hip and its toes; an ankle from its toes, as that tells how the foot is rolled; elbows and wrists from their
 * shoulder. */
void beside_place(struct beside *b, const struct vec *joints);
/* joints: ALL_JOINTS rows, of all the frames that were asked for. off: of each frame all BESIDE_JOINTS. Several cores may ask at once. */
void beside_off(const struct beside *b, const struct vec *joints, struct off_by *off);
