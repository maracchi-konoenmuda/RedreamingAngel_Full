/* soft_chest.h: a dancer's chest that gives way to her own arms: worked out for all frames of a dance at once, and given out for any moment.
 * In:     her file, with one outfit; her dance in it
 * Out:    how far each node of the cage round her chest goes at a moment; how deep an arm is still in her in a frame, and which bone of it
 * Test:   tests/shared/test_soft_chest.c
 *
 * All of it may be called from another thread than the one that draws, and nothing here is changed once it is there. */
#pragma once
#include "dance_text.h"
#include "soft_cage.h"

struct soft_chest;
struct soft_chest *soft_chest_begin(const struct character *her);    /* NULL if she has none that gives way. It hangs on the outfit alone, and takes some 0.15 s: several may begin side by side, each in a thread of its own. She has to stay open as long */
void soft_chest_end(struct soft_chest *c);                   /* NULL: nothing to do */
const struct soft_cage *soft_chest_cage(const struct soft_chest *c);    /* its nodes as she was built, and which drawn points go with them */

/* clip: her dance in that outfit. of: in its frames; those before and after it are cut off, and nothing gives way in them. c has to stay as long as what comes back. NULL if there is no memory for so many frames. */
struct soft_goes;
struct soft_goes *soft_chest_solve(const struct soft_chest *c, const struct clip *clip, struct frames of);
void soft_goes_end(struct soft_goes *g);                     /* NULL: nothing to do */
/* Of each node, m, as the bone of her spine sees it. Between two frames it is in between. share: of 1, by how much she is in that dance: goes is that much less. places: of her bones, as pose_place gives them.
 * False if nothing gives way then, and goes is left as it is. */
bool soft_chest_at(const struct soft_goes *g, double seconds, float share, const struct matrix *places, float (*goes)[3]);

struct frames soft_goes_frames(const struct soft_goes *g);   /* those that were worked out; last is before first if there are none */
struct soft_still { float deep; const char *bone; };         /* m; so deep the deepest spot of an arm is still in her, 0 if none is: then no flesh can make room, and the pose has to be changed. bone: by its name in her file, or NULL */
struct soft_still soft_still_in(const struct soft_goes *g, int frame);
