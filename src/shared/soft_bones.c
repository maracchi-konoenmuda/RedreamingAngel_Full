/* soft_bones.c: which of her bones each node of the cage goes with, and how much: so that it is carried as the drawn points near it are, and smoothly from node to node.
 * In:     the nodes as she was built; the drawn points in the cage
 * Out:    of each node its bones
 * Test:   tests/shared/test_soft_cage.c
 *
 * For each bone the shares of the nodes are looked for that, blended in each cell, come nearest to the shares of the drawn points there, and differ little from node to node: a sum of squares, whose
 * least is found by going down along ways that do not undo one another (conjugate gradients). The layer on her ribs goes as the skin over it would without a chest: under her chest with the bone of her
 * spine alone, and beside it with collarbones and belly, or the flesh beside her chest would be torn as she raises a shoulder or bends. Arms count for nothing: what goes with an arm
 * by half goes with her trunk by the other half, and the nodes go as that does; or raising an arm would turn the cells of her armpit inside out. Where the drawn skin folds, the nodes do too: src/4_press/unfold.c opens them. */
#include "soft_bones.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const float HARDLY_HERS = 0.3f;                       /* of 1; what goes with her trunk by less than that says little about it */
static const double SMOOTH = 0.1;                            /* so much a difference from node to node counts, against 1 for all drawn points of a cell together. With 0.01 the drawn skin is followed by 0.2 mm nearer in the mean, but between her breasts, where the game goes from one to the other within a centimetre, what unfold.c has to open changed 3 times as much from frame to frame */
static const float LEAST = 0.004f;                           /* of 1; less of a bone is left out: some 5 of 25 stay */
enum { STEPS = 400 };                                        /* at most; mostly THERE comes first */
static const double THERE = 1e-10;                           /* of what was off to begin with, squared */

struct wish { int nodes[8]; float shares[8]; double counts; int part, vertex; };    /* a drawn point */
struct wishes { struct wish *of; int count; struct cage_size size; };

/* What the nodes would have to be pulled by, for their shares x. */
static void pulled_by(const struct wishes *w, const double *x, double *to)
{
    const struct cage_size s = w->size;
    memset(to, 0, cage_nodes(s) * sizeof *to);
    for (int i = 0; i < w->count; i++) {
        const struct wish *p = &w->of[i];
        double sum = 0;
        for (int k = 0; k < 8; k++) sum += p->shares[k] * x[p->nodes[k]];
        for (int k = 0; k < 8; k++) to[p->nodes[k]] += p->counts * p->shares[k] * sum;
    }
    for (int z = 0; z < s.deep; z++) for (int y = 0; y < s.high; y++) for (int c = 0; c < s.wide; c++) {
        const int n = cage_node(s, c, y, z), next[3] = { c + 1 < s.wide ? n + 1 : n, y + 1 < s.high ? n + s.wide : n, z + 1 < s.deep ? n + s.wide * s.high : n };
        for (int k = 0; k < 3; k++) {
            const double by = SMOOTH * (x[n] - x[next[k]]);
            to[n] += by, to[next[k]] -= by;
        }
    }
}

static double product_of(const double *a, const double *b, int from, int to) { double sum = 0; for (int i = from; i < to; i++) sum += a[i] * b[i]; return sum; }

/* x: the nodes before the first are given; all others are found. asks: what the drawn points ask of each node; it is used up. */
static void find_shares(const struct wishes *w, double *asks, double *x, int first)
{
    const int nodes = cage_nodes(w->size);
    double *off = room_for(nodes, sizeof *off), *way = room_for(nodes, sizeof *way), *pull = room_for(nodes, sizeof *pull);
    pulled_by(w, x, pull);
    for (int n = first; n < nodes; n++) way[n] = off[n] = asks[n] - pull[n];
    double left = product_of(off, off, first, nodes);
    const double enough = left * THERE;
    for (int t = 0; t < STEPS && left > enough; t++) {
        pulled_by(w, way, pull);
        const double by = left / product_of(way, pull, first, nodes), was = left;
        for (int n = first; n < nodes; n++) x[n] += by * way[n], off[n] -= by * pull[n];
        left = product_of(off, off, first, nodes);
        for (int n = first; n < nodes; n++) way[n] = off[n] + left / was * way[n];
    }
    free(off), free(way), free(pull), free(asks);
}

static struct wishes take_wishes(const struct sorted *s, struct cage_size size, const struct pressed_point *points, int count, bool *asked)
{
    struct wishes w = { room_for(count, sizeof *w.of), 0, size };
    int *in_cell = room_for(cage_nodes(size), sizeof *in_cell);
    for (int i = 0; i < count; i++) {
        const struct part *part = &s->her->parts[points[i].part];
        const float trunk = share_whose(s, part, points[i].vertex, OF_TRUNK), arm = share_whose(s, part, points[i].vertex, OF_ARM);
        struct pull pulls[4];
        if (trunk < HARDLY_HERS || trunk + arm < 1 - LEAST) continue;    /* what hangs on her says nothing about where she is */
        struct wish *p = &w.of[w.count++];
        *p = (struct wish){ .counts = points[i].cell, .part = (int)points[i].part, .vertex = (int)points[i].vertex };
        in_cell[points[i].cell]++;
        corner_shares(points[i].on, p->shares);
        for (int k = 0; k < 8; k++) p->nodes[k] = corner_node(size, points[i].cell, k);
        for (int k = pulls_of(part, points[i].vertex, pulls) - 1; k >= 0; k--) asked[pulls[k].bone] = asked[pulls[k].bone] || s->whose[pulls[k].bone] == OF_TRUNK;
    }
    for (int i = 0; i < w.count; i++) w.of[i].counts = 1.0 / in_cell[(int)w.of[i].counts];
    free(in_cell);
    return w;
}

static float share_with(const struct sorted *s, const struct wish *p, int bone)    /* of what of it is her trunk's */
{
    const struct part *part = &s->her->parts[p->part];
    struct pull pulls[4];
    float sum = 0;
    for (int k = pulls_of(part, p->vertex, pulls) - 1; k >= 0; k--) if (pulls[k].bone == bone) sum += pulls[k].share;
    return sum / share_whose(s, part, p->vertex, OF_TRUNK);
}

/* What the drawn points ask of each node for that bone. */
static double *asks_of(const struct sorted *s, const struct wishes *w, int bone, int nodes)
{
    double *asks = room_for(nodes, sizeof *asks);
    for (int i = 0; i < w->count; i++) {
        const double share = share_with(s, &w->of[i], bone) * w->of[i].counts;
        for (int k = 0; share > 0 && k < 8; k++) asks[w->of[i].nodes[k]] += share * w->of[i].shares[k];
    }
    return asks;
}

/* Of each bone and node the share. */
static void find_all_shares(const struct sorted *s, const struct wishes *w, const bool *asked, double **shares)
{
    const int all = cage_nodes(w->size), bones = (int)s->her->bone_count, on_ribs = w->size.wide * w->size.high;
    int b;
    /* Twice: first as if there were no ribs; then their layer is given by what came out for the skin over them. */
#pragma omp parallel for schedule(dynamic, 1)
    for (b = 0; b < bones; b++) if (asked[b]) find_shares(w, asks_of(s, w, b, all), shares[b], 0);
    for (int n = 0; n < on_ribs; n++) {
        const int skin = n + (w->size.deep - 1) * on_ribs;
        double others = 0;
        for (b = 0; b < bones; b++) if (asked[b] && b != s->trunk) others += shares[b][n] = s->is_chest[b] ? 0 : fmax(shares[b][skin], 0);
        shares[s->trunk][n] = fmax(1 - others, 0);
    }
#pragma omp parallel for schedule(dynamic, 1)
    for (b = 0; b < bones; b++) if (asked[b]) find_shares(w, asks_of(s, w, b, all), shares[b], on_ribs);
}

static struct carried carried_by(const struct sorted *s, int all, const struct vector *nodes, const struct matrix *built, const bool *asked, double *const *shares)
{
    const int bones = (int)s->her->bone_count;
    struct carried go = { 0 };
    struct matrix *back = room_for(bones, sizeof *back);
    struct pull *pulls = room_for(bones, sizeof *pulls);
    for (int b = 0; b < bones; b++) back[b] = undone(&built[b]);
    for (int n = 0; n < all; n++) {
        double sum = 0;
        int pulled = 0;
        for (int b = 0; b < bones; b++) if (asked[b] && shares[b][n] >= LEAST) sum += shares[b][n];
        for (int b = 0; b < bones; b++) {
            if (!asked[b] || shares[b][n] < LEAST) continue;
            const float share = (float)(shares[b][n] / sum);
            const struct vector at = place_from(&back[b], nodes[n]);
            pulls[pulled++] = (struct pull){ b, { share * at.x, share * at.y, share * at.z }, share };
        }
        carried_add(&go, pulls, pulled);
    }
    free(back), free(pulls);
    return go;
}

void nodes_go_with(struct carried *go, const struct sorted *s, struct cage_size size, const struct vector *nodes, const struct matrix *built, const struct pressed_point *points, int count)
{
    const int all = cage_nodes(size), bones = (int)s->her->bone_count;
    bool *asked = room_for(bones, sizeof *asked);
    double **shares = room_for(bones, sizeof *shares);
    const struct wishes w = take_wishes(s, size, points, count, asked);
    asked[s->trunk] = true;
    for (int b = 0; b < bones; b++) if (asked[b]) shares[b] = room_for(all, sizeof *shares[b]);
    find_all_shares(s, &w, asked, shares);
    *go = carried_by(s, all, nodes, built, asked, shares);
    for (int b = 0; b < bones; b++) free(shares[b]);
    free(shares), free(asked), free(w.of);
}
