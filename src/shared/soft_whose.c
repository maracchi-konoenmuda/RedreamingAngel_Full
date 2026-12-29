/* soft_whose.c: what of a dancer her trunk is, what her chest, what hangs on both, and what her arms are: by the bones that each drawn point goes with.
 * In:     her file, with one outfit
 * Out:    of each bone and each drawn point, whose it is; and where points are that go with several bones
 * Test:   tests/shared/test_soft_cage.c */
#include "soft_whose.h"
#include "bone_name.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static bool of_chest(const char *bone) { return strstr(bone, "_Chest_Cj_") != NULL; }

/* By the nearest bone of the body itself that it hangs on, or is. What swings by itself on her trunk goes along, but is no wall that an arm would lie against; but her chest is one, although some of
 * its bones swing too. What swings on an arm, as a sleeve does, is as much of the arm as what it is over. Her neck counts as trunk: collars hang on it and lie on her chest. */
static enum whose whose_bone(const struct character *her, const bool *swings, int bone)
{
    bool hangs = false;
    for (; bone >= 0; bone = her->bones[bone].parent) {
        const char *name = name_on_body(her->bones[bone].name);
        hangs = hangs || (swings[bone] && !of_chest(her->bones[bone].name));
        if (!name) continue;
        if (strstr(name, "UpperArm") || strstr(name, "Forearm") || strstr(name, "Hand") || strstr(name, "Finger")) return OF_ARM;
        if (strstr(name, "Spine") || strstr(name, "Clavicle") || strstr(name, "Neck") || strstr(name, "Pelvis")) return hangs ? HANGS_ON_TRUNK : OF_TRUNK;
        return OF_NOBODY;
    }
    return OF_NOBODY;
}

void sorted_begin(struct sorted *s, const struct character *her)
{
    *s = (struct sorted){ .her = her, .hangs_on = { -1, -1 }, .trunk = -1, .whose = room_for(her->bone_count, sizeof *s->whose), .is_chest = room_for(her->bone_count, sizeof *s->is_chest) };
    bool *swings = room_for(her->bone_count, sizeof *swings);
    for (uint32_t i = 0; i < her->cloth_count; i++) {
        const struct cloth *cloth = &her->rest.cloths[i];
        for (uint32_t n = 0; n < cloth->head->nodes; n++) if (cloth->nodes[n].bone >= 0 && cloth->nodes[n].parent >= 0) swings[cloth->nodes[n].bone] = true;
    }
    for (uint32_t i = 0; i < her->bone_count; i++) {
        s->whose[i] = (uint8_t)whose_bone(her, swings, (int)i);
        s->is_chest[i] = of_chest(her->bones[i].name);
        const int root = her->bones[i].parent;
        if (!s->is_chest[i] || root < 0 || s->is_chest[root]) continue;
        s->hangs_on[s->hangs_on[0] >= 0 && s->hangs_on[0] != root] = root;
        s->trunk = her->bones[root].parent;
    }
    free(swings);
}
void sorted_free(struct sorted *s)
{
    free(s->whose);
    free(s->is_chest);
}

static const float *weights_of(const struct part *part, uint32_t vertex) { return &part->vertices[vertex].weights.x; }
static uint32_t bone_of(const struct part *part, uint32_t vertex, int k) { return part->joints[part->vertices[vertex].joints.of[k]].bone; }

float share_whose(const struct sorted *s, const struct part *part, uint32_t vertex, enum whose whose)
{
    float sum = 0;
    for (int k = 0; k < 4; k++) if (weights_of(part, vertex)[k] > 0 && s->whose[bone_of(part, vertex, k)] == whose) sum += weights_of(part, vertex)[k];
    return fminf(sum, 1);
}
float share_of_chest(const struct sorted *s, const struct part *part, uint32_t vertex)
{
    float sum = 0;
    for (int k = 0; k < 4; k++) if (weights_of(part, vertex)[k] > 0 && s->is_chest[bone_of(part, vertex, k)]) sum += weights_of(part, vertex)[k];
    return fminf(sum, 1);
}
bool is_seen(const struct sorted *s, const struct file_patch *patch) { return patch->material < s->her->material_count && patch->count; }

/* ---- Points that go with several bones ---- */

void carried_add(struct carried *c, const struct pull *pulls, int count)
{
    if (!c->count) c->first = more_room(NULL, 0, sizeof *c->first), c->first[0] = 0;
    c->first = more_room(c->first, c->count + 1, sizeof *c->first);
    int last = c->first[c->count];
    for (int i = 0; i < count; i++) {
        c->pulls = more_room(c->pulls, last, sizeof *c->pulls);
        c->pulls[last++] = pulls[i];
    }
    c->first[++c->count] = last;
}
void carried_free(struct carried *c)
{
    free(c->first);
    free(c->pulls);
    *c = (struct carried){ 0 };
}

struct vector place_pulled(const struct matrix *seen, const struct pull *pulls, int count)
{
    float sum[3] = { 0 };
    for (int i = 0; i < count; i++) {
        const struct pull *p = &pulls[i];
        const struct matrix *m = &seen[p->bone];
        for (int r = 0; r < 3; r++) sum[r] += m->row[r][0] * p->at[0] + m->row[r][1] * p->at[1] + m->row[r][2] * p->at[2] + m->row[r][3] * p->share;
    }
    return (struct vector){ sum[0], sum[1], sum[2] };
}
void carried_place(const struct carried *c, const struct matrix *seen, float (*at)[3])
{
    for (int i = 0; i < c->count; i++) {
        const struct vector v = place_pulled(seen, &c->pulls[c->first[i]], c->first[i + 1] - c->first[i]);
        at[i][0] = v.x, at[i][1] = v.y, at[i][2] = v.z;
    }
}

int pulls_of(const struct part *part, uint32_t vertex, struct pull pulls[4])
{
    int count = 0;
    for (int k = 0; k < 4; k++) {
        const float share = weights_of(part, vertex)[k];
        if (!(share > 0)) continue;
        const struct vector at = place_from(&part->joints[part->vertices[vertex].joints.of[k]].from_mesh, part->vertices[vertex].position);
        pulls[count++] = (struct pull){ (int)bone_of(part, vertex, k), { share * at.x, share * at.y, share * at.z }, share };
    }
    return count;
}

/* ---- As a bone sees it ---- */

struct matrix undone(const struct matrix *m)
{
    const struct vector x = { m->row[0][0], m->row[1][0], m->row[2][0] }, y = { m->row[0][1], m->row[1][1], m->row[2][1] }, z = { m->row[0][2], m->row[1][2], m->row[2][2] };
    const struct vector of[3] = { cross(y, z), cross(z, x), cross(x, y) }, at = bone_place(m);
    const float size = dot(x, of[0]);
    struct matrix back;
    for (int i = 0; i < 3; i++) {
        const float by = fabsf(size) > 0 ? 1 / size : 0;
        back.row[i][0] = of[i].x * by, back.row[i][1] = of[i].y * by, back.row[i][2] = of[i].z * by, back.row[i][3] = -dot(of[i], at) * by;
    }
    return back;
}
struct matrix *seen_from(const struct character *her, const struct matrix *places, int bone)
{
    struct matrix *seen = room_for(her->bone_count, sizeof *seen);
    const struct matrix back = undone(&places[bone]);
    for (uint32_t i = 0; i < her->bone_count; i++) seen[i] = combine(&back, &places[i]);
    return seen;
}
