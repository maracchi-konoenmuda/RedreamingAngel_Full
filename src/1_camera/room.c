/* room.c: the room of the rehearsal video as planes, so that it is known how far away a spot of the picture is.
 * In:     3_measures/camera.json, with the mirror; 3_measures/room-points.json: the line of the back wall on the floor, and spots of the floor's edge from there on
 * Out:    how far away what is seen in a pixel is; the second of the video whose picture all that was measured on
 * Test:   tests/1_camera/test_camera.c */
#include "room.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const double HIGHEST = 2.3;             /* m; above that hang lamps and panels, and the ceiling is not measured */
static const double MIRRORS_FOOT = 0.12;       /* m; so high goes the board on which the mirror stands: above it something is seen that is elsewhere */
static const double SAME_CORNER = 0.05;        /* m; two measured spots so near to each other are one corner */
static const double RADIANS = 0.017453292519943295;    /* in a degree */

static bool number_after(const char *text, const char *word, double *to)
{
    const char *at = text ? strstr(text, word) : NULL;
    return at && sscanf(at + strlen(word), " : [ %lf", to) + sscanf(at + strlen(word), " : %lf", to) > 0;
}
static bool open_text(const wchar_t *path, char *text, size_t room, char *why)
{
    FILE *file = _wfopen(path, L"rb");
    if (!file) return refuse(why, "%ls cannot be opened.", path);
    text[fread(text, 1, room - 1, file)] = 0;
    fclose(file);
    return true;
}

static bool add_edge(struct room *r, double x, double y)    /* false if there is no room for it */
{
    if (r->edge_count == MOST_EDGES) return false;
    double *to = r->edges[r->edge_count];
    studio_floor(&r->studio, x, y, 0, &to[0], &to[1]);
    if (!r->edge_count || hypot(to[0] - to[-2], to[1] - to[-1]) > SAME_CORNER) r->edge_count++;
    return true;
}

bool room_open(const wchar_t *camera, const wchar_t *points, struct room *r, char why[REASON_ROOM])
{
    static char text[1 << 16];
    char because[REASON_ROOM];
    double x[2], y[2], high;
    *r = (struct room){ 0 };
    if (!studio_open(camera, &r->studio, because)) return refuse(why, "%ls: %s", camera, because);
    if (!open_text(camera, text, sizeof text, why)) return false;
    r->has_mirror = number_after(strstr(text, "\"mirror\""), "\"left\"", &r->mirror_left) && number_after(strstr(text, "\"mirror\""), "\"along\"", &r->mirror_along);
    r->mirror_along *= RADIANS;
    if (!open_text(points, text, sizeof text, why)) return false;
    if (!number_after(text, "\"second\"", &r->second)) return refuse(why, "%ls does not say \"second\", which picture it was measured on.", points);
    const char *back = strstr(text, "\"back\"");
    if (!back || sscanf(back, "\"back\" : [ [ %lf , %lf ] , [ %lf , %lf ]", &x[0], &y[0], &x[1], &y[1]) != 4) return refuse(why, "%ls does not say where the back wall stands on the floor.", points);
    for (int i = 0; i < 2; i++) add_edge(r, x[i], y[i]);
    for (const char *at = strstr(text, "\"at\""); at;) {
        const char *next = strstr(at + 1, "\"at\""), *is_high = strstr(at, "\"high\"");
        if (is_high && (!next || is_high < next) && number_after(at, "\"high\"", &high) && !high && sscanf(at, "\"at\" : [ %lf , %lf ]", &x[0], &y[0]) == 2 && !add_edge(r, x[0], y[0])) return refuse(why, "%ls has more than %d spots at which a wall stands.", points, MOST_EDGES);
        at = next;
    }
    return r->edge_count >= 2 || refuse(why, "%ls does not say where the walls stand.", points);
}

/* How far along a way over the floor a wall is that goes from one spot to another; INFINITY if the way does not meet it. */
static double wall_away(const double way[2], const double a[2], const double b[2], bool goes_on)
{
    double along[2] = { b[0] - a[0], b[1] - a[1] }, across = way[0] * along[1] - way[1] * along[0];
    double far_away = (a[0] * along[1] - a[1] * along[0]) / across, share = (a[0] * way[1] - a[1] * way[0]) / across;
    return far_away > 0 && share >= (goes_on ? -INFINITY : -0.01) && share <= 1.01 ? far_away : INFINITY;    /* a hundredth more: the walls meet, whatever the last digit */
}

double room_away(const struct room *r, double x, double y, int *surface)
{
    const struct studio *s = &r->studio;
    const double seen[3] = { (x - s->middle[0]) / s->focal, (y - s->middle[1]) / s->focal, 1 };
    double way[3] = { 0 }, away = INFINITY;
    for (int k = 0; k < 3; k++) for (int j = 0; j < 3; j++) way[k] += seen[j] * s->turn[j][k];
    const double over_floor[2] = { way[0], way[2] };
    *surface = FLOOR;
    if (way[1] < 0) away = -s->height / way[1];
    for (int i = 0; i + 1 < r->edge_count; i++) {
        double wall = wall_away(over_floor, r->edges[i], r->edges[i + 1], !i);
        if (wall < away) { away = wall; *surface = FIRST_WALL + i; }
    }
    if (r->has_mirror) {
        double a[2] = { -r->mirror_left, 0 }, b[2] = { a[0] + 100 * sin(r->mirror_along), 100 * cos(r->mirror_along) }, mirror = wall_away(over_floor, a, b, false);
        if (mirror < away) { if (mirror * way[1] + s->height > MIRRORS_FOOT) return 0; away = mirror; *surface = MIRRORS_BOARD; }
    }
    return isinf(away) || s->height + away * way[1] > HIGHEST ? 0 : away;
}
