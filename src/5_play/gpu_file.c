/* gpu_file.c: writes a picture to a .bmp file.
 * In:     a picture's pixels: red, green, blue and one more byte; the top row first
 * Out:    the file
 * Test:   tests/5_play/test_start.c */
#include "gpu_inside.h"
#include "report.h"
#include <stdio.h>
#include <stdlib.h>

void gpu_write_file(const wchar_t *path, const unsigned char *pixels, int wide, int high, UINT row)
{
    DWORD line = ((DWORD)wide * 3 + 3) & ~3u;    /* a .bmp's rows end on 4 bytes */
    BITMAPINFOHEADER info = { .biSize = sizeof info, .biWidth = wide, .biHeight = high, .biPlanes = 1, .biBitCount = 24 };
    BITMAPFILEHEADER start = { .bfType = 0x4D42, .bfOffBits = sizeof start + sizeof info };
    start.bfSize = start.bfOffBits + line * (DWORD)high;

    unsigned char *bytes = calloc(line, 1);
    FILE *file = _wfopen(path, L"wb");
    if (!file || !bytes) report_stop("Cannot write the picture %ls.", path);
    bool written = fwrite(&start, sizeof start, 1, file) == 1 && fwrite(&info, sizeof info, 1, file) == 1;
    for (int y = high - 1; y >= 0; y--) {       /* the bottom row comes first */
        const unsigned char *from = pixels + (size_t)y * row;
        for (int x = 0; x < wide; x++)
            for (int color = 0; color < 3; color++) bytes[x * 3 + color] = from[x * 4 + 2 - color];
        written = written && fwrite(bytes, line, 1, file) == 1;
    }
    if (fclose(file) || !written) report_stop("Cannot write the picture %ls.", path);
    free(bytes);
}
