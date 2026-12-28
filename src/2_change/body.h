/* body.h: a dancer in one outfit as the changes see her: which bone belongs to which part of her, and how all of them go in some frames.
 * In:     her character and her dance in that outfit
 * Out:    her bones by part; their places and turns in doubles, frame by frame; poses, and which way she faces
 * Test:   tests/2_change/test_change.c */
#pragma once
#include "bend.h"
#include "clip.h"
#include "dance_text.h"

enum { OF_NO_PART = -1 };                            /* what hangs on none of them, such as a thing on the stage */
struct body {
    const struct character *her;
    const struct clip *clip;                         /* how she goes before any change */
    struct skeleton s;
    int *part;                                       /* of each bone: enum changed_part, or OF_NO_PART */
    int *partner;                                    /* the bone on her other side; itself if it is in the middle; -1 if there is none that is built alike */
};

/* like: NULL, or whose names are to be used, so that the same bone is called the same with all of them. */
bool body_open(struct body *b, const struct character *her, const struct clip *clip, const struct skeleton *like, char why[REASON_ROOM]);
void body_close(struct body *b);

/* So many frames of the dance from first on; before its beginning and behind its end she stays as she is there. Only bones that the dance moves have rows. */
void body_take(const struct body *b, int first, int count, struct moves *m);

void moves_copy(const struct moves *from, int first, int count, struct moves *to);    /* some of its frames */
int body_finger(const char *name, int side);         /* 0 the thumb to 4 the little finger, of whichever of its bones; -1 if it is no finger of that hand */
static inline bool same_vec(struct vec a, struct vec b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
static inline bool same_quat(struct quat a, struct quat b) { return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w; }

/* Where the bones of a pose are to be in the room: put into it as their parents see them. The pose has to be followed anew afterwards. */
void body_put_place(struct posed *p, int bone, struct vec at);
void body_turn(struct posed *p, int bone, struct quat by);    /* turned in the room about where it is; what hangs on it goes along */
void body_store(const struct posed *p, int bone, struct moves *m, int frame);    /* as it now is in the pose, if the dance moves it */

double body_faces(const struct skeleton *s, struct quat round, int bone);        /* radians; which way a bone that is turned so faces: 0 is towards the audience, a quarter round its left */
struct quat body_share(struct quat by, double share);                            /* so much of a turn, the way round in which it is written down */
