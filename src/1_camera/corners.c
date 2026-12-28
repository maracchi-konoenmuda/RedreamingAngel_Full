/* corners.c: spots of the room that can be found again in another picture of the video: corners, and pieces of edges.
 * In:     the picture on which the room was measured, and others, a byte for each pixel; the room
 * Out:    the spots; where each is in another picture, as nearly as was expected
 * Test:   tests/1_camera/test_camera.c */
#include "corners.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { CELL = 120, OF_A_CELL = 8, APART = 12 };    /* pixels, spots, pixels: so they lie all over the picture, and not all in the lettering */
enum { AROUND = 3 };                           /* pixels to each side by which it is judged whether a spot can be known again */
static const double LEAST = 0.3;               /* grey levels a pixel, squared: less is noise of the video */
static const double LEAST_OF_BEST = 0.02;      /* of the best spot of its cell */
static const double LOOKS_ALIKE = 0.85;        /* of 1: how alike a spot has to look; less is somebody who stands before it */
static const uint8_t *row_of(const uint8_t *picture, int y) { return picture + (size_t)y * WIDE; }

/* How the picture changes round a spot: xx, xy, yy, the mean over a square. */
static void changes(const uint8_t *picture, int x, int y, int around, double to[3])
{
    to[0] = to[1] = to[2] = 0;
    for (int v = y - around; v <= y + around; v++) for (int u = x - around; u <= x + around; u++) {
        double across = (row_of(picture, v)[u + 1] - row_of(picture, v)[u - 1]) / 2.0, down = (row_of(picture, v + 1)[u] - row_of(picture, v - 1)[u]) / 2.0;
        to[0] += across * across;
        to[1] += across * down;
        to[2] += down * down;
    }
    for (int k = 0; k < 3; k++) to[k] /= (2.0 * around + 1) * (2 * around + 1);
}
static double least_change(const double c[3]) { return (c[0] + c[2]) / 2 - hypot((c[0] - c[2]) / 2, c[1]); }
static double most_change(const double c[3]) { return (c[0] + c[2]) / 2 + hypot((c[0] - c[2]) / 2, c[1]); }

static void make_corner(const uint8_t *picture, int x, int y, double away, int surface, struct corner *c)
{
    *c = (struct corner){ .x = x, .y = y, .away = away, .surface = surface, .stays = true };
    changes(picture, x, y, PATCH, c->sure);
    double most = most_change(c->sure);
    for (int k = 0; k < 3; k++) c->sure[k] /= most;
    for (int v = 0; v < PATCH_WIDE; v++) memcpy(c->patch + v * PATCH_WIDE, row_of(picture, y - PATCH + v) + x - PATCH, PATCH_WIDE);
}

int corners_pick(const uint8_t *picture, const struct room *room, struct corner *corners)
{
    enum { EDGE = PATCH + 2 };
    int count = 0;
    double *good = room_for((size_t)CELL * CELL, sizeof *good), c[3];
    for (int top = 0; top < HIGH; top += CELL) for (int left = 0; left < WIDE; left += CELL) {
        double best = 0;
        for (int y = 0; y < CELL; y++) for (int x = 0; x < CELL; x++) {
            int u = left + x, v = top + y;
            double *to = &good[y * CELL + x];
            *to = 0;
            if (u < EDGE || v < EDGE || u >= WIDE - EDGE || v >= HIGH - EDGE) continue;
            changes(picture, u, v, AROUND, c);
            *to = least_change(c);
            best = fmax(best, *to);
        }
        for (int nth = 0; nth < OF_A_CELL && count < MOST_CORNERS; nth++) {
            int at = 0;
            for (int i = 1; i < CELL * CELL; i++) if (good[i] > good[at]) at = i;
            if (good[at] < fmax(LEAST, LEAST_OF_BEST * best)) break;
            int x = at % CELL, y = at / CELL, surface;
            double away = room_away(room, left + x, top + y, &surface);
            if (away) make_corner(picture, left + x, top + y, away, surface, &corners[count++]);
            for (int v = max(y - APART, 0); v < min(y + APART + 1, CELL); v++) for (int u = max(x - APART, 0); u < min(x + APART + 1, CELL); u++) good[v * CELL + u] = 0;
        }
    }
    free(good);
    return count;
}

/* How alike a spot is to the patch: 1 is the same but for how bright and how strong it is. */
static double alike(const struct corner *c, const uint8_t *picture, int x, int y)
{
    int sum = 0, squares = 0, both = 0, own = 0, own_squares = 0;
    for (int v = 0; v < PATCH_WIDE; v++) {
        const uint8_t *a = c->patch + v * PATCH_WIDE, *b = row_of(picture, y - PATCH + v) + x - PATCH;
        for (int u = 0; u < PATCH_WIDE; u++) { sum += b[u]; squares += b[u] * b[u]; both += a[u] * b[u]; own += a[u]; own_squares += a[u] * a[u]; }
    }
    double n = PATCH_WIDE * PATCH_WIDE, of_a = own_squares - (double)own * own / n, of_b = squares - (double)sum * sum / n;
    return (both - (double)own * sum / n) / sqrt(fmax(of_a * of_b, 1));
}

static double between_three(double before, double at, double after) { double bend = before - 2 * at + after; return bend < 0 ? (before - after) / 2 / bend : 0; }    /* where the top of a parabola is, in pixels from the middle one */

bool corner_find(const struct corner *c, const uint8_t *picture, const double near_by[2], int reach, double found[2])
{
    enum { MOST_REACH = 32, ROOM = 2 * MOST_REACH + 1 };
    static __declspec(thread) double is[ROOM][ROOM];
    int x = (int)floor(near_by[0] + 0.5), y = (int)floor(near_by[1] + 0.5), best_x = 0, best_y = 0, wide = 2 * reach + 1;
    if (reach > MOST_REACH || x - reach < PATCH || y - reach < PATCH || x + reach >= WIDE - PATCH || y + reach >= HIGH - PATCH) return false;
    for (int v = 0; v < wide; v++) for (int u = 0; u < wide; u++) {
        is[v][u] = alike(c, picture, x - reach + u, y - reach + v);
        if (is[v][u] > is[best_y][best_x]) { best_y = v; best_x = u; }
    }
    double most = is[best_y][best_x];
    if (most < LOOKS_ALIKE || !best_x || !best_y || best_x == wide - 1 || best_y == wide - 1) return false;
    found[0] = x - reach + best_x + between_three(is[best_y][best_x - 1], most, is[best_y][best_x + 1]);
    found[1] = y - reach + best_y + between_three(is[best_y - 1][best_x], most, is[best_y + 1][best_x]);
    return true;
}
