/* test_pushed_off.c: has the graphics card push made-up hair off made-up surfaces, in many frames at once and several times, against going from point to point and looking at every triangle.
 * In:     build/card.dll if it was built, and a card if there is one; src/shared/held_off.h
 * Out:    ends with 1 if anything is wrong. Where there is no card it says so, and nothing is tested */
#include <windows.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#undef far                                                   /* words of 16-bit Windows */
#undef near
#define CARD_LIBRARY L"..\\card.dll"                         /* a test lies one folder deeper than the programs */
#include "../../src/shared/card.c"
void in_memory_asked_card(double seconds) { (void)seconds; }    /* nobody counts it here */
#include "../../src/shared/exact.h"

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }

enum { DOWN = 14, ROUND = 28, SPOTS = (DOWN + 1) * ROUND, POINTS_ON = 2 * SPOTS, MORE = 12, MOST_TRIANGLES = 2 * DOWN * ROUND + MORE, SURFACES = 3 };    /* each spot has two points, as where two cloths are sewn together */
enum { FRAMES = 40, LAID_FIRST = 25, BONES = 50, PIECES = 7, ON_LOCKS = 150, ASKS = 8 };
static const double OFF = 0.012;                             /* m */

static int corners[SURFACES][MOST_TRIANGLES][3], spot[SURFACES][POINTS_ON];
static bool border[SURFACES][SPOTS], neck[SURFACES][SPOTS];
static struct vector at[SURFACES][FRAMES][POINTS_ON];
static struct vec out[SURFACES][FRAMES][SPOTS], low[SURFACES][FRAMES];
static struct card_surface surfaces[SURFACES];
static struct lock_point points[ON_LOCKS];
enum { ALL_THREE, ONE_ALONE, HAIRS };                        /* the hair of all these surfaces, and once more on the second one alone, by turns */
static int hints[HAIRS][FRAMES][ON_LOCKS][SURFACES];

static double by_chance(void) { static unsigned long long is = 20261228; is = is * 6364136223846793005ull + 1442695040888963407ull; return (double)(is >> 40) / (1 << 24); }    /* the same each time; from 0 to 1 */
static double off_by_chance(double far) { return (2 * by_chance() - 1) * far; }
static struct vec way_by_chance(double far) { return (struct vec){ off_by_chance(far), off_by_chance(far), off_by_chance(far) }; }

/* ---- What it lies on: a body with a border at its neck, a smaller one that goes otherwise, and nothing at all ---- */

static int needles;
static void make_surface(int s, struct vec middle, struct vec wide)
{
    int count = 0;
    for (int d = 0; d < DOWN; d++) for (int r = 0; r < ROUND; r++) {
        int a = d * ROUND + r, b = d * ROUND + (r + 1) % ROUND, sewn = r % 2 ? SPOTS : 0;
        memcpy(corners[s][count++], (int[3]){ a + sewn, a + ROUND, b }, sizeof corners[s][0]);
        memcpy(corners[s][count++], (int[3]){ b, a + ROUND + sewn, b + ROUND }, sizeof corners[s][0]);
    }
    for (int i = 0; i < 4; i++) { memcpy(corners[s][count], corners[s][50 + 71 * i], sizeof corners[s][0]); count++; }    /* some are there twice */
    for (int i = 0; i < 4; i++) memcpy(corners[s][count++], (int[3]){ 60 + 31 * i, 61 + 31 * i, 300 - 17 * i }, sizeof corners[s][0]);    /* narrow ones right through it */
    for (int i = 0; i < 4; i++) memcpy(corners[s][count++], (int[3]){ 70 + 23 * i, 350 - 19 * i, 180 + 29 * i }, sizeof corners[s][0]);    /* and needles */
    for (int i = 0; i < POINTS_ON; i++) spot[s][i] = i % SPOTS;
    for (int i = 0; i < SPOTS; i++) { border[s][i] = i / ROUND == 3; neck[s][i] = i / ROUND <= 4; }
    for (int f = 0; f < FRAMES; f++) {
        struct quat q = turn_of((struct vec){ 0.02 * f, 0.05 * f * (s + 1), 0 });
        low[s][f] = (struct vec){ INFINITY, INFINITY, INFINITY };
        for (int i = 0; i < SPOTS; i++) {
            double down = (i / ROUND) * HALF_ROUND / DOWN, round = (i % ROUND) * 2 * HALF_ROUND / ROUND;
            struct vec v = { wide.x * sin(down) * sin(round), wide.y * cos(down), wide.z * sin(down) * cos(round) };
            struct vec is = plus(plus(turn_vec(q, plus(v, middle)), (struct vec){ 1.5 + 0.01 * f, 1.2, -2 }), way_by_chance(f % 3 ? 0.002 : 0));
            at[s][f][i] = at[s][f][i + SPOTS] = (struct vector){ (float)is.x, (float)is.y, (float)is.z };
            out[s][f][i] = unit_vec(turn_vec(q, (struct vec){ v.x / (wide.x * wide.x), v.y / (wide.y * wide.y), v.z / (wide.z * wide.z) }));
        }
        for (int t = count - 4; t < count; t++) {            /* the last corner of a needle lies between the two others, but for some thousandths of a millimetre */
            const int *k = corners[s][t];
            struct vec is = plus(mix_vecs(exactly(at[s][f][k[0]]), exactly(at[s][f][k[1]]), 0.4), way_by_chance(5e-6));
            at[s][f][k[2]] = at[s][f][k[2] + SPOTS] = (struct vector){ (float)is.x, (float)is.y, (float)is.z };
            needles += is_needle(exactly(at[s][f][k[0]]), exactly(at[s][f][k[1]]), exactly(at[s][f][k[2]]), FURTHEST_ASKED);
        }
        for (int i = 0; i < 3 * count; i++) low[s][f] = less_of(low[s][f], exactly(at[s][f][corners[s][i / 3][i % 3]]));
    }
    surfaces[s] = (struct card_surface){ POINTS_ON, SPOTS, count, corners[s], spot[s], border[s], neck[s] };
}

/* ---- Hair: points that some bones carry, near the first surface, each going along with some pieces ---- */

static void make_points(void)
{
    for (int i = 0; i < ON_LOCKS; i++) {
        struct lock_point *p = &points[i];
        p->carry_count = 1 + i % 3;
        p->end_count = 1 + i % 4;
        p->piece = i % PIECES;
        for (int c = 0; c < p->carry_count; c++) p->carry[c] = (struct carries){ (i / 3 + c) % BONES, 1.0 / p->carry_count, way_by_chance(p->carry_count == 1 && i % 2 ? 0 : 0.02) };
        for (int e = 0; e < p->end_count; e++) p->ends[e] = (struct end){ (i + 2 * e) % PIECES, i % 11 ? 0.9 / (e + 1) : 0.001 };
    }
}

struct asked { int count, frames[FRAMES]; struct vec at[FRAMES][BONES], ends[FRAMES][PIECES]; struct quat round[FRAMES][BONES]; };
static struct asked asked;
static void make_asked(int ask)    /* some of the frames, another way round each time */
{
    asked.count = 0;
    for (int f = 0; f < FRAMES; f++) if ((f + ask) % 3) asked.frames[asked.count++] = ask % 2 ? FRAMES - 1 - f : f;
    for (int n = 0; n < asked.count; n++) {
        for (int b = 0; b < BONES; b++) {
            const struct vector v = at[b % 2][asked.frames[n]][(37 * b + 5 * n + ask) % SPOTS];
            asked.at[n][b] = plus(exactly(v), way_by_chance(b % 2 ? 0.03 : 0.004));
            asked.round[n][b] = turn_of(way_by_chance(3));
        }
        for (int i = 0; i < PIECES; i++) asked.ends[n][i] = way_by_chance(2);
    }
    /* What lies right at a bone is every other time within a triangle, and the next time somewhere along its edge or a little out from there. There two are equally near and give the spot otherwise by a
     * last digit, and the one that was nearest before counts. */
    for (int n = 0; n < asked.count; n++) {
        int f = asked.frames[n];
        for (int b = 0; b < BONES; b++) {
            const int *k = corners[0][(97 * f + 31 * b + 13 * (ask / 2)) % (surfaces[0].triangles - MORE)];
            struct vec a = exactly(at[0][f][k[b % 3]]), c = exactly(at[0][f][k[(b + 1) % 3]]), third = exactly(at[0][f][k[(b + 2) % 3]]), on = mix_vecs(a, c, by_chance());
            asked.at[n][b] = plus_times(ask % 2 ? on : mix_vecs(on, third, 0.3), out[0][f][spot[0][k[0]]], b % 2 ? 0 : 0.011 * by_chance());
        }
    }
}

/* ---- By every triangle, and from point to point ---- */

static int equal, pushes, close_to;
static bool nearest_by_all(int s, int f, struct vec place, int hint, int *is, double *share, double *far)
{
    static double fars[MOST_TRIANGLES];
    double best = REACH;
    int same = 0;
    *is = -1;
    for (int t = 0; t < surfaces[s].triangles; t++) {
        const int *k = corners[s][t];
        fars[t] = long_is(way_to_triangle(place, exactly(at[s][f][k[0]]), exactly(at[s][f][k[1]]), exactly(at[s][f][k[2]]), share));
        if (fars[t] < best) best = fars[t];
    }
    for (int t = 0; t < surfaces[s].triangles; t++) {
        if (fars[t] != best || !(best < REACH)) continue;
        same++;
        if (*is < 0 || t == hint) { *is = t; continue; }
        if (*is == hint) continue;
        struct vec_box boxes[2];
        for (int b = 0; b < 2; b++) {
            const int *k = corners[s][b ? *is : t];
            struct vec v[3] = { exactly(at[s][f][k[0]]), exactly(at[s][f][k[1]]), exactly(at[s][f][k[2]]) };
            boxes[b] = (struct vec_box){ less_of(less_of(v[0], v[1]), v[2]), more_of(more_of(v[0], v[1]), v[2]) };
        }
        if (is_met_first(place, low[s][f], &boxes[0], t, &boxes[1], *is)) *is = t;
    }
    equal += same > 1;
    if (*is < 0) return false;
    *far = best;
    const int *k = corners[s][*is];
    on_triangle(place, exactly(at[s][f][k[0]]), exactly(at[s][f][k[1]]), exactly(at[s][f][k[2]]), share);
    return true;
}

static bool push_one(int whose, int n, struct vec *now)
{
    const int first = whose == ONE_ALONE, last = whose == ONE_ALONE ? 1 : SURFACES - 1;
    static struct touch touches[ON_LOCKS][SURFACES];
    const struct vec *was = asked.ends[n];
    int f = asked.frames[n];
    bool any = false;
    memcpy(now, was, sizeof asked.ends[n]);
    for (int i = 0; i < ON_LOCKS; i++) for (int s = first; s <= last; s++) {
        struct vec place = lock_point_at(&points[i], asked.at[n], asked.round[n]);
        double share[3], far;
        struct corner_faces faces[3];
        int is;
        touches[i][s].there = false;
        bool found = nearest_by_all(s, f, place, hints[whose][f][i][s], &is, share, &far);
        hints[whose][f][i][s] = is;
        if (!found) continue;
        const int *k = corners[s][is];
        for (int c = 0; c < 3; c++) faces[c] = (struct corner_faces){ out[s][f][spot[s][k[c]]], border[s][spot[s][k[c]]], neck[s][spot[s][k[c]]] };
        close_to += touch_is(place, spot_of_triangle(exactly(at[s][f][k[0]]), exactly(at[s][f][k[1]]), exactly(at[s][f][k[2]]), share), far, share, faces, OFF, &touches[i][s]);
    }
    for (int i = 0; i < ON_LOCKS; i++) for (int s = first; s <= last; s++) {
        if (!touches[i][s].there) continue;
        struct to_move m = touch_misses(&points[i], &touches[i][s], OFF, was, now);
        if (!m.missing) continue;
        touch_push(&points[i], &touches[i][s], m, now);
        pushes++;
        any = true;
    }
    return any;
}

/* ---- ---- */

static bool lay_all(const struct card_asks *asks, struct card_hair *hair, int from, int to)
{
    for (int s = from; s <= to; s++) for (int first = 0; first < FRAMES; first += LAID_FIRST) {    /* not all at once */
        int now = min(FRAMES - first, LAID_FIRST), count = surfaces[s].points;
        struct card_laid room = asks->hair_lay_room(hair, s - from, now);
        if (!count) continue;
        if (!room.points) return false;
        memcpy(room.points, at[s][first], now * sizeof at[s][0]);
        memcpy(room.out, out[s][first], now * sizeof out[s][0]);
        memcpy(room.low, &low[s][first], now * sizeof low[s][0]);
        if (!asks->hair_lay(hair, s - from, first, now)) return false;
    }
    return true;
}

int main(void)
{
    const struct card_asks *asks = card();
    if (!asks) { printf("NOTHING WAS TESTED: there is no card here, or build\\card.dll was not built\n"); return 0; }
    make_surface(0, (struct vec){ 0 }, (struct vec){ 0.15, 0.25, 0.1 });
    make_surface(1, (struct vec){ 0.05, 0.05, 0.08 }, (struct vec){ 0.08, 0.08, 0.08 });
    make_points();
    memset(hints, -1, sizeof hints);
    struct card_hair *hairs[HAIRS] = { asks->hair_begin(&(struct card_hair_size){ FRAMES, SURFACES, ON_LOCKS, BONES, PIECES, OFF }, surfaces, points),
                                       asks->hair_begin(&(struct card_hair_size){ FRAMES, 1, ON_LOCKS, BONES, PIECES, OFF }, &surfaces[1], points) };
    check(hairs[0] && hairs[1] && lay_all(asks, hairs[ALL_THREE], 0, SURFACES - 1) && lay_all(asks, hairs[ONE_ALONE], 1, 1), "the surfaces are laid on the card in all frames");
    int others = 0, other_any = 0, all = 0;
    for (int ask = 0; ask < ASKS && !failed; ask++) {
        struct card_pushed pushed[HAIRS];
        make_asked(ask);
        for (int whose = 0; whose < HAIRS; whose++) {
            struct card_hung room = asks->hair_room(hairs[whose], asked.count);
            check(room.frames != NULL, "there is room for what is asked");
            if (!room.frames) break;
            memcpy(room.frames, asked.frames, asked.count * sizeof *room.frames);
            memcpy(room.at, asked.at, asked.count * sizeof asked.at[0]);
            memcpy(room.round, asked.round, asked.count * sizeof asked.round[0]);
            memcpy(room.ends, asked.ends, asked.count * sizeof asked.ends[0]);
        }
        for (int whose = 0; whose < HAIRS && !failed; whose++) { pushed[whose] = asks->hair_push(hairs[whose], asked.count); check(pushed[whose].ends != NULL, "the card pushes it"); }
        for (int whose = 0; whose < HAIRS && !failed; whose++) for (int n = 0; n < asked.count; n++, all++) {
            struct vec now[PIECES];
            const struct vec *is = &pushed[whose].ends[n * PIECES];
            bool any = push_one(whose, n, now);
            if (memcmp(now, is, sizeof now) && others++ < 3) printf("  time %d, frame %d: its first piece ends at %.17g, and not %.17g\n", ask, asked.frames[n], is->x, now[0].x);
            other_any += any != (pushed[whose].any[n] != 0);
        }
    }
    for (int whose = 0; whose < HAIRS; whose++) asks->hair_end(hairs[whose]);
    if (others) printf("  %d of %d are otherwise\n", others, all);
    printf("%d frames, %d points near a surface, %d of them pushed something; %d times several triangles were equally near\n", all, close_to, pushes, equal);
    check(all > 100 && !others, "the pieces end where they do if one goes from point to point, to the last digit, and two may have hair there at a time");
    check(!other_any, "in the same frames nothing was to be pushed");
    check(close_to > 3000 && pushes > 500 && equal > 500 && needles == 2 * 4 * FRAMES, "all of that was asked for, with needles among them");
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
