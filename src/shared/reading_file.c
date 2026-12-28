/* reading_file.c: reads a .reading: a dancer of the rehearsal video as she was read three ways, and those made one.
 * In:     a .reading
 * Out:    what is in it, or why it cannot be used
 * Test:   tests/1_read/test_read.c */
#include "reading_file.h"

const struct file_kind READING_FILE = { "SUN READ", 1, "a reading" };
const struct file_kind OUTLINES_FILE = { "SUN OUTL", 1, "a file of the dancers' outlines" };

static bool take_joints(struct reader *from, size_t all, struct joints *j)
{
    j->places = take(from, all, sizeof *j->places, "the joints");
    j->turns = j->places ? take(from, all, sizeof *j->turns, "the turns") : NULL;
    return j->turns != NULL;
}

bool reading_open(const wchar_t *path, struct reading *r, char why[REASON_ROOM])
{
    struct reader from = { .why = why };
    *r = (struct reading){ .file = file_open(path, &READING_FILE, &from) };
    const struct file_reading *h = r->head = r->file ? take(&from, 1, sizeof *r->head, "its beginning") : NULL;
    bool right = h && ((h->frames > 0 && h->joints > 0 && h->joints <= MOST_JOINTS && h->first >= 0 && ends(h->dancer, NAME_ROOM)) || refuse(why, "its numbers make no sense."));
    const void *names = right ? take(&from, h->joints, NAME_ROOM, "the names") : NULL;
    size_t frames = right ? h->frames : 0, all = right ? frames * h->joints : 0;
    right = names && bones_know(&r->bones, names, h->joints, why) && (r->still = take(&from, h->joints, sizeof *r->still, "how she stands")) != NULL
         && take_joints(&from, all, &r->one) && (r->doubts = take(&from, frames, sizeof *r->doubts, "the doubts")) != NULL
         && (r->areas = take(&from, frames, sizeof *r->areas, "how much is seen")) != NULL;
    for (int w = 0; right && w < WAYS; w++)
        right = take_joints(&from, all, &r->ways[w]) && (r->points[w] = take(&from, all, sizeof **r->points, "the places in the picture")) != NULL;
    if (!right) reading_close(r);
    return right;
}

void reading_close(struct reading *r)
{
    file_close(r->file);
    *r = (struct reading){ 0 };
}
