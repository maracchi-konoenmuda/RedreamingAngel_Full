/* reading.h: a dancer as she was read: three ways, and those made one.
 * In:     the three files of GEM-X; or a .reading
 * Out:    a .reading; or what is in it
 * Test:   tests/1_read/test_read.c */
#pragma once
#include "bones.h"
#include "bytes.h"
#include "files.h"
#include "people.h"
#include "task.h"

/* bodies: a file of GEM-X for each of the three ways. */
bool reading_make(const wchar_t *const bodies[WAYS], const struct outlines *o, int dancer, const struct lens *lens, struct bytes *made, char why[REASON_ROOM]);

struct joints { const float (*places)[3], (*turns)[4]; };    /* frame by frame, joint by joint */
struct reading {
    const uint8_t *file;
    const struct file_reading *head;
    struct bones bones;
    const float (*still)[3];
    struct joints one, ways[WAYS];          /* one: the three made one */
    const float (*points[WAYS])[3];         /* where in the picture each was seen: x, y, how sure */
    const uint32_t *doubts;                 /* of each frame, enum doubt */
    const int32_t *areas;                   /* of each frame, pixels of an outline */
};
bool reading_open(const wchar_t *path, struct reading *r, char why[REASON_ROOM]);
void reading_close(struct reading *r);
