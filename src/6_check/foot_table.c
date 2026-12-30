/* foot_table.c: reads where the dancers' feet point in the rehearsal video, stand by stand, as it was measured in the picture by hand.
 * In:     where-the-feet-point.csv beside the studio's camera; foot_table.h says how it is laid out
 * Out:    the stands in it, or in which line it is wrong
 * Test:   tests/6_check/test_feet_point.c */
#include "foot_table.h"
#include "memory.h"
#include <windows.h>
#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const wchar_t CALLED[] = L"where-the-feet-point.csv";
enum column { COLUMN_FIRST, COLUMN_LAST, COLUMN_DANCER, COLUMN_FOOT, COLUMN_STANDS, COLUMN_DEGREES, COLUMN_SURE, COLUMNS };

/* Cuts a line at its commas. strtok would leave out what is empty. */
static bool cut(char *line, char *columns[COLUMNS])
{
    int count = 0;
    line[strcspn(line, "\r\n")] = 0;
    for (char *at = line; at; count++) {
        char *comma = strchr(at, ',');
        if (comma) *comma++ = 0;
        if (count < COLUMNS) columns[count] = at;
        at = comma;
    }
    return count == COLUMNS;
}

static int which_of(const char *word, const char *const *words, int count)    /* -1 if it is none of them */
{
    for (int i = 0; i < count; i++) if (!strcmp(word, words[i])) return i;
    return -1;
}

static bool whole_number(const char *word, int *is)
{
    char *end;
    *is = (int)strtol(word, &end, 10);
    return *word && !*end;
}
static bool degrees_in(const char *word, double *are)
{
    char *end;
    *are = strtod(word, &end);
    return *word && !*end && fabs(*are) <= 180;
}

/* False if the line is wrong. stands: whether it is of a foot that stands. */
static bool take_line(const struct dance_text *text, char *line, struct foot_stand *it, bool *stands)
{
    static const char *const FEET[] = { "left", "right" }, *const TOLD[] = { "marked", "eye", "hidden" }, *const DOES[] = { "air", "stands" };
    char *is[COLUMNS];
    if (!cut(line, is) || !whole_number(is[COLUMN_FIRST], &it->frames.first) || !whole_number(is[COLUMN_LAST], &it->frames.last) || it->frames.last < it->frames.first) return false;
    const int told = which_of(is[COLUMN_SURE], TOLD, _countof(TOLD)), does = which_of(is[COLUMN_STANDS], DOES, _countof(DOES));
    it->dancer = dance_changes_dancer(text, is[COLUMN_DANCER]);
    it->side = which_of(is[COLUMN_FOOT], FEET, _countof(FEET));
    if (told < 0 || does < 0 || it->dancer < 0 || it->side < 0) return false;
    it->told = (enum foot_told)told;
    *stands = does;
    return it->told == FOOT_HIDDEN || degrees_in(is[COLUMN_DEGREES], &it->points);
}

void foot_table_open(const struct dance_text *text, const wchar_t *data, struct foot_table *t)
{
    wchar_t path[2 * MAX_PATH];
    char line[512];
    const wchar_t *slash = wcsrchr(text->studio, L'/');
    *t = (struct foot_table){ 0 };
    if (!text->studio[0]) return;
    if (_snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%.*s%s", data, slash ? (int)(slash + 1 - text->studio) : 0, text->studio, CALLED) < 0) { refuse(t->why, "the path of %ls is too long.", CALLED); return; }
    FILE *file = _wfopen(path, L"r");
    if (!file) { if (errno != ENOENT) refuse(t->why, "%ls cannot be read.", CALLED); return; }
    for (int number = 1; fgets(line, sizeof line, file); number++) {
        struct foot_stand it = { 0 };
        bool stands = false;
        if (number == 1 || line[strspn(line, " \t\r\n")] == 0) continue;    /* the first names the columns */
        if (!take_line(text, line, &it, &stands)) { refuse(t->why, "%ls: its line %d does not say where a foot of one of the dancers points.", CALLED, number); break; }
        if (!stands) continue;
        t->stands = more_room(t->stands, t->count, sizeof it);
        t->stands[t->count++] = it;
    }
    fclose(file);
}

void foot_table_free(struct foot_table *t)
{
    free(t->stands);
    *t = (struct foot_table){ 0 };
}
