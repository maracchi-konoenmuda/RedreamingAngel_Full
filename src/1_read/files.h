/* files.h: how the files of this step are laid out, number by number. models.py reads and writes two of them.
 * In:     nothing
 * Out:    the structures that lie in the files, and which kinds of file there are
 * Test:   tests/1_read/test_read.c
 *
 * All are little-endian, without gaps, and begin with file_head of src/shared/form.h. An outline is a count and as many lengths of runs, 4 bytes each (mask.h).
 *
 * people, from SAM 3.1, "SUN PEOP":    how many outlines; each: who as the model counts them, the picture, 4 bytes each, and the outline
 * outlines, "SUN OUTL":                file_outlines; the dancers' names, NAME_ROOM letters each; of each frame an outline of each dancer
 * task, for GEM-X, "SUN TASK":         file_task; of each frame the box round the dancer: left, top, right, bottom, in pixels of the picture; of each frame
 *                                      what is painted over
 * body, from GEM-X, "SUN GEMX":        how many frames and joints; the joints' names; where each is when she stands upright; and of each frame and joint
 *                                      where it is, how it is turned against its parent (axis times angle), and where in the picture it was seen: x, y, how sure
 * .reading, what comes out, "SUN READ": file_reading; the joints' names; where each is when she stands upright; of each frame and joint where it is, and
 *                                      how it is turned; of each frame its doubts (enum doubt), and how many pixels of her are seen, 4 bytes each; and
 *                                      of each of the three ways: where the joints are, how they are turned, and where in the picture they were seen
 *
 * Places are metres as the camera sees them: x to the right, y down, z away. Turns are quaternions x, y, z, w in the same space. In a .reading a mirrored
 * reading is turned back already. */
#pragma once
#include "reader.h"
#include <stdint.h>

extern const struct file_kind PEOPLE_FILE, OUTLINES_FILE, TASK_FILE, BODY_FILE, READING_FILE;

enum way { AS_FILMED, MIRRORED, WIDER, WAYS };                 /* how a dancer is read; three times, so that what one has wrong becomes a third as large */
enum doubt { HIDDEN = 1, NOT_FOUND = 2, APART = 4 };           /* of a frame; more than one may be true */

struct file_outlines { int32_t first, frames, dancers; };      /* first: which frame of the video, counted from 0 */
struct file_task { int32_t frames, mirrored; float focal, middle_x, middle_y, wider; };    /* the lens in pixels; wider: so many times the usual crop */
struct file_reading { char dancer[NAME_ROOM]; int32_t first, frames, joints; float focal, middle_x, middle_y; };
