/* text_code.c: opens a text beside the dance's own that stands in code, and hands on each of its calls as the line that it stands for: faces, look, sheet, clothes.
 * In:     a dance, or a file such as dances/<dance>/faces.c; the library that build.cmd made of its folder
 * Out:    where such a file lies; line after line, to the reader of such a text; or in plain words why not, with the line and the call
 * Test:   tests/shared/test_text_code.c
 *
 * So what a line may say, and what is made of it, stands in one place: its reader. What stands in code cannot come to mean something else than what stands in a text.
 * Nothing is lost on the way: a number is written so that reading it gives the same one back, to the last bit. */
#include "text_code.h"
#include "dance_code.h"
#include "place.h"
#include "text_call.h"
#include <stdio.h>
#include <string.h>

enum { LINE_OF_CODE = 4096, MOST_OF_A_CALL = 160 };          /* letters: far more than any reader takes in one line; so much of a call is said if something is wrong with it */

struct reading { takes_line *take; void *to; bool is_right; char *why; };

bool text_is_code(const wchar_t *path)
{
    const wchar_t *ending = wcsrchr(path, L'.');
    return ending && !_wcsicmp(ending, L".c");
}

/* A name goes on to the next blank, so it can have none; and no line can go on in the next one. */
static bool can_stand(const struct call_piece *p)
{
    if (!p->words || !*p->words) return false;
    for (const char *at = p->words; *at; at++) if ((*at > 0 && *at < ' ' && *at != '\t') || (p->is == PIECE_NAME && strchr(" \t", *at))) return false;
    return true;
}

static bool put_piece(char *line, const struct call_piece *p, char *why)
{
    char number[NUMBER_ROOM];
    const bool is_word = p->is == PIECE_NAME || p->is == PIECE_WORDS, goes_on = p->is == PIECE_UNTIL || p->is == PIECE_UNTIL_TIMELINE, of_timeline = p->is == PIECE_TIMELINE || p->is == PIECE_UNTIL_TIMELINE;
    if (is_word && !can_stand(p)) return refuse(why, "%s is needed there.", p->is == PIECE_NAME ? "a name without a blank" : "a line of words");
    if (!is_word) dance_code_number(p->number, number);
    return (!strcat_s(line, LINE_OF_CODE, goes_on ? "-" : " ") && !strcat_s(line, LINE_OF_CODE, of_timeline ? "@" : "") && !strcat_s(line, LINE_OF_CODE, is_word ? p->words : number));
}

static void take_call(void *to, const struct text_call *call)
{
    struct reading *r = to;
    char line[LINE_OF_CODE], because[REASON_ROOM];
    size_t length = strlen(call->word) + 1;
    if (!r->is_right) return;                                /* only the first fault is said */
    strcpy_s(line, sizeof line, call->word);
    for (int i = 0; r->is_right && i < call->count; i++) {
        const struct call_piece *p = &call->pieces[i];
        length += NUMBER_ROOM + (p->words ? strlen(p->words) : 0);
        r->is_right = (length < sizeof line || refuse(because, "this is too long.")) && put_piece(line, p, because);
    }
    r->is_right = r->is_right && r->take(r->to, line, because);
    if (!r->is_right) refuse(r->why, "line %d: %.*s%s: %s", call->line, MOST_OF_A_CALL, call->called, strlen(call->called) > MOST_OF_A_CALL ? "..." : "", because);
}

/* ---- Where it lies ---- */

static bool is_there(const wchar_t *path) { return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES; }
static bool is_folder(const wchar_t *path) { return is_there(path) && GetFileAttributesW(path) & FILE_ATTRIBUTE_DIRECTORY; }
static wchar_t *name_in(wchar_t *path)                       /* what stands behind its last \ or / */
{
    wchar_t *name = path + wcslen(path);
    while (name > path && !wcschr(L"\\/", name[-1])) name--;
    return name;
}

static bool whole_path(const wchar_t *of, wchar_t whole[MAX_PATH])
{
    const DWORD length = GetFullPathNameW(of, MAX_PATH, whole, NULL);
    return length && length < MAX_PATH;
}

static bool folder_of(const wchar_t *dance, wchar_t folder[PATH_ROOM], char *why)
{
    if (wcslen(dance) >= MOST_PATH) return refuse(why, "the path of %ls is too long.", dance);
    wcscpy_s(folder, PATH_ROOM, dance);
    if (!is_folder(folder)) {
        wchar_t *name = name_in(folder), *ending = wcsrchr(name, L'.');
        if (!_wcsicmp(name, L"the_dance.c")) *name = 0;
        else if (ending) *ending = 0;
    }
    for (size_t last = wcslen(folder); last > 3 && wcschr(L"\\/", folder[last - 1]); last--) folder[last - 1] = 0;    /* C:\ stays */
    return true;
}

bool text_beside(const wchar_t *dance, const wchar_t *what, wchar_t path[PATH_ROOM], char why[REASON_ROOM])
{
    wchar_t folder[PATH_ROOM], text[PATH_ROOM];
    if (!folder_of(dance, folder, why)) return false;
    swprintf_s(path, PATH_ROOM, L"%s\\%s.c", folder, what);
    swprintf_s(text, PATH_ROOM, L"%s.%s", folder, what);
    if (is_there(path)) return !is_there(text) || refuse(why, "%ls and %ls are both there: take away the one that no longer counts.", path, text);
    wcscpy_s(path, PATH_ROOM, text);
    return true;
}

static const wchar_t LIBRARY[] = L"the_dance.dll";           /* what it is called in the folder itself */

/* All .c files of a folder are one library. It lies in the folder itself, as beside a made dance, or where build.cmd put it: build\dances\<name>.dll for a folder in dances\, build\outfits\<name>.dll for one in outfits\. */
static bool library_of(const wchar_t *source, wchar_t library[MAX_PATH], char *why)
{
    wchar_t folder[MAX_PATH], own[MAX_PATH], beside[MAX_PATH];
    wcscpy_s(folder, MAX_PATH, source);
    *wcsrchr(folder, L'\\') = 0;
    if (_snwprintf_s(library, MAX_PATH, _TRUNCATE, L"%s\\%s", folder, LIBRARY) < 0) return refuse(why, "its path is too long.");
    if (!is_there(library)) {
        const wchar_t *group = name_in(folder);
        if (group - folder > 3) for (group--; group > folder && group[-1] != L'\\';) group--;    /* "dances\<name>" */
        if (_snwprintf_s(beside, MAX_PATH, _TRUNCATE, L"build\\%s.dll", group) < 0 || !place_beside(group, own, why)) return refuse(why, "its path is too long.");
        if (_wcsicmp(own, folder) || !place_beside(beside, library, why) || !is_there(library)) return refuse(why, "it was not compiled yet: run build.cmd.");    /* one of the same name that lies elsewhere has another library */
    }
    WIN32_FILE_ATTRIBUTE_DATA made;
    FILETIME newest;
    return (dance_code_newest(source, &newest) && GetFileAttributesExW(library, GetFileExInfoStandard, &made) && CompareFileTime(&newest, &made.ftLastWriteTime) <= 0) || refuse(why, "it was changed after it was compiled: run build.cmd.");
}

bool text_goes_along(const wchar_t *dance, const wchar_t *what, const wchar_t *made, char why[REASON_ROOM])
{
    wchar_t from[PATH_ROOM], folder[PATH_ROOM], to[PATH_ROOM], whole[MAX_PATH], library[MAX_PATH], beside[PATH_ROOM];
    char because[REASON_ROOM];
    if (!text_beside(dance, what, from, why) || !folder_of(made, folder, why)) return false;
    if (!is_there(from)) return true;
    const bool is_code = text_is_code(from);
    swprintf_s(to, PATH_ROOM, is_code ? L"%s\\%s.c" : L"%s.%s", folder, what);
    if (!_wcsicmp(from, to) || (is_code && is_there(to))) return true;    /* it is the same dance, or the whole folder came along */
    if (!is_code) return CopyFileW(from, to, FALSE) || refuse(why, "%ls cannot be copied (error %lu).", from, GetLastError());
    if (!whole_path(from, whole)) return refuse(why, "the path of %ls is too long.", from);
    if (!library_of(whole, library, because)) return refuse(why, "%ls: %s", from, because);
    CreateDirectoryW(folder, NULL);
    swprintf_s(beside, PATH_ROOM, L"%s\\%s", folder, LIBRARY);
    return (CopyFileW(from, to, FALSE) && CopyFileW(library, beside, FALSE)) || refuse(why, "%ls cannot be copied (error %lu).", from, GetLastError());    /* copies keep their time, so the library is still the newer one */
}

/* ---- What it says ---- */

bool text_code_read(const wchar_t *source, const char *says, takes_line *take, void *to, char why[REASON_ROOM])
{
    wchar_t library[MAX_PATH], whole[MAX_PATH];
    struct reading reading = { .take = take, .to = to, .is_right = true, .why = why };
    if (!whole_path(source, whole) || !is_there(whole)) return refuse(why, "it cannot be opened.");
    if (!library_of(whole, library, why)) return false;
    HMODULE opened = LoadLibraryExW(library, NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!opened) return refuse(why, "its library %ls cannot be opened (error %lu).", library, GetLastError());
    text_says *say = (text_says *)(void *)GetProcAddress(opened, says);
    bool right = say || refuse(why, "it says something else than is looked for there: its library has no \"%s\".", says);
    if (right && say(take_call, &reading) != FORM_OF_TEXT_CALLS) right = refuse(why, "it was compiled for another version of this program: run build.cmd.");
    FreeLibrary(opened);
    return right && reading.is_right;
}
