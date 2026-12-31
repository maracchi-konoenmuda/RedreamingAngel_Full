/* colors_file.c: a color texture that was cleaned, as a file of its own beside the game's, which stay as they are.
 * In:     a .colors file, and the texture that it was made from
 * Out:    the new colors in all sizes, or in plain words why they do not go with that texture
 * Test:   tests/9_clean/test_clean.c */
#include "colors_file.h"
#include "bytes.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

static const struct file_kind COLORS_FILE = { "SUN COLO", 1, "a file of cleaned colors" };
_Static_assert(sizeof(struct file_colors) == 80, "as in the file");

void colors_name(wchar_t name[NAME_ROOM + 16], const struct file_texture *of) { swprintf_s(name, NAME_ROOM + 16, L"%.*hs.colors", NAME_ROOM - 1, of->name); }

size_t colors_size(uint32_t wide, uint32_t high, uint32_t sizes)
{
    size_t size = 0;
    for (uint32_t i = 0; i < sizes; i++) size += (size_t)max(wide >> i, 1) * max(high >> i, 1) * 4;
    return size;
}

bool colors_keep(const wchar_t *path, const struct texture *of, const uint8_t *colors, char why[REASON_ROOM])
{
    struct file_colors head = { .wide = of->head->width, .high = of->head->height, .sizes = of->head->mips, .made_from = file_checksum(of->bytes, of->head->size) };
    const size_t size = colors_size(head.wide, head.high, head.sizes);
    struct bytes b;
    memcpy(head.name, of->head->name, sizeof head.name);
    bool right = bytes_begin_with_room(&b, sizeof(struct file_head) + sizeof head + size) && bytes_put(&b, &head, sizeof head) && bytes_put(&b, colors, size);
    right = right ? bytes_keep(&b, path, &COLORS_FILE, why) : refuse(why, "There is no memory for %ls.", path);
    bytes_free(&b);
    return right;
}

bool colors_open(const wchar_t *path, const struct texture *of, struct clean_colors *c, char why[REASON_ROOM])
{
    struct reader r = { .why = why };
    *c = (struct clean_colors){ .file = file_open(path, &COLORS_FILE, &r) };
    if (!c->file) return false;
    const struct file_colors *head = c->head = take(&r, 1, sizeof *head, "its first numbers");
    bool right = head != NULL;
    if (right && (memcmp(head->name, of->head->name, sizeof head->name) || head->made_from != file_checksum(of->bytes, of->head->size)))
        right = refuse(why, "it was made from another texture than the one that is worn now; build\\tools\\clean.exe makes it anew.");
    if (right && (head->wide != of->head->width || head->high != of->head->height || head->sizes != of->head->mips)) right = refuse(why, "it has other sizes than the texture that it is to stand for.");
    if (right) right = (c->colors = take(&r, c->size = colors_size(head->wide, head->high, head->sizes), 1, "its colors")) != NULL;
    if (right && r.left) right = refuse(why, "it goes on after its end.");
    if (!right) colors_close(c);
    return right;
}

void colors_close(struct clean_colors *c)
{
    file_close(c->file);
    *c = (struct clean_colors){ 0 };
}
