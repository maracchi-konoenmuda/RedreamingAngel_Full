/* drawn.c: makes a dancer ready for the graphics card, which draws her.
 * In:     a character in one outfit, her dance, and how she goes with the wished changes
 * Out:    her on the card; and of each frame that is asked for, where each joint takes its points to
 * Test:   tests/2_wish/test_pictures.c */
#include "drawn.h"
#include "card.h"
#include "memory.h"
#include "pose.h"
#include <stdlib.h>
#include <string.h>

/* ---- Once ---- */

static bool is_seen(const struct character *c, const struct file_patch *p) { return p->material < c->material_count; }    /* others only throw shadows */

static void take_point(const struct vertex *v, int first_joint, struct sheet_point *p)
{
    *p = (struct sheet_point){ { v->position.x, v->position.y, v->position.z }, { v->normal.x, v->normal.y, v->normal.z }, { v->uv.x, v->uv.y }, { v->back_uv.x, v->back_uv.y },
                               { v->weights.x, v->weights.y, v->weights.z, v->weights.w }, { 0 }, v->marks.of[0] };
    for (int k = 0; k < 4; k++) p->joints[k] = first_joint + v->joints.of[k];
}

static struct sheet_material material_of(const struct file_material *m)
{
    return (struct sheet_material){ m->texture, m->look == LOOK_EYES ? m->eye_colors : -1, m->laid_over || m->look == LOOK_EYES, m->look < LOOK_FACE,
                                    { m->color.x, m->color.y, m->color.z, m->color.w }, { m->piece.x, m->piece.y, m->piece.z, m->piece.w } };
}

/* first: which of her points is the first of each part. */
static void take_shifts(const struct character *c, const int *first, struct sheet_figure *f)
{
    int all = 0, *begins = room_for((size_t)f->points + 2, sizeof *begins);
    for (uint32_t s = 0; s < c->shape_count; s++) for (uint32_t i = 0; i < c->shapes[s].head->shifts && first[c->shapes[s].head->part] >= 0; i++) { begins[first[c->shapes[s].head->part] + c->shapes[s].shifts[i].vertex + 2]++; all++; }
    for (int i = 0; i <= f->points; i++) begins[i + 1] += begins[i];
    struct sheet_shift *shift = room_for((size_t)all + 1, sizeof *shift);
    for (uint32_t s = 0; s < c->shape_count; s++) for (uint32_t i = 0; i < c->shapes[s].head->shifts && first[c->shapes[s].head->part] >= 0; i++) {
        const struct file_shift *is = &c->shapes[s].shifts[i];
        shift[begins[first[c->shapes[s].head->part] + is->vertex + 1]++] = (struct sheet_shift){ (int32_t)s, { is->by.x, is->by.y, is->by.z } };
    }
    f->first_shift = begins;
    f->shift = shift;
}

struct card_figure *drawn_begin(const struct character *c)
{
    size_t points = 0, triangles = 0;
    int *first = room_for((size_t)c->part_count + 1, sizeof *first);
    for (uint32_t i = 0; i < c->part_count; i++) { points += c->parts[i].head->vertices; triangles += c->parts[i].head->indices / 3; }
    struct sheet_point *point = room_for(points + 1, sizeof *point);
    struct sheet_triangle *triangle = room_for(triangles + 1, sizeof *triangle);
    struct sheet_material *material = room_for((size_t)c->material_count + 1, sizeof *material);
    struct sheet_texture *texture = room_for((size_t)c->texture_count + 1, sizeof *texture);
    struct sheet_figure f = { .materials = (int)c->material_count, .textures = (int)c->texture_count, .shapes = (int)c->shape_count, .point = point, .triangle = triangle, .material = material, .texture = texture };
    for (uint32_t i = 0; i < c->part_count; i++) {
        const struct part *part = &c->parts[i];
        first[i] = part->shown ? f.points : -1;
        if (!part->shown) continue;
        for (uint32_t k = 0; k < part->head->patches; k++) for (uint32_t n = 0; is_seen(c, &part->patches[k]) && n + 2 < part->patches[k].count; n += 3) {
            const uint32_t *at = part->indices + part->patches[k].first + n;
            triangle[f.triangles++] = (struct sheet_triangle){ { f.points + (int)at[0], f.points + (int)at[1], f.points + (int)at[2] }, (int)part->patches[k].material };
        }
        for (uint32_t v = 0; v < part->head->vertices; v++) take_point(&part->vertices[v], f.joints, &point[f.points++]);
        f.joints += (int)part->head->joints;
    }
    for (uint32_t i = 0; i < c->material_count; i++) material[i] = material_of(&c->materials[i]);
    for (uint32_t i = 0; i < c->texture_count; i++) {
        const struct file_texture *t = c->textures[i].head;
        texture[i] = (struct sheet_texture){ c->textures[i].bytes, texture_is_packed(t->format), t->format == COLORS_SRGB || t->format == PACKED_SRGB, (int)t->width, (int)t->height, (int)t->mips };
    }
    take_shifts(c, first, &f);
    struct card_figure *there = card()->figure_begin(&f);
    free(first);
    free(point);
    free(triangle);
    free(material);
    free(texture);
    free((void *)f.first_shift);
    free((void *)f.shift);
    return there;
}

/* ---- For each sheet ---- */

static int joints_of(const struct character *c)
{
    int joints = 0;
    for (uint32_t i = 0; i < c->part_count; i++) if (c->parts[i].shown) joints += (int)c->parts[i].head->joints;
    return joints;
}

/* So many times as large around a spot on the floor. */
static struct matrix enlarged(struct matrix m, double larger, double x, double z)
{
    const double from[3] = { x, 0, z };
    for (int i = 0; i < 3; i++) for (int k = 0; k < 4; k++) m.row[i][k] = (float)(m.row[i][k] * larger + (k == 3 ? from[i] * (1 - larger) : 0));
    return m;
}

void drawn_pose(const struct at_work *w, int her, const struct danced *goes, int nth, int frame, struct pose *pose)
{
    const struct dancer *d = &w->all.dancers[her];
    const struct clip *clip = &d->dances[0].clip;
    pose_take(&d->characters[0], clip, frame / (double)clip->rate, pose);
    for (int b = 0; nth >= 0 && nth < goes->frames && b < goes->s->count; b++) {
        if (goes->placed[b]) { const struct vec v = danced_at(goes, nth)[b].place; pose->placed[b].position = (struct vector){ (float)v.x, (float)v.y, (float)v.z }; }
        if (goes->turned[b]) { const struct quat q = danced_at(goes, nth)[b].turn; pose->placed[b].turn = (struct turn){ (float)q.x, (float)q.y, (float)q.z, (float)q.w }; }
    }
}

/* What no change moves, such as her face and what swings, is as the dance has it that was carried over. */
struct drawn_poses drawn_take(const struct at_work *w, int her, const int *frames, int count, double larger)
{
    const struct dancer *d = &w->all.dancers[her];
    const struct character *c = &d->characters[0];
    const int joints = joints_of(c), *is = w->lines.works[her][0].body.s.is;
    struct drawn_poses p = { room_for((size_t)count * 2 * joints + 1, sizeof *p.joints), room_for((size_t)count * 2 * c->shape_count + 1, sizeof *p.shapes), room_for((size_t)count * 2 * c->bone_count + 1, sizeof *p.places) };
    int n;
#pragma omp parallel
    {
        struct pose pose;
        if (!pose_create(c, &pose)) stop_for_memory();
#pragma omp for schedule(static)
        for (n = 0; n < count; n++) {
            drawn_pose(w, her, &w->goes[her], frames[n] - w->first, frames[n], &pose);
            pose_place(c, (struct spot){ d->text->mark_x, d->text->mark_z, 0 }, &pose);
            const struct matrix *left = &pose.places[is[on_side(FOOT, LEFT)]], *right = &pose.places[is[on_side(FOOT, RIGHT)]];
            const double x = (left->row[0][3] + right->row[0][3]) / 2, z = (left->row[2][3] + right->row[2][3]) / 2;
            for (int size = 0; size < 2; size++) {
                const size_t nth = (size_t)size * count + n;
                sheet_matrix *to = p.joints + nth * joints;
                memcpy(p.shapes + nth * c->shape_count, pose.shapes, c->shape_count * sizeof *p.shapes);
                for (uint32_t b = 0; b < c->bone_count; b++) p.places[nth * c->bone_count + b] = enlarged(pose.places[b], size ? larger : 1, x, z);
                for (uint32_t i = 0; i < c->part_count; i++) for (uint32_t j = 0; c->parts[i].shown && j < c->parts[i].head->joints; j++) {
                    const struct matrix m = enlarged(combine(&pose.places[c->parts[i].joints[j].bone], &c->parts[i].joints[j].from_mesh), size ? larger : 1, x, z);
                    memcpy(*to++, m.row, sizeof *to);
                }
            }
        }
        pose_free(&pose);
    }
    return p;
}

void drawn_leave(struct drawn_poses *p)
{
    free(p->joints);
    free(p->shapes);
    free(p->places);
    *p = (struct drawn_poses){ 0 };
}
