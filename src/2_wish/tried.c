/* tried.c: wishes in code that are only tried, or in which numbers are looked for: they come as words of a call, and are put into a small file that is compiled like any other stretch of the dance.
 * In:     calls such as "turn(SOMEBODY, LEFT_ARM, frames(330, 400), about(LEFT, 10));", in which a ? may stand for a number; the text that is worked on, whose files with code know the names of the dancers
 * Out:    a line "code" that names the small file; what these calls say as lines, with "?0", "?1" and so on for the numbers; the calls with numbers in them
 * Test:   tests/2_wish/test_wish_in_code.c */
#include "tried.h"
#include "dance_call.h"
#include "dance_folder.h"
#include "place.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

enum { LINE_ROOM = 512 };                                    /* bytes; as dance_text.c reads them */

/* Two files, as numbers may be looked for behind lines that are tried. */
static void name_of(bool solves, char to[FILE_ROOM]) { sprintf_s(to, FILE_ROOM, "build/dances/wished/%s_%lu.c", solves ? "sought" : "tried", GetCurrentProcessId()); }
static bool path_of(bool solves, wchar_t to[MAX_PATH], char *why)
{
    char name[FILE_ROOM];
    wchar_t wide[FILE_ROOM];
    name_of(solves, name);
    swprintf_s(wide, FILE_ROOM, L"%hs", name);
    for (wchar_t *at = wide; *at; at++) if (*at == L'/') *at = L'\\';
    return place_beside(wide, to, why);
}

bool tried_is_code(const char *words)
{
    words += strspn(words, " ");
    const char *behind = words;
    while (isalnum((unsigned char)*behind) || *behind == '_') behind++;
    return behind > words && behind[strspn(behind, " ")] == '(';
}

/* What the first file with code that the text names includes, named whole, as the small file lies elsewhere. */
static bool put_names(const wchar_t *text, FILE *to, char *why)
{
    char line[LINE_ROOM], file[FILE_ROOM], name[FILE_ROOM];
    wchar_t wide[FILE_ROOM], source[MAX_PATH] = L"", header[MAX_PATH];
    bool any = false;
    enum dance_named named;
    if (!dance_folder_of(text, &named, header, why)) return false;
    if (named != NAMED_BY_A_TEXT) {                          /* a dance that is code has them all in one file */
        if (!WideCharToMultiByte(CP_UTF8, 0, header, -1, line, sizeof line, NULL, NULL)) return refuse(why, "the path of %ls is too long.", header);
        return fprintf(to, "#include \"%s\\names.h\"\n", line) > 0;
    }
    FILE *from = _wfopen(text, L"rb");
    while (from && !source[0] && fgets(line, sizeof line, from)) {
        if (sscanf(line, " code %127[^\r\n]", file) != 1 || strncmp(line + strspn(line, " \t"), "code", 4) || !MultiByteToWideChar(CP_UTF8, 0, file, -1, wide, FILE_ROOM)) continue;
        for (wchar_t *at = wide; *at; at++) if (*at == L'/') *at = L'\\';
        if (!place_beside(wide, source, why)) { fclose(from); return false; }
    }
    if (from) fclose(from);
    if (!source[0]) return refuse(why, "a call needs the names of the dancers, and this text names no file with code that has them; say it as a line \"change\".");
    if ((from = _wfopen(source, L"rb")) == NULL) return refuse(why, "%ls cannot be read, and a call needs the names in it.", source);
    while (fgets(line, sizeof line, from)) {
        if (sscanf(line, " # include \"%127[^\"]\"", name) != 1) continue;
        MultiByteToWideChar(CP_UTF8, 0, name, -1, wide, FILE_ROOM);
        wcscpy_s(header, MAX_PATH, source);
        wcscpy_s(wcsrchr(header, L'\\') + 1, MAX_PATH - (wcsrchr(header, L'\\') + 1 - header), wide);
        const bool is_beside = GetFileAttributesW(header) != INVALID_FILE_ATTRIBUTES;    /* else it is one of src/shared, which the compiler finds */
        if (WideCharToMultiByte(CP_UTF8, 0, is_beside ? header : wide, -1, line, sizeof line, NULL, NULL)) fprintf(to, "#include \"%s\"\n", line);
        any = true;
    }
    fclose(from);
    return any || refuse(why, "%ls includes nothing that has the names of the dancers.", source);
}

/* One to a line, so that a message of the compiler says which. A ' stands for a ", which no shell hands on easily; C has no other use for it here. */
static void put_call(const char *call, FILE *to, int *looked_for)
{
    for (const char *at = call; *at; at++) {
        if (*at == '?') fprintf(to, "%d", LOOKED_FOR + (*looked_for)++);
        else fputc(*at == '\'' ? '"' : *at, to);
    }
    fputs(";\n", to);                                        /* one more does no harm */
}

bool tried_put(const wchar_t *text, char (*calls)[TRIED_ROOM], int count, bool solves, char to[FILE_ROOM + 8], int *looked_for, char *why)
{
    char name[FILE_ROOM];
    wchar_t path[MAX_PATH], folder[MAX_PATH];
    *looked_for = 0;
    if (!place_beside(L"build\\dances\\wished", folder, why) || !path_of(solves, path, why)) return false;
    CreateDirectoryW(folder, NULL);
    FILE *file = _wfopen(path, L"wb");
    if (!file) return refuse(why, "%ls cannot be written.", path);
    bool right = put_names(text, file, why);
    fputs("THE_DANCE\n{\n", file);
    for (int i = 0; i < count; i++) put_call(calls[i], file, looked_for);
    fputs("}\n", file);
    right = !fclose(file) && right;
    name_of(solves, name);
    sprintf_s(to, FILE_ROOM + 8, "code %s\n", name);
    return right;
}

bool tried_lines(const struct dance_text *text, bool solves, char (*lines)[CHANGE_ROOM], int most, int *count, char *why)
{
    wchar_t path[MAX_PATH];
    return path_of(solves, path, why) && dance_code_lines(text, path, lines, most, count, why);
}

void tried_fill(const char *call, char (*numbers)[LONGEST_NUMBER], int *next, char *to, size_t room)
{
    size_t used = 0;
    to[0] = 0;
    for (const char *at = call; *at && used + 16 < room; at++) {
        if (*at == '?') used += sprintf_s(to + used, room - used, "%s", numbers[(*next)++]);
        else { to[used++] = *at == '\'' ? '"' : *at; to[used] = 0; }
    }
    while (used && to[used - 1] == ' ') to[--used] = 0;
    if (used && !strchr(";}", to[used - 1])) strcat_s(to, room, ";");
}

void tried_end(void)
{
    wchar_t path[MAX_PATH];
    char why[REASON_ROOM];
    for (int solves = 0; solves < 2; solves++) if (path_of(solves, path, why)) DeleteFileW(path);
}
