/* dance_compile.c: compiles the code of a dance without build.cmd, for whoever stays open while somebody writes in it.
 * In:     files with code; build/obj/code.txt, in which build.cmd says where the compiler is and what it is told
 * Out:    objects, and a library of them; or what the compiler says is wrong
 * Test:   tests/2_wish/test_wish_in_code.c */
#include "dance_compile.h"
#include "place.h"
#include "result.h"
#include "run.h"
#include <stdio.h>
#include <string.h>

enum { COMMAND_ROOM = 32000, SAYS = 700 };            /* letters: Windows takes 32767; so much of what the compiler says is told */
static wchar_t compiler[MAX_PATH], compiles[2048], links[2048], root[MAX_PATH];    /* the compiler is looked for once */

static bool take_line(FILE *from, wchar_t *to, int room)
{
    if (!fgetws(to, room, from)) return false;
    to[wcscspn(to, L"\r\n")] = 0;
    return to[0] != 0;
}

static bool find_compiler(char *why)
{
    wchar_t path[MAX_PATH];
    if (compiler[0]) return true;
    FILE *file = place_beside(L"build\\obj\\code.txt", path, why) && place_beside(L".", root, why) ? _wfopen(path, L"r") : NULL;
    if (!file || !take_line(file, compiler, _countof(compiler)) || !take_line(file, compiles, _countof(compiles)) || !take_line(file, links, _countof(links))) compiler[0] = 0;
    if (file) fclose(file);
    return compiler[0] || refuse(why, "it was changed, and build\\obj\\code.txt does not say where the compiler is: run build.cmd.");
}

/* What the compiler said, but for the names of the files with which it begins. */
static bool refuse_by(const wchar_t *log, char *why)
{
    char says[SAYS], *from = says, *error;
    FILE *file = _wfopen(log, L"rb");
    says[file ? fread(says, 1, sizeof says - 1, file) : 0] = 0;
    if (file) fclose(file);
    if ((error = strstr(says, "): ")) != NULL || (error = strstr(says, " : ")) != NULL) for (from = error; from > says && from[-1] != '\n';) from--;
    if (from > says) from--;                          /* the end of the line before it parts it from our own words */
    return refuse(why, "it cannot be compiled:%s", *from ? from : " the compiler says nothing.");
}

static bool run_compiler(wchar_t *command, const wchar_t *beside, char *why)
{
    wchar_t log[MAX_PATH + 32];
    char because[REASON_ROOM];
    swprintf_s(log, _countof(log), L"%s.said", beside);
    const bool right = program_run(command, log, because) || refuse_by(log, why);
    DeleteFileW(log);
    return right;
}

static bool add(wchar_t *command, const wchar_t *what, char *why) { return !wcsncat_s(command, COMMAND_ROOM, what, _TRUNCATE) || refuse(why, "it has too many files, or their names are too long."); }

bool compile_objects(wchar_t (*sources)[MAX_PATH], int count, const wchar_t *into, char *why)
{
    static wchar_t command[COMMAND_ROOM];
    wchar_t one[MAX_PATH + 8];
    if (!find_compiler(why)) return false;
    /* /Isrc\shared is as seen from the project's folder, and a program that is started has ours: so that folder is named whole. */
    swprintf_s(command, COMMAND_ROOM, L"\"%s\" %s /c /MP /I\"%s\\src\\shared\" /Fo\"%s\\\\\"", compiler, compiles, root, into);
    for (int i = 0; i < count; i++) { swprintf_s(one, _countof(one), L" \"%s\"", sources[i]); if (!add(command, one, why)) return false; }
    return run_compiler(command, into, why);
}

bool compile_library(wchar_t (*sources)[MAX_PATH], int count, const wchar_t *objects, const wchar_t *library, char *why)
{
    static wchar_t command[COMMAND_ROOM];
    wchar_t one[2 * MAX_PATH + 8], name[MAX_PATH];
    if (!find_compiler(why)) return false;
    swprintf_s(command, COMMAND_ROOM, L"\"%s\" /nologo /LD /Fe\"%s\"", compiler, library);
    for (int i = 0; i < count; i++) {
        _wsplitpath_s(sources[i], NULL, 0, NULL, 0, name, MAX_PATH, NULL, 0);
        swprintf_s(one, _countof(one), L" \"%s\\%s.obj\"", objects, name);
        if (!add(command, one, why)) return false;
    }
    return add(command, L" ", why) && add(command, links, why) && run_compiler(command, library, why);
}

int compile_sources(const wchar_t *folder, wchar_t sources[MOST_FILES_OF_CODE][MAX_PATH])
{
    wchar_t all[MAX_PATH];
    WIN32_FIND_DATAW found;
    int count = 0;
    bool fits = _snwprintf_s(all, MAX_PATH, _TRUNCATE, L"%s\\*.c", folder) >= 0;
    HANDLE search = fits ? FindFirstFileW(all, &found) : INVALID_HANDLE_VALUE;
    for (BOOL more = search != INVALID_HANDLE_VALUE; more && fits; more = FindNextFileW(search, &found)) {
        fits = count < MOST_FILES_OF_CODE && _snwprintf_s(sources[count], MAX_PATH, _TRUNCATE, L"%s\\%s", folder, found.cFileName) >= 0;
        count++;
    }
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
    return fits ? count : 0;
}

static bool compile_all(wchar_t (*sources)[MAX_PATH], int count, const wchar_t *library, char *why)
{
    wchar_t objects[MAX_PATH];
    if (_snwprintf_s(objects, MAX_PATH, _TRUNCATE, L"%s.objects", library) < 0) return refuse(why, "the path of %ls is too long.", library);
    CreateDirectoryW(objects, NULL);
    const bool right = compile_objects(sources, count, objects, why) && compile_library(sources, count, objects, library, why);
    result_forget(objects);
    return right;
}
bool compile_folder(const wchar_t *folder, const wchar_t *library, char *why)
{
    static wchar_t sources[MOST_FILES_OF_CODE][MAX_PATH];
    const int count = compile_sources(folder, sources);
    if (!count) return refuse(why, "there is no code in %ls, or it has more than %d files.", folder, MOST_FILES_OF_CODE);
    return compile_all(sources, count, library, why);
}
bool compile_file(const wchar_t *source, const wchar_t *library, char *why)
{
    wchar_t only[1][MAX_PATH];
    wcscpy_s(only[0], MAX_PATH, source);
    return compile_all(only, 1, library, why);
}
