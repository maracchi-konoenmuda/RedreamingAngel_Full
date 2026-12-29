/* arms.c: what of a dancer's arms presses against her: the drawn triangles of both, with hands and sleeves, but not the piece at the shoulder that grows out of her trunk.
 * In:     her file, with one outfit, as she was built
 * Out:    the triangles, their corners, and what each corner goes with
 * Test:   tests/4_press/test_cage.c
 *
 * As she was built her arms are held off her trunk. The piece at the shoulder is what lies along the upper arm no further out than the last spot of the arm, or of what hangs on it, that is within CLEAR
 * of her trunk. So an arm is cut off square, nothing that lies in her trunk as she was built is left of it, and it begins equally far out in front, behind and in the armpit. */
#include "arms.h"
#include "bone_name.h"
#include "both_ways.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const float MOSTLY_ARM = 0.5f;                            /* of 1: a triangle belongs to what each of its corners goes with by more than that */
static const float CLEAR = 0.025f;                           /* m; the folds of the armpit and what is sewn on there reach up to 2 cm from her trunk */

struct side { int upper; struct vector from, along; float begins; };    /* begins: m along the upper arm */

static struct vector is_at(const struct part *part, uint32_t vertex, const struct matrix *built)
{
    struct pull pulls[4];
    const int count = pulls_of(part, vertex, pulls);
    return place_pulled(built, pulls, count);
}

/* Which of her arms a point goes with: -1 for none. */
static int side_of(const struct sorted *s, const struct part *part, uint32_t vertex, const struct side sides[SIDES])
{
    if (!(share_whose(s, part, vertex, OF_ARM) > MOSTLY_ARM)) return -1;
    float share[SIDES] = { 0 };
    struct pull pulls[4];
    for (int k = pulls_of(part, vertex, pulls) - 1; k >= 0; k--) for (int side = 0; side < SIDES; side++)
        for (int bone = pulls[k].bone; bone >= 0; bone = s->her->bones[bone].parent) if (bone == sides[side].upper) { share[side] += pulls[k].share; break; }
    return share[LEFT] > MOSTLY_ARM ? LEFT : share[RIGHT] > MOSTLY_ARM ? RIGHT : -1;
}

/* The corners of all triangles of her trunk, three for each. */
static struct vec *trunk_of(const struct sorted *s, const struct matrix *built, int *count)
{
    struct vec *corners = NULL;
    *count = 0;
    for (uint32_t i = 0; i < s->her->part_count; i++) {
        const struct part *part = &s->her->parts[i];
        for (uint32_t k = 0; part->shown && k < part->head->patches; k++) {
            if (!is_seen(s, &part->patches[k])) continue;
            for (uint32_t t = part->patches[k].first; t + 2 < part->patches[k].first + part->patches[k].count; t += 3) {
                const uint32_t *n = &part->indices[t];
                if (!(share_whose(s, part, n[0], OF_TRUNK) > MOSTLY_ARM && share_whose(s, part, n[1], OF_TRUNK) > MOSTLY_ARM && share_whose(s, part, n[2], OF_TRUNK) > MOSTLY_ARM)) continue;
                for (int c = 0; c < 3; c++) {
                    const struct vector at = is_at(part, n[c], built);
                    corners = more_room(corners, *count, sizeof *corners);
                    corners[(*count)++] = vec_is(at.x, at.y, at.z);
                }
            }
        }
    }
    return corners;
}
static bool is_by_trunk(struct vector at, const struct vec *trunk, int count)
{
    const struct vec place = vec_is(at.x, at.y, at.z);
    for (int t = 0; t < count; t += 3) {
        const struct vec low = less_of(less_of(trunk[t], trunk[t + 1]), trunk[t + 2]), high = more_of(more_of(trunk[t], trunk[t + 1]), trunk[t + 2]);
        double share[3];
        if (place.x < low.x - CLEAR || place.y < low.y - CLEAR || place.z < low.z - CLEAR || place.x > high.x + CLEAR || place.y > high.y + CLEAR || place.z > high.z + CLEAR) continue;
        if (long_is(way_to_triangle(place, trunk[t], trunk[t + 1], trunk[t + 2], share)) < CLEAR) return true;
    }
    return false;
}

static float along(const struct side *side, struct vector at) { return dot(way_between(side->from, at), side->along); }

static bool find_sides(const struct sorted *s, const struct matrix *built, struct side sides[SIDES])
{
    for (int side = 0; side < SIDES; side++) {
        const int upper = character_bone_of_body(s->her, side == LEFT ? "L UpperArm" : "R UpperArm"), fore = character_bone_of_body(s->her, side == LEFT ? "L Forearm" : "R Forearm");
        if (upper < 0 || fore < 0) return false;
        sides[side] = (struct side){ upper, bone_place(&built[upper]), unit_vector(way_between(bone_place(&built[upper]), bone_place(&built[fore]))), -INFINITY };
    }
    int count;
    struct vec *trunk = trunk_of(s, built, &count);
    for (uint32_t i = 0; i < s->her->part_count; i++) {
        const struct part *part = &s->her->parts[i];
        for (uint32_t v = 0; part->shown && v < part->head->vertices; v++) {
            const int side = side_of(s, part, v, sides);
            const struct vector at = is_at(part, v, built);
            if (side >= 0 && along(&sides[side], at) > sides[side].begins && is_by_trunk(at, trunk, count)) sides[side].begins = along(&sides[side], at);
        }
    }
    free(trunk);
    return true;
}

/* Which of the points it is; a new one if there is none such yet. Where two pieces of a texture meet, the file has a point twice, and the solver is to have it once. */
static int point_of(struct arms *a, const struct part *part, uint32_t vertex)
{
    struct pull pulls[4] = { 0 };
    const int count = pulls_of(part, vertex, pulls);
    for (int i = 0; i < a->points.count; i++) {
        const int first = a->points.first[i];
        if (a->points.first[i + 1] - first == count && !memcmp(&a->points.pulls[first], pulls, count * sizeof *pulls)) return i;
    }
    carried_add(&a->points, pulls, count);
    return a->points.count - 1;
}

void arms_take(struct arms *a, const struct sorted *s, const struct matrix *built)
{
    struct side sides[SIDES];
    *a = (struct arms){ 0 };
    if (!find_sides(s, built, sides)) return;
    for (uint32_t i = 0; i < s->her->part_count; i++) {
        const struct part *part = &s->her->parts[i];
        if (!part->shown) continue;
        bool *presses = room_for(part->head->vertices, sizeof *presses);
        int *known = room_for(part->head->vertices, sizeof *known);    /* which point it is, and one more; 0: not looked up yet */
        for (uint32_t v = 0; v < part->head->vertices; v++) {
            const int side = side_of(s, part, v, sides);
            presses[v] = side >= 0 && along(&sides[side], is_at(part, v, built)) > sides[side].begins;
        }
        for (uint32_t k = 0; k < part->head->patches; k++) {
            if (!is_seen(s, &part->patches[k])) continue;
            for (uint32_t t = part->patches[k].first; t + 2 < part->patches[k].first + part->patches[k].count; t += 3) {
                const uint32_t *n = &part->indices[t];
                int corners[3];
                if (!presses[n[0]] || !presses[n[1]] || !presses[n[2]]) continue;
                for (int c = 0; c < 3; c++) {
                    if (!known[n[c]]) known[n[c]] = point_of(a, part, n[c]) + 1;
                    corners[c] = known[n[c]] - 1;
                }
                if (corners[0] == corners[1] || corners[1] == corners[2] || corners[2] == corners[0]) continue;    /* no more than a line */
                a->triangles = more_room(a->triangles, a->triangle_count, sizeof *a->triangles);
                memcpy(a->triangles[a->triangle_count++], corners, sizeof corners);
            }
        }
        free(presses), free(known);
    }
}
void arms_free(struct arms *a)
{
    carried_free(&a->points);
    free(a->triangles);
}
