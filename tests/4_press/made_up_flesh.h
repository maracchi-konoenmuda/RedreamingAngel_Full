/* made_up_flesh.h: flesh and arms that never were, a slab, a mound, a ball, a round bar and one with a sharp edge, a wedge and a spike of a few large triangles, and what is to be seen of them, all by its own geometry in doubles.
 * In:     MADE_UP_WIDE and MADE_UP_HIGH, if the flesh is not to be as large as a chest is
 * Out:    cages of nodes a centimetre apart, triangles of arms, and whether one goes through the other
 *
 * Nothing here is the solver's: how a surface is cut into triangles is told once more, and so is everything else. */
#pragma once
#include <math.h>
#include <string.h>

#ifndef MADE_UP_WIDE
#define MADE_UP_WIDE 44
#define MADE_UP_HIGH 30
#endif
enum { WIDE = MADE_UP_WIDE, HIGH = MADE_UP_HIGH, DEEP = 6, NODES = WIDE * HIGH * DEEP, SKIN = 2 * (WIDE - 1) * (HIGH - 1), MOST_ARM = 4000 };
#define APART 0.01                                           /* m; from node to node */
static float rest[NODES][3], soft[NODES], arm_shape[MOST_ARM][3], arm[MOST_ARM][3], arm_before[MOST_ARM][3], goes[NODES][3], goes_before[NODES][3];
static int arm_corners[2 * MOST_ARM][3], arm_points, arm_triangles;
static const struct cage_size CAGE = { WIDE, HIGH, DEEP };

/* ---- Flesh ---- */

static double smooth(double s) { s = s < 0 ? 0 : s > 1 ? 1 : s; return s * s * (3 - 2 * s); }
/* z is up, out of her. round: 0: a slab that lies flat; otherwise it lies round a pillar of that radius, m, and is thicker in the middle, as a chest. */
static void lay_flesh(double round, double swing)            /* swing: m; how far its middle is pushed aside, as her bones may do */
{
    for (int z = 0; z < DEEP; z++) for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) {
        const int n = cage_node(CAGE, x, y, z);
        const double u = (x - (WIDE - 1) / 2.0) * APART, v = (y - (HIGH - 1) / 2.0) * APART;
        const double rim = smooth(fmin(fmin(x, WIDE - 1 - x), fmin(y, HIGH - 1 - y)) / 6);
        const double thick = z * APART * (round > 0 ? 1 + 0.8 * exp(-(u * u + v * v) / 0.006) : 1), aside = swing * rim * z / (DEEP - 1);
        soft[n] = (float)(rim * fmin(1, z / 2.0));
        if (round > 0) { const double way = u / (round + 0.05); rest[n][0] = (float)((round + thick) * sin(way) + aside); rest[n][2] = (float)((round + thick) * cos(way) - round); }
        else { rest[n][0] = (float)(u + aside); rest[n][2] = (float)thick; }
        rest[n][1] = (float)v;
    }
}
static double top_of(double round) { return (DEEP - 1) * APART * (round > 0 ? 1.8 : 1); }
static int skin_corner(int t, int k)                         /* of the outermost layer: each square is cut from its least corner to its greatest */
{
    static const int ON[2][3][2] = { { { 0, 0 }, { 1, 0 }, { 1, 1 } }, { { 0, 0 }, { 1, 1 }, { 0, 1 } } };
    const int x = t / 2 % (WIDE - 1), y = t / 2 / (WIDE - 1);
    return cage_node(CAGE, x + ON[t % 2][k][0], y + ON[t % 2][k][1], DEEP - 1);
}

/* ---- Arms ---- */

static void add_corner(int a, int b, int c) { const int those[3] = { a, b, c }; memcpy(arm_corners[arm_triangles++], those, sizeof those); }
/* A closed tube along y: at each of its rings a radius and a place; its outline is round, or a square that stands on its edge. */
static void make_tube(double radius, double length, bool sharp)    /* length: m; between its two ends, which are half balls if it is round. 0: a ball */
{
    enum { ROUND = 32, RINGS = 60, END = 10 };
    const int rings = length > 0 ? RINGS : 2 * END;
    arm_points = arm_triangles = 0;
    for (int r = 0; r <= rings; r++) {
        double along, wide;
        if (r <= END) { along = -length / 2 - radius * cos(r * 1.5707963 / END); wide = radius * sin(r * 1.5707963 / END); }
        else if (r >= rings - END) { along = length / 2 + radius * cos((rings - r) * 1.5707963 / END); wide = radius * sin((rings - r) * 1.5707963 / END); }
        else { along = length * ((double)(r - END) / (rings - 2 * END) - 0.5); wide = radius; }
        if (sharp) { along = (length + 2 * radius) * ((double)r / rings - 0.5); wide = r == 0 || r == rings ? 0 : radius; }
        for (int k = 0; k < ROUND; k++) {
            double x = sin(k * 6.283185307 / ROUND), z = -cos(k * 6.283185307 / ROUND);
            if (sharp) { const double s = 1 / (fabs(x) + fabs(z)); x *= s; z *= s; }    /* an edge of 90 degrees, right below */
            const float is[3] = { (float)(wide * x), (float)along, (float)(wide * z) };
            memcpy(arm_shape[arm_points++], is, sizeof is);
        }
    }
    for (int r = 0; r < rings; r++) for (int k = 0; k < ROUND; k++) {
        const int a = r * ROUND + k, b = r * ROUND + (k + 1) % ROUND;
        if (r) add_corner(a, b, a + ROUND);
        if (r + 1 < rings) add_corner(b, b + ROUND, a + ROUND);
    }
}
/* An arm of few corners, as sleeves and nails have them: below is an edge along y, or a point if it has no length, and above that a flat top. Its point or edge is where a tube has its middle. */
static void add_wedge(double length, double wide, double high)    /* m */
{
    const int first = arm_points;
    const double end = length / 2 + (length > 0 ? 0 : wide / 2);
    const double at[6][3] = { { 0, -length / 2, 0 }, { 0, length / 2, 0 }, { -wide / 2, -end, high }, { wide / 2, -end, high }, { wide / 2, end, high }, { -wide / 2, end, high } };
    static const int ON[8][3] = { { 0, 2, 3 }, { 1, 4, 5 }, { 0, 3, 4 }, { 0, 5, 2 }, { 2, 5, 4 }, { 2, 4, 3 }, { 0, 4, 1 }, { 0, 1, 5 } };    /* the last two are nothing at a point */
    for (int i = 0; i < 6; i++) for (int k = 0; k < 3; k++) arm_shape[first + i][k] = (float)at[i][k];
    arm_points += 6;
    for (int t = 0; t < (length > 0 ? 8 : 6); t++) add_corner(first + (length > 0 || ON[t][0] != 1 ? ON[t][0] : 0), first + ON[t][1], first + ON[t][2]);
}
static void put_arm(double x, double y, double z)
{
    memcpy(arm_before, arm, sizeof arm);
    for (int i = 0; i < arm_points; i++) { arm[i][0] = arm_shape[i][0] + (float)x; arm[i][1] = arm_shape[i][1] + (float)y; arm[i][2] = arm_shape[i][2] + (float)z; }
}

/* ---- What is to be seen ---- */

struct point { double x, y, z; };
static struct point less(struct point a, struct point b) { return (struct point){ a.x - b.x, a.y - b.y, a.z - b.z }; }
static struct point cross(struct point a, struct point b) { return (struct point){ a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; }
static double dot(struct point a, struct point b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static double length_of(struct point a) { return sqrt(dot(a, a)); }
static struct point node_at(int n) { return (struct point){ (double)rest[n][0] + goes[n][0], (double)rest[n][1] + goes[n][1], (double)rest[n][2] + goes[n][2] }; }
static struct point arm_at(int i) { return (struct point){ arm[i][0], arm[i][1], arm[i][2] }; }

/* Where a line from p to q goes through a triangle: one looks along the line, and sees whether it is within all three edges. */
static bool pierces(struct point p, struct point q, const struct point *t)
{
    const struct point out = cross(less(t[1], t[0]), less(t[2], t[0]));
    const double from = dot(out, less(p, t[0])), to = dot(out, less(q, t[0]));
    if (from * to >= 0) return false;
    const double s = from / (from - to);
    const struct point at = { p.x + s * (q.x - p.x), p.y + s * (q.y - p.y), p.z + s * (q.z - p.z) };
    for (int k = 0; k < 3; k++) if (dot(out, cross(less(t[(k + 1) % 3], t[k]), less(at, t[k]))) < 0) return false;
    return true;
}
static void bounds_of(const struct point *t, double low[3], double high[3])
{
    low[0] = fmin(fmin(t[0].x, t[1].x), t[2].x); low[1] = fmin(fmin(t[0].y, t[1].y), t[2].y); low[2] = fmin(fmin(t[0].z, t[1].z), t[2].z);
    high[0] = fmax(fmax(t[0].x, t[1].x), t[2].x); high[1] = fmax(fmax(t[0].y, t[1].y), t[2].y); high[2] = fmax(fmax(t[0].z, t[1].z), t[2].z);
}
static bool all_above(void)                                 /* whether the whole arm is higher than any of the skin: then nobody has to look at each two triangles */
{
    double skin = -1, low = 1;
    for (int n = NODES - WIDE * HIGH; n < NODES; n++) skin = fmax(skin, node_at(n).z);
    for (int i = 0; i < arm_points; i++) low = fmin(low, arm[i][2]);
    return low > skin;
}
/* How many triangles of the skin go through one of the arm. The arm is where it was to be. */
static int gone_through(void)
{
    static struct point skins[SKIN][3];
    static double lows[SKIN][3], highs[SKIN][3];
    int found = 0;
    if (all_above()) return 0;
    for (int t = 0; t < SKIN; t++) { for (int k = 0; k < 3; k++) skins[t][k] = node_at(skin_corner(t, k)); bounds_of(skins[t], lows[t], highs[t]); }
    for (int a = 0; a < arm_triangles; a++) {
        const struct point is[3] = { arm_at(arm_corners[a][0]), arm_at(arm_corners[a][1]), arm_at(arm_corners[a][2]) };
        double low[3], high[3];
        bounds_of(is, low, high);
        for (int t = 0; t < SKIN; t++) {
            if (low[2] > highs[t][2] || high[2] < lows[t][2] || low[0] > highs[t][0] || high[0] < lows[t][0] || low[1] > highs[t][1] || high[1] < lows[t][1]) continue;
            bool through = false;
            for (int k = 0; k < 3 && !through; k++) through = pierces(is[k], is[(k + 1) % 3], skins[t]) || pierces(skins[t][k], skins[t][(k + 1) % 3], is);
            found += through;
        }
    }
    return found;
}
/* m; how deep a point of the arm lies under the skin at the most, where it was to be. Under it is what has an odd number of its triangles right over it. */
static double lies_under(void)
{
    static struct point skins[SKIN][3];
    static double lows[SKIN][3], highs[SKIN][3];
    double deepest = 0;
    for (int t = 0; t < SKIN; t++) { for (int k = 0; k < 3; k++) skins[t][k] = node_at(skin_corner(t, k)); bounds_of(skins[t], lows[t], highs[t]); }
    for (int i = 0; i < arm_points; i++) {
        const struct point is = arm_at(i), up = { is.x, is.y, is.z + 1 };
        double nearest = 1e9;
        int over = 0;
        for (int t = 0; t < SKIN; t++) if (is.x >= lows[t][0] && is.x <= highs[t][0] && is.y >= lows[t][1] && is.y <= highs[t][1]) over += pierces(is, up, skins[t]);
        if (over % 2 == 0) continue;
        for (int t = 0; t < SKIN; t++) {
            const struct point off = { fmax(fmax(lows[t][0] - is.x, is.x - highs[t][0]), 0), fmax(fmax(lows[t][1] - is.y, is.y - highs[t][1]), 0), fmax(fmax(lows[t][2] - is.z, is.z - highs[t][2]), 0) };
            if (length_of(off) >= nearest) continue;
            for (int a = 0; a <= 8; a++) for (int b = 0; a + b <= 8; b++) {    /* a net of spots on each triangle: 1.3 mm apart, so it tells the way up to 1 mm too far */
                const struct point *c = skins[t], at = { c[0].x + a / 8.0 * (c[1].x - c[0].x) + b / 8.0 * (c[2].x - c[0].x), c[0].y + a / 8.0 * (c[1].y - c[0].y) + b / 8.0 * (c[2].y - c[0].y), c[0].z + a / 8.0 * (c[1].z - c[0].z) + b / 8.0 * (c[2].z - c[0].z) };
                nearest = fmin(nearest, length_of(less(at, is)));
            }
        }
        deepest = fmax(deepest, nearest);
    }
    return deepest;
}
/* The cage's cells, each cut into six by its own way of counting: from the least corner to the greatest, always one step along x, y or z. all: the volume of all in which a node is soft, against rest. */
static double smallest_cell(double *all)
{
    static const int WAYS[6][2] = { { 1, 2 }, { 2, 4 }, { 4, 1 }, { 1, 4 }, { 4, 2 }, { 2, 1 } };    /* bit 1: along x, 2: y, 4: z; the last three run the other way round */
    double smallest = 1e9, is_all = 0, was_all = 0;
    for (int z = 0; z + 1 < DEEP; z++) for (int y = 0; y + 1 < HIGH; y++) for (int x = 0; x + 1 < WIDE; x++) for (int k = 0; k < 6; k++) {
        const int on[4] = { 0, WAYS[k][0], WAYS[k][0] | WAYS[k][1], 7 };
        struct point is[4], was[4];
        bool any = false;
        for (int c = 0; c < 4; c++) {
            const int n = cage_node(CAGE, x + (on[c] & 1), y + (on[c] >> 1 & 1), z + (on[c] >> 2));
            is[c] = node_at(n);
            was[c] = (struct point){ rest[n][0], rest[n][1], rest[n][2] };
            any |= soft[n] > 0;
        }
        const double volume = dot(less(is[1], is[0]), cross(less(is[2], is[0]), less(is[3], is[0]))), before = dot(less(was[1], was[0]), cross(less(was[2], was[0]), less(was[3], was[0])));
        smallest = fmin(smallest, volume / before);
        if (any) { is_all += fabs(volume); was_all += fabs(before); }
    }
    *all = is_all / was_all;
    return smallest;
}
