/* soft_bones.c: which of her bones each node of the cage goes with, and how much: so that it is carried as the drawn points near it are, and smoothly from node to node.
 * In:     the nodes as she was built; the drawn points in the cage
 * Out:    of each node its bones
 * Test:   tests/shared/test_soft_cage.c
 *
 * For each bone the shares of the nodes are looked for that, blended in each cell, come nearest to the shares of the drawn points there, and differ little from node to node: a sum of squares, whose
 * least is found by going down along ways that do not undo one another (conjugate gradients). The layer on her ribs goes as the skin over it would without a chest: under her chest with the bone of her
 * spine alone, and beside it with collarbones and belly, or the flesh beside her chest would be torn as she raises a shoulder or bends. Arms count for nothing: what goes with an arm
 * by half goes with her trunk by the other half, and the nodes go as that does; or raising an arm would turn the cells of her armpit inside out. Where the drawn skin folds, the nodes do too; but of each column only the two at its ends are placed by this in a dance (soft_chest.c). */
#include "soft_bones.h"
#include "memory.h"
#include <emmintrin.h>
#include <stdlib.h>
#include <string.h>

static const float HARDLY_HERS = 0.3f;                       /* of 1; what goes with her trunk by less than that says little about it */
static const double SMOOTH = 0.1;                            /* so much a difference from node to node counts, against 1 for all drawn points of a cell together. With 0.01 the drawn skin is followed by 0.2 mm nearer in the mean, but between her breasts, where the game goes from one to the other within a centimetre, what folds there changed 3 times as much from frame to frame */
static const float LEAST = 0.004f;                           /* of 1; less of a bone is left out: some 5 of 25 stay */
enum { STEPS = 400 };                                        /* at most; mostly THERE comes first */
static const double THERE = 1e-10;                           /* of what was off to begin with, squared */

enum { SEVERAL = 4 };                                        /* bones whose shares are looked for side by side, in the same steps: so a processor does several sums at once and waits for none */
typedef __declspec(align(16)) double several[SEVERAL];  /* a number for each of these */

struct wish { int nodes[8]; double counts, shares[8], pulls[8]; int part, vertex; };    /* a drawn point; pulls: its shares times what it counts */
struct wishes { struct wish *of; int count; struct cage_size size; };
struct asked_bones { int *of, count; };                            /* those of her that any drawn point there goes with, in their order */
/* The shares of all nodes for a bone: SEVERAL bones together, node by node. */
static several *shares_for(several *all, struct cage_size s, int i) { return all + (size_t)(i / SEVERAL) * cage_nodes(s); }

/* Two of them at a time, as a processor has them. h: the first of the two */
static inline __m128d half_of(const double *of, int h) { return _mm_load_pd(of + h); }
static inline void half_plus(double *to, int h, __m128d what) { _mm_store_pd(to + h, _mm_add_pd(half_of(to, h), what)); }

/* What the nodes would have to be pulled by, for their shares x; and the products of both, summed up from the first node on. */
static void pulled_by(const struct wishes *w, const several *x, several *to, int first, several products)
{
    const struct cage_size s = w->size;
    const int up = s.wide, out = s.wide * s.high;
    const __m128d smooth = _mm_set1_pd(SMOOTH);
    __m128d all[SEVERAL / 2] = { _mm_setzero_pd(), _mm_setzero_pd() };
    memset(to, 0, cage_nodes(s) * sizeof *to);
    for (int i = 0; i < w->count; i++) for (int h = 0; h < SEVERAL; h += 2) {
        const struct wish *p = &w->of[i];
        __m128d sum = _mm_setzero_pd();
        for (int k = 0; k < 8; k++) sum = _mm_add_pd(sum, _mm_mul_pd(_mm_set1_pd(p->shares[k]), half_of(x[p->nodes[k]], h)));
        for (int k = 0; k < 8; k++) half_plus(to[p->nodes[k]], h, _mm_mul_pd(_mm_set1_pd(p->pulls[k]), sum));
    }
    /* From each of up to six neighbours, those before it first, as the sums are rounded in that order. */
    for (int z = 0; z < s.deep; z++) for (int y = 0; y < s.high; y++) for (int c = 0; c < s.wide; c++) {
        const int n = cage_node(s, c, y, z);
        for (int h = 0; h < SEVERAL; h += 2) {
            const __m128d here = half_of(x[n], h);
            __m128d sum = half_of(to[n], h);
            if (z > 0) sum = _mm_sub_pd(sum, _mm_mul_pd(smooth, _mm_sub_pd(half_of(x[n - out], h), here)));
            if (y > 0) sum = _mm_sub_pd(sum, _mm_mul_pd(smooth, _mm_sub_pd(half_of(x[n - up], h), here)));
            if (c > 0) sum = _mm_sub_pd(sum, _mm_mul_pd(smooth, _mm_sub_pd(half_of(x[n - 1], h), here)));
            if (c + 1 < s.wide) sum = _mm_add_pd(sum, _mm_mul_pd(smooth, _mm_sub_pd(here, half_of(x[n + 1], h))));
            if (y + 1 < s.high) sum = _mm_add_pd(sum, _mm_mul_pd(smooth, _mm_sub_pd(here, half_of(x[n + up], h))));
            if (z + 1 < s.deep) sum = _mm_add_pd(sum, _mm_mul_pd(smooth, _mm_sub_pd(here, half_of(x[n + out], h))));
            _mm_store_pd(to[n] + h, sum);
            if (n >= first) all[h / 2] = _mm_add_pd(all[h / 2], _mm_mul_pd(here, sum));
        }
    }
    for (int h = 0; h < SEVERAL; h += 2) _mm_store_pd(products + h, all[h / 2]);
}

/* One step along the way. squares: of what is off then, summed up */
static void step_on(several *x, several *off, const several *way, const several *pull, const several by, int first, int nodes, several squares)
{
    for (int h = 0; h < SEVERAL; h += 2) {
        const __m128d so_far = half_of(by, h);
        __m128d all = _mm_setzero_pd();
        for (int n = first; n < nodes; n++) {
            const __m128d left = _mm_sub_pd(half_of(off[n], h), _mm_mul_pd(so_far, half_of(pull[n], h)));
            half_plus(x[n], h, _mm_mul_pd(so_far, half_of(way[n], h)));
            _mm_store_pd(off[n] + h, left);
            all = _mm_add_pd(all, _mm_mul_pd(left, left));
        }
        _mm_store_pd(squares + h, all);
    }
}
static bool any_of(const bool goes[SEVERAL]) { bool any = false; for (int k = 0; k < SEVERAL; k++) any = any || goes[k]; return any; }

/* x: the nodes before the first are given; all others are found. asks: what the drawn points ask of each node. A bone that is there stays as it is while others beside it go on. */
static void find_shares(const struct wishes *w, const several *asks, several *x, int first)
{
    static const several ALL_OF_IT = { 1, 1, 1, 1 };
    const int nodes = cage_nodes(w->size);
    several *off = room_for(nodes, sizeof *off), *way = room_for(nodes, sizeof *way), *pull = room_for(nodes, sizeof *pull), left, enough, product;
    bool goes[SEVERAL];
    pulled_by(w, x, pull, first, product);
    memcpy(off + first, asks + first, (nodes - first) * sizeof *off);
    step_on(x, off, way, pull, ALL_OF_IT, first, nodes, left);    /* there is no way yet: x stays */
    memcpy(way + first, off + first, (nodes - first) * sizeof *way);
    for (int k = 0; k < SEVERAL; k++) enough[k] = left[k] * THERE, goes[k] = left[k] > enough[k];
    for (int t = 0; t < STEPS && any_of(goes); t++) {
        several by, on;
        pulled_by(w, way, pull, first, product);
        for (int k = 0; k < SEVERAL; k++) by[k] = goes[k] ? left[k] / product[k] : 0;
        step_on(x, off, way, pull, by, first, nodes, product);
        for (int k = 0; k < SEVERAL; k++) on[k] = goes[k] ? product[k] / left[k] : 0, left[k] = product[k], goes[k] = goes[k] && left[k] > enough[k];
        for (int n = first; n < nodes; n++) for (int h = 0; h < SEVERAL; h += 2) _mm_store_pd(way[n] + h, _mm_add_pd(half_of(off[n], h), _mm_mul_pd(half_of(on, h), half_of(way[n], h))));
    }
    free(off), free(way), free(pull);
}

static struct wishes take_wishes(const struct sorted *s, struct cage_size size, const struct soft_point *points, int count, bool *asked)
{
    struct wishes w = { room_for(count, sizeof *w.of), 0, size };
    int *in_cell = room_for(cage_nodes(size), sizeof *in_cell);
    for (int i = 0; i < count; i++) {
        const struct part *part = &s->her->parts[points[i].part];
        const float trunk = share_whose(s, part, points[i].vertex, OF_TRUNK), arm = share_whose(s, part, points[i].vertex, OF_ARM);
        struct pull pulls[4];
        float shares[8];
        if (trunk < HARDLY_HERS || trunk + arm < 1 - LEAST) continue;    /* what hangs on her says nothing about where she is */
        struct wish *p = &w.of[w.count++];
        *p = (struct wish){ .part = (int)points[i].part, .vertex = (int)points[i].vertex };
        in_cell[points[i].cell]++;
        corner_shares(points[i].on, shares);
        for (int k = 0; k < 8; k++) p->nodes[k] = corner_node(size, points[i].cell, k), p->shares[k] = shares[k];
        for (int k = pulls_of(part, points[i].vertex, pulls) - 1; k >= 0; k--) asked[pulls[k].bone] = asked[pulls[k].bone] || s->whose[pulls[k].bone] == OF_TRUNK;
    }
    for (int i = 0; i < w.count; i++) {
        struct wish *p = &w.of[i];
        p->counts = 1.0 / in_cell[p->nodes[0]];
        for (int k = 0; k < 8; k++) p->pulls[k] = p->counts * p->shares[k];
    }
    free(in_cell);
    return w;
}

/* What the drawn points ask of each node for each bone: so much of what of them is her trunk's goes with it. */
static several *asks_of(const struct sorted *s, const struct wishes *w, const struct asked_bones *bones)
{
    several *all = room_for((size_t)(bones->count / SEVERAL + 1) * cage_nodes(w->size), sizeof *all);
    for (int i = 0; i < w->count; i++) {
        const struct wish *p = &w->of[i];
        const struct part *part = &s->her->parts[p->part];
        const float trunk = share_whose(s, part, p->vertex, OF_TRUNK);
        struct pull pulls[4];
        const int pulled = pulls_of(part, p->vertex, pulls);
        for (int b = 0; b < bones->count; b++) {
            float sum = 0;
            for (int k = pulled - 1; k >= 0; k--) if (pulls[k].bone == bones->of[b]) sum += pulls[k].share;
            const double share = sum / trunk * p->counts;
            several *asks = shares_for(all, w->size, b);
            for (int k = 0; share > 0 && k < 8; k++) asks[p->nodes[k]][b % SEVERAL] += share * p->shares[k];
        }
    }
    return all;
}

/* Of each bone and node the share. */
static several *find_all_shares(const struct sorted *s, const struct wishes *w, const struct asked_bones *bones)
{
    const int on_ribs = w->size.wide * w->size.high, skin = (w->size.deep - 1) * on_ribs, count = bones->count;
    several *asks = asks_of(s, w, bones), *shares = room_for((size_t)(count / SEVERAL + 1) * cage_nodes(w->size), sizeof *shares);
    int b;
    /* Twice: first as if there were no ribs; then their layer is given by what came out for the skin over them. */
#pragma omp parallel for schedule(dynamic, 1)
    for (b = 0; b < count; b += SEVERAL) find_shares(w, shares_for(asks, w->size, b), shares_for(shares, w->size, b), 0);
    for (int n = 0; n < on_ribs; n++) {
        double others = 0, *trunk = NULL;
        for (b = 0; b < count; b++) {
            several *of = shares_for(shares, w->size, b);
            if (bones->of[b] == s->trunk) trunk = &of[n][b % SEVERAL];
            else others += of[n][b % SEVERAL] = s->is_chest[bones->of[b]] ? 0 : fmax(of[n + skin][b % SEVERAL], 0);
        }
        if (trunk) *trunk = fmax(1 - others, 0);
    }
#pragma omp parallel for schedule(dynamic, 1)
    for (b = 0; b < count; b += SEVERAL) find_shares(w, shares_for(asks, w->size, b), shares_for(shares, w->size, b), on_ribs);
    free(asks);
    return shares;
}

static struct carried carried_by(struct cage_size size, const struct vector *nodes, const struct matrix *built, const struct asked_bones *bones, several *shares)
{
    struct carried go = { 0 };
    struct matrix *back = room_for(bones->count, sizeof *back);
    struct pull *pulls = room_for(bones->count, sizeof *pulls);
    for (int b = 0; b < bones->count; b++) back[b] = undone(&built[bones->of[b]]);
    for (int n = 0; n < cage_nodes(size); n++) {
        double sum = 0;
        int pulled = 0;
        for (int b = 0; b < bones->count; b++) { const double share = shares_for(shares, size, b)[n][b % SEVERAL]; if (share >= LEAST) sum += share; }
        for (int b = 0; b < bones->count; b++) {
            const double all = shares_for(shares, size, b)[n][b % SEVERAL];
            if (all < LEAST) continue;
            const float share = (float)(all / sum);
            const struct vector at = place_from(&back[b], nodes[n]);
            pulls[pulled++] = (struct pull){ bones->of[b], { share * at.x, share * at.y, share * at.z }, share };
        }
        carried_add(&go, pulls, pulled);
    }
    free(back), free(pulls);
    return go;
}

void nodes_go_with(struct carried *go, const struct sorted *s, struct cage_size size, const struct vector *nodes, const struct matrix *built, const struct soft_point *points, int count)
{
    const int all = (int)s->her->bone_count;
    bool *asked = room_for(all, sizeof *asked);
    struct asked_bones bones = { room_for(all, sizeof *bones.of), 0 };
    const struct wishes w = take_wishes(s, size, points, count, asked);
    asked[s->trunk] = true;
    for (int b = 0; b < all; b++) if (asked[b]) bones.of[bones.count++] = b;
    several *shares = find_all_shares(s, &w, &bones);
    *go = carried_by(size, nodes, built, &bones, shares);
    free(shares), free(asked), free(bones.of), free(w.of);
}
