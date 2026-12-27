/* mask.c: an outline as runs of pixels: some 6 KB instead of 500.
 * In:     pixels, or the lengths of runs of them, as they lie in our files
 * Out:    the other of the two
 * Test:   tests/1_read/test_read.c */
#include "mask.h"
#include <string.h>

bool mask_take(struct runs runs, uint8_t *pixels)
{
    size_t at = 0;
    for (uint32_t i = 0; i < runs.count; i++) {
        if (runs.lengths[i] > MASK_PIXELS - at) return false;
        memset(pixels + at, i & 1, runs.lengths[i]);
        at += runs.lengths[i];
    }
    return at == MASK_PIXELS;
}

int mask_area(struct runs runs)
{
    int area = 0;
    for (uint32_t i = 1; i < runs.count; i += 2) area += runs.lengths[i];
    return area;
}

bool mask_put(struct bytes *to, const uint8_t *pixels)
{
    size_t head = to->size;
    uint32_t count = 0, length = 0;
    bool right = bytes_put(to, &count, sizeof count);    /* its place; filled in below */
    uint8_t inside = 0;
    for (size_t at = 0; right && at < MASK_PIXELS; at++, length++) {
        if (pixels[at] == inside) continue;
        right = bytes_put(to, &length, sizeof length);
        count++;
        length = 0;
        inside = pixels[at];
    }
    right = right && bytes_put(to, &length, sizeof length);
    count++;
    if (right) memcpy(to->all + head, &count, sizeof count);
    return right;
}

void mask_mirror(uint8_t *pixels)
{
    for (uint8_t *row = pixels; row < pixels + MASK_PIXELS; row += MASK_WIDE)
        for (int left = 0, right = MASK_WIDE - 1; left < right; left++, right--) {
            uint8_t kept = row[left];
            row[left] = row[right];
            row[right] = kept;
        }
}
