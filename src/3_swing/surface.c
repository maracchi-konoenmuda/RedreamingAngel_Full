/* surface.c: finds a surface as it is drawn, on which long hair lies: her body with her clothes, or the back of a cape; and where it is in a frame.
 * In:     her file, the bones that carry it, and where all her bones are in a frame
 * Out:    its triangles, where their corners are in that frame, and which way is out there
 * Test:   tests/3_swing/test_hair.c */
#include "surface.h"
#include "bone_name.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const double ONE_SPOT = 1e-5;                 /* m; points nearer to each other than that are at the same spot */
static const double OF_NECK = 0.3;                   /* of 1; what her neck carries more of is of it */
static const double UP_TOO = 0.3;                    /* of 1; what faces up at her back counts as facing away from her, by so much */
static const double FACES_AWAY = 0.1;                /* the cosine at least between where a triangle faces and the way out from her */

static struct vec exactly(struct vector v) { return (struct vec){ v.x, v.y, v.z }; }
static struct vec square_to(struct vec a, struct vec b, struct vec c) { return across(minus(b, a), minus(c, a)); }
static bool is_called(const char *bone, const char *name) { const char *is = name_on_body(bone); return is && !strcmp(is, name); }
static bool is_neck(const char *bone) { return is_called(bone, "Neck"); }

/* Bones are asked for by a function that gets nothing but a name; so what it holds that against lies here, for each core its own, while it is asked. */
static __declspec(thread) const char *asked;
static bool is_asked(const char *bone)
{
    char one[sizeof((struct lies_on_text *)0)->bones], *left = NULL;
    strcpy_s(one, sizeof one, asked);
    for (const char *name = strtok_s(one, " \t", &left); name; name = strtok_s(NULL, " \t", &left)) if (name_fits(bone, name)) return true;
    return false;
}

/* ---- Which triangles count ---- */

static struct vec middle_of_her(const struct character *her)    /* as she was built */
{
    static const struct clip NOTHING_MOVES = { .rate = 1, .length = 1 };
    struct stage built;
    struct vec middle = { 0 };
    stage_begin(&built, her, &NOTHING_MOVES, 0, 1, 0, 0);
    for (int i = 0; i < built.bones; i++) if (is_called(her->bones[i].name, "Spine2")) middle = built.at[i];
    stage_end(&built);
    return middle;
}
static bool faces_away(struct vec a, struct vec b, struct vec c, struct vec middle)
{
    struct vec way = minus(times(plus(plus(a, b), c), 1 / 3.0), middle);
    way.y = 0;
    return inner(unit_vec(square_to(a, b, c)), plus_times(unit_vec(way), UPWARDS, UP_TOO)) > FACES_AWAY;
}

static void keep_what_counts(struct drawn_body *b, const struct vector *at, bool only_behind, struct vec middle)
{
    int left = 0;
    for (int t = 0; t < b->count; t++) {
        const int *k = b->corners[t];
        if (only_behind ? !faces_away(exactly(at[k[0]]), exactly(at[k[1]]), exactly(at[k[2]]), middle) : !b->outer[t]) continue;
        memmove(b->corners[left++], k, sizeof b->corners[0]);
    }
    b->count = left;
}

/* ---- Spots, and where the surface ends ---- */

struct at_spot { long long at[3]; int point; };
static int by_place(const void *a, const void *b)
{
    const struct at_spot *x = a, *y = b;
    for (int k = 0; k < 3; k++) if (x->at[k] != y->at[k]) return x->at[k] < y->at[k] ? -1 : 1;
    return x->point - y->point;
}
static void find_spots(struct surface *s, const struct vector *at)
{
    int points = s->body.skin.count;
    struct at_spot *those = room_for(points, sizeof *those);
    s->spot = room_for(points, sizeof *s->spot);
    for (int i = 0; i < points; i++) those[i] = (struct at_spot){ { llrint(at[i].x / ONE_SPOT), llrint(at[i].y / ONE_SPOT), llrint(at[i].z / ONE_SPOT) }, i };
    qsort(those, points, sizeof *those, by_place);
    for (int i = 0; i < points; i++) {
        if (!i || memcmp(those[i].at, those[i - 1].at, sizeof those[i].at)) s->spot_count++;
        s->spot[those[i].point] = s->spot_count - 1;
    }
    free(those);
}

struct side { int a, b; };                           /* spots, the lower one first */
static int by_ends(const void *a, const void *b)
{
    const struct side *x = a, *y = b;
    return x->a != y->a ? x->a - y->a : x->b - y->b;
}
static void find_borders(struct surface *s)
{
    int count = 3 * s->body.count;
    struct side *sides = room_for(count, sizeof *sides);
    s->border = room_for(s->spot_count, sizeof *s->border);
    for (int i = 0; i < count; i++) {
        int a = s->spot[s->body.corners[i / 3][i % 3]], b = s->spot[s->body.corners[i / 3][(i + 1) % 3]];
        sides[i] = (struct side){ min(a, b), max(a, b) };
    }
    qsort(sides, count, sizeof *sides, by_ends);
    for (int i = 0; i < count; i++) {                /* a side that only one triangle has */
        if ((i && !by_ends(&sides[i], &sides[i - 1])) || (i + 1 < count && !by_ends(&sides[i], &sides[i + 1]))) continue;
        s->border[sides[i].a] = s->border[sides[i].b] = true;
    }
    free(sides);
}
/* Where one piece of clothing ends lies the next: she is open only where her neck ends below her head. */
static void find_neck(struct surface *s, const struct character *her)
{
    bool any = false, *used = room_for(s->body.skin.count, sizeof *used);
    s->neck = room_for(s->spot_count, sizeof *s->neck);
    for (int i = 0; i < 3 * s->body.count; i++) used[s->body.corners[i / 3][i % 3]] = true;
    for (int i = 0; i < s->body.skin.count; i++) if (used[i] && point_carried(her, &s->body.skin, i, is_neck) > OF_NECK) any = s->neck[s->spot[i]] = true;
    for (int i = 0; i < s->spot_count; i++) s->border[i] = s->border[i] && (!any || s->neck[i]);
    free(used);
}

void surface_choose(struct surface *s, const struct character *her, const struct lies_on_text *on)
{
    *s = (struct surface){ 0 };
    asked = on->bones;
    drawn_body_choose(her, is_asked, &s->body);
    struct vector *at = room_for(s->body.skin.count, sizeof *at);
    skin_as_built(her, &s->body.skin, at);
    keep_what_counts(&s->body, at, on->only_behind, middle_of_her(her));
    find_spots(s, at);
    find_borders(s);
    find_neck(s, her);
    free(at);
}

void surface_free(struct surface *s)
{
    drawn_body_free(&s->body);
    free(s->spot);
    free(s->border);
    free(s->neck);
    *s = (struct surface){ 0 };
}

/* ---- Where it is ---- */

void surface_room(struct surface_at *at, const struct surface *s, int bones)
{
    *at = (struct surface_at){ room_for(s->body.skin.count, sizeof *at->points), room_for(s->spot_count, sizeof *at->out), room_for(bones, sizeof *at->bones), room_for(s->body.skin.joint_count, sizeof *at->joints) };
}
void surface_leave(struct surface_at *at)
{
    free(at->points);
    free(at->out);
    free(at->bones);
    free(at->joints);
    *at = (struct surface_at){ 0 };
}

void surface_place(const struct surface *s, const struct stage *stage, int f, struct surface_at *at)
{
    for (int i = 0; i < stage->bones; i++) {
        struct vec p = stage_at(stage, f)[i], size = stage->size[(size_t)f * stage->bones + i];
        struct quat q = stage_round(stage, f)[i];
        at->bones[i] = matrix_of(&(struct placement){ { (float)p.x, (float)p.y, (float)p.z }, { (float)q.x, (float)q.y, (float)q.z, (float)q.w }, { (float)size.x, (float)size.y, (float)size.z } });
    }
    skin_place(&s->body.skin, at->bones, at->joints, at->points);
    memset(at->out, 0, s->spot_count * sizeof *at->out);
    for (int t = 0; t < s->body.count; t++) {
        const int *k = s->body.corners[t];
        struct vec flat = square_to(exactly(at->points[k[0]]), exactly(at->points[k[1]]), exactly(at->points[k[2]]));
        for (int n = 0; n < 3; n++) at->out[s->spot[k[n]]] = plus(at->out[s->spot[k[n]]], flat);    /* a larger triangle counts for more */
    }
    for (int i = 0; i < s->spot_count; i++) at->out[i] = unit_vec(at->out[i]);
}
