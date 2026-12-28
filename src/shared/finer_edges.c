/* finer_edges.c: finds out where the surface of a character is round, where it has an edge, and where that edge goes on evenly.
 * In:     her triangles, which vertices are one spot, and what a text says of single places of her
 * Out:    of each triangle how its edges leave its corners
 * Test:   tests/shared/test_finer.c */
#include "finer_inside.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* ---- What is sharp. Found by looking at the three in both outfits, #69 ---- */

static const float SHARP_FROM = 75;          /* degrees between the two triangles of an edge. Fingers of 6 sides are 60 apart, and have to get round */
static const float SHARP_IF_BROKEN = 25;     /* degrees; from here on an edge is sharp if whoever built her broke the light there. Below that a seam of the light is no edge to be seen */
static const float BROKEN = 5;               /* degrees between the two normals of the file at an end of the edge; more than rounding makes of the same one */
static const float RIDGED_FROM = 35;         /* degrees; from here on an edge is sharp where the text calls a place ridged, however the light goes. The ridge round a boot's cuff turns by 37 and more, its round sides by 32 at most */
static const float RIDGE_TURNS = 25;         /* degrees; a line that turns more at a spot has a corner there, in such a place */
static const float ROUND_UP_TO = 170;        /* degrees, for what the text calls round; beyond, two sides lie on each other */
static const uint32_t STONE = 24;            /* triangles at most of a cut stone or a spike, a small piece that touches nothing else; bent out, it would be a pebble. A button has 32 */
static const float STONE_FROM = 50;          /* degrees: such a piece is one if any of its edges turns so far. A button of 8 sides has 45 */
static const float CLOSE_OVER = 0.002f;      /* m; brows and lashes lie less than this over the skin of a face */
static const float LINE_TURNS = 50;          /* degrees; a line that turns more at a spot has a corner there. A hem round a leg has 8 pieces or more, so 45 */

/* ---- Triangles ---- */

static uint32_t bone_of(const struct finer_work *w, const struct piece *p)    /* that carries most of the three corners together */
{
    float most = 0;
    uint32_t bone = 0;
    for (int n = 0; n < 12; n++) {
        uint32_t asked = bone_at(w, p->corner[n / 4], n % 4);
        float sum = 0;
        for (int k = 0; k < 3; k++) sum += weight_of(w, p->corner[k], asked);
        if (sum > most) { most = sum; bone = asked; }
    }
    return bone;
}

static uint32_t whole_of(uint32_t *of, uint32_t one)    /* of what hangs together, the one that stands for all */
{
    while (of[one] != one) one = of[one] = of[of[one]];
    return one;
}

struct carried { uint32_t thing, bone; };

static int by_thing(const void *a, const void *b)
{
    const struct carried *p = a, *q = b;
    return p->thing != q->thing ? (p->thing < q->thing ? -1 : 1) : p->bone != q->bone ? (p->bone < q->bone ? -1 : 1) : 0;
}

/* What the text says of each triangle: of its thing, or else of its bone, or else of its material. The sides have to be in order. */
static void take_words(struct finer_work *w, const struct edge_words *words, const char *who)
{
    if (!words || !words->count) return;
    uint32_t *of = room_for(w->pieces, sizeof *of), *bone = room_for(w->pieces, sizeof *bone), *most = room_for(w->pieces, sizeof *most);
    struct carried *carried = room_for(w->pieces, sizeof *carried);
    for (uint32_t i = 0; i < w->pieces; i++) of[i] = i;
    for (uint32_t i = 0; i < w->sides; i = end_of_group(w, i))
        for (uint32_t a = i; a < end_of_group(w, i); a++)
            for (uint32_t b = a + 1; b < end_of_group(w, i); b++)
                if (w->piece[w->side[a].piece].material == w->piece[w->side[b].piece].material) of[whole_of(of, w->side[b].piece)] = whole_of(of, w->side[a].piece);
    for (uint32_t i = 0; i < w->pieces; i++) carried[i] = (struct carried){ whole_of(of, i), w->piece[i].bone = bone_of(w, &w->piece[i]) };
    qsort(carried, w->pieces, sizeof *carried, by_thing);
    for (uint32_t i = 0, end; i < w->pieces; i = end) {
        for (end = i + 1; end < w->pieces && !by_thing(&carried[i], &carried[end]); ) end++;
        if (end - i > most[carried[i].thing]) { most[carried[i].thing] = end - i; bone[carried[i].thing] = carried[i].bone; }
    }
    for (uint32_t i = 0; i < w->pieces; i++) {
        struct piece *p = &w->piece[i];
        const char *material = p->material < w->her->material_count ? w->her->materials[p->material].name : "";
        p->are = edge_words_of(words, BY_THING, who, w->her->bones[bone[whole_of(of, i)]].name, material);
        if (p->are == EDGES_AS_FOUND) p->are = edge_words_of(words, BY_BONE, who, w->her->bones[p->bone].name, material);
        if (p->are == EDGES_AS_FOUND) p->are = edge_words_of(words, BY_MATERIAL, who, material, material);
        p->kept |= p->are == EDGES_SHARP;
    }
    free(of); free(bone); free(most); free(carried);
}

static double angle_between(struct vector a, struct vector b)    /* radians */
{
    struct vector c = cross(a, b);
    return atan2(vector_length(c), dot(a, b));
}

static struct vector corner_of(const struct finer_work *w, const struct piece *p, int k) { return w->vertex[p->corner[k]]->position; }

static bool close_over(const struct finer_work *w, const struct piece *p, const struct piece *q)    /* the boxes round them do not lie apart */
{
    for (int axis = 0; axis < 3; axis++) {
        float p_from = 1e9f, p_to = -1e9f, q_from = 1e9f, q_to = -1e9f;
        for (int k = 0; k < 3; k++) {
            struct vector a = corner_of(w, p, k), b = corner_of(w, q, k);
            p_from = fminf(p_from, (&a.x)[axis]); p_to = fmaxf(p_to, (&a.x)[axis]);
            q_from = fminf(q_from, (&b.x)[axis]); q_to = fmaxf(q_to, (&b.x)[axis]);
        }
        if (p_from > q_to + CLOSE_OVER || q_from > p_to + CLOSE_OVER) return false;
    }
    return true;
}

/* Brows and lashes are thin sheets close over the skin. If either were bent it would come through the other, and their edges would look frayed. */
static void flatten_brows(struct finer_work *w)
{
    uint32_t *brows = room_for(w->pieces, sizeof *brows), count = 0;
    for (uint32_t i = 0; i < w->pieces; i++) if (w->piece[i].on_face == FACE_BROW) { w->piece[i].flat = true; brows[count++] = i; }
    for (uint32_t i = 0; i < w->pieces; i++)
        for (uint32_t k = 0; k < count && w->piece[i].on_face == FACE_SKIN && !w->piece[i].flat; k++) w->piece[i].flat = close_over(w, &w->piece[i], &w->piece[brows[k]]);
    free(brows);
}

static void take_pieces(struct finer_work *w)
{
    for (uint32_t i = 0, n = 0; i < w->her->part_count; i++) {
        const struct part *part = &w->her->parts[i];
        if (part->head->shown != PART_SHOWN) continue;
        uint32_t *material = room_for(part->head->indices / 3, sizeof *material);
        memset(material, 0xFF, part->head->indices / 3 * sizeof *material);
        for (uint32_t k = 0; k < part->head->patches; k++)
            for (uint32_t t = part->patches[k].first / 3; t < (part->patches[k].first + part->patches[k].count) / 3; t++) material[t] = part->patches[k].material;
        for (uint32_t t = 0; t < part->head->indices / 3; t++, n++) {
            struct piece *p = &w->piece[n];
            struct vector at[3];
            p->part = i;
            for (int k = 0; k < 3; k++) { p->corner[k] = w->first[i] + part->indices[3 * t + k]; at[k] = w->vertex[p->corner[k]]->position; }
            p->out = unit_vector(cross(way_between(at[0], at[1]), way_between(at[0], at[2])));
            for (int k = 0; k < 3; k++) p->size[k] = angle_between(way_between(at[k], at[(k + 1) % 3]), way_between(at[k], at[(k + 2) % 3]));
            p->material = material[t];
            const struct file_material *of = material[t] < w->her->material_count ? &w->her->materials[material[t]] : NULL;
            /* What lies in the eyes is flat pictures close before each other; bent, they would come through one another. */
            p->kept = of && of->look == LOOK_EYES;
            p->on_face = !of || of->look != LOOK_FACE ? NO_FACE : of->shows_through ? FACE_BROW : FACE_SKIN;
        }
        free(material);
    }
    flatten_brows(w);
}

/* ---- Edges ---- */

static int by_spots(const void *a, const void *b)
{
    const struct side *p = a, *q = b;
    if (p->low != q->low) return p->low < q->low ? -1 : 1;
    if (p->high != q->high) return p->high < q->high ? -1 : 1;
    return 3 * p->piece + p->at < 3 * q->piece + q->at ? -1 : 1;
}

static int fan_at(const struct side *s, bool low) { return (int)(3 * s->piece + (s->at + (s->from_low == low ? 0 : 1)) % 3); }

static enum state state_between(const struct finer_work *w, const struct side *a, const struct side *b)
{
    const struct piece *p = &w->piece[a->piece], *q = &w->piece[b->piece];
    static const double DEGREES = 57.29577951;
    double turned = DEGREES * angle_between(p->out, q->out), broken = 180;
    if (p->kept || q->kept) return KEPT_EDGE;
    if (p->are == EDGES_ROUND && q->are == EDGES_ROUND) return turned > ROUND_UP_TO ? SHARP_EDGE : ROUND_EDGE;
    if ((p->are == EDGES_RIDGED || q->are == EDGES_RIDGED) && turned > RIDGED_FROM) return SHARP_EDGE;
    for (int low = 0; low < 2; low++)
        broken = fmin(broken, DEGREES * angle_between(w->vertex[corner_at(w, a, low)]->normal, w->vertex[corner_at(w, b, low)]->normal));
    return turned > SHARP_FROM || (turned > SHARP_IF_BROKEN && broken > BROKEN) ? SHARP_EDGE : ROUND_EDGE;
}

/* More than two triangles may share an edge, as where two sides of a thin cloth lie on each other. Then those go together that are turned the least against
 * each other, and run along the edge in opposite ways, as the two sides of one surface do. */
static void pair_sides(struct finer_work *w, struct side *s, uint32_t count)
{
    for (;;) {
        double least = 1e9;
        struct side *one = NULL, *other = NULL;
        for (uint32_t i = 0; i < count; i++)
            for (uint32_t k = i + 1; k < count; k++) {
                double turned = angle_between(w->piece[s[i].piece].out, w->piece[s[k].piece].out);
                if (s[i].other != NONE || s[k].other != NONE || s[i].from_low == s[k].from_low || turned >= least) continue;
                least = turned; one = &s[i]; other = &s[k];
            }
        if (!one) return;
        one->other = (int)(other - w->side);
        other->other = (int)(one - w->side);
        one->state = other->state = state_between(w, one, other);
    }
}

/* All that hang on one edge take the same line along it, or there would be a gap: so where a flap hangs on a round surface, the edge is a line of both. */
static void agree(const struct finer_work *w, struct side *s, uint32_t count)
{
    bool line = false, kept = false, flat = false;
    for (uint32_t i = 0; i < count; i++) {
        if (s[i].state == OPEN_EDGE && w->piece[s[i].piece].kept) s[i].state = KEPT_EDGE;
        flat |= s[i].state == FLAT_EDGE || w->piece[s[i].piece].flat;
        line |= s[i].state != ROUND_EDGE && s[i].state != FLAT_EDGE;
        kept |= s[i].state == KEPT_EDGE;
    }
    kept |= flat && line;
    for (uint32_t i = 0; i < count; i++) if (kept) s[i].state = KEPT_EDGE; else if (flat) s[i].state = FLAT_EDGE; else if (line && s[i].state == ROUND_EDGE) s[i].state = SHARP_EDGE;
}

/* A stone stays as whoever built her cut it. A ball of 20 triangles, the fewest that anybody would take for one, turns by 42 degrees and gets round. */
static void keep_stones(struct finer_work *w)
{
    struct whole { uint32_t triangles; bool turns; } *whole = room_for(w->spots, sizeof *whole);
    uint32_t *of = room_for(w->spots, sizeof *of);
    for (uint32_t i = 0; i < w->spots; i++) of[i] = i;
    for (uint32_t i = 0; i < w->sides; i++) of[whole_of(of, w->side[i].high)] = whole_of(of, w->side[i].low);
    for (uint32_t i = 0; i < w->sides; i++) {
        const struct side *s = &w->side[i];
        struct whole *its = &whole[whole_of(of, s->low)];
        its->triangles += s->at == 0;
        its->turns |= s->state == ROUND_EDGE && angle_between(w->piece[s->piece].out, w->piece[w->side[s->other].piece].out) > STONE_FROM / 360 * WHOLE_TURN;
    }
    for (uint32_t i = 0; i < w->sides; i++) {
        const struct whole *its = &whole[whole_of(of, w->side[i].low)];
        struct piece *p = &w->piece[w->side[i].piece];
        if (its->triangles > STONE || !its->turns || p->are == EDGES_ROUND) continue;
        p->kept = true;
        w->side[i].state = KEPT_EDGE;
    }
    free(of);
    free(whole);
}

static void find_edges(struct finer_work *w, const struct edge_words *words, const char *who)
{
    w->sides = 0;
    for (uint32_t n = 0; n < w->pieces; n++)
        for (uint8_t k = 0; k < 3; k++) {
            uint32_t from = w->spot[w->piece[n].corner[k]], to = w->spot[w->piece[n].corner[(k + 1) % 3]];
            w->side[w->sides++] = (struct side){ .low = min(from, to), .high = max(from, to), .piece = n, .at = k, .from_low = from < to, .state = OPEN_EDGE, .other = NONE };
        }
    qsort(w->side, w->sides, sizeof *w->side, by_spots);
    take_words(w, words, who);
    for (uint32_t i = 0; i < w->sides; i = end_of_group(w, i)) if (w->side[i].low != w->side[i].high) pair_sides(w, &w->side[i], end_of_group(w, i) - i);
    keep_stones(w);
    for (uint32_t i = 0; i < w->sides; i++) w->side_of[3 * w->side[i].piece + w->side[i].at] = i;
}

/* ---- Which way is out: of each fan of triangles round a spot, between two edges ---- */

static int fan_of(struct finer_work *w, int corner)
{
    while (w->fan[corner] != corner) corner = w->fan[corner] = w->fan[w->fan[corner]];
    return corner;
}

static void find_fans(struct finer_work *w)
{
    for (uint32_t i = 0; i < 3 * w->pieces; i++) { w->fan[i] = (int)i; w->out[i] = (struct vector){ 0 }; }
    for (uint32_t i = 0; i < w->sides; i++)
        for (int low = 0; low < 2 && w->side[i].other != NONE && (w->side[i].state == ROUND_EDGE || w->side[i].state == FLAT_EDGE); low++) {
            int a = fan_of(w, fan_at(&w->side[i], low)), b = fan_of(w, fan_at(&w->side[w->side[i].other], low));
            w->fan[max(a, b)] = min(a, b);
        }
    for (uint32_t i = 0; i < 3 * w->pieces; i++) {
        const struct piece *p = &w->piece[i / 3];
        struct vector *out = &w->out[fan_of(w, (int)i)];
        float size = (float)p->size[i % 3];
        *out = (struct vector){ out->x + p->out.x * size, out->y + p->out.y * size, out->z + p->out.z * size };
    }
    for (uint32_t i = 0; i < 3 * w->pieces; i++) w->out[i] = unit_vector(w->out[i]);
}

/* ---- Which way a line goes on ---- */

struct line *finer_find_lines(const struct finer_work *w)
{
    struct line *lines = room_for(w->spots, sizeof *lines);
    for (uint32_t i = 0; i < w->sides; i = end_of_group(w, i)) {
        bool is_line = false, kept = false, ridged = false;
        for (uint32_t k = i; k < end_of_group(w, i); k++) { is_line |= w->side[k].state != ROUND_EDGE && w->side[k].state != FLAT_EDGE; kept |= w->side[k].state == KEPT_EDGE; ridged |= w->piece[w->side[k].piece].are == EDGES_RIDGED; }
        if (!is_line || w->side[i].low == w->side[i].high) continue;
        for (int n = 0; n < 2; n++) {
            struct line *l = &lines[n ? w->side[i].high : w->side[i].low];
            if (l->count < 2) l->to[l->count] = n ? w->side[i].low : w->side[i].high;
            l->count++;
            l->kept |= kept;
            l->ridged |= ridged;
        }
    }
    return lines;
}

/* How the edge that is no round one leaves a spot for another. */
static struct edge_end line_end(const struct finer_work *w, const struct line *lines, uint32_t from, uint32_t to)
{
    static const struct edge_end STRAIGHT = { { 0, 0, 0 }, EDGE_STRAIGHT };
    const struct line *l = &lines[from];
    if (l->count != 2 || l->kept) return STRAIGHT;
    struct vector on = unit_vector(way_between(w->place[from], w->place[to])), back = unit_vector(way_between(w->place[l->to[l->to[0] == to]], w->place[from]));
    if (dot(on, back) < cosf((l->ridged ? RIDGE_TURNS : LINE_TURNS) / 360 * WHOLE_TURN)) return STRAIGHT;
    struct vector way = unit_vector((struct vector){ on.x + back.x, on.y + back.y, on.z + back.z });
    return (struct edge_end){ { way.x, way.y, way.z }, EDGE_LINE };
}

struct edge_end finer_end_at(struct finer_work *w, const struct line *lines, const struct side *s, bool low)
{
    if (s->low == s->high || s->state == KEPT_EDGE || s->state == FLAT_EDGE) return (struct edge_end){ { 0, 0, 0 }, EDGE_STRAIGHT };
    if (s->state != ROUND_EDGE) return line_end(w, lines, low ? s->low : s->high, low ? s->high : s->low);
    struct vector out = w->out[fan_of(w, fan_at(s, low))];
    return (struct edge_end){ { out.x, out.y, out.z }, EDGE_ROUND };
}

static void fill_ends(struct finer_work *w)
{
    struct line *lines = finer_find_lines(w);
    uint32_t *counts[] = { [EDGE_ROUND] = &w->to->round_count, [EDGE_LINE] = &w->to->line_count, [EDGE_STRAIGHT] = &w->to->straight_count };
    for (int i = 0; i < 3; i++) *counts[i] = 0;
    for (uint32_t n = 0; n < w->pieces; n++) {
        const struct piece *p = &w->piece[n];
        struct round_triangle *t = &w->to->parts[p->part].triangles[n - w->first_piece[p->part]];
        for (int k = 0; k < 3; k++) {
            const struct side *next = &w->side[w->side_of[3 * n + k]], *last = &w->side[w->side_of[3 * n + (k + 2) % 3]];
            t->corner[k] = p->corner[k] - w->first[p->part];
            t->end[2 * k] = finer_end_at(w, lines, next, next->from_low);
            t->end[2 * k + 1] = finer_end_at(w, lines, last, !last->from_low);
            (*counts[t->end[2 * k].kind])++;
            (*counts[t->end[2 * k + 1].kind])++;
        }
    }
    free(lines);
}

void finer_find_ends(struct finer_work *w)
{
    for (uint32_t i = 0; i < w->sides; i = end_of_group(w, i)) agree(w, &w->side[i], end_of_group(w, i) - i);
    find_fans(w);
    fill_ends(w);
}

void finer_find_edges(struct finer_work *w, const struct edge_words *words, const char *who)
{
    take_pieces(w);
    find_edges(w, words, who);
    finer_find_ends(w);
}
