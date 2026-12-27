/* skin.c: chooses points of a dancer's skin, clothes and shoes, and works out where they are in a pose: as the viewer draws them.
 * In:     a character, and which points are wanted, by the bone that moves each most
 * Out:    where these points are
 * Test:   tests/6_check/test_check.c */
#include "skin.h"
#include "bone_name.h"
#include "memory.h"
#include "pose.h"
#include <stdlib.h>
#include <string.h>

struct candidate { long at[3]; uint32_t vertex; };    /* at: its place, rounded */

static int by_place(const void *a, const void *b)
{
    const struct candidate *x = a, *y = b;
    for (int k = 0; k < 3; k++) if (x->at[k] != y->at[k]) return x->at[k] < y->at[k] ? -1 : 1;
    return x->vertex < y->vertex ? -1 : x->vertex > y->vertex;
}

static const char *mostly_moved_by(const struct character *c, const struct part *part, const struct vertex *v)
{
    const float weights[4] = { v->weights.x, v->weights.y, v->weights.z, v->weights.w };
    int most = 0;
    for (int k = 1; k < 4; k++) if (weights[k] > weights[most]) most = k;
    return c->bones[part->joints[v->joints.of[most]].bone].name;
}

static void add_point(struct skin *s, const struct character *c, const struct part *part, const struct vertex *v)
{
    struct point *p = &s->points[s->count++];
    *p = (struct point){ .place = v->position, .weights = { v->weights.x, v->weights.y, v->weights.z, v->weights.w }, .left = is_left(mostly_moved_by(c, part, v)) };
    for (int k = 0; k < 4; k++) p->joints[k] = (uint32_t)s->joint_count + v->joints.of[k];
}

static void choose_in_part(const struct character *c, const struct part *part, bool (*is_wanted)(const char *bone), double same, int each, struct skin *s)
{
    struct candidate *those = room_for(part->head->vertices, sizeof *those);
    size_t count = 0;
    for (uint32_t i = 0; i < part->head->vertices; i++) {
        const struct vertex *v = &part->vertices[i];
        if (!is_wanted(mostly_moved_by(c, part, v))) continue;
        struct candidate *one = &those[count++];
        one->vertex = i;
        const float at[3] = { v->position.x, v->position.y, v->position.z };
        for (int k = 0; k < 3; k++) one->at[k] = lrintf(at[k] * (float)(1 / same));
    }
    qsort(those, count, sizeof *those, by_place);
    int different = 0;
    for (size_t i = 0; i < count; i++) {
        if (i && !memcmp(those[i].at, those[i - 1].at, sizeof those[i].at)) continue;
        if (different++ % each == 0) add_point(s, c, part, &part->vertices[those[i].vertex]);
    }
    free(those);
}

static void begin_skin(const struct character *c, struct skin *s)
{
    size_t vertices = 0, joints = 0;
    for (uint32_t i = 0; i < c->part_count; i++) { vertices += c->parts[i].head->vertices; joints += c->parts[i].head->joints; }
    *s = (struct skin){ .joints = room_for(joints, sizeof *s->joints), .points = room_for(vertices, sizeof *s->points) };
}
static void add_joints(struct skin *s, const struct part *part)
{
    memcpy(s->joints + s->joint_count, part->joints, part->head->joints * sizeof *part->joints);
    s->joint_count += (int)part->head->joints;
}

void skin_choose(const struct character *c, bool (*is_wanted)(const char *bone), double same, int each, struct skin *s)
{
    begin_skin(c, s);
    for (uint32_t i = 0; i < c->part_count; i++) {
        const struct part *part = &c->parts[i];
        if (part->head->shown != PART_SHOWN) continue;
        choose_in_part(c, part, is_wanted, same, each, s);
        add_joints(s, part);
    }
}

void skin_choose_look(const struct character *c, enum look look, struct skin *s)
{
    begin_skin(c, s);
    for (uint32_t i = 0; i < c->part_count; i++) {
        const struct part *part = &c->parts[i];
        bool *wanted = room_for(part->head->vertices, sizeof *wanted);
        for (uint32_t k = 0; k < part->head->patches && part->head->shown == PART_SHOWN; k++) {
            const struct file_patch *patch = &part->patches[k];
            if (patch->material >= c->material_count || c->materials[patch->material].look != (uint32_t)look) continue;
            for (uint32_t n = 0; n < patch->count; n++) wanted[part->indices[patch->first + n]] = true;
        }
        for (uint32_t v = 0; v < part->head->vertices; v++) if (wanted[v]) add_point(s, c, part, &part->vertices[v]);
        add_joints(s, part);
        free(wanted);
    }
}

double point_carried(const struct character *c, const struct skin *s, int point, bool (*carries)(const char *bone))
{
    double sum = 0;
    for (int k = 0; k < 4; k++) if (s->points[point].weights[k] > 0 && carries(c->bones[s->joints[s->points[point].joints[k]].bone].name)) sum += s->points[point].weights[k];
    return sum;
}

void skin_choose_carried(const struct character *c, bool (*carries)(const char *bone), double share, struct skin *s, int *kept)
{
    begin_skin(c, s);
    for (uint32_t i = 0; i < c->part_count; i++) {
        const struct part *part = &c->parts[i];
        if (part->head->shown != PART_SHOWN) continue;
        int joints = s->joint_count;
        add_joints(s, part);
        for (uint32_t v = 0; v < part->head->vertices; v++) {
            s->joint_count = joints;         /* add_point counts them from there */
            add_point(s, c, part, &part->vertices[v]);
            bool stays = point_carried(c, s, s->count - 1, carries) > share;
            s->count -= !stays;
            if (kept) *kept++ = stays ? s->count - 1 : -1;
        }
        s->joint_count = joints + (int)part->head->joints;
    }
}

void skin_one_of_each(const struct character *c, double same, struct skin *s)
{
    struct vector *at = room_for(s->count, sizeof *at);
    struct candidate *those = room_for(s->count, sizeof *those);
    bool *stays = room_for(s->count, sizeof *stays);
    skin_as_built(c, s, at);
    for (int i = 0; i < s->count; i++) those[i] = (struct candidate){ { lrint(at[i].x / same), lrint(at[i].y / same), lrint(at[i].z / same) }, (uint32_t)i };
    qsort(those, s->count, sizeof *those, by_place);
    for (int i = 0; i < s->count; i++) stays[those[i].vertex] = !i || memcmp(those[i].at, those[i - 1].at, sizeof those[i].at);
    int left = 0;
    for (int i = 0; i < s->count; i++) if (stays[i]) s->points[left++] = s->points[i];
    s->count = left;
    free(at);
    free(those);
    free(stays);
}

void skin_as_built(const struct character *c, const struct skin *s, struct vector *at)
{
    static const struct clip NOTHING_MOVES = { .rate = 1, .length = 1 };
    struct pose built;
    struct matrix *moved = room_for(s->joint_count, sizeof *moved);
    if (!pose_create(c, &built)) stop_for_memory();
    pose_take(c, &NOTHING_MOVES, 0, &built);
    pose_place(c, (struct spot){ 0 }, &built);
    skin_place(s, built.places, moved, at);
    pose_free(&built);
    free(moved);
}

/* The game calls a foot's bones Bip001 L Foot, and what hangs on it Skn_L_Shoe_01 and the like. */
static bool moves_shoe(const char *bone)
{
    static const char *const THOSE[] = { "L Foot", "L Toe", "R Foot", "R Toe", "_L_Foot", "_L_Toe", "_L_Heel", "_L_Shoe", "_R_Foot", "_R_Toe", "_R_Heel", "_R_Shoe" };
    for (int i = 0; i < _countof(THOSE); i++) if (strstr(bone, THOSE[i])) return true;
    return false;
}

void skin_choose_soles(const struct character *c, struct skin *s)
{
    static const double SAME = 0.0001;    /* m */
    static const float THICK = 0.045f;    /* m; what is so little over the lowest point of a shoe is its sole */
    float lowest[2] = { INFINITY, INFINITY };
    int left = 0;
    skin_choose(c, moves_shoe, SAME, 1, s);
    struct vector *at = room_for(s->count, sizeof *at);
    skin_as_built(c, s, at);
    for (int i = 0; i < s->count; i++) lowest[s->points[i].left] = fminf(lowest[s->points[i].left], at[i].y);
    for (int i = 0; i < s->count; i++) if (at[i].y < lowest[s->points[i].left] + THICK) s->points[left++] = s->points[i];
    s->count = left;
    free(at);
}

void skin_free(struct skin *s)
{
    free(s->joints);
    free(s->points);
    *s = (struct skin){ 0 };
}

static struct vector place_point(const struct point *p, const struct matrix *moved)
{
    float sum[3] = { 0 };
    for (int k = 0; k < 4; k++) {
        if (!(p->weights[k] > 0)) continue;
        const struct matrix *m = &moved[p->joints[k]];
        for (int j = 0; j < 3; j++) sum[j] += p->weights[k] * (m->row[j][0] * p->place.x + m->row[j][1] * p->place.y + m->row[j][2] * p->place.z + m->row[j][3]);
    }
    return (struct vector){ sum[0], sum[1], sum[2] };
}

void skin_place(const struct skin *s, const struct matrix *places, struct matrix *moved, struct vector *at)
{
    for (int i = 0; i < s->joint_count; i++) moved[i] = combine(&places[s->joints[i].bone], &s->joints[i].from_mesh);
    for (int i = 0; i < s->count; i++) at[i] = place_point(&s->points[i], moved);
}

void skin_place_these(const struct skin *s, const struct matrix *places, const int *these, int count, struct matrix *moved, struct vector *at)
{
    for (int i = 0; i < s->joint_count; i++) moved[i] = combine(&places[s->joints[i].bone], &s->joints[i].from_mesh);
    for (int i = 0; i < count; i++) at[these[i]] = place_point(&s->points[these[i]], moved);
}

bool skin_is_clothes(const char *bone)
{
    static const char *const THOSE[] = { "Skirt", "Dress", "Pelvis", "Thigh_Twist" };
    const char *name = name_on_body(bone);
    for (int i = 0; i < _countof(THOSE); i++) if (strstr(bone, THOSE[i])) return true;
    return name && !strcmp(name, "Spine");
}
