/* table.c: reads a table that a line "change" names, for a movement that goes by numbers frame after frame: too many of them for the line itself.
 * In:     the table's name as it lies in data/, a text with a row for each frame: the frame of the timeline, and then so many numbers
 * Out:    its rows, one after another, each as long as 1 frame and its numbers
 * Test:   tests/2_change/test_change_tables.c */
#include "table.h"
#include "memory.h"
#include "result.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MOST_ROWS = 10000, ROW_ROOM = 1024 };

/* One row; false if it has more or fewer numbers than it is to have. */
static bool row_of(const char *text, int numbers, double *row)
{
    for (int i = 0; i <= numbers; i++) {
        char *end;
        row[i] = strtod(text, &end);
        if (end == text || !isfinite(row[i])) return false;
        text = end;
    }
    return !text[strspn(text, " \t\r\n")];
}

double *table_open(const struct change *c, const char *words, int numbers, int *rows, char *why)
{
    char name[FILE_ROOM], text[ROW_ROOM];
    wchar_t path[MOST_PATH];
    int end = 0;
    if (sscanf(words, " %127s %n", name, &end) != 1 || words[end]) { refuse(why, "%s needs %s", c->kind->word, c->kind->needs); return NULL; }
    if (_snwprintf_s(path, MOST_PATH, _TRUNCATE, L"%s\\%hs", c->data, name) < 0) { refuse(why, "the path of the table %s is too long", name); return NULL; }
    FILE *file = _wfopen(path, L"r");
    if (!file) { refuse(why, "there is no table %s in the data folder", name); return NULL; }
    const int wide = 1 + numbers;
    double *all = room_for((size_t)MOST_ROWS * wide, sizeof *all);
    bool right = true;
    int line = 0;
    for (*rows = 0; right && fgets(text, sizeof text, file); ) {
        line++;
        if (!text[strspn(text, " \t\r\n")]) continue;
        double *row = &all[(size_t)*rows * wide];
        right = *rows < MOST_ROWS - 1 && row_of(text, numbers, row) && (!*rows || row[0] > row[-wide]);
        ++*rows;
    }
    fclose(file);
    if (right && *rows >= 2) return all;
    free(all);
    if (right) refuse(why, "the table %s needs two rows at least", name);
    else refuse(why, "the table %s is wrong in its line %d: a row is a frame, later than the one before, and %d numbers", name, line, numbers);
    return NULL;
}
