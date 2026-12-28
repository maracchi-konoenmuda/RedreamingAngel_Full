/* pictures.h: the four textures of the clothes, as they go into an outfit's file.
 * In:     colors, made-of and finish as .dds files, packed already and in all sizes; the normals as a picture that Windows can read
 * Out:    each with its head and its bytes, or in plain words why it cannot be used
 * Test:   tests/0_dress/test_dress.c */
#pragma once
#include "clothes_text.h"

enum { CLOTHES_PICTURES = CLOTHES_FILES - FILE_COLORS };
struct picture { struct file_texture head; uint8_t *file; const uint8_t *bytes; };    /* the bytes lie in file */

/* which: the first is that of FILE_COLORS. name: of the texture, NAME_ROOM letters at most. Free it in any case. */
bool picture_read(const struct clothes_text *text, const wchar_t *folder, enum clothes_file which, const char *name, struct picture *picture, char why[REASON_ROOM]);
void picture_free(struct picture *picture);
