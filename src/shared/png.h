/* png.h: has Windows write a picture as a .png.
 * In:     a file's path, and the picture: red, green, blue and one byte more of each pixel, line by line from the top
 * Out:    the file, or what Windows says is wrong
 * Test:   tests/5_play/test_screenshot.c */
#pragma once
#include <windows.h>

HRESULT png_write(const wchar_t *path, const unsigned char *pixels, int width, int height, UINT row_bytes);
