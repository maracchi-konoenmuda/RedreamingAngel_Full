/* colors_file.h: a color texture that was cleaned, as a file of its own beside the game's, which stay as they are.
 * In:     a .colors file, and the texture that it was made from
 * Out:    the new colors in all sizes, or in plain words why they do not go with that texture
 * Test:   tests/9_clean/test_clean.c
 *
 * Little-endian, "SUN COLO": file_head; file_colors; then each size from the largest down, red, green, blue and alpha of each pixel (COLORS_SRGB), row by row. They are not packed, as packing
 * changes the neighbors of a changed pixel too. */
#pragma once
#include "character.h"

struct file_colors { char name[NAME_ROOM]; uint32_t wide, high, sizes, made_from; };    /* made_from: the checksum of the texture's bytes in the game's file */

struct clean_colors { const uint8_t *file; const struct file_colors *head; const uint8_t *colors; size_t size; };
void colors_name(wchar_t name[NAME_ROOM + 16], const struct file_texture *of);    /* of the file, without its folder */
size_t colors_size(uint32_t wide, uint32_t high, uint32_t sizes);                  /* bytes of all sizes together */
bool colors_keep(const wchar_t *path, const struct texture *of, const uint8_t *colors, char why[REASON_ROOM]);
bool colors_open(const wchar_t *path, const struct texture *of, struct clean_colors *to, char why[REASON_ROOM]);
void colors_close(struct clean_colors *c);
