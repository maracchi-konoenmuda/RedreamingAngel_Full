/* drawn_body.c: the surface of somebody's body as it is drawn, clothes and all: which of its triangles are seen from outside.
 * In:     a character, and which bones carry the part of her that is asked for
 * Out:    the triangles of that part, and which of them are seen from outside
 * Test:   tests/3_clear/test_chest.c */
#include "drawn_body.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>


/* ---- Which bones ---- */

bool moves_trunk(const char *bone) { return strstr(bone, "_Chest") || strstr(bone, "Spine") || name_ends(bone, "Neck") || strstr(bone, "_Pelvis") || name_ends(bone, "Pelvis"); }
bool moves_upper_arm(const char *bone) { return name_ends(bone, "UpperArm") || strstr(bone, "_UpArm"); }
bool moves_arm(const char *bone)
{
    static const char *const ON_BODY[] = { "UpperArm", "Forearm", "Hand", "Finger" }, *const HANGS_ON_IT[] = { "_UpArm", "_ForeArm", "_Forearm", "_Elbow", "_Finesse", "_Wristband" };    /* _Finesse: at the wrist; cuffs hang on it */
    const char *name = name_on_body(bone);
    for (int i = 0; i < _countof(ON_BODY); i++) if (name && strlen(name) > 2 && !strncmp(name + 2, ON_BODY[i], strlen(ON_BODY[i]))) return true;    /* behind L or R */
    for (int i = 0; i < _countof(HANGS_ON_IT); i++) {
        const char *at = strstr(bone, HANGS_ON_IT[i]);
        if (at && at - bone >= 2 && at[-2] == '_' && (at[-1] == 'L' || at[-1] == 'R')) return true;
    }
    return false;
}

static const double SKIN_ON_SKIN = 0.001, UPPER_ARM_BESIDE = 0.017, UPPER_ARM_IN_CHEST = 0.03;    /* m */
static const double HARDLY_ANY_CHEST = 0.3;  /* of 1 */
double arm_may_be_in(bool is_upper, double of_chest) { return !is_upper ? SKIN_ON_SKIN : of_chest < HARDLY_ANY_CHEST ? UPPER_ARM_BESIDE : UPPER_ARM_IN_CHEST; }

/* ---- Which triangles ---- */

static const double CARRIED = 0.5;           /* of 1; what the bones carry more of is of that part */
static const double NO_TRIANGLE = 1e-9;      /* m2; twice what one has at least that is one */
static const double BESIDE = 0.004;          /* m; so far on both sides of a triangle it is asked whether one is in her */

/* How often the surface goes round a place: 1 inside of it, 0 outside, and something between where it is open. */
static double goes_round(const struct drawn_body *b, const struct vec *at, struct vec place)
{
    double sum = 0;
    for (int t = 0; t < b->count; t++) {
        struct vec p = minus(at[b->corners[t][0]], place), q = minus(at[b->corners[t][1]], place), r = minus(at[b->corners[t][2]], place);
        double far_p = long_is(p), far_q = long_is(q), far_r = long_is(r);
        sum += atan2(inner(p, across(q, r)), far_p * far_q * far_r + inner(p, q) * far_r + inner(q, r) * far_p + inner(r, p) * far_q);
    }
    return sum / (2 * HALF_ROUND);
}

static void find_outer(struct drawn_body *b, const struct vec *at)
{
    int t;
#pragma omp parallel for schedule(dynamic, 64)
    for (t = 0; t < b->count; t++) {
        struct vec p = at[b->corners[t][0]], q = at[b->corners[t][1]], r = at[b->corners[t][2]];
        struct vec middle = times(plus(plus(p, q), r), 1 / 3.0), out = times(unit_vec(across(minus(q, p), minus(r, p))), BESIDE);
        b->outer[t] = goes_round(b, at, plus(middle, out)) < 0.5 && goes_round(b, at, minus(middle, out)) > 0.5;
    }
}

static void take_triangles(struct drawn_body *b, const struct character *c, const int *first, const int *kept, const struct vector *at)
{
    for (uint32_t i = 0; i < c->part_count; i++) {
        const struct part *part = &c->parts[i];
        if (first[i] < 0) continue;
        for (uint32_t k = 0; k + 2 < part->head->indices; k += 3) {
            int corners[3];
            bool whole = true;
            for (int n = 0; n < 3; n++) { corners[n] = kept[first[i] + part->indices[k + n]]; whole = whole && corners[n] >= 0; }
            if (!whole) continue;
            struct vec p = exactly(at[corners[0]]);
            if (long_is(across(minus(exactly(at[corners[1]]), p), minus(exactly(at[corners[2]]), p))) <= NO_TRIANGLE) continue;
            memcpy(b->corners[b->count++], corners, sizeof corners);
        }
    }
}

void drawn_body_choose(const struct character *c, bool (*carries)(const char *bone), struct drawn_body *b)
{
    size_t vertices = 0, indices = 0;
    int *first = room_for(c->part_count, sizeof *first);
    for (uint32_t i = 0; i < c->part_count; i++) {
        bool shown = c->parts[i].shown;
        first[i] = shown ? (int)vertices : -1;
        if (shown) { vertices += c->parts[i].head->vertices; indices += c->parts[i].head->indices; }
    }
    int *kept = room_for(vertices, sizeof *kept);
    *b = (struct drawn_body){ .corners = room_for(indices / 3, sizeof *b->corners) };
    skin_choose_carried(c, carries, CARRIED, &b->skin, kept);
    struct vector *at = room_for(b->skin.count, sizeof *at);
    struct vec *exact = room_for(b->skin.count, sizeof *exact);
    skin_as_built(c, &b->skin, at);
    for (int i = 0; i < b->skin.count; i++) exact[i] = exactly(at[i]);
    take_triangles(b, c, first, kept, at);
    b->outer = room_for(b->count, sizeof *b->outer);
    find_outer(b, exact);
    free(first);
    free(kept);
    free(at);
    free(exact);
}

void drawn_body_free(struct drawn_body *b)
{
    skin_free(&b->skin);
    free(b->corners);
    free(b->outer);
    *b = (struct drawn_body){ 0 };
}
