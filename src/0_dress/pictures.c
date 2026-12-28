/* pictures.c: reads the four textures of the clothes, and makes the smaller sizes of the normals.
 * In:     colors, made-of and finish as .dds files, packed already and in all sizes; the normals as a picture that Windows can read
 * Out:    each with its head and its bytes, or in plain words why it cannot be used
 * Test:   tests/0_dress/test_dress.c */
#include "pictures.h"
#include "character.h"
#include "memory.h"
#include "png.h"
#include "whole_file.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* What stands at the beginning of a .dds file that says its format by Direct3D's number. */
struct dds_head {
    char mark[4];
    uint32_t size, flags, height, width, row, depth, mips, unused[11], format_size, format_flags;
    char kind[4];
    uint32_t more[10], format, more_of_it[4];
};
_Static_assert(sizeof(struct dds_head) == 148 && offsetof(struct dds_head, kind) == 84 && offsetof(struct dds_head, format) == 128, "as in the file");
enum { SIZE_THAT_IT_SAYS = 124 };             /* of the head, without its mark and the last part */

/* The normals are not packed, so they take four times the room of the others: twice as large each way as the game's own is enough. */
enum { LARGEST_NORMALS = 2048 };              /* pixels, each way */
enum { LARGEST_PICTURE = 4096 };              /* the same, as it comes: so many bytes can be added up in 32 bits */

static bool take_packed(struct picture *p, size_t size, enum clothes_file which, char *why)
{
    const struct dds_head *h = (const struct dds_head *)p->file;
    if (size < sizeof *h || memcmp(h->mark, "DDS ", 4) || h->size != SIZE_THAT_IT_SAYS || memcmp(h->kind, "DX10", 4)) return refuse(why, "it is not a .dds file that says its format by Direct3D's number.");
    const bool is_right = h->format == PACKED_SRGB ? which == FILE_COLORS : (h->format == PACKED_LINEAR || h->format == PACKED_BRIGHT) && which != FILE_COLORS;
    if (!is_right && which == FILE_COLORS) return refuse(why, "it is of format %u, and %d (BC7, sRGB) is needed.", h->format, PACKED_SRGB);
    if (!is_right) return refuse(why, "it is of format %u, and %d (BC6H) or %d (BC7) is needed.", h->format, PACKED_BRIGHT, PACKED_LINEAR);
    p->head.format = h->format;
    p->head.width = h->width;
    p->head.height = h->height;
    p->head.mips = max(h->mips, 1);
    const uint64_t needed = texture_size(&p->head);
    if (!needed) return refuse(why, "there can be no texture of %u by %u pixels in %u sizes.", h->width, h->height, h->mips);
    if (needed != size - sizeof *h) return refuse(why, "it is of a wrong size: %u by %u pixels in %u sizes take %llu bytes, and %zu are there.", h->width, h->height, p->head.mips, needed, size - sizeof *h);
    p->head.size = (uint32_t)needed;
    p->bytes = p->file + sizeof *h;
    return true;
}

static bool can_be_halved(int side) { return side > 0 && side <= LARGEST_PICTURE && !(side & (side - 1)); }

/* sums: of each pixel's four bytes over all pixels of the picture that lie in it, and so many these are. Halves it in place, each way that is not 1 already. */
static void halve(uint32_t *sums, int *wide, int *high, uint32_t *each)
{
    const int across = *wide > 1 ? 2 : 1, down = *high > 1 ? 2 : 1, w = *wide / across, h = *high / down;
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) for (int k = 0; k < 4; k++) {
        uint32_t sum = 0;
        for (int i = 0; i < down; i++) for (int j = 0; j < across; j++) sum += sums[((size_t)(y * down + i) * *wide + x * across + j) * 4 + k];
        sums[((size_t)y * w + x) * 4 + k] = sum;    /* never before what is still to be read */
    }
    *wide = w; *high = h; *each *= across * down;
}

/* Every size is the mean of the picture as it came, and not of the size before it, so that nothing is rounded twice. */
static bool take_normals(struct picture *p, const wchar_t *path, char *why)
{
    rgba *pixels;
    int wide, high;
    uint32_t each = 1;
    if (!png_read(path, &pixels, &wide, &high, why)) return false;
    if (!can_be_halved(wide) || !can_be_halved(high)) { free(pixels); return refuse(why, "it has %d by %d pixels, and each has to be a power of two, up to %d.", wide, high, LARGEST_PICTURE); }
    const size_t numbers = (size_t)wide * high * sizeof *pixels;
    uint32_t *sums = room_for(numbers, sizeof *sums);
    for (size_t i = 0; i < numbers; i++) sums[i] = (*pixels)[i];
    free(pixels);
    while (max(wide, high) > LARGEST_NORMALS) halve(sums, &wide, &high, &each);
    p->head.format = COLORS_LINEAR;
    p->head.width = wide;
    p->head.height = high;
    for (int side = max(wide, high); side; side /= 2) p->head.mips++;
    p->head.size = (uint32_t)texture_size(&p->head);
    uint8_t *to = p->file = room_for(p->head.size, 1);
    p->bytes = p->file;
    for (uint32_t mip = 0; mip < p->head.mips; mip++) {
        for (size_t i = 0; i < (size_t)wide * high * 4; i++) *to++ = (uint8_t)(((uint64_t)sums[i] + each / 2) / each);
        halve(sums, &wide, &high, &each);
    }
    free(sums);
    return true;
}

bool picture_read(const struct clothes_text *text, const wchar_t *folder, enum clothes_file which, const char *name, struct picture *p, char why[REASON_ROOM])
{
    wchar_t path[PATH_ROOM];
    char because[REASON_ROOM];
    size_t size;
    *p = (struct picture){ 0 };
    strcpy_s(p->head.name, NAME_ROOM, name);
    if (!path_in(folder, text->files[which], path, why)) return false;
    const bool right = which == FILE_NORMALS ? take_normals(p, path, because) : (p->file = whole_file(path, &size, because)) != NULL && take_packed(p, size, which, because);
    return right || refuse(why, "%ls: %s", text->files[which], because);
}

void picture_free(struct picture *p)
{
    free(p->file);
    *p = (struct picture){ 0 };
}
