/* pressed_in.c: draws a dancer's chest as her arms press into it, as press.exe has worked it out for the dance.
 * In:     a .pressed file (pressed_file.h), a moment, and where her bones are then
 * Out:    the points of her skin and clothes, moved so that they come to lie so
 * Test:   tests/5_play/test_pressed_in.c
 *
 * A drawn point goes as far as the 8 nodes of its cell go, blended. Which way it faces follows from how much further its neighbourhood goes on one side than on the other. That is worked out at the nodes
 * and blended too: so it goes over from cell to cell without an edge, which would be seen in the light. But flesh under an arm is pressed nearly flat, and what is blended there may say that it is turned
 * inside out, by which a normal would point into her: then it goes by how the layer turns that the point lies in, and less by how thin it gets. The shaders move her points by her bones, so it is said
 * of each how it would have to lie on her as she was built for them to carry it there. */
#include "pressed_in.h"
#include "memory.h"
#include "pose.h"
#include "pressed_file.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

enum { HANDS = 4 };                                          /* so many cores share the points of a part; the others are left to whatever else runs */
enum { ALONE = 1000 };                                       /* points: for fewer it does not pay to wake other cores */
static const float FLAT = 1e-12f;                            /* m3, or of 1; a cell or a bone that is smaller than that has no way back out of it */

static const float THINNEST = 0.2f;                          /* of its volume as her bones carry it: flesh pressed together further than that turns a normal by its layer alone, or some points in a dent face into her */
enum { HALVES = 8 };                                         /* so near is it told how far a layer may turn that is folded itself: 1/256 of the way */

struct ways { float of[3][3]; };                             /* what becomes of a way, and not of a place: each row times (x, y, z) */
struct node_now { float goes[3], bends[3][3]; };             /* m; bends: how much further it goes for each m further on, as she was built */
_Static_assert(sizeof(struct node_now) == 12 * sizeof(float), "blended as twelve numbers");
enum { NUMBERS = 12 };

struct outwards { struct vector out, layer; };               /* from layer to layer; and what is square to the layer, so long that both multiplied give 1. 0 where cells are flat */

struct pressed_in {
    const struct character *her;
    struct pressed_file *file;
    struct cage_size size;
    int trunk;
    const struct pressed_point *points;
    int *first;                                              /* of each part the first of its points, and one more */
    struct ways *built;                                      /* of each point, how her bones turn it as she was built, seen from the trunk */
    struct outwards *outwards;                               /* of each point, as she was built, seen from the trunk */
    struct ways *to_cells;                                   /* of each node, from a way in m to shares of the way from its one side to the other */
    float (*goes)[3];                                        /* of each node, now */
    struct node_now *nodes;
    uint8_t *stirs;                                          /* of each node, whether nodes has anything but 0 */
};

/* ---- Ways ---- */

static struct ways ways_of(const struct matrix *m)
{
    struct ways w;
    for (int i = 0; i < 3; i++) for (int k = 0; k < 3; k++) w.of[i][k] = m->row[i][k];
    return w;
}
static struct ways both(const struct ways *outer, const struct ways *inner)
{
    struct ways w;
    for (int i = 0; i < 3; i++) for (int k = 0; k < 3; k++) w.of[i][k] = outer->of[i][0] * inner->of[0][k] + outer->of[i][1] * inner->of[1][k] + outer->of[i][2] * inner->of[2][k];
    return w;
}
static struct vector way(const struct ways *w, struct vector v)
{
    return (struct vector){ w->of[0][0] * v.x + w->of[0][1] * v.y + w->of[0][2] * v.z, w->of[1][0] * v.x + w->of[1][1] * v.y + w->of[1][2] * v.z, w->of[2][0] * v.x + w->of[2][1] * v.y + w->of[2][2] * v.z };
}
/* What a surface faces after that, times how much larger it is then: from three ways that are square to each other, and each other two. */
static struct ways facing(const struct ways *w)
{
    const float (*m)[3] = w->of;
    return (struct ways){ { { m[1][1] * m[2][2] - m[1][2] * m[2][1], m[1][2] * m[2][0] - m[1][0] * m[2][2], m[1][0] * m[2][1] - m[1][1] * m[2][0] },
                            { m[2][1] * m[0][2] - m[2][2] * m[0][1], m[2][2] * m[0][0] - m[2][0] * m[0][2], m[2][0] * m[0][1] - m[2][1] * m[0][0] },
                            { m[0][1] * m[1][2] - m[0][2] * m[1][1], m[0][2] * m[1][0] - m[0][0] * m[1][2], m[0][0] * m[1][1] - m[0][1] * m[1][0] } } };
}
static float size_after(const struct ways *w, const struct ways *f)    /* f: what it faces. How much larger what is in the way gets; below 0: turned inside out */
{
    return w->of[0][0] * f->of[0][0] + w->of[0][1] * f->of[0][1] + w->of[0][2] * f->of[0][2];
}
static bool undo(const struct ways *w, struct ways *back)    /* false if there is no way back */
{
    const struct ways f = facing(w);
    const float size = size_after(w, &f);
    if (!(fabsf(size) > FLAT)) return false;
    for (int i = 0; i < 3; i++) for (int k = 0; k < 3; k++) back->of[i][k] = f.of[k][i] / size;
    return true;
}

/* What the bones of a part do to ways, seen from the trunk: so what the cage says fits as it is, wherever she stands. Free it; NULL if the trunk has no size. */
static struct ways *joints_now(const struct pressed_in *p, const struct part *part, const struct matrix *places)
{
    const struct ways trunk = ways_of(&places[p->trunk]);
    struct ways from_room;
    if (!undo(&trunk, &from_room)) return NULL;
    struct ways *joints = room_for(part->head->joints, sizeof *joints);
    for (uint32_t i = 0; i < part->head->joints; i++) {
        const struct ways bone = ways_of(&places[part->joints[i].bone]), from_mesh = ways_of(&part->joints[i].from_mesh), in_room = both(&bone, &from_mesh);
        joints[i] = both(&from_room, &in_room);
    }
    return joints;
}
static struct ways carried_by(const struct ways *joints, const struct vertex *v)
{
    const float weights[4] = { v->weights.x, v->weights.y, v->weights.z, v->weights.w };
    struct ways sum = { 0 };
    for (int k = 0; k < 4; k++) {
        if (!(weights[k] > 0)) continue;
        const struct ways *joint = &joints[v->joints.of[k]];
        for (int i = 0; i < 3; i++) for (int n = 0; n < 3; n++) sum.of[i][n] += weights[k] * joint->of[i][n];
    }
    return sum;
}

/* ---- A new picture ---- */

struct around { int less, more; };                           /* the two nodes on both sides of one; at a rim the node itself is one of them */
static struct around around(int node, int at, int nodes, int step)
{
    return (struct around){ at == 0 ? node : node - step, at == nodes - 1 ? node : node + step };
}
static void sides_of(struct cage_size s, int x, int y, int z, struct around side[3])
{
    const int node = cage_node(s, x, y, z);
    side[0] = around(node, x, s.wide, 1), side[1] = around(node, y, s.high, s.wide), side[2] = around(node, z, s.deep, s.wide * s.high);
}
/* How something that is known at each node changes from the one side to the other, each way. That is over one cell or over two, but the same for all that is known there. */
static struct ways changes(const float (*of)[3], const struct around side[3])
{
    struct ways w;
    for (int k = 0; k < 3; k++) for (int i = 0; i < 3; i++) w.of[i][k] = of[side[k].more][i] - of[side[k].less][i];
    return w;
}

static bool is_still(const float goes[3]) { return goes[0] == 0 && goes[1] == 0 && goes[2] == 0; }

bool pressed_in_take(struct pressed_in *p, double seconds, float share, const struct matrix *places)
{
    const struct cage_size s = p->size;
    (void)places;                                            /* all is seen from her trunk, wherever that is */
    if (!pressed_at(p->file, seconds, share, p->goes)) return false;
    for (int z = 0; z < s.deep; z++) for (int y = 0; y < s.high; y++) for (int x = 0; x < s.wide; x++) {
        const int n = cage_node(s, x, y, z);
        struct around side[3];
        sides_of(s, x, y, z, side);
        p->stirs[n] = !is_still(p->goes[n]);
        for (int k = 0; k < 3; k++) p->stirs[n] |= !is_still(p->goes[side[k].less]) || !is_still(p->goes[side[k].more]);
        if (!p->stirs[n]) { p->nodes[n] = (struct node_now){ 0 }; continue; }
        const struct ways by_cell = changes((const float (*)[3])p->goes, side), by_metre = both(&by_cell, &p->to_cells[n]);
        memcpy(p->nodes[n].goes, p->goes[n], sizeof p->nodes[n].goes);
        memcpy(p->nodes[n].bends, by_metre.of, sizeof by_metre.of);
    }
    return true;
}

bool pressed_in_moves(const struct pressed_in *p, uint32_t part) { return p->first[part + 1] > p->first[part]; }

/* What the 8 nodes round a point do, blended. False if none of them does anything. */
static bool blend(const struct pressed_in *p, const struct pressed_point *point, struct node_now *is)
{
    const int up = p->size.wide, out = p->size.wide * p->size.high, cell = (int)point->cell;
    const uint8_t *s = p->stirs + cell;
    float sum[NUMBERS] = { 0 };
    if (!(point->share > 0) || !(s[0] | s[1] | s[up] | s[up + 1] | s[out] | s[out + 1] | s[out + up] | s[out + up + 1])) return false;
    for (int corner = 0; corner < 8; corner++) {
        const bool x = corner & 1, y = corner & 2, z = corner & 4;
        const float share = point->share * (x ? point->on[0] : 1 - point->on[0]) * (y ? point->on[1] : 1 - point->on[1]) * (z ? point->on[2] : 1 - point->on[2]);
        const float *node = (const float *)&p->nodes[cell + x + y * up + z * out];
        for (int k = 0; k < NUMBERS; k++) sum[k] += share * node[k];
    }
    memcpy(is, sum, sizeof *is);
    return true;
}

/* What is done to her as her bones carry her now, and which way she faces by it. bent: what is added to a way. */
static struct ways pressed_by(const struct ways *bent, const struct ways *back)
{
    struct ways pressed = both(bent, back);
    for (int k = 0; k < 3; k++) pressed.of[k][k] += 1;
    return pressed;
}
static float room_left(const struct ways *bends, const struct ways *built, const struct ways *back, struct ways *bent, struct ways *turns)
{
    *bent = both(bends, built);
    const struct ways pressed = pressed_by(bent, back);
    *turns = facing(&pressed);
    return size_after(&pressed, turns);
}
/* How a point turns: bent and turns. As much of how thin its layers get is left out that THINNEST is left; that changes the room evenly, so it is known at once how much. If the layer itself is folded, it turns only so far as that. */
static void turn_point(const struct pressed_in *p, int number, struct ways bends, const struct ways *back, struct ways *bent, struct ways *turns)
{
    const struct ways *built = &p->built[number];
    const struct outwards *o = &p->outwards[number];
    const float room = room_left(&bends, built, back, bent, turns);
    if (room >= THINNEST) return;
    const struct vector thinner = way(&bends, o->out);
    const float further[3] = { thinner.x, thinner.y, thinner.z }, layer[3] = { o->layer.x, o->layer.y, o->layer.z };
    struct ways even = bends;                                /* as if all layers went as far as this one */
    for (int i = 0; i < 3; i++) for (int k = 0; k < 3; k++) even.of[i][k] -= further[i] * layer[k];
    const float room_then = room_left(&even, built, back, bent, turns);
    if (room_then > THINNEST) {
        const float share = (room_then - THINNEST) / (room_then - room);
        for (int i = 0; i < 3; i++) for (int k = 0; k < 3; k++) bends.of[i][k] = mix(even.of[i][k], bends.of[i][k], share);
        room_left(&bends, built, back, bent, turns);
        return;
    }
    float share = 0;
    for (float step = 0.5f; step > 1.0f / (1 << (HALVES + 1)); step /= 2) {
        for (int i = 0; i < 3; i++) for (int k = 0; k < 3; k++) bends.of[i][k] = (share + step) * even.of[i][k];
        if (room_left(&bends, built, back, bent, turns) >= THINNEST) share += step;
    }
    for (int i = 0; i < 3; i++) for (int k = 0; k < 3; k++) bends.of[i][k] = share * even.of[i][k];
    room_left(&bends, built, back, bent, turns);
}

static void lay_point(const struct pressed_in *p, int number, const struct ways *joints, const struct vertex *was, struct vertex *is)
{
    struct node_now now;
    struct ways back, bends, bent, turns;
    if (!blend(p, &p->points[number], &now)) return;
    const struct ways carried = carried_by(joints, was);
    if (!undo(&carried, &back)) return;                      /* a bone without any size: nothing of it is seen */
    memcpy(bends.of, now.bends, sizeof bends.of);

    const struct vector goes = way(&back, (struct vector){ now.goes[0], now.goes[1], now.goes[2] });
    is->position = (struct vector){ was->position.x + goes.x, was->position.y + goes.y, was->position.z + goes.z };

    /* From how she was built to how it is bent now; the bones' own turning is in the first and is taken out again by the last. */
    turn_point(p, number, bends, &back, &bent, &turns);
    const struct vector normal = unit_vector(way(&back, unit_vector(way(&turns, way(&carried, was->normal)))));
    const struct vector tangent = { was->tangent.x, was->tangent.y, was->tangent.z }, further = way(&bent, tangent), further_back = way(&back, further);
    const struct vector along = unit_vector((struct vector){ tangent.x + further_back.x, tangent.y + further_back.y, tangent.z + further_back.z });
    const float leans = dot(normal, along), leant = dot(was->normal, tangent), across = sqrtf(fmaxf(1 - leant * leant, 0));    /* flesh is pushed aside too: that is taken out again, so that both are as square to each other as in her file */
    const struct vector square = unit_vector((struct vector){ along.x - leans * normal.x, along.y - leans * normal.y, along.z - leans * normal.z });
    is->normal = normal;
    is->tangent.x = across * square.x + leant * normal.x, is->tangent.y = across * square.y + leant * normal.y, is->tangent.z = across * square.z + leant * normal.z;    /* the fourth stays: to which side v grows */
}

void pressed_in_lay(const struct pressed_in *p, uint32_t number, const struct matrix *places, struct vertex *vertices)
{
    const struct part *part = &p->her->parts[number];
    const int first = p->first[number], end = p->first[number + 1];
    if (end == first) return;
    struct ways *joints = joints_now(p, part, places);
    if (!joints) return;
    int i;
#pragma omp parallel for num_threads(HANDS) if (end - first > ALONE)
    for (i = first; i < end; i++) lay_point(p, i, joints, &part->vertices[p->points[i].vertex], &vertices[p->points[i].vertex]);
    free(joints);
}

/* ---- Begin and end ---- */

static struct outwards outwards_at(const struct pressed_in *p, const struct pressed_point *point)
{
    const float (*built)[3] = pressed_built(p->file);
    struct vector ways[3] = { 0 };                           /* from one side of its cell to the other */
    for (int corner = 0; corner < 8; corner++) {
        const float *at = built[(int)point->cell + (corner & 1) + (corner >> 1 & 1) * p->size.wide + (corner >> 2) * p->size.wide * p->size.high];
        for (int k = 0; k < 3; k++) {
            float share = corner >> k & 1 ? 1.0f : -1.0f;
            for (int other = 0; other < 3; other++) if (other != k) share *= corner >> other & 1 ? point->on[other] : 1 - point->on[other];
            ways[k] = (struct vector){ ways[k].x + share * at[0], ways[k].y + share * at[1], ways[k].z + share * at[2] };
        }
    }
    const struct vector faces = cross(ways[0], ways[1]);
    const float size = dot(faces, ways[2]);
    if (!(fabsf(size) > FLAT)) return (struct outwards){ 0 };
    return (struct outwards){ ways[2], { faces.x / size, faces.y / size, faces.z / size } };
}
static void take_points(struct pressed_in *p)
{
    const struct character *her = p->her;
    struct pose built;
    int count, next = 0;
    p->points = pressed_points(p->file, &count);
    p->first = room_for((size_t)her->part_count + 1, sizeof *p->first);
    p->built = room_for((size_t)count, sizeof *p->built), p->outwards = room_for((size_t)count, sizeof *p->outwards);
    for (int i = 0; i < count; i++) p->outwards[i] = outwards_at(p, &p->points[i]);
    if (!pose_create(her, &built)) stop_for_memory();
    pose_take(her, &NOTHING_MOVES, 0, &built);
    pose_place(her, (struct spot){ 0 }, &built);
    for (uint32_t i = 0; i < her->part_count; i++) {
        struct ways *joints = joints_now(p, &her->parts[i], built.places);
        p->first[i] = next;
        for (; next < count && p->points[next].part == i; next++) if (joints) p->built[next] = carried_by(joints, &her->parts[i].vertices[p->points[next].vertex]);
        free(joints);
    }
    p->first[her->part_count] = next;
    pose_free(&built);
}

static void take_cage(struct pressed_in *p)
{
    const struct cage_size s = p->size = pressed_size(p->file);
    const size_t nodes = (size_t)cage_nodes(s);
    const float (*built)[3] = pressed_built(p->file);
    p->goes = room_for(nodes, sizeof *p->goes), p->nodes = room_for(nodes, sizeof *p->nodes), p->stirs = room_for(nodes, sizeof *p->stirs), p->to_cells = room_for(nodes, sizeof *p->to_cells);
    for (int z = 0; z < s.deep; z++) for (int y = 0; y < s.high; y++) for (int x = 0; x < s.wide; x++) {
        struct around side[3];
        sides_of(s, x, y, z, side);
        const struct ways cell = changes(built, side);
        undo(&cell, &p->to_cells[cage_node(s, x, y, z)]);    /* where cells are flat it stays 0: there nothing is turned */
    }
}

struct pressed_in *pressed_in_begin(const wchar_t *path, const struct character *her, struct danced danced, char why[REASON_ROOM])
{
    why[0] = 0;
    if (GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES) return NULL;
    struct pressed_file *file = pressed_open(path, her, danced, why);
    if (!file) return NULL;
    struct pressed_in *p = room_for(1, sizeof *p);
    *p = (struct pressed_in){ .her = her, .file = file, .trunk = pressed_trunk(file) };
    take_cage(p);
    take_points(p);
    return p;
}

void pressed_in_end(struct pressed_in *p)
{
    if (!p) return;
    pressed_close(p->file);
    free(p->first), free(p->built), free(p->outwards), free(p->goes), free(p->nodes), free(p->stirs), free(p->to_cells);
    free(p);
}
