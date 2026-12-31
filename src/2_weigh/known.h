/* known.h: what has to be known of the dancers before they are given their weight: where each foot stands, how far her feet can carry her, when she is in the air, what she holds, and
 *          on which side of the other a limb passes; and by how much each number may give.
 * In:     how they dance now, and the lines "reach" of the dance's text
 * Out:    everything that src/shared/weighed.h asks for, in some frames
 * Test:   tests/2_weigh/test_weigh.c */
#pragma once
#include "figure.h"

struct dancing { const struct body *body, *other; const struct danced *moves; struct vec mark; const bool *accepted; const struct w_figure *figure; };    /* one of them; other: in her other outfit, or NULL; moves: from the first frame of the known ones on; figure: NULL, or hers if it was taken before */
struct known {
    struct weighed w;                                        /* all of it but what only the work itself needs */
    struct w_given *given;
    struct w_figure *figures;
    struct w_stand *stands;
    double built[MOST_DANCERS][W_SIDES];                     /* m; how high the ball of each foot is as she is built */
};

/* first: which frame of the timeline the first of these frames is. */
void known_take(const struct dancing *dancers, int dancer_count, int frames, const struct dance_text *text, int first, struct known *k);
/* The same of how they go once these numbers were put on them. What they hold, and where they look, stays as it was at first. No frame is free then. */
void known_again(struct known *k, const double *is);
void known_leave(struct known *k);
