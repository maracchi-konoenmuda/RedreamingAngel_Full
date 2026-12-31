/* maps_file.c: gives out what the depth and facing maps of the rehearsal video say: how far from the camera a spot of a frame is, and which way its surface looks.
 * In:     the text file that says where they are, the maps themselves, and their common scale; maps_file.h says how they are laid out
 * Out:    metres and directions, or that there are none
 * Test:   tests/shared/test_maps_file.c */
#include "maps_file.h"
#include "memory.h"
#include "npz.h"
#include "png.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { LINE_ROOM = 3 * MAPS_PATH };                          /* bytes; a letter may take three */
static const double MOST_OFF = 0.05;                         /* share of a distance. In the pictures of the rehearsal the room is off by 0.003 to 0.03; in the black one at its end by 0.19 */

/* What stands behind a word at the beginning of a line; false if no line begins so. */
static bool said_behind(FILE *file, const char *word, wchar_t to[MAPS_PATH])
{
    char line[LINE_ROOM];
    rewind(file);
    while (fgets(line, sizeof line, file)) {
        if (strncmp(line, word, strlen(word))) continue;
        char *said = line + strlen(word), *end = said + strlen(said);
        said += strspn(said, " \t");
        while (end > said && strchr(" \t\r\n", end[-1])) *--end = 0;
        return *said && MultiByteToWideChar(CP_UTF8, 0, said, -1, to, MAPS_PATH);
    }
    return false;
}

static bool said_pictures(FILE *file, const wchar_t *list, const char *word, wchar_t to[2][MAPS_PATH], char *why)
{
    wchar_t said[MAPS_PATH], *from = NULL, *until = NULL;
    if (said_behind(file, word, said) && (from = wcschr(said, L'<')) != NULL) until = wcschr(from, L'>');
    if (!until) return refuse(why, "%ls does not say \"%s\", with <frame> where its number stands.", list, word);
    wcscpy_s(to[1], MAPS_PATH, until + 1);
    *from = 0;
    wcscpy_s(to[0], MAPS_PATH, said);
    return true;
}

static bool take_row(const struct npz *file, const char *name, int count, double **to, char *why)
{
    struct array row;
    if (!npz_take(file, name, "<f8", 1, &row, why)) return false;
    const bool right = row.shape[0] == (size_t)count || refuse(why, "\"%s\" in it is not as long as its frames.", name);
    if (right) memcpy(*to = room_for(count, sizeof **to), row.bytes, count * sizeof **to);
    array_free(&row);
    return right;
}
static bool take_frames(const struct npz *file, struct maps *m, char *why)
{
    struct array row;
    if (!npz_take(file, "frames.npy", "<i8", 1, &row, why)) return false;
    bool right = true;
    m->count = (int)row.shape[0];
    m->frames = room_for(m->count, sizeof *m->frames);
    for (int i = 0; i < m->count; i++) {
        int64_t frame;
        memcpy(&frame, row.bytes + i * sizeof frame, sizeof frame);
        m->frames[i] = (int)frame;
        if (i && m->frames[i] <= m->frames[i - 1]) right = refuse(why, "its frames do not follow one another.");
    }
    array_free(&row);
    return right;
}
static bool read_scale(const wchar_t *path, struct maps *m, char *why)
{
    struct npz file;
    char because[REASON_ROOM];
    const bool right = npz_open(path, &file, because) && take_frames(&file, m, because) && take_row(&file, "a.npy", m->count, &m->a, because)
                    && take_row(&file, "b.npy", m->count, &m->b, because) && take_row(&file, "off.npy", m->count, &m->off, because);
    npz_close(&file);
    return right || refuse(why, "%ls: %s", path, because);
}

bool maps_open(const wchar_t *list, struct maps *m, char why[REASON_ROOM])
{
    wchar_t scale[MAPS_PATH];
    *m = (struct maps){ 0 };
    FILE *file = _wfopen(list, L"r");
    if (!file) return refuse(why, "%ls cannot be opened.", list);
    const bool said = said_pictures(file, list, "depth maps:", m->depth, why) && said_pictures(file, list, "facing maps:", m->facing, why)
                   && (said_behind(file, "common scale:", scale) || refuse(why, "%ls does not say \"common scale:\".", list));
    fclose(file);
    if (said && read_scale(scale, m, why)) return true;
    maps_close(m);
    return false;
}

void maps_close(struct maps *m)
{
    free(m->frames);
    free(m->a);
    free(m->b);
    free(m->off);
    *m = (struct maps){ 0 };
}

static int place_of(const struct maps *m, int frame)    /* -1 if there is no such frame */
{
    int low = 0, high = m->count - 1;
    while (low <= high) {
        const int middle = (low + high) / 2;
        if (m->frames[middle] == frame) return middle;
        if (m->frames[middle] < frame) low = middle + 1; else high = middle - 1;
    }
    return -1;
}

bool maps_know(const struct maps *m, int frame)
{
    const int i = place_of(m, frame);
    return i >= 0 && m->off[i] <= MOST_OFF;
}

static bool path_of(const wchar_t pattern[2][MAPS_PATH], int frame, wchar_t path[MAPS_PATH], char *why)
{
    return _snwprintf_s(path, MAPS_PATH, _TRUNCATE, L"%s%05d%s", pattern[0], frame, pattern[1]) > 0 || refuse(why, "the path of the map of frame %d is too long.", frame);
}

bool map_take(const struct maps *m, int frame, int which, struct map *map, char why[REASON_ROOM])
{
    wchar_t path[MAPS_PATH];
    int wide = 0, high = 0;
    *map = (struct map){ .frame = frame };
    if (!maps_know(m, frame)) return refuse(why, "there is no map of frame %d, or none in which the room was found.", frame);
    map->a = m->a[place_of(m, frame)];
    map->b = m->b[place_of(m, frame)];
    bool right = !(which & DEPTH_MAP) || (path_of(m->depth, frame, path, why) && png_read_deep(path, &map->depth, &map->wide, &map->high, why));
    if (right && which & FACING_MAP) {
        right = path_of(m->facing, frame, path, why) && png_read(path, &map->facing, &wide, &high, why)
             && (!map->depth || (wide == map->wide && high == map->high) || refuse(why, "%ls is not as large as the depth map of that frame.", path));
        map->wide = wide;
        map->high = high;
    }
    if (!right) map_free(map);
    return right;
}

void map_free(struct map *map)
{
    free(map->depth);
    free(map->facing);
    *map = (struct map){ 0 };
}

static bool pixel_at(const struct map *map, double x, double y, size_t *at)
{
    if (!(x >= 0 && y >= 0 && x < map->wide && y < map->high)) return false;    /* also what is no number */
    *at = (size_t)y * map->wide + (size_t)x;
    return true;
}

enum map_says map_distance(const struct map *map, double x, double y, double *metres)
{
    size_t at;
    if (!map->depth || !pixel_at(map, x, y, &at) || map->depth[at] == DEPTH_NOTHING) return OUTSIDE_THE_CUT;
    const double v = depth_value(map->depth[at]);
    if (fabs(v) >= DEPTH_ENDS) return END_OF_RANGE;
    *metres = exp(map->a * v + map->b);
    return MAP_KNOWS;
}

enum map_says map_facing(const struct map *map, double x, double y, double way[3])
{
    static const double HALF_OF_LEVELS = 127.5;              /* a byte holds (n + 1) times that */
    size_t at;
    if (!map->facing || !pixel_at(map, x, y, &at)) return OUTSIDE_THE_CUT;
    const uint8_t *c = map->facing[at];
    if (!c[0] && !c[1] && !c[2]) return OUTSIDE_THE_CUT;     /* black: no surface looks left, down and away all at once */
    const struct vec to = unit_vec(vec_is(c[0] / HALF_OF_LEVELS - 1, c[1] / HALF_OF_LEVELS - 1, c[2] / HALF_OF_LEVELS - 1));
    way[0] = to.x;
    way[1] = to.y;
    way[2] = to.z;
    return MAP_KNOWS;
}
