/* run_flow.h: runs the measuring of the moves on a made-up dance, and finds in what came out what a test asks for.
 * In:     build/tools/flow.exe and its options
 * Out:    what it ended with, what it said, and single values of the matrix that it wrote */
#pragma once
#include "made_up_moves.h"

static int passed, failed;
static char said[1 << 20], written[4 << 20];

static void check(int right, const char *what)
{
    if (right) passed++;
    else { failed++; printf("FAILED: %s; it said:\n%s\n", what, said); }
}
static void read_into(char *to, size_t room, const char *path)
{
    FILE *file = fopen(path, "r");
    to[file ? fread(to, 1, room - 1, file) : 0] = 0;
    if (file) fclose(file);
}

/* Gives back what it ended with. before: what the shell does first, such as setting a variable. */
static int run_flow(const char *before, const char *options)
{
    char command[1024];
    DeleteFileA(HERE_NARROW "\\matrix.tsv");
    sprintf_s(command, sizeof command, "\"%sbuild\\tools\\flow.exe %s >" HERE_NARROW "\\said.txt 2>&1\"", before, options);
    int code = system(command);
    read_into(said, sizeof said, HERE_NARROW "\\said.txt");
    read_into(written, sizeof written, HERE_NARROW "\\matrix.tsv");
    return code;
}
static int run_measure(const char *section, const char *shows)
{
    char options[512];
    sprintf_s(options, sizeof options, "%s %s --dance " HERE_NARROW "\\dance.txt --data " HERE_NARROW " --into " HERE_NARROW "\\matrix.tsv", section, shows);
    return run_flow("", options);
}
static int measure(const char *section) { return run_measure(section, "--whole"); }

/* As it comes without being asked for more: all moves as one matrix. Remembers the widest line of all runs. */
static size_t widest;
static int overview(const char *section)
{
    int code = run_measure(section, "");
    for (const char *at = said; *at; at += at[strcspn(at, "\n")] == '\n') { size_t length = strcspn(at, "\n"); widest = max(widest, length); at += length; }
    return code;
}

/* Whether one line of what it said holds all of these words. */
static int says(const char *a, const char *b, const char *c)
{
    static char line[4096];
    for (const char *at = said; *at;) {
        size_t length = strcspn(at, "\n");
        strncpy_s(line, sizeof line, at, min(length, sizeof line - 1));
        if (strstr(line, a) && strstr(line, b) && strstr(line, c)) return 1;
        at += length + (at[length] == '\n');
    }
    return 0;
}

/* A value of the matrix as it was written, by the names in the file's head line; "" if there is none. */
enum { SECTION, MOVE, BESIDE, FIRST, LAST, DANCER, OUTFIT, PART, MEASURE, VALUE, COLUMNS };
static const char *word_of(const char *move, const char *beside, const char *dancer, const char *outfit, const char *part, const char *measure)
{
    static char line[4096];
    const char *asked[COLUMNS] = { NULL, move, beside, NULL, NULL, dancer, outfit, part, measure, NULL };
    for (const char *at = written; *at;) {
        size_t length = strcspn(at, "\n");
        char *cell = line;
        int column = 0;
        strncpy_s(line, sizeof line, at, min(length, sizeof line - 1));
        for (; column < VALUE; column++) {
            char *tab = strchr(cell, '\t');
            if (!tab) break;
            *tab = 0;
            if (asked[column] && strcmp(cell, asked[column])) break;
            cell = tab + 1;
        }
        if (column == VALUE) return cell;
        at += length + (at[length] == '\n');
    }
    return "";
}
static double number_of(const char *move, const char *beside, int who, const char *part, const char *measure)    /* in the default outfit; -999 if it is no number */
{
    const char *word = word_of(move, beside, MADE_UP[who].name, "default", part, measure);
    char *end;
    double number = strtod(word, &end);
    return end == word || *end ? -999 : number;
}
static int near_to(double a, double b, double within) { return fabs(a - b) <= within; }
