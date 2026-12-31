/* drawn.h: a dancer as the graphics card draws her: her points, triangles and colors once, and how her bones go in the frames that are asked for.
 * In:     a character in one outfit, her dance, and how she goes with the wished changes
 * Out:    what sheet_asks.h asks for
 * Test:   tests/2_wish/test_pictures.c */
#pragma once
#include "at_work.h"
#include "pose.h"
#include "sheet_asks.h"

struct card_figure;
struct card_figure *drawn_begin(const struct character *her);    /* NULL if the card has no room */

/* Of so many frames of the dance, one pose after another: first as she is on the stage, and then all of them once more so many times larger around where her feet stand.
 * places: where her bones are, bone_count for each pose. */
struct drawn_poses { sheet_matrix *joints; float *shapes; struct matrix *places; };
/* How she is in one frame of the dance as it was carried over, with these movements laid on it; not yet placed. nth: which frame of goes that is. */
void drawn_pose(const struct at_work *w, int her, const struct danced *goes, int nth, int frame, struct pose *pose);
struct drawn_poses drawn_take(const struct at_work *w, int her, const int *frames, int count, double larger);
void drawn_leave(struct drawn_poses *p);
