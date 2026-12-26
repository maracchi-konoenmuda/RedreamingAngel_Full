/* private_files.c: looks for the private files that the review room shows, and keeps what is wrong with them.
 * In:     the data folder; docs/data-list.md says what lies in it
 * Out:    the names of those that are not there or cannot be used, one on each line
 * Test:   tests/5_play/test_start.c */
#include "private_files.h"
#include "report.h"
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

static wchar_t unusable[2048];

bool private_files_find(const wchar_t *data, const wchar_t *name, wchar_t *path)
{
    return _snwprintf_s(path, 2 * MAX_PATH, _TRUNCATE, L"%s/%s", data, name) > 0 && GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
}

void private_files_cannot_use(const wchar_t *name, const char *why)
{
    size_t used = wcslen(unusable);
    _snwprintf_s(unusable + used, _countof(unusable) - used, _TRUNCATE, L"%s%s: %hs", used ? L"\n" : L"", name, why);
    report_line("damaged %ls: %s", name, why);
}

const wchar_t *private_files_unusable(void) { return unusable; }

int private_files_missing(const wchar_t *data, wchar_t *names, size_t room)
{
    int count = 0;
    names[0] = 0;
    for (int i = 0; i < _countof(FILES); i++) {
        wchar_t path[2 * MAX_PATH];
        if (private_files_find(data, FILES[i], path)) continue;
        if (count++) wcscat_s(names, room, L"\n");
        wcscat_s(names, room, FILES[i]);
    }
    return count;
}
