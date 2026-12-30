/* follow.h: where in the picture each dancer of the rehearsal video and her hands are, frame by frame of a section, and how fast the hands go.
 * In:     the lines "reading" of the dance's text, and the files that they name, of both kinds
 * Out:    that, for each dancer; or why it cannot be used
 * Test:   tests/1_poses/test_poses.c */
#pragma once
#include "bone_name.h"
#include "dance_text.h"

struct sighted {                             /* one frame */
    bool is_read, hidden;                    /* hidden: behind another, or not found; what was read there is a guess */
    double faster;                           /* m/s, in the picture, against her neck: the faster one of her wrists */
    double hands[SIDES][2], sure[SIDES];     /* pixels of the video, the knuckles; 0 to 1, how surely they were seen. Left and right are her own */
    double around[2][2];                     /* pixels; from and to, of all her joints */
    double a_metre;                          /* pixels of the video, as far away as she is */
    bool has_face;                           /* false if the reading has no eyes */
    double faces;                            /* degrees, as view_faces of view.h: 0 to the camera, 90 to the right of the picture, -90 to its left */
};
struct followed { struct frames of; struct sighted *at; };    /* of: of the timeline, the same for all dancers */

/* followed: room for as many as there are dancers. of: may go on beyond the end of what was read; it is cut there. size: of the video's picture, pixels. */
bool follow(const struct dance_text *text, const wchar_t *data, struct frames of, struct followed *followed, int size[2], char why[REASON_ROOM]);
void follow_free(struct followed *followed, int count);
