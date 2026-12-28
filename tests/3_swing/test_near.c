/* test_near.c: asks which triangle of a made-up surface is nearest to a place, between two frames too, against looking at every triangle, and at every cell where two are equally near.
 * In:     src/3_swing/near.c and what it needs
 * Out:    ends with 1 if anything is wrong */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../src/3_swing/near.c"
#include "../../src/shared/memory.c"

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }

enum { DOWN = 24, ROUND = 48, POINTS = (DOWN + 1) * ROUND, NEEDLES = 10, MOST_TRIANGLES = 2 * DOWN * ROUND + 20 + NEEDLES, FRAMES = 6, PLACES = 3000 };
static int corners[MOST_TRIANGLES][3];
static struct vector at[FRAMES][POINTS];
static struct surface surface = { .body = { .corners = corners, .skin = { .count = POINTS } } };

static double by_chance(void) { static unsigned long long is = 20261228; is = is * 6364136223846793005ull + 1442695040888963407ull; return (double)(is >> 40) / (1 << 24); }    /* the same each time; from 0 to 1 */
static double off_by_chance(double far) { return (2 * by_chance() - 1) * far; }

static void add_triangle(int a, int b, int c) { const int those[3] = { a, b, c }; memcpy(corners[surface.body.count++], those, sizeof those); }

/* A round body whose rows meet at its poles, with some triangles twice and some narrow ones and needles right through it; in each frame it is turned, somewhere else and a little out of shape. */
static void make_surface(void)
{
    for (int d = 0; d < DOWN; d++) for (int r = 0; r < ROUND; r++) {
        int a = d * ROUND + r, b = d * ROUND + (r + 1) % ROUND;
        add_triangle(a, a + ROUND, b);
        add_triangle(b, a + ROUND, b + ROUND);
    }
    for (int i = 0; i < 10; i++) { int k[3]; memcpy(k, corners[100 + 131 * i], sizeof k); add_triangle(k[0], k[1], k[2]); }
    for (int i = 0; i < 10; i++) add_triangle(200 + 61 * i, 201 + 61 * i, 1100 - 37 * i);
    for (int i = 0; i < NEEDLES; i++) add_triangle(300 + 67 * i, 1000 - 41 * i, 150 + 53 * i);
    for (int f = 0; f < FRAMES; f++) {
        for (int d = 0; d <= DOWN; d++) for (int r = 0; r < ROUND; r++) {
            double down = d * HALF_ROUND / DOWN, round = r * 2 * HALF_ROUND / ROUND;
            struct vec v = turn_vec(turn_of((struct vec){ 0.1 * f, 0.2 * f, 0 }), (struct vec){ 0.16 * sin(down) * sin(round), 0.25 * cos(down), 0.1 * sin(down) * cos(round) });
            double shakes = f ? 0.001 : 0;
            at[f][d * ROUND + r] = (struct vector){ (float)(v.x + 0.02 * f + off_by_chance(shakes)), (float)(v.y + 1.2 + off_by_chance(shakes)), (float)(v.z + off_by_chance(shakes)) };
        }
        for (int t = surface.body.count - NEEDLES; t < surface.body.count; t++) {    /* a needle: its last corner lies between the two others, but for some thousandths of a millimetre */
            struct vec on = mix_vecs(exactly(at[f][corners[t][0]]), exactly(at[f][corners[t][1]]), 0.4);
            at[f][corners[t][2]] = (struct vector){ (float)(on.x + off_by_chance(5e-6)), (float)(on.y + off_by_chance(5e-6)), (float)(on.z + off_by_chance(5e-6)) };
        }
    }
}

static struct vec corner_in(int from, int to, double part, int t, int k) { return from == to ? exactly(at[from][corners[t][k]]) : mix_vecs(exactly(at[from][corners[t][k]]), exactly(at[to][corners[t][k]]), part); }
static struct vec low_in(int from, int to, const int *k, int count)
{
    struct vec low = { INFINITY, INFINITY, INFINITY };
    for (int i = 0; i < count; i++) low = less_of(low, less_of(exactly(at[from][k[i]]), exactly(at[to][k[i]])));
    return low;
}
static struct vec high_in(int from, int to, const int *k)
{
    struct vec high = { -INFINITY, -INFINITY, -INFINITY };
    for (int i = 0; i < 3; i++) high = more_of(high, more_of(exactly(at[from][k[i]]), exactly(at[to][k[i]])));
    return high;
}

/* Which of those that are equally near lies in the cell that comes first, going from cell to cell. */
static int first_met(const int *those, int count, int from, int to, struct vec place)
{
    struct vec low = low_in(from, to, &corners[0][0], 3 * surface.body.count);
    const int x = cell_at(place.x, low.x), y = cell_at(place.y, low.y), z = cell_at(place.z, low.z);
    for (int ring = 0; ring < 200; ring++) for (int dz = -ring; dz <= ring; dz++) for (int dy = -ring; dy <= ring; dy++) for (int dx = -ring; dx <= ring; dx++) {
        if (max(max(abs(dx), abs(dy)), abs(dz)) != ring) continue;
        for (int i = count - 1; i >= 0; i--) {
            struct vec least = low_in(from, to, corners[those[i]], 3), most = high_in(from, to, corners[those[i]]);
            if (x + dx >= cell_at(least.x, low.x) && x + dx <= cell_at(most.x, low.x) && y + dy >= cell_at(least.y, low.y) && y + dy <= cell_at(most.y, low.y) && z + dz >= cell_at(least.z, low.z) && z + dz <= cell_at(most.z, low.z)) return those[i];
        }
    }
    return -1;
}

static int others, equal, hints_counted, beyond_reach;
static void ask_one(const struct near_tree *n, int from, int to, double part, struct vec place, double within, int hint)
{
    static int those[MOST_TRIANGLES];                        /* the nearest, in their order */
    int count = 0, is = -1;
    double best = within, share[3];
    for (int t = 0; t < surface.body.count; t++) {
        double far = long_is(way_to_triangle(place, corner_in(from, to, part, t, 0), corner_in(from, to, part, t, 1), corner_in(from, to, part, t, 2), share));
        if (far < best) { best = far; count = 0; }
        if (far == best && far < within) those[count++] = t;
    }
    for (int i = 0; i < count; i++) if (those[i] == hint) is = hint;
    if (is >= 0 && count > 1) hints_counted++;
    if (is < 0 && count) is = count > 1 ? first_met(those, count, from, to, place) : those[0];
    equal += count > 1;
    beyond_reach += !count;
    struct near_place found;
    bool any = near_find(n, part, place, within, hint, &found);
    if ((any != (count > 0) || found.triangle != is || (any && found.far != best)) && others++ < 5) printf("  frames %d and %d: triangle %d at %.17g, and not %d at %.17g; %d are equally near\n", from, to, found.triangle, found.far, is, best, count);
}

int main(void)
{
    int needles = 0;
    make_surface();
    struct near_tree *n = near_begin(&surface);
    for (int f = 0; f < FRAMES; f++) for (int between = 0; between < 2; between++) {
        int to = between ? (f + 1) % FRAMES : f, last = -1;
        struct surface_at one = { .points = at[f] }, other = { .points = at[to] };
        near_from(n, &one, between ? &other : &one);
        for (int i = 0; i < n->needle_count; i++) needles += n->needles[i] >= surface.body.count - NEEDLES;
        for (int i = 0; i < PLACES / FRAMES / 2; i++) {
            double part = between ? (i % 7) / 6.0 : 0;
            int t = (int)(by_chance() * (surface.body.count - 1));
            struct vec a = corner_in(f, to, part, t, 0), b = corner_in(f, to, part, t, 1), place;
            double off = i % 4 == 3 ? 0.12 : 0.03;
            place = i % 4 == 0 ? a : i % 4 == 1 ? mix_vecs(a, b, 0.5) : plus(a, (struct vec){ off_by_chance(off), off_by_chance(off), off_by_chance(off) });    /* right at a corner and in the middle of an edge several are equally near */
            ask_one(n, f, to, part, place, REACH, i % 3 == 0 ? -1 : i % 3 == 1 ? t : last);
            last = t;
        }
    }
    near_end(n);
    if (others) printf("  %d of %d are otherwise\n", others, PLACES);
    printf("%d places had several triangles equally near, %d of them the hint; %d were beyond reach\n", equal, hints_counted, beyond_reach);
    check(!others, "the nearest is the one that looking at every triangle finds, and of two that are equally near the hint, or the one that is met first from cell to cell");
    check(equal > 300 && hints_counted > 100 && beyond_reach > 30 && needles == 2 * FRAMES * NEEDLES, "all of that was asked for, with needles among them");

    struct surface none = { 0 };
    struct near_place found;
    n = near_begin(&none);
    struct surface_at nowhere = { 0 };
    near_from(n, &nowhere, &nowhere);
    check(!near_find(n, 0, (struct vec){ 0 }, REACH, -1, &found) && found.triangle == -1, "a surface without triangles has none that is nearest");
    near_end(n);
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
