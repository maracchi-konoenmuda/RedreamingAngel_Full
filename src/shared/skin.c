/* skin.c: chooses points of a dancer's skin, clothes and shoes, and works out where they are in a pose: as the viewer draws them.
 * In:     a character, and which points are wanted, by the bone that moves each most
 * Out:    where these points are
 * Test:   tests/6_check/test_check.c */
#include "skin.h"
#include "bone_name.h"
#include "memory.h"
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

void skin_choose(const struct character *c, bool (*is_wanted)(const char *bone), double same, int each, struct skin *s)
{
    size_t vertices = 0, joints = 0;
    for (uint32_t i = 0; i < c->part_count; i++) { vertices += c->parts[i].head->vertices; joints += c->parts[i].head->joints; }
    *s = (struct skin){ .joints = room_for(joints, sizeof *s->joints), .points = room_for(vertices, sizeof *s->points) };
    for (uint32_t i = 0; i < c->part_count; i++) {
        const struct part *part = &c->parts[i];
        if (part->head->shown != PART_SHOWN) continue;
        choose_in_part(c, part, is_wanted, same, each, s);
        memcpy(s->joints + s->joint_count, part->joints, part->head->joints * sizeof *part->joints);
        s->joint_count += (int)part->head->joints;
    }
}

void skin_free(struct skin *s)
{
    free(s->joints);
    free(s->points);
    *s = (struct skin){ 0 };
}

void skin_place(const struct skin *s, const struct matrix *places, struct matrix *moved, struct vector *at)
{
    for (int i = 0; i < s->joint_count; i++) moved[i] = combine(&places[s->joints[i].bone], &s->joints[i].from_mesh);
    for (int i = 0; i < s->count; i++) {
        const struct point *p = &s->points[i];
        float sum[3] = { 0 };
        for (int k = 0; k < 4; k++) {
            if (!(p->weights[k] > 0)) continue;
            const struct matrix *m = &moved[p->joints[k]];
            for (int j = 0; j < 3; j++) sum[j] += p->weights[k] * (m->row[j][0] * p->place.x + m->row[j][1] * p->place.y + m->row[j][2] * p->place.z + m->row[j][3]);
        }
        at[i] = (struct vector){ sum[0], sum[1], sum[2] };
    }
}
