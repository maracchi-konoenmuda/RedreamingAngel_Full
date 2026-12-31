/* movement.h: a movement as it is stored: a .motion, on the skeleton of a figure that is not in the dance.
 * In:     the file
 * Out:    how the bones go in some of its frames; and the bytes of a new file, in which these frames are others and all else is the same bit by bit
 * Test:   tests/2_carry/test_carry.c
 *
 * A .motion is little-endian: "MOTION01"; how many frames, 4 bytes; how many a second, a float; how many bones and how many shapes of the face, 4 bytes each.
 * Then of each bone its name, NAME_ROOM letters, and for each frame where it is and how it is turned as its parent sees it: 7 floats, x y z and x y z w.
 * Then of each shape its name, and for each frame a float: how much there is of it. */
#pragma once
#include "dance_text.h"
#include "skeleton.h"

struct movement {
    uint8_t *bytes;
    size_t size;
    int frames, bone_count;
    int *bones;                  /* of each bone of the skeleton, which of those in the movement it is, or -1 */
};

int movement_frames(const wchar_t *path);    /* how many a file has, without opening it whole; 0 if it cannot be read */
bool movement_read(const wchar_t *path, struct movement *movement, char why[REASON_ROOM]);    /* its bytes alone, whatever skeleton it is on: bones is NULL. Close it too */
bool movement_open(const wchar_t *path, const struct skeleton *s, struct movement *movement, char why[REASON_ROOM]);
void movement_close(struct movement *movement);

/* Of the bones that are in the movement: frames from first on, so many. Before its beginning and beyond its end it stays as it is there. */
void movement_take(const struct movement *movement, const struct skeleton *s, int first, int count, struct moves *m);
bool movement_is_like(const struct movement *one, const struct movement *other);    /* as long, and of the same bones and shapes */
bool movement_has_same_bones(const struct movement *one, const struct movement *other);    /* in the same order; it may be longer or shorter, and have another face */
const char *movement_bone(const struct movement *movement, int bone);                      /* what one of its bones is called in it */
/* One bone goes over into how another movement has it, whose frames are earlier by so many: share, of each of these frames, how much of that is there; where it is 1 the numbers are the same bit by bit. */
void movement_go_over(struct movement *to, const struct movement *other, int bone, struct frames of, int earlier, const double *share);
void movement_copy(struct movement *to, const struct movement *from, int first, int last);    /* all that these frames hold, bones and shapes; both have to be alike */
void movement_put(struct movement *movement, const struct skeleton *s, int first, const struct moves *m, const bool *moved);    /* only the bones that moved; the first frame of m is first */
