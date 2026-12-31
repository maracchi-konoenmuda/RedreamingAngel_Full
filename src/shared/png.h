/* png.h: has Windows write a picture as a .png, and read one.
 * In:     a file's path, and the picture: red, green, blue and one byte more of each pixel, line by line from the top
 * Out:    the file, or the picture, or what Windows says is wrong
 * Test:   tests/5_play/test_screenshot.c */
#pragma once
#include "painted.h"
#include "reason.h"
#include <windows.h>

HRESULT png_write(const wchar_t *path, const unsigned char *pixels, int width, int height, UINT row_bytes);          /* the fourth byte is left out */
HRESULT png_write_layer(const wchar_t *path, const unsigned char *pixels, int width, int height, UINT row_bytes);    /* the fourth byte is how much the pixel covers */
bool png_read(const wchar_t *path, rgba **pixels, int *wide, int *high, char why[REASON_ROOM]);                       /* free the pixels */
bool png_read_deep(const wchar_t *path, uint16_t **pixels, int *wide, int *high, char why[REASON_ROOM]);              /* one of 16 bits of grey, exactly as they stand in it; any other is refused */
