/* sole_lines.h: how far away a shoe is that stands, by the line of its sole in the picture: the lowest edge of the dancer's outline where the shoe is.
 * In:     the outlines of a reading; the reading as the camera saw it; how the camera moved
 * Out:    in each picture and of each foot, how far ahead of the camera the middle of the shoe is on the studio's floor
 * Test:   tests/2_carry/test_camera_moves.c */
#pragma once
#include "bone_name.h"
#include "camera_moves.h"
#include "dance_text.h"

/* The lowest row of each outline in each column. */
struct lowest_edges { int first, frames, dancers; char (*names)[NAME_ROOM]; short *rows; };    /* first: frame of the video; rows: frame by frame, dancer by dancer, MASK_WIDE each; -1 where there is none */
bool lowest_edges_open(const wchar_t *path, struct lowest_edges *edges, char why[REASON_ROOM]);
void lowest_edges_free(struct lowest_edges *edges);

struct sole_lines { int pictures; double *away[SIDES]; };    /* m from where the camera stood; NAN where the shoe is hidden, or does not lie flat on the floor */
void sole_lines_find(const struct lowest_edges *edges, const char *dancer, const struct seen *seen, const struct studio *still, const struct camera_moves *moves, struct sole_lines *lines);
void sole_lines_free(struct sole_lines *lines);
