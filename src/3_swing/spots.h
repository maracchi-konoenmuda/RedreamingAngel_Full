/* spots.h: keeps what hangs out of a dancer: spots on it, at its ends, along it and between the strips of a skirt, are pushed out of round bodies on her bones.
 * In:     what hangs on her, and where her bones are
 * Out:    the spots; the ends of the pieces, moved so that no spot is deeper in a body than as she stands
 * Test:   tests/3_swing/test_hang.c */
#pragma once
#include "hanging.h"
#include "stage.h"

void spots_find(struct hanging *h, const struct standing *stands);

/* Where the bodies are at the moment. lines: room for as many as there are. */
struct line { struct vec from, way; double square; };        /* square: of how long it is */
void spots_bodies(const struct hanging *h, const struct vec *at, const struct quat *round, struct line *lines);
void spots_push(struct hanging *h, const struct line *lines, const struct vec *at, const struct quat *round);
/* Only what a line "kept-off" names, and that not quite as far out: so much nearer it may come, in m. False if nothing was to be moved. */
bool spots_push_kept(struct hanging *h, const struct line *lines, const struct vec *at, const struct quat *round, double nearer);
