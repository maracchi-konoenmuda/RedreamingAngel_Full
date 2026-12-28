/* finer_points.c: cuts the triangles of a character finer: the points on them, which of these lie at one spot, and the triangles between them.
 * In:     her triangles, and how their edges leave their corners
 * Out:    points, spots and finer triangles
 * Test:   tests/shared/test_finer.c */
#include "finer_inside.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* ---- Points ---- */

static bool same_way(struct edge_end a, struct edge_end b)    /* the two sides of a thin cloth bend alike, though out is the other way */
{
    float along = f3_inner(a.way, b.way);
    return a.kind == b.kind && (a.kind == EDGE_STRAIGHT || (a.kind == EDGE_LINE ? along : fabsf(along)) > 1 - 1e-6f);
}

/* Triangles that share an edge share its points if these go the same way. */
static void find_curves(struct finer_work *w, const struct line *lines)
{
    for (uint32_t i = 0, end; i < w->sides; i = end) {
        end = end_of_group(w, i);
        for (uint32_t k = i; k < end; k++) {
            struct side *s = &w->side[k];
            s->curve = NONE;
            for (uint32_t n = i; n < k && s->curve == NONE; n++)
                if (same_way(finer_end_at(w, lines, s, true), finer_end_at(w, lines, &w->side[n], true)) && same_way(finer_end_at(w, lines, s, false), finer_end_at(w, lines, &w->side[n], false))) s->curve = w->side[n].curve;
            if (s->curve == NONE) s->curve = (int)w->curves++;
        }
    }
}

/* A point on an edge or at a corner is made once for all triangles of the part that have the same vertices there, and the same marks that are not mixed. */
struct made { uint32_t a, b, step, curve, marks, point; };
struct table { struct made *of; uint32_t room; };
static struct made *look_up(const struct table *t, struct made wanted)
{
    uint32_t at = (wanted.a * 2654435761u ^ wanted.b * 2246822519u ^ wanted.step * 3266489917u ^ wanted.curve * 668265263u ^ wanted.marks) & (t->room - 1);
    while (t->of[at].point != UINT32_MAX && (t->of[at].a != wanted.a || t->of[at].b != wanted.b || t->of[at].step != wanted.step || t->of[at].curve != wanted.curve || t->of[at].marks != wanted.marks))
        at = (at + 1) & (t->room - 1);
    return &t->of[at];
}

struct cutting { struct finer_work *w; struct table table; uint32_t part, cuts, *corner_spots, *curve_spots; };

static uint32_t new_spot(struct finer_work *w, uint32_t part, uint32_t point)
{
    w->to->spots[w->to->spot_count] = (struct finer_spot){ part, point };
    return w->to->spot_count++;
}

/* in: how many steps of the edges the point is away from the side opposite to each corner; together as many as there are cuts. */
static uint32_t point_at(struct cutting *c, uint32_t piece, uint32_t number, const uint32_t in[3])
{
    struct finer_work *w = c->w;
    struct finer_part *to = &w->to->parts[c->part];
    const struct piece *p = &w->piece[piece];
    uint32_t zeros = !in[0] + !in[1] + !in[2], *spot = NULL;
    struct made *made = NULL, wanted = { .marks = w->vertex[p->corner[0]]->marks.of[2], .curve = UINT32_MAX };
    if (zeros == 2) {
        wanted.a = p->corner[in[0] ? 0 : in[1] ? 1 : 2];
        spot = &c->corner_spots[w->spot[wanted.a]];
    } else if (zeros == 1) {
        int at = !in[2] ? 0 : !in[0] ? 1 : 2;    /* the side from this corner to the next */
        const struct side *s = &w->side[w->side_of[3 * piece + at]];
        wanted.a = corner_at(w, s, true);
        wanted.b = corner_at(w, s, false);
        wanted.step = in[s->from_low ? (at + 1) % 3 : at];    /* from the low spot on */
        wanted.curve = (uint32_t)s->curve;
        spot = &c->curve_spots[(size_t)s->curve * (FINER_CUTS - 1) + (wanted.step * FINER_CUTS / c->cuts - 1)];
    }
    if (zeros) made = look_up(&c->table, wanted);
    if (made && made->point != UINT32_MAX) return made->point;
    uint32_t point = to->point_count++, place = spot ? *spot : UINT32_MAX;
    if (place == UINT32_MAX) place = new_spot(w, c->part, point);
    if (spot) *spot = place;
    if (made) { *made = wanted; made->point = point; }
    to->points[point] = (struct round_point){ number, { (float)in[0] / (float)c->cuts, (float)in[1] / (float)c->cuts }, place };
    return point;
}

static void cut(struct cutting *c, uint32_t piece, uint32_t number)
{
    struct finer_part *to = &c->w->to->parts[c->part];
    uint32_t points[FINER_CUTS + 1][FINER_CUTS + 1], n = c->cuts;
    for (uint32_t i = 0; i <= n; i++) for (uint32_t k = 0; i + k <= n; k++) points[i][k] = point_at(c, piece, number, (const uint32_t[3]){ i, k, n - i - k });
    for (uint32_t i = 0; i < n; i++)
        for (uint32_t k = 0; i + k < n; k++) {
            const uint32_t upright[3] = { points[i + 1][k], points[i][k + 1], points[i][k] };
            memcpy(to->corners + to->corner_count, upright, sizeof upright);
            to->corner_count += 3;
            if (i + k + 2 > n) continue;
            const uint32_t between[3] = { points[i][k + 1], points[i + 1][k], points[i + 1][k + 1] };
            memcpy(to->corners + to->corner_count, between, sizeof between);
            to->corner_count += 3;
        }
}

static uint32_t cuts_for(const struct finer_part *p)
{
    for (uint32_t i = 0; i < 6 * p->triangle_count; i++) if (p->triangles[i / 6].end[i % 6].kind != EDGE_STRAIGHT) return FINER_CUTS;
    return 1;
}

static uint32_t *all_unknown(size_t count)
{
    uint32_t *list = room_for(count, sizeof *list);
    memset(list, 0xFF, count * sizeof *list);
    return list;
}

void finer_cut_all(struct finer_work *w)
{
    struct line *lines = finer_find_lines(w);
    find_curves(w, lines);
    free(lines);
    struct cutting c = { .w = w, .corner_spots = all_unknown(w->spots), .curve_spots = all_unknown((size_t)w->curves * (FINER_CUTS - 1)) };
    size_t most = 0;    /* points: that a triangle can have, if none were shared */
    for (uint32_t i = 0; i < w->her->part_count; i++) most += (size_t)w->to->parts[i].triangle_count * (FINER_CUTS + 1) * (FINER_CUTS + 2) / 2;
    w->to->spots = room_for(most, sizeof *w->to->spots);
    for (uint32_t i = 0, piece = 0; i < w->her->part_count; i++) {
        struct finer_part *p = &w->to->parts[i];
        if (!p->triangle_count) continue;
        p->cuts = cuts_for(p);
        c.part = i;
        c.cuts = p->cuts;
        for (c.table.room = 1; c.table.room < 24 * p->triangle_count; c.table.room *= 2) {}    /* a triangle has at most 12 on its edges */
        c.table.of = room_for(c.table.room, sizeof *c.table.of);
        for (uint32_t k = 0; k < c.table.room; k++) c.table.of[k].point = UINT32_MAX;
        p->points = room_for((size_t)p->triangle_count * (FINER_CUTS + 1) * (FINER_CUTS + 2) / 2, sizeof *p->points);
        p->corners = room_for((size_t)p->triangle_count * 3 * p->cuts * p->cuts, sizeof *p->corners);
        for (uint32_t k = 0; k < p->triangle_count; k++) cut(&c, piece++, k);
        free(c.table.of);
    }
    free(c.corner_spots);
    free(c.curve_spots);
}
