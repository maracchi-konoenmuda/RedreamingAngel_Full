/* private_files.c: looks for the private files that the review room shows.
 * In:     the data folder; docs/data-list.md says what lies in it
 * Out:    the names of those that are not there, one on each line
 * Test:   tests/5_play/test_start.c */
#include "private_files.h"
#include <windows.h>

static const wchar_t *const FILES[] = {
    L"1_source/song.wav",
    L"1_source/rehearsal.mp4",
    L"5_characters/Eldreda.character",
    L"5_characters/Eldreda.Moonlit.outfit",
    L"5_characters/Lindverne.form",
    L"5_characters/Lindverne.Moonlit.outfit",
    L"5_characters/Dracaene.form",
    L"5_characters/Dracaene.Moonlit.outfit",
    L"5_characters/together.txt",
};

int private_files_missing(const wchar_t *data, wchar_t *names, size_t room)
{
    int count = 0;
    names[0] = 0;
    for (int i = 0; i < _countof(FILES); i++) {
        wchar_t path[2 * MAX_PATH];
        _snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s", data, FILES[i]);
        if (GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES) continue;
        if (count++) wcscat_s(names, room, L"\n");
        wcscat_s(names, room, FILES[i]);
    }
    return count;
}
