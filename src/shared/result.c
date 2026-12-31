/* result.c: what each step that makes a dance anew begins and ends with: which frames are asked for, and the folder of its own that the result goes into; and what lies beside the dance's text.
 * In:     a section's name, or frames, as they were typed; the folders of the data and of the result; the dance's text
 * Out:    the frames; a folder that is not there yet, or in plain words why there can be none, and nothing of it if the run is refused; the file that is called like the text
 * Test:   tests/2_carry/test_carry.c */
#include "result.h"
#include "dance_folder.h"
#include <windows.h>
#include <limits.h>
#include <stdio.h>

const wchar_t RESULTS[] = L"8_carried_over";

bool result_frames(const struct dance_text *text, const char *section, const wchar_t *frames, struct frames *of, char *why)
{
    int nth = dance_text_section(text, section), begins = dance_text_frame(text->begins), first, last, end = 0;
    if (frames) {
        if (swscanf_s(frames, L"%d-%d%n", &first, &last, &end) != 2 || frames[end] || first < begins || last < first) return refuse(why, "--frames needs the first and the last frame of the timeline, as in 1200-1440.");
    } else {
        if (nth < 0) return refuse(why, "the dance has no section \"%s\"; for any other frames say --frames.", section);
        first = nth ? dance_text_first_frame(text, text->sections[nth].first) : begins;
        last = nth == text->section_count - 1 ? INT_MAX : dance_text_first_frame(text, text->sections[nth].last + 1) - 1;
    }
    *of = (struct frames){ first, last };
    return true;
}

bool result_path(const wchar_t *of, wchar_t path[MAX_PATH], char *why)
{
    DWORD length = GetFullPathNameW(of, MAX_PATH, path, NULL);
    if (!length || length >= MAX_PATH) return refuse(why, "the path of %ls is not valid.", of);
    if (length > 3 && (path[length - 1] == L'\\' || path[length - 1] == L'/')) path[length - 1] = 0;
    return true;
}
bool result_is_there(const wchar_t *path) { return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES; }

bool result_named(const wchar_t *data, const wchar_t *folder, wchar_t to[PATH_ROOM], char *why)
{
    size_t same = 0, ends = 0;
    for (; data[same] && towlower(data[same]) == towlower(folder[same]); same++) if (data[same] == L'\\') ends = same + 1;
    if (!data[same] && (folder[same] == L'\\' || !folder[same])) ends = same + (folder[same] != 0);
    if (!ends) return refuse(why, "%ls is on another drive than the data folder, so that a dance's text cannot name it.", folder);
    to[0] = 0;
    if (data[same] || ends <= same) for (const wchar_t *p = data + ends - (data[ends - 1] != L'\\'); p && *p; p = wcschr(p + 1, L'\\')) wcscat_s(to, PATH_ROOM, L"../");
    if (wcslen(to) + wcslen(folder + ends) >= FILE_ROOM) return refuse(why, "the way from the data folder to %ls is too long for a dance's text; choose another folder by --into.", folder);
    wcscat_s(to, PATH_ROOM, folder + ends);
    for (wchar_t *p = to; *p; p++) if (*p == L'\\') *p = L'/';
    return true;
}

bool result_begin(const wchar_t *folder, const wchar_t *part, char *why)
{
    wchar_t above[PATH_ROOM];
    wcscpy_s(above, PATH_ROOM, folder);
    wchar_t *last = wcsrchr(above, L'\\');
    if (last) { *last = 0; CreateDirectoryW(above, NULL); }
    if (result_is_there(part)) return refuse(why, "%ls is left from a run that was broken off, or another one is at work there. If none is, delete that folder.", part);
    return CreateDirectoryW(part, NULL) || refuse(why, "%ls cannot be made (error %lu).", part, GetLastError());
}

void result_forget(const wchar_t *part)
{
    wchar_t all[PATH_ROOM], inside[PATH_ROOM + MAX_PATH];
    WIN32_FIND_DATAW found;
    if (_snwprintf_s(all, _countof(all), _TRUNCATE, L"%s\\*", part) < 0) return;
    HANDLE search = FindFirstFileW(all, &found);
    if (search == INVALID_HANDLE_VALUE) return;
    do {
        if (!wcscmp(found.cFileName, L".") || !wcscmp(found.cFileName, L"..") || found.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) continue;    /* what a link leads to is not of this run */
        swprintf_s(inside, _countof(inside), L"%s\\%s", part, found.cFileName);
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) result_forget(inside); else DeleteFileW(inside);
    } while (FindNextFileW(search, &found));
    FindClose(search);
    RemoveDirectoryW(part);
}

void result_beside(wchar_t to[PATH_ROOM], const wchar_t *dance, const wchar_t *ending)
{
    const wchar_t *file = wcsrchr(dance, L'\\'), *dot = wcsrchr(dance, L'.');
    const DWORD is = GetFileAttributesW(dance);
    const bool is_folder = is != INVALID_FILE_ATTRIBUTES && is & FILE_ATTRIBUTE_DIRECTORY;
    wcscpy_s(to, PATH_ROOM, dance);
    if (file && !_wcsicmp(file + 1, THE_DANCE_FILE)) to[file - dance] = 0;    /* named by the file in its folder */
    else if (dot && !is_folder && (!file || dot > file)) to[dot - dance] = 0;
    wcscat_s(to, PATH_ROOM, ending);
}
