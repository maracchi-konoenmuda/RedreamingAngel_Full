/* hall_pictures.h: reads the textures of the hall, and makes their smaller sizes.
 * In:     .png files
 * Out:    their pixels in all sizes, or in plain words why one cannot be used
 * Test:   tests/5_play/test_hall_files.c */
#pragma once
#include "hall_set.h"

bool hall_pictures_read(struct hall_texture *textures, int count, const wchar_t *data, char why[REASON_ROOM]);
