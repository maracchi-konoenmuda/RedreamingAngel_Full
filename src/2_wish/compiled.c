/* compiled.c: a stretch of the dance that stands in code is compiled at once when somebody has changed it, so that a wish written there shows without build.cmd.
 * In:     the file with the code; build/obj/code.txt, in which build.cmd says where the compiler is and what it is told
 * Out:    its library, under a new name each time; or what the compiler says is wrong
 * Test:   tests/2_wish/test_wish_in_code.c
 *
 * The compiler and its linker need nothing of the environment that vcvars64.bat makes, which alone would take longer than all else: the code includes only our own files, and is linked to nothing of Windows or C. */
#include "compiled.h"
#include "place.h"
#include "run.h"
#include <omp.h>
#include <stdio.h>
#include <string.h>

enum { MOST_FILES_OF_CODE = 64, COMMAND_ROOM = 8192, SAYS = 700 };    /* files: as dance_code.c takes; letters; so much of what the compiler says is told */

static struct one { wchar_t source[MAX_PATH], library[MAX_PATH]; FILETIME of; bool is_ours; } files[MOST_FILES_OF_CODE];    /* of: the time of the file that this library was made from; is_ours: made here, and not by build.cmd */
static int count, made;
static double took;
static wchar_t compiler[MAX_PATH], compiles[COMMAND_ROOM / 4], links[COMMAND_ROOM / 4], root[MAX_PATH];

static bool take_line(FILE *from, wchar_t *to, int room)
{
    if (!fgetws(to, room, from)) return false;
    to[wcscspn(to, L"\r\n")] = 0;
    return to[0] != 0;
}

/* What the compiler said, but for the name of the file with which it begins. */
static bool refuse_by(const wchar_t *log, char *why)
{
    char says[SAYS], *from = says;
    FILE *file = _wfopen(log, L"rb");
    says[file ? fread(says, 1, sizeof says - 1, file) : 0] = 0;
    if (file) fclose(file);
    from += strcspn(from, "\n");
    return refuse(why, "it cannot be compiled:%s", *from ? from : " the compiler says nothing.");
}

static bool compile(const wchar_t *source, wchar_t library[MAX_PATH], char *why)
{
    wchar_t folder[MAX_PATH], name[MAX_PATH], object[MAX_PATH + 32], log[MAX_PATH + 32], command[COMMAND_ROOM];
    char because[REASON_ROOM];
    if (!compiler[0]) return refuse(why, "it was changed, and build\\obj\\code.txt does not say where the compiler is: run build.cmd.");
    if (!place_beside(L"build\\dances\\wished", folder, why)) return false;
    CreateDirectoryW(folder, NULL);
    _wsplitpath_s(source, NULL, 0, NULL, 0, name, MAX_PATH, NULL, 0);
    if (_snwprintf_s(library, MAX_PATH, _TRUNCATE, L"%s\\%s %lu %d.dll", folder, name, GetCurrentProcessId(), ++made) < 0) return refuse(why, "its name is too long.");
    swprintf_s(object, _countof(object), L"%s.obj", library);
    swprintf_s(log, _countof(log), L"%s.said", library);
    /* /Isrc\shared is as seen from the project's folder, and a program that is started has ours: so that folder is named whole. */
    if (_snwprintf_s(command, COMMAND_ROOM, _TRUNCATE, L"\"%s\" %s /I\"%s\\src\\shared\" /Fo\"%s\" /Fe\"%s\" \"%s\" %s", compiler, compiles, root, object, library, source, links) < 0) return refuse(why, "its name is too long.");
    const bool right = program_run(command, log, because) || refuse_by(log, why);
    DeleteFileW(object);
    DeleteFileW(log);
    return right;
}

static bool find(const wchar_t *source, wchar_t library[MAX_PATH], char *why)
{
    int i = 0;
    char because[REASON_ROOM];
    FILETIME now;
    while (i < count && _wcsicmp(files[i].source, source)) i++;
    if (!dance_code_newest(source, &now)) return refuse(why, "there is no such file.");
    if (i < count && !CompareFileTime(&now, &files[i].of)) { wcscpy_s(library, MAX_PATH, files[i].library); return true; }
    const bool is_ours = i < count || !dance_code_built(source, library, because);
    const double began = omp_get_wtime();
    if (i == MOST_FILES_OF_CODE) return refuse(why, "there are too many files with code.");
    if (is_ours && !compile(source, library, why)) return false;
    if (is_ours) took += omp_get_wtime() - began;
    if (i == count) count++;
    else if (files[i].is_ours) DeleteFileW(files[i].library);
    files[i] = (struct one){ .of = now, .is_ours = is_ours };
    wcscpy_s(files[i].source, MAX_PATH, source);
    wcscpy_s(files[i].library, MAX_PATH, library);
    return true;
}

void compiled_begin(void)
{
    wchar_t path[MAX_PATH];
    char why[REASON_ROOM];
    FILE *file = place_beside(L"build\\obj\\code.txt", path, why) && place_beside(L".", root, why) ? _wfopen(path, L"r") : NULL;
    if (!file || !take_line(file, compiler, _countof(compiler)) || !take_line(file, compiles, _countof(compiles)) || !take_line(file, links, _countof(links))) compiler[0] = 0;
    if (file) fclose(file);
    dance_code_found_by(find);
}

double compiled_took(void)
{
    const double so_long = took;
    took = 0;
    return so_long;
}

void compiled_end(void) { for (int i = 0; i < count; i++) if (files[i].is_ours) DeleteFileW(files[i].library); }
