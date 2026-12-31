/* cheek.c: draws a face as a cheek gives way to the tip of an index finger, her own left or right one.
 * In:     a character, where her bones are now, and the points of the part her face is in, with what the face does already in them
 * Out:    these points, moved so that the skin lies round the finger; how deep the finger is
 * Test:   tests/5_play/test_cheek.c
 *
 * A cheek is soft and thick, and a fingertip is small and round: that is a ball pressed into an elastic body, and for that Hertz found in 1882 what solving it piece by piece would give too.
 * Under the ball the skin lies on it; beside it, it goes down less and less. A cheek is no endless body: so it is over WIDE away, and what is pressed out swells a little in a ring round the finger.
 * It asks for nothing but where the finger is now: the same finger always lies in the same dent, and no picture asks for the one before. */
#include "cheek.h"
#include "space.h"
#include <math.h>
#include <string.h>

static const float PI = 3.14159265f;
static const float BALL = 0.0085f;                           /* m; how round a fingertip is */
static const float WIDE = 0.034f;                            /* m; so far from the finger nothing moves any more */
static const float THICK = 0.025f;                           /* m; what lies further before or behind the skin under the finger is not this cheek */
static const float DEEPEST = 0.012f;                         /* m; there her teeth are */
static const float SEEN_FROM = 0.05f;                        /* m; so far back along the finger the skin is looked for */
static const float SWELLS = 0.12f, RING = 0.022f, RING_WIDE = 0.005f;    /* of the depth; m: how high the ring is, how far round the finger and how wide */

static bool is_face(const struct character *her, const struct part *part, uint32_t patch)
{
    const uint32_t m = part->patches[patch].material;
    return m < her->material_count && her->materials[m].look == LOOK_FACE;
}

bool cheek_find(const struct character *her, uint32_t number, struct cheek *cheek)
{
    static const char *const TIP[SIDES] = { "L Finger12", "R Finger12" };
    const struct part *part = &her->parts[number];
    bool face = false;
    for (uint32_t i = 0; i < part->head->patches; i++) face |= is_face(her, part, i);
    *cheek = (struct cheek){ .head = -1, .tips = { -1, -1 } };
    for (uint32_t i = 0; i < part->head->joints; i++) {
        const char *name = name_on_body(her->bones[part->joints[i].bone].name);
        if (name && !strcmp(name, "Head")) cheek->head = (int)i;
    }
    if (!face || cheek->head < 0) return false;
    for (uint32_t p = 0; p < her->part_count; p++) {
        const struct part *with = &her->parts[p];
        if (!with->shown) continue;
        for (uint32_t j = 0; j < with->head->joints; j++) for (int side = 0; side < SIDES; side++) {
            const char *name = name_on_body(her->bones[with->joints[j].bone].name);
            if (!name || strcmp(name, TIP[side])) continue;
            cheek->tips[side] = (int)with->joints[j].bone;
            for (uint32_t v = 0; v < with->head->vertices; v++) for (int k = 0; k < 4; k++) {
                const struct vertex *of = &with->vertices[v];
                if (of->joints.of[k] != j || (&of->weights.x)[k] < 0.7f) continue;
                cheek->reach[side] = fmaxf(cheek->reach[side], -place_from(&with->joints[j].from_mesh, of->position).x);    /* a finger goes on against its bone's x */
            }
        }
    }
    return cheek->tips[LEFT] >= 0 || cheek->tips[RIGHT] >= 0;
}

/* How far along the way the skin of the face is from there; INFINITY if there is none. */
static float skin_on_way(const struct character *her, const struct part *part, const struct vertex *vertices, struct vector from, struct vector way)
{
    float nearest = INFINITY;
    for (uint32_t p = 0; p < part->head->patches; p++) {
        if (!is_face(her, part, p)) continue;
        const uint32_t *i = part->indices + part->patches[p].first;
        for (uint32_t k = 0; k + 2 < part->patches[p].count; k += 3) {
            const struct vector a = vertices[i[k]].position, one = way_between(a, vertices[i[k + 1]].position), other = way_between(a, vertices[i[k + 2]].position), square = cross(way, other), to = way_between(a, from);
            const float size = dot(one, square);
            if (fabsf(size) < 1e-12f) continue;
            const float u = dot(to, square) / size;
            const struct vector q = cross(to, one);
            const float v = dot(way, q) / size, far = dot(other, q) / size;
            if (u >= 0 && v >= 0 && u + v <= 1 && far > 0 && far < nearest) nearest = far;
        }
    }
    return nearest;
}

/* How far the skin goes down so far from the middle of a ball that is so deep in it. */
static float goes_down(float away, float deep)
{
    if (away >= WIDE) return 0;
    const float touches = fminf(sqrtf(BALL * deep), BALL), ball = touches * touches / deep;
    float down;
    if (away <= touches) down = deep - away * away / (2 * ball);
    else {
        const float r = away / touches;
        down = deep / PI * ((2 - r * r) * asinf(1 / r) + sqrtf(r * r - 1));
    }
    const float left = 1 - away * away / (WIDE * WIDE), ring = (away - RING) / RING_WIDE;
    return down * left * left - deep * SWELLS * expf(-ring * ring) * left;
}

void cheek_lay(const struct character *her, uint32_t number, const struct cheek *cheek, const struct matrix *places, struct vertex *vertices, float deep[SIDES])
{
    const struct part *part = &her->parts[number];
    const struct file_joint *head = &part->joints[cheek->head];
    const struct matrix to_stage = combine(&places[head->bone], &head->from_mesh);
    const struct vector x = { to_stage.row[0][0], to_stage.row[1][0], to_stage.row[2][0] }, y = { to_stage.row[0][1], to_stage.row[1][1], to_stage.row[2][1] },
        z = { to_stage.row[0][2], to_stage.row[1][2], to_stage.row[2][2] }, middle = bone_place(&to_stage);
    const float size = dot(x, x);                            /* her head is only turned and as large on all sides: so the way back is the same three ways once more */
    for (int side = 0; side < SIDES; side++) {
        deep[side] = 0;
        if (cheek->tips[side] < 0 || !(size > 0)) continue;
        const struct matrix *bone = &places[cheek->tips[side]];
        const struct vector tip = way_between(middle, place_from(bone, (struct vector){ -cheek->reach[side], 0, 0 })), joint = way_between(middle, bone_place(bone));
        const struct vector at = { dot(tip, x) / size, dot(tip, y) / size, dot(tip, z) / size }, behind = { dot(joint, x) / size, dot(joint, y) / size, dot(joint, z) / size };
        const float scale = 1 / sqrtf(size);                 /* of the part's own measure, for each m */
        const struct vector way = unit_vector(way_between(behind, at));
        const struct vector from = { at.x - way.x * SEEN_FROM * scale, at.y - way.y * SEEN_FROM * scale, at.z - way.z * SEEN_FROM * scale };
        const float skin = skin_on_way(her, part, vertices, from, way) / scale;
        const float d = fminf(SEEN_FROM - skin, DEEPEST);
        if (!(d > 0)) continue;
        deep[side] = d;
        const struct vector spot = { from.x + way.x * skin * scale, from.y + way.y * skin * scale, from.z + way.z * skin * scale };
        for (uint32_t v = 0; v < part->head->vertices; v++) {
            const struct vector to = way_between(spot, vertices[v].position);
            const float along = dot(to, way), away = sqrtf(fmaxf(dot(to, to) - along * along, 0)) / scale;
            if (away >= WIDE || fabsf(along) / scale > THICK) continue;
            float hers = 0;
            for (int k = 0; k < 4; k++) if (vertices[v].joints.of[k] == cheek->head) hers += (&vertices[v].weights.x)[k];
            /* A cheek is round: skin that lies further back already is not pressed so far. */
            const float falls = fmaxf(along / scale, 0) * (away < BALL ? 1 : BALL / away), down = goes_down(away, d) * hers, goes = down > 0 ? fmaxf(down - falls * down / d, 0) : down;
            float3 *p = &vertices[v].position, *n = &vertices[v].normal;
            const float steep = (goes_down(away + 0.0005f, d) - goes_down(fmaxf(away - 0.0005f, 0), d)) / (away > 0.0005f ? 0.001f : 0.0005f + away) * hers, faces = dot(*n, way);
            *p = (struct vector){ p->x + way.x * goes * scale, p->y + way.y * goes * scale, p->z + way.z * goes * scale };
            if (away > 1e-5f) {
                const float by = steep * faces / (away * scale);
                *n = unit_vector((struct vector){ n->x - (to.x - way.x * along) * by, n->y - (to.y - way.y * along) * by, n->z - (to.z - way.z * along) * by });
            }
        }
    }
}
