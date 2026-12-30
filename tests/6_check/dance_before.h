/* dance_before.h: keeps the made-up dance that is there as the one before, which the next is held against.
 * In:     the dances of the three as they were written last, and the text that goes with them
 * Out:    the same dances in a folder of their own, and before.txt, a dance's text that names them */
#pragma once

static void keep_as_before(const char *text)
{
    static const char NAMED[] = "dance 6_characters_and_dance/";
    static char lines[1 << 14];
    wchar_t from[MAX_PATH], to[MAX_PATH];
    size_t length = 0;
    swprintf_s(to, MAX_PATH, L"%ls\\before", HERE);
    CreateDirectoryW(to, NULL);
    for (int who = 0; who < THREE; who++) for (int moonlit = 0; moonlit < 2; moonlit++) {
        const wchar_t *file = moonlit ? MADE_UP[who].moonlit_dance : MADE_UP[who].dance;
        swprintf_s(from, MAX_PATH, L"%ls\\%ls", HERE, file);
        swprintf_s(to, MAX_PATH, L"%ls\\before\\%ls", HERE, wcsrchr(file, L'\\') ? wcsrchr(file, L'\\') + 1 : wcsrchr(file, L'/') + 1);
        if (!CopyFileW(from, to, FALSE)) { printf("cannot write %ls\n", to); exit(1); }
    }
    while (*text) {
        if (strncmp(text, NAMED, sizeof NAMED - 1)) { lines[length++] = *text++; continue; }
        memcpy(lines + length, "dance before/", 13);
        length += 13;
        text += sizeof NAMED - 1;
    }
    write_file(HERE, L"before.txt", lines, length);
}
