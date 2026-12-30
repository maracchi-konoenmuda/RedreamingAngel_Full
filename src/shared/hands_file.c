/* hands_file.c: reads a .hands: the hands of all dancers of the rehearsal video as WiLoR read them from its pictures.
 * In:     a .hands
 * Out:    what is in it, or why it cannot be used
 * Test:   tests/1_hands/test_read_hands.c */
#include "hands_file.h"
#include <math.h>
#include <string.h>

const struct file_kind HANDS_FILE = { "SUN HAND", 1, "a reading of hands" };
enum { MOST_FRAMES = 1 << 20, MOST_WHO = 64 };   /* some five hours of video, and far more than dancers: what is beyond is no such file */

bool hands_open(const wchar_t *path, struct hands *h, char why[REASON_ROOM])
{
    struct reader from = { .why = why };
    *h = (struct hands){ .file = file_open(path, &HANDS_FILE, &from) };
    h->head = h->file ? take(&from, 1, sizeof *h->head, "its beginning") : NULL;
    bool right = h->head && ((h->head->first >= 0 && h->head->frames > 0 && h->head->frames <= MOST_FRAMES && h->head->dancers > 0 && h->head->dancers <= MOST_WHO) || refuse(why, "its numbers make no sense."));
    right = right && (h->names = take(&from, h->head->dancers, NAME_ROOM, "the names")) != NULL;
    for (int i = 0; right && i < h->head->dancers; i++) right = ends(h->names[i], NAME_ROOM) || refuse(why, "a name in it has no end.");
    right = right && (h->all = take(&from, (size_t)h->head->dancers * 2 * h->head->frames * HAND_SIZES, sizeof *h->all, "the hands")) != NULL;
    if (!right) hands_close(h);
    return right;
}

void hands_close(struct hands *h)
{
    file_close(h->file);
    *h = (struct hands){ 0 };
}

int hands_whose(const struct hands *h, const char *dancer)
{
    int i = 0;
    while (i < h->head->dancers && strcmp(h->names[i], dancer)) i++;
    return i < h->head->dancers ? i : -1;
}

hand_seen *hands_at(const struct hands *h, int dancer, int side, int frame, int size)
{
    const int at = frame - h->head->first;
    if (at < 0 || at >= h->head->frames) return NULL;
    hand_seen *seen = &h->all[(((size_t)dancer * 2 + side) * h->head->frames + at) * HAND_SIZES + size];
    return isfinite((*seen)[HAND_JOINTS - 1][0]) ? seen : NULL;
}
