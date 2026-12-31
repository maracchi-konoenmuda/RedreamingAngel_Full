/* made_up_outlines.h: made-up outlines of three dancers, in files as SAM 2.1's were kept.
 * In:     where the dancers are in each frame
 * Out:    <first frame>.npz with frames and logits */
#pragma once
#include "../6_check/made_up_studio.h"

enum { OUTLINE = 256, IN_A_FILE = 10 };                      /* numbers each way; frames: as many as the room for a made-up file holds */
struct block { int left, top, right, bottom; };              /* in numbers of an outline, right and bottom not in it; one that is empty is no dancer */

/* A file of so many frames, every second one; at: of each frame three dancers. Beside a dancer it says -127, within 40, and right at the edge -3, which is still nearly dancer. */
static void write_outlines_of(const wchar_t *folder, int first, int count, const struct block at[][3])
{
    static int8_t drawn[IN_A_FILE][3][OUTLINE][OUTLINE];
    int64_t frames[IN_A_FILE];
    wchar_t name[32];
    char shape[48];
    memset(drawn, -127, sizeof drawn);
    for (int i = 0; i < count; i++) {
        frames[i] = first + 2 * i;
        for (int d = 0; d < 3; d++) {
            const struct block b = at[i][d];
            for (int y = max(b.top - 1, 0); b.right > b.left && y < min(b.bottom + 1, OUTLINE); y++) for (int x = max(b.left - 1, 0); x < min(b.right + 1, OUTLINE); x++)
                drawn[i][d][y][x] = x >= b.left && x < b.right && y >= b.top && y < b.bottom ? 40 : -3;
        }
    }
    file_size = 0;
    sprintf_s(shape, sizeof shape, "(%d,)", count);
    put_array("frames.npy", "<i8", shape, frames, count * sizeof *frames);
    sprintf_s(shape, sizeof shape, "(%d, 3, 256, 256)", count);
    put_array("logits.npy", "|i1", shape, drawn, count * sizeof *drawn);
    swprintf_s(name, _countof(name), L"%d.npz", first);
    close_npz(folder, name);
}
