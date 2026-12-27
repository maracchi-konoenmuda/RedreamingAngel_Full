/* task.h: what GEM-X is given of one dancer: where she is in each picture, and what has to be painted over so that she is alone in it.
 * In:     the outlines of all dancers, the lens, and one of the three ways to read
 * Out:    a file with the task
 * Test:   tests/1_read/test_read.c */
#pragma once
#include "bytes.h"
#include "files.h"
#include "people.h"

struct lens { float focal, middle_x, middle_y; };    /* pixels of the video's picture. The camera stands still */
bool lens_open(const wchar_t *path, struct lens *lens, char why[REASON_ROOM]);

bool task_make(const struct outlines *o, int dancer, enum way way, const struct lens *lens, struct bytes *made, char why[REASON_ROOM]);
