/* files.h: how the files of this step are laid out, number by number. models.py reads and writes two of them.
 * In:     nothing
 * Out:    the structures that lie in the files, and which kinds of file there are
 * Test:   tests/1_read/test_read.c
 *
 * All are little-endian, without gaps, and begin with file_head of src/shared/form.h. An outline is a count and as many lengths of runs, 4 bytes each (mask.h).
 *
 * people, from SAM 3.1, "SUN PEOP":    how many outlines; each: who as the model counts them, the picture, 4 bytes each, and the outline
 * outlines, "SUN OUTL":                reading_file.h of src/shared, as src/2_carry reads it too
 * task, for GEM-X, "SUN TASK":         file_task; of each frame the box round the dancer: left, top, right, bottom, in pixels of the picture; of each frame
 *                                      what is painted over
 * body, from GEM-X, "SUN GEMX":        how many frames and joints; the joints' names; where each is when she stands upright; and of each frame and joint
 *                                      where it is, how it is turned against its parent (axis times angle), and where in the picture it was seen: x, y, how sure
 * .reading, what comes out: reading_file.h of src/shared
 *
 * Places are metres as the camera sees them: x to the right, y down, z away. Turns are quaternions x, y, z, w in the same space. */
#pragma once
#include "reading_file.h"
#include <stdint.h>

extern const struct file_kind PEOPLE_FILE, TASK_FILE, BODY_FILE;

struct file_task { int32_t frames, mirrored; float focal, middle_x, middle_y, wider; };    /* the lens in pixels; wider: so many times the usual crop */
