/* soft_arms.c: what of a dancer's arms presses against her: the drawn triangles of both, with hands and sleeves, but not the piece at the shoulder that grows out of her trunk.
 * In:     her file, with one outfit, as she was built
 * Out:    the triangles, their corners, and what each corner goes with
 * Test:   tests/shared/test_soft_cage.c
 *
 * As she was built her arms are held off her trunk. The piece at the shoulder is what lies along the upper arm no further out than the last spot of the arm, or of what hangs on it, that is within CLEAR
 * of her trunk. So an arm is cut off square, nothing that lies in her trunk as she was built is left of it, and it begins equally far out in front, behind and in the armpit. */
#include "soft_arms.h"
#include "bone_name.h"
#include "both_ways.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const float MOSTLY_ARM = 0.5f;                       /* of 1: a triangle belongs to what each of its corners goes with by more than that */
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

struct of_trunk { struct vec corners[3], low, high; };       /* a triangle of her trunk, and the box that is CLEAR round it */
static struct of_trunk *trunk_of(const struct sorted *s, const struct matrix *built, int *count)
{
    struct of_trunk *all = NULL;
    *count = 0;
    for (uint32_t i = 0; i < s->her->part_count; i++) {
        const struct part *part = &s->her->parts[i];
        for (uint32_t k = 0; part->shown && k < part->head->patches; k++) {
            if (!is_seen(s, &part->patches[k])) continue;
            for (uint32_t t = part->patches[k].first; t + 2 < part->patches[k].first + part->patches[k].count; t += 3) {
                const uint32_t *n = &part->indices[t];
                if (!(share_whose(s, part, n[0], OF_TRUNK) > MOSTLY_ARM && share_whose(s, part, n[1], OF_TRUNK) > MOSTLY_ARM && share_whose(s, part, n[2], OF_TRUNK) > MOSTLY_ARM)) continue;
                struct of_trunk one;
                for (int c = 0; c < 3; c++) { const struct vector at = is_at(part, n[c], built); one.corners[c] = vec_is(at.x, at.y, at.z); }
                one.low = minus(less_of(less_of(one.corners[0], one.corners[1]), one.corners[2]), vec_is(CLEAR, CLEAR, CLEAR));
                one.high = plus(more_of(more_of(one.corners[0], one.corners[1]), one.corners[2]), vec_is(CLEAR, CLEAR, CLEAR));
                all = more_room(all, *count, sizeof *all);
                all[(*count)++] = one;
            }
        }
    }
    return all;
}
static bool is_by_trunk(struct vector at, const struct of_trunk *trunk, int count)
{
    const struct vec place = vec_is(at.x, at.y, at.z);
    double share[3];
    for (int t = 0; t < count; t++) if (is_in_box(place, trunk[t].low, trunk[t].high) && long_is(way_to_triangle(place, trunk[t].corners[0], trunk[t].corners[1], trunk[t].corners[2], share)) < CLEAR) return true;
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
    struct of_trunk *trunk = trunk_of(s, built, &count);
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

/* The points that there are, by what carries them. */
enum { BUCKETS = 4096 };                                     /* hers are some 4000 points */
struct known { int first[BUCKETS], *next; };                 /* first: one more than a point, or 0; next: of each point, the same */
static int bucket_of(const struct pull *pulls, int count)
{
    const uint8_t *bytes = (const uint8_t *)pulls;
    uint32_t sum = 2166136261u;                              /* FNV-1a: any that spreads them does */
    for (size_t i = 0; i < count * sizeof *pulls; i++) sum = (sum ^ bytes[i]) * 16777619u;
    return (int)(sum % BUCKETS);
}
/* Which of the points it is; a new one if there is none such yet. Where two pieces of a texture meet, the file has a point twice, and the solver is to have it once. */
static int point_of(struct arms *a, struct known *known, const struct part *part, uint32_t vertex)
{
    struct pull pulls[4] = { 0 };
    const int count = pulls_of(part, vertex, pulls), bucket = bucket_of(pulls, count);
    for (int i = known->first[bucket]; i; i = known->next[i - 1]) {
        const int first = a->points.first[i - 1];
        if (a->points.first[i] - first == count && !memcmp(&a->points.pulls[first], pulls, count * sizeof *pulls)) return i - 1;
    }
    known->next = more_room(known->next, a->points.count, sizeof *known->next);
    known->next[a->points.count] = known->first[bucket];
    carried_add(&a->points, pulls, count);
    known->first[bucket] = a->points.count;
    return a->points.count - 1;
}

void arms_take(struct arms *a, const struct sorted *s, const struct matrix *built)
{
    struct side sides[SIDES];
    *a = (struct arms){ 0 };
    if (!find_sides(s, built, sides)) return;
    struct known *points = room_for(1, sizeof *points);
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
                    if (!known[n[c]]) known[n[c]] = point_of(a, points, part, n[c]) + 1;
                    corners[c] = known[n[c]] - 1;
                }
                if (corners[0] == corners[1] || corners[1] == corners[2] || corners[2] == corners[0]) continue;    /* no more than a line */
                a->triangles = more_room(a->triangles, a->triangle_count, sizeof *a->triangles);
                memcpy(a->triangles[a->triangle_count++], corners, sizeof corners);
            }
        }
        free(presses), free(known);
    }
    free(points->next), free(points);
}
void arms_free(struct arms *a)
{
    carried_free(&a->points);
    free(a->triangles);
}

const char *arms_bone(const struct arms *a, const struct character *her, int point)
{
    const struct carried *of = &a->points;
    const struct pull *most = &of->pulls[of->first[point]];
    for (int i = of->first[point]; i < of->first[point + 1]; i++) if (of->pulls[i].share > most->share) most = &of->pulls[i];
    return her->bones[most->bone].name;
}
