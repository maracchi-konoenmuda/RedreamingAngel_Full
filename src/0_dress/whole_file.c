/* whole_file.c: reads a file of the clothes as a whole.
 * In:     its path
 * Out:    its bytes, or in plain words why there are none
 * Test:   tests/0_dress/test_dress.c */
#include "whole_file.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>

uint8_t *whole_file(const wchar_t *path, size_t *size, char why[REASON_ROOM])
{
    FILE *file = _wfopen(path, L"rb");
    if (!file) { refuse(why, "it cannot be opened. Is it there?"); return NULL; }
    long long length = !_fseeki64(file, 0, SEEK_END) ? _ftelli64(file) : -1;
    uint8_t *bytes = length >= 0 && !_fseeki64(file, 0, SEEK_SET) ? room_for((size_t)length, 1) : NULL;
    bool right = bytes && fread(bytes, 1, (size_t)length, file) == (size_t)length;
    fclose(file);
    *size = right ? (size_t)length : 0;
    if (right) return bytes;
    free(bytes);
    refuse(why, "it cannot be read.");
    return NULL;
}
