/* reading_file.h: a .reading: a dancer of the rehearsal video as she was read three ways, and those made one. src/1_read writes it.
 * In:     a .reading
 * Out:    what is in it, or why it cannot be used
 * Test:   tests/1_read/test_read.c
 *
 * .reading, what comes out, "SUN READ": file_reading; the joints' names; where each is when she stands upright; of each frame and joint where it is, and
 *                                      how it is turned; of each frame its doubts (enum doubt), and how many pixels of her are seen, 4 bytes each; and
 *                                      of each of the three ways: where the joints are, how they are turned, and where in the picture they were seen
 *
 * outlines, dancers.outlines, "SUN OUTL": file_outlines; the dancers' names, NAME_ROOM letters each; of each frame an outline of each dancer, as many pixels as a mask has,
 *                                      row by row: how many runs of them, and their lengths, 4 bytes each. The first is of pixels outside and may be 0
 *
 * Both are little-endian, without gaps, and begin with file_head of form.h. Places are metres as the camera sees them: x to the right, y down, z away. Turns are
 * quaternions x, y, z, w in the same space. What was read mirrored is turned back already. */
#pragma once
#include "bones.h"
#include "reader.h"
#include <stdint.h>

extern const struct file_kind READING_FILE, OUTLINES_FILE;

enum way { AS_FILMED, MIRRORED, WIDER, WAYS };                 /* how a dancer is read; three times, so that what one has wrong becomes a third as large */
enum doubt { HIDDEN = 1, NOT_FOUND = 2, APART = 4 };           /* of a frame; more than one may be true */

/* first: which frame of the video, counted from 0; the video and the song begin together. The lens in pixels. */
struct file_reading { char dancer[NAME_ROOM]; int32_t first, frames, joints; float focal, middle_x, middle_y; };

enum { MASK_WIDE = 960, MASK_HIGH = 540, MASK_PIXELS = MASK_WIDE * MASK_HIGH };    /* half of the video's size each way: the edge of an outline is no surer */
struct file_outlines { int32_t first, frames, dancers; };      /* first: which frame of the video, counted from 0 */

struct joints { const float (*places)[3], (*turns)[4]; };    /* frame by frame, joint by joint */
struct reading {
    const uint8_t *file;
    const struct file_reading *head;
    struct bones bones;
    const float (*still)[3];
    struct joints one, ways[WAYS];          /* one: the three made one */
    const float (*points[WAYS])[3];         /* where in the picture each was seen: x, y, how sure */
    const uint32_t *doubts;                 /* of each frame, enum doubt */
    const int32_t *areas;                   /* of each frame, pixels of an outline */
};
bool reading_open(const wchar_t *path, struct reading *r, char why[REASON_ROOM]);
void reading_close(struct reading *r);
