/* lies.c: where the camera was when a picture was filmed, by where the spots of the room are in it.
 * In:     the spots, how far away each is, and where each was found; where the camera was in the pictures before and after
 * Out:    where it was and how it was turned, against the picture on which the room was measured; and how sure that is
 * Test:   tests/1_camera/test_camera.c */
#include "lies.h"
#include "even.h"
#include "memory.h"
#include "solve.h"
#include <stdlib.h>
#include <string.h>

enum { TIMES = 14 };                           /* it has come to rest after some 10 */
static const double NEARLY = 1.5;              /* pixels: a spot that is so far off counts a quarter; what was measured of the room is no surer */
static const double SOONER = 0.7;              /* each time what is far off counts so much less, down to that */
static const double SPOT_SURE = 0.5;           /* pixels: how surely one spot is found */
static const double FARTHEST[2] = { 0.1, 0.3 };    /* radians, m: a camera on its stand hardly goes further. Without that, few spots could put it anywhere */
static const double BESIDE[2] = { 0.0009, 0.004 }; /* radians, m: from one looked-at picture to the next it goes less, but when it slips; and then the spots are stronger */
static const double A_LITTLE = 1e-6;
static const double AHEAD = 3;                 /* m: about there the dancers are */

/* From the picture that the room was measured on to this one. */
static struct vec now_seen(const double c[OF_CAMERA], struct vec was) { return turn_vec(turn_of((struct vec){ c[0], c[1], c[2] }), minus(was, (struct vec){ c[3], c[4], c[5] })); }

static void expected(const struct studio *s, const struct corner *corner, const double c[OF_CAMERA], double at[2])
{
    struct vec v = now_seen(c, times((struct vec){ (corner->x - s->middle[0]) / s->focal, (corner->y - s->middle[1]) / s->focal, 1 }, corner->away));
    at[0] = s->focal * v.x / v.z + s->middle[0];
    at[1] = s->focal * v.y / v.z + s->middle[1];
}
void lies_expected(const struct room *room, const struct corner *corners, int count, const double camera[OF_CAMERA], double (*at)[2])
{
    for (int i = 0; i < count; i++) expected(&room->studio, &corners[i], camera, at[i]);
}

double lies_off(const struct corner *c, const double is[2], const double found[2])
{
    double x = is[0] - found[0], y = is[1] - found[1];
    return sqrt(fmax(c->sure[0] * x * x + 2 * c->sure[1] * x * y + c->sure[2] * y * y, 0));
}

/* What the spots say, as equations: how each number of the camera has to change. a: only up to the middle line, as solve_take_apart has it. */
static void ask_spots(const struct room *room, const struct corner *corners, int count, const struct spots_found *found, const double c[OF_CAMERA], double cut, double a[OF_CAMERA][OF_CAMERA], double b[OF_CAMERA])
{
    memset(a, 0, OF_CAMERA * sizeof *a);
    memset(b, 0, OF_CAMERA * sizeof *b);
    for (int i = 0; i < count; i++) {
        const struct corner *k = &corners[i];
        double at[2], by[OF_CAMERA][2];
        if (!k->stays || !found->is[i]) continue;
        expected(&room->studio, k, c, at);
        double off = lies_off(k, at, found->at[i]) / cut, counts = k->counts / ((1 + off * off) * (1 + off * off)) / (SPOT_SURE * SPOT_SURE), x = at[0] - found->at[i][0], y = at[1] - found->at[i][1];
        for (int n = 0; n < OF_CAMERA; n++) {
            double other[OF_CAMERA];
            memcpy(other, c, sizeof other);
            other[n] += A_LITTLE;
            expected(&room->studio, k, other, by[n]);
            for (int axis = 0; axis < 2; axis++) by[n][axis] = (by[n][axis] - at[axis]) / A_LITTLE;
        }
        for (int n = 0; n < OF_CAMERA; n++) {
            double across = k->sure[0] * by[n][0] + k->sure[1] * by[n][1], down = k->sure[1] * by[n][0] + k->sure[2] * by[n][1];
            for (int m = 0; m < OF_CAMERA; m++) a[n][m] += counts * (across * by[m][0] + down * by[m][1]);
            b[n] += counts * (across * x + down * y);
        }
    }
}

/* Solves a x = b; false if nothing says enough. */
static bool solved(double a[OF_CAMERA][OF_CAMERA], double x[OF_CAMERA])
{
    enum { BESIDE_IT = OF_CAMERA - 1 };
    double packed[OF_CAMERA * OF_CAMERA] = { 0 };
    for (int i = 0; i < OF_CAMERA; i++) for (int j = 0; j <= i; j++) packed[i * OF_CAMERA + j - i + BESIDE_IT] = a[i][j];
    if (!solve_take_apart(packed, OF_CAMERA, BESIDE_IT)) return false;
    solve_for(packed, OF_CAMERA, BESIDE_IT, x);
    return true;
}

/* Where on the floor the way of sight ends that ends AHEAD of a camera that has not moved. */
static double floor_ahead(const struct room *room, const double c[OF_CAMERA])
{
    struct camera_line line = lies_line(room, &(struct place_of_camera){ .is = { c[0], c[1], c[2], c[3], c[4], c[5] } }, 0);
    struct view view = camera_view(&(struct camera_moves){ &line, 1 }, &room->studio, 0);
    const struct studio *s = &room->studio;
    double down[3] = { 0 }, x, z;
    for (int k = 0; k < 3; k++) down[k] = s->turn[k][1] * -s->height + s->turn[k][2] * AHEAD;
    view_floor(&view, s->focal * down[0] / down[2] + s->middle[0], s->focal * down[1] / down[2] + s->middle[1], 0, &x, &z);
    return z;
}

void lies_find(const struct room *room, const struct corner *corners, int count, const struct spots_found *found, const double like[OF_CAMERA], const double *to, double far_off, struct place_of_camera *p)
{
    double a[OF_CAMERA][OF_CAMERA], b[OF_CAMERA], *off = room_for(count, sizeof *off);
    memcpy(p->is, like, sizeof p->is);
    for (int time = 0; time <= TIMES; time++) {
        double cut = fmax(far_off * pow(SOONER, time), NEARLY);
        ask_spots(room, corners, count, found, p->is, cut, a, b);
        for (int n = 0; n < OF_CAMERA; n++) {
            double held = to ? 1 / (BESIDE[n / 3] * BESIDE[n / 3]) : 0, still = 1 / (FARTHEST[n / 3] * FARTHEST[n / 3]);
            a[n][n] += held + still;
            b[n] += still * p->is[n] + (to ? held * (p->is[n] - to[n]) : 0);
        }
        if (time == TIMES || !solved(a, b)) break;
        for (int n = 0; n < OF_CAMERA; n++) p->is[n] -= b[n];
    }

    p->found = 0;
    for (int i = 0; i < count; i++) {
        double at[2];
        if (!corners[i].stays || !found->is[i]) continue;
        expected(&room->studio, &corners[i], p->is, at);
        off[p->found++] = lies_off(&corners[i], at, found->at[i]);
    }
    p->rest = p->found ? middle_of(off, p->found) : INFINITY;
    double way[OF_CAMERA], back_from[OF_CAMERA], is = p->ahead = floor_ahead(room, p->is), sum = 0;
    for (int n = 0; n < OF_CAMERA; n++) {
        double other[OF_CAMERA];
        memcpy(other, p->is, sizeof other);
        other[n] += A_LITTLE;
        way[n] = back_from[n] = (floor_ahead(room, other) - is) / A_LITTLE;
    }
    if (solved(a, back_from)) for (int n = 0; n < OF_CAMERA; n++) sum += way[n] * back_from[n];
    p->unsure = p->found ? sqrt(sum) * fmax(p->rest / SPOT_SURE, 1) : INFINITY;
    free(off);
}

struct camera_line lies_line(const struct room *room, const struct place_of_camera *p, int frame)
{
    struct camera_line line = { .frame = frame, .turned = { p->is[0], p->is[1], p->is[2] } };
    double at[3] = { 0 };
    for (int k = 0; k < 3; k++) for (int j = 0; j < 3; j++) at[k] += p->is[3 + j] * room->studio.turn[j][k];
    line.at = vec_of(at);
    return line;
}
