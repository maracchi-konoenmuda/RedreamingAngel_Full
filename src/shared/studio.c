/* studio.c: the camera of the rehearsal video, which stands still, and where on the studio's floor a spot of its picture is.
 * In:     its file, such as camera.json: size [across, down], focal, middle [x, y] in pixels; height in m; pitch, less than 0 as it looks up, and roll in degrees
 * Out:    m, with y up from the floor
 * Test:   tests/6_check/test_check.c */
#include "studio.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const double RADIANS = 0.017453292519943295;    /* in a degree */

/* So many numbers behind a word in quotes. The file is a flat list, so nothing more of JSON is needed. */
static bool numbers_of(const char *text, const char *word, int count, double *to, char *why)
{
    const char *at = strstr(text, word);
    if (at) at += strlen(word) + strspn(at + strlen(word), " \t\r\n:[");
    for (int i = 0; i < count; i++) {
        char *end = NULL;
        to[i] = at ? strtod(at, &end) : 0;
        if (!at || end == at || !isfinite(to[i])) return refuse(why, "it does not say %s.", word);
        at = end + strspn(end, " \t\r\n,");
    }
    return true;
}

bool studio_open(const wchar_t *path, struct studio *s, char why[REASON_ROOM])
{
    char text[4096];
    double pitch, roll;
    FILE *file = _wfopen(path, L"rb");
    if (!file) return refuse(why, "it cannot be opened.");
    text[fread(text, 1, sizeof text - 1, file)] = 0;
    fclose(file);
    if (!numbers_of(text, "\"size\"", 2, s->size, why) || !numbers_of(text, "\"focal\"", 1, &s->focal, why) || !numbers_of(text, "\"middle\"", 2, s->middle, why) || !numbers_of(text, "\"height\"", 1, &s->height, why)
        || !numbers_of(text, "\"pitch\"", 1, &pitch, why) || !numbers_of(text, "\"roll\"", 1, &roll, why)) return false;
    if (!(s->focal > 0)) return refuse(why, "\"focal\" has to be more than 0.");
    double cp = cos(pitch * RADIANS), sp = sin(pitch * RADIANS), cr = cos(roll * RADIANS), sr = sin(roll * RADIANS);
    /* First nodded and then rolled; and down in the picture is down in the studio, where y goes up. */
    const double turn[3][3] = { { cr, -sr * cp, -sr * sp }, { -sr, -cr * cp, -cr * sp }, { 0, -sp, cp } };
    memcpy(s->turn, turn, sizeof turn);
    return true;
}

static double along(const struct studio *s, const double seen[3], int axis) { return seen[0] * s->turn[0][axis] + seen[1] * s->turn[1][axis] + seen[2] * s->turn[2][axis]; }

double studio_up(const struct studio *s, const double seen[3]) { return along(s, seen, 1); }

void studio_floor(const struct studio *s, double x, double y, double over_floor, double *floor_x, double *floor_z)
{
    const double way[3] = { (x - s->middle[0]) / s->focal, (y - s->middle[1]) / s->focal, 1 };
    double far_away = (over_floor - s->height) / along(s, way, 1);
    *floor_x = along(s, way, 0) * far_away;
    *floor_z = along(s, way, 2) * far_away;
}
