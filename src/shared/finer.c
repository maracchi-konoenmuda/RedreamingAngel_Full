/* finer.c: the finer surface of a character: finds which vertices of hers are one spot, and has the rest worked out from there.
 * In:     a character, and what a text says of single places of her
 * Out:    the curved patches, the points on them, and the triangles between these
 * Test:   tests/shared/test_finer.c */
#include "finer_inside.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* ---- What is one spot ---- */

static const float ONE_SPOT = 1e-6f;         /* m; no more than rounding: the hair of one of the three has triangles 0.005 mm narrow, whose corners are two spots */
static const float SAME_BONES = 1e-3f;       /* of 1; carried otherwise than that, two vertices do not stay together: half a metre of a leg would be half a millimetre */
static const float SAME_SPACE = 1e-3f;       /* parts whose meshes are given in the same space, but for rounding; m, and of 1 */

/* ---- Spots ---- */

static struct matrix *as_built(const struct character *c)
{
    struct matrix *places = room_for(c->bone_count, sizeof *places);
    for (uint32_t i = 0; i < c->bone_count; i++) {
        struct matrix own = matrix_of(&c->bones[i].built);
        places[i] = c->bones[i].parent < 0 ? own : combine(&places[c->bones[i].parent], &own);
    }
    return places;
}

static bool is_seen(const struct character *c, const struct part *p)
{
    for (uint32_t k = 0; k < p->head->patches; k++) if (p->patches[k].material < c->material_count) return true;
    return false;
}

/* Of each part, the first one whose mesh is given in the same space. What only throws a shadow lies on what is seen, and touches nothing. */
static uint32_t *find_spaces(const struct character *c)
{
    uint32_t *space = room_for(c->part_count, sizeof *space);
    struct matrix *bones = as_built(c), *mesh = room_for(c->part_count, sizeof *mesh);
    for (uint32_t i = 0; i < c->part_count; i++) {
        const struct part *p = &c->parts[i];
        space[i] = i;
        if (!p->head->joints || !is_seen(c, p)) continue;
        mesh[i] = combine(&bones[p->joints[0].bone], &p->joints[0].from_mesh);
        for (uint32_t k = 0; k < i && space[i] == i; k++) {
            float apart = 0;
            for (int n = 0; n < 12; n++) apart = fmaxf(apart, fabsf(mesh[i].row[n / 4][n % 4] - mesh[k].row[n / 4][n % 4]));
            if (c->parts[k].head->joints && is_seen(c, &c->parts[k]) && apart < SAME_SPACE) space[i] = space[k];
        }
    }
    free(bones);
    free(mesh);
    return space;
}

static bool same_bones(const struct finer_work *w, uint32_t a, uint32_t b)
{
    for (int k = 0; k < 4; k++) {
        uint32_t one = bone_at(w, a, k), other = bone_at(w, b, k);
        if (fabsf(weight_of(w, a, one) - weight_of(w, b, one)) > SAME_BONES || fabsf(weight_of(w, a, other) - weight_of(w, b, other)) > SAME_BONES) return false;
    }
    return true;
}

struct placed { struct vector at; uint32_t space, vertex; };
static int by_place(const void *a, const void *b)
{
    const struct placed *p = a, *q = b;
    if (p->space != q->space) return p->space < q->space ? -1 : 1;
    if (p->at.x != q->at.x) return p->at.x < q->at.x ? -1 : 1;
    return p->vertex < q->vertex ? -1 : 1;
}

static void find_spots(struct finer_work *w)
{
    uint32_t *space = w->space = find_spaces(w->her);
    struct placed *all = room_for(w->vertices, sizeof *all);
    for (uint32_t v = 0; v < w->vertices; v++) all[v] = (struct placed){ w->vertex[v]->position, space[w->part_of[v]], v };
    qsort(all, w->vertices, sizeof *all, by_place);
    w->place = room_for(w->vertices, sizeof *w->place);
    for (uint32_t i = 0; i < w->vertices; i++) {
        uint32_t v = all[i].vertex, found = UINT32_MAX;
        for (uint32_t k = i; k-- > 0 && all[k].space == all[i].space && all[i].at.x - all[k].at.x <= ONE_SPOT && found == UINT32_MAX;)
            if (vector_length(way_between(all[k].at, all[i].at)) <= ONE_SPOT && same_bones(w, v, all[k].vertex)) found = w->spot[all[k].vertex];
        if (found == UINT32_MAX) { found = w->spots++; w->place[found] = all[i].at; }
        w->spot[v] = found;
    }
    free(all);
}

/* ---- All of it ---- */

void finer_make(const struct character *her, const struct edge_words *words, const char *who, struct finer *to)
{
    struct finer_work w = { .her = her, .to = to };
    uint32_t *first = room_for(her->part_count, sizeof *first), *first_piece = room_for(her->part_count, sizeof *first_piece);
    *to = (struct finer){ .part_count = her->part_count, .parts = room_for(her->part_count, sizeof *to->parts) };
    for (uint32_t i = 0; i < her->part_count; i++) {
        const struct file_part *head = her->parts[i].head;
        first[i] = w.vertices;
        first_piece[i] = w.pieces;
        w.vertices += head->vertices;
        if (head->shown != PART_SHOWN) continue;
        to->parts[i].triangle_count = head->indices / 3;
        to->parts[i].triangles = room_for(head->indices / 3, sizeof *to->parts[i].triangles);
        w.pieces += head->indices / 3;
    }
    w.first = first;
    w.first_piece = first_piece;
    w.vertex = room_for(w.vertices, sizeof *w.vertex);
    w.part_of = room_for(w.vertices, sizeof *w.part_of);
    w.spot = room_for(w.vertices, sizeof *w.spot);
    for (uint32_t i = 0; i < her->part_count; i++)
        for (uint32_t v = 0; v < her->parts[i].head->vertices; v++) { w.vertex[first[i] + v] = &her->parts[i].vertices[v]; w.part_of[first[i] + v] = i; }
    w.piece = room_for(w.pieces, sizeof *w.piece);
    w.side = room_for(3 * (size_t)w.pieces, sizeof *w.side);
    w.side_of = room_for(3 * (size_t)w.pieces, sizeof *w.side_of);
    w.fan = room_for(3 * (size_t)w.pieces, sizeof *w.fan);
    w.out = room_for(3 * (size_t)w.pieces, sizeof *w.out);
    find_spots(&w);
    finer_find_edges(&w, words, who);
    finer_keep_layers(&w);
    finer_cut_all(&w);
    free(first);
    free(first_piece);
    free(w.space);
    free((void *)w.vertex);
    free(w.part_of);
    free(w.spot);
    free(w.place);
    free(w.piece);
    free(w.side);
    free(w.side_of);
    free(w.fan);
    free(w.out);
}

void finer_free(struct finer *f)
{
    for (uint32_t i = 0; i < f->part_count; i++) { free(f->parts[i].triangles); free(f->parts[i].points); free(f->parts[i].corners); }
    free(f->parts);
    free(f->spots);
    *f = (struct finer){ 0 };
}

static struct f3 carried(const struct matrix *m, struct f3 v, float as_place)    /* as_place: 1 for a place, 0 for a way */
{
    return f3_is(m->row[0][0] * v.x + m->row[0][1] * v.y + m->row[0][2] * v.z + m->row[0][3] * as_place, m->row[1][0] * v.x + m->row[1][1] * v.y + m->row[1][2] * v.z + m->row[1][3] * as_place,
                 m->row[2][0] * v.x + m->row[2][1] * v.y + m->row[2][2] * v.z + m->row[2][3] * as_place);
}

struct f3 finer_place(const struct finer_part *part, const struct vertex *vertices, const struct matrix *to_stage, uint32_t point)
{
    const struct round_point *p = &part->points[point];
    const struct round_triangle *t = &part->triangles[p->triangle];
    struct f3 at[3], way[6];
    uint32_t kind[6];
    for (int i = 0; i < 3; i++) {
        const struct vertex *v = &vertices[t->corner[i]];
        struct matrix m = { 0 };
        for (int k = 0; k < 4; k++) for (int n = 0; n < 12; n++) m.row[n / 4][n % 4] += (&v->weights.x)[k] * to_stage[v->joints.of[k]].row[n / 4][n % 4];
        at[i] = carried(&m, f3_is(v->position.x, v->position.y, v->position.z), 1);
        for (int e = 2 * i; e < 2 * i + 2; e++) {
            struct f3 turned = carried(&m, t->end[e].way, 0);
            float length = f3_long(turned);
            way[e] = f3_mix(turned, length > 1e-9f ? 1 / length : 0, turned, 0);    /* a bone without any size leaves nothing of it */
            kind[e] = t->end[e].kind;
        }
    }
    return round_place(at, way, kind, p->share[0], p->share[1]);
}
