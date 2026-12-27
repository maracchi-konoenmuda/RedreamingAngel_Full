/* private_files.c: looks for the private files that the review room shows, and keeps what is wrong with them.
 * In:     the data folder, and the names of the files in the dance's text
 * Out:    the names of those that are not there or cannot be used, one on each line
 * Test:   tests/5_play/test_start.c */
#include "private_files.h"
#include "report.h"
#include <windows.h>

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

int private_files_missing(const wchar_t *data, const struct dance_text *text, wchar_t *names, size_t room)
{
    int count = 0;
    names[0] = 0;
    for (int i = 0; i < text->file_count; i++) {
        wchar_t path[2 * MAX_PATH];
        if (private_files_find(data, text->files[i], path)) continue;
        if (count++) wcsncat_s(names, room, L"\n", _TRUNCATE);
        wcsncat_s(names, room, text->files[i], _TRUNCATE);
    }
    return count;
}
