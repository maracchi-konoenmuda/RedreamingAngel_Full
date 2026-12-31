/* run_check.h: runs the check on the made-up dance, and finds in what it said what a test asks for.
 * In:     build/tools/check.exe, the section to look over, and lines that a test adds to the dance's text
 * Out:    what the check ended with, and whether it says this or names that fault */
#pragma once
#include "made_up_reading.h"

enum { ALL_WELL, FAULTS, NOT_ALL_MEASURED, CANNOT };    /* what the check ends with */
static int passed, failed;
static char said[1 << 20];

static void check(int right, const char *what)
{
    if (right) passed++;
    else { failed++; printf("FAILED: %s; it said:\n%s\n", what, said); }
}

/* Gives back what the check ended with; what it said is in said. */
static int run_check(const char *options)
{
    char command[1024];
    sprintf_s(command, sizeof command, "\"build\\tools\\check.exe %s >%ls\\said.txt 2>&1\"", options, HERE);
    int code = system(command);
    FILE *file = fopen(FOLDER "\\said.txt", "rb");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    return code;
}
static const char *more_text = "";                      /* lines that a test adds to the dance's text */
static const char *left_out = "";                       /* and lines that it leaves out of it */
static int look_again(const char *section)              /* at the dances that are there */
{
    char options[512], text[4096];
    const char *cut = strstr(STEPS_TEXT, left_out), *after = cut ? cut + strlen(left_out) : NULL;
    if (!cut) { printf("the dance's text has no \"%s\"\n", left_out); exit(1); }
    sprintf_s(text, sizeof text, "%.*s%s%s", (int)(cut - STEPS_TEXT), STEPS_TEXT, after, more_text);
    write_file(HERE, L"dance.txt", text, strlen(text));
    sprintf_s(options, sizeof options, "%s --dance " FOLDER "\\dance.txt --data " FOLDER, section);
    return run_check(options);
}
static int look(const char *section)
{
    write_dances();
    return look_again(section);
}
static void make_folders(void)
{
    static const wchar_t *const FOLDERS[] = { L"", L"\\6_characters_and_dance", L"\\reading" };
    wchar_t path[MAX_PATH];
    CreateDirectoryW(L"build\\tests", NULL);
    for (int i = 0; i < _countof(FOLDERS); i++) { swprintf_s(path, MAX_PATH, L"%ls%ls", HERE, FOLDERS[i]); CreateDirectoryW(path, NULL); }
}
static int look_without(const wchar_t *file, const char *section)
{
    wchar_t path[MAX_PATH], aside_path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%ls\\%ls", HERE, file);
    swprintf_s(aside_path, MAX_PATH, L"%ls.away", path);
    MoveFileExW(path, aside_path, MOVEFILE_REPLACE_EXISTING);
    int code = look_again(section);
    MoveFileExW(aside_path, path, MOVEFILE_REPLACE_EXISTING);
    return code;
}

/* The next line of what it said that holds all of these words, NULL if there is none; from goes on behind it. */
static const char *line_with(const char **from, const char *a, const char *b, const char *c)
{
    static char line[2048];
    for (const char *at = *from; *at; at = *from) {
        size_t length = strcspn(at, "\n");
        *from = at + length + (at[length] == '\n');
        strncpy_s(line, sizeof line, at, min(length, sizeof line - 1));
        if (strstr(line, a) && strstr(line, b) && strstr(line, c)) return line;
    }
    return NULL;
}
static int says(const char *a, const char *b, const char *c)
{
    const char *from = said;
    return line_with(&from, a, b, c) != NULL;
}

/* Whether it names this fault in these frames of the dance, or up to so many earlier or later. */
static int names(const char *much, const char *who, int first, int last, int within)
{
    const char *next = said;
    for (const char *line; (line = line_with(&next, much, who, ", frame")) != NULL;) {
        int from = 0, to = 0;
        const char *frames = strstr(line, ", frame");
        if (sscanf(frames, frames[7] == 's' ? ", frames %d to %d" : ", frame %d", &from, &to) == 1) to = from;
        if (abs(from - BEGINS_IN - first) <= within && abs(to - BEGINS_IN - last) <= within) return 1;
    }
    return 0;
}
