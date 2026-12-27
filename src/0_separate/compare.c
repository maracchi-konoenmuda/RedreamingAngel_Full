/* compare.c: compares the new files, as src/shared reads them, with the earlier one.
 * In:     an earlier file, and what src/shared reads in the new ones
 * Out:    yes, or in plain words the first thing that is not the same
 * Test:   tests/0_separate/test_separate.c */
#include "compare.h"
#include "pose.h"
#include <stdio.h>
#include <string.h>

static bool same(const void *a, const void *b, size_t count, size_t size) { return !count || !memcmp(a, b, count * size); }

static bool same_part(const struct part *a, const struct part *b)
{
    return same(a->head, b->head, 1, sizeof *a->head) && same(a->vertices, b->vertices, a->head->vertices, sizeof *a->vertices)
        && same(a->joints, b->joints, a->head->joints, sizeof *a->joints) && same(a->indices, b->indices, a->head->indices, sizeof *a->indices)
        && same(a->patches, b->patches, a->head->patches, sizeof *a->patches);
}

static bool compare_body(const struct character *a, const struct character *b, char *why)
{
    if (!same(a->name, b->name, 2, NAME_ROOM)) return refuse(why, "her name or her outfit's is not the same.");
    if (a->bone_count != b->bone_count || !same(a->bones, b->bones, a->bone_count, sizeof *a->bones)) return refuse(why, "the bones are not the same.");
    if (a->texture_count != b->texture_count) return refuse(why, "there are not as many textures.");
    for (uint32_t i = 0; i < a->texture_count; i++)
        if (a->textures[i].in_default != b->textures[i].in_default || !same(a->textures[i].head, b->textures[i].head, 1, sizeof *a->textures->head)
            || !same(a->textures[i].bytes, b->textures[i].bytes, a->textures[i].head->size, 1)) return refuse(why, "texture %u is not the same.", i);
    if (a->material_count != b->material_count || !same(a->materials, b->materials, a->material_count, sizeof *a->materials)) return refuse(why, "the materials are not the same.");
    if (a->part_count != b->part_count) return refuse(why, "there are not as many parts.");
    for (uint32_t i = 0; i < a->part_count; i++) if (!same_part(&a->parts[i], &b->parts[i])) return refuse(why, "part %u is not the same.", i);
    if (a->shape_count != b->shape_count) return refuse(why, "there are not as many face shapes.");
    for (uint32_t i = 0; i < a->shape_count; i++)
        if (!same(a->shapes[i].head, b->shapes[i].head, 1, sizeof *a->shapes->head)
            || !same(a->shapes[i].shifts, b->shapes[i].shifts, a->shapes[i].head->shifts, sizeof *a->shapes->shifts)) return refuse(why, "face shape %u is not the same.", i);
    if (a->defaults && (!same(a->bones_here, b->bones_here, a->defaults->bone_count, sizeof *a->bones_here)
                        || !same(a->shapes_here, b->shapes_here, a->defaults->shape_count, sizeof *a->shapes_here)))
        return refuse(why, "what it shares with the default outfit is not the same.");
    return true;
}

static bool same_clip(const struct clip *a, const struct clip *b)
{
    if (a->frames != b->frames || a->rate != b->rate || a->length != b->length || a->goes_round != b->goes_round || a->leaves_outfit != b->leaves_outfit
        || a->track_count != b->track_count || a->borrowed != b->borrowed) return false;
    for (uint32_t i = 0; i < a->track_count; i++)
        if (!same(&a->tracks[i].head, &b->tracks[i].head, 1, sizeof a->tracks->head)
            || !same(a->tracks[i].keys, b->tracks[i].keys, a->tracks[i].head.keys, track_numbers(a->tracks[i].head.moves) * sizeof(float))) return false;
    return true;
}

/* A clip that is named by its number has to be the same one: its number is new, its names are not. Some clips
 * share a name in the game, and differ in plain words. */
static bool names_the_same(int32_t before, const struct earlier *in, int32_t after, const struct character *now)
{
    if (before < 0 || after < 0) return before < 0 && after < 0;
    if ((uint32_t)after >= now->clip_count) return false;
    const struct file_earlier_clip *a = in->clips[before].head;
    const struct file_clip *b = now->clips[after].head;
    return same(a->name, b->name, 1, sizeof a->name) && same(a->plain, b->plain, 1, sizeof a->plain);
}

static bool compare_clips(const struct earlier *before, const struct earlier *defaults, const struct character *after, char *why)
{
    if (after->clip_count != before->count[STAYS]) return refuse(why, "there are not as many clips as should stay.");
    uint32_t number = 0;
    for (uint32_t i = 0; i < before->her.clip_count; i++) {
        if (before->clips[i].fate != STAYS) continue;
        const struct file_earlier_clip *a = before->clips[i].head;
        const struct file_clip *b = after->clips[number].head;
        if (!same(a->name, b->name, 1, sizeof a->name) || !same(a->plain, b->plain, 1, sizeof a->plain) || !same(a->group, b->group, 1, sizeof a->group)
            || a->use != b->use || !same_clip(&before->her.clips[i], &after->clips[number])) return refuse(why, "clip %s is not the same.", a->name);
        if (!names_the_same(a->then, before, b->then, after)) return refuse(why, "clip %s leads into another than before.", a->name);
        if (defaults && !names_the_same(before->her.clips_in_default[i], defaults, after->clips_in_default[number], after->defaults))
            return refuse(why, "clip %s is not that of the default outfit any more.", a->name);
        number++;
    }
    return true;
}

static bool same_state(const struct file_state *a, const struct earlier *before, const struct file_state *b, const struct character *after)
{
    struct file_state renumbered = *a;
    renumbered.clip = b->clip;
    return same(&renumbered, b, 1, sizeof *b) && names_the_same((int32_t)a->clip, before, (int32_t)b->clip, after)
        && same(a + 1, b + 1, rest_state_size(a) - sizeof *a, 1);
}

static bool same_move(const struct file_move *a, const struct rest *before, const struct file_move *b, const struct rest *after)
{
    struct file_move renumbered = *a;
    renumbered.from = b->from;
    renumbered.to = b->to;
    return same(&renumbered, b, 1, sizeof *b) && b->from < after->state_count && b->to < after->state_count
        && !strcmp(before->states[a->from]->name, after->states[b->from]->name) && !strcmp(before->states[a->to]->name, after->states[b->to]->name);
}

static bool compare_rest(const struct earlier *before, const struct character *after, const struct rest *b, char *why)
{
    const struct rest *a = &before->rest;
    if (!same(a->swing, b->swing, 1, sizeof *a->swing) || a->cloths_size != b->cloths_size || !same(a->cloths, b->cloths, a->cloths_size, 1)
        || !same(a->looking, b->looking, 1, sizeof *a->looking) || !same(a->steps, b->steps, 1, sizeof *a->steps)) return refuse(why, "how she swings, looks and steps is not the same.");
    uint32_t number = 0;
    for (uint32_t i = 0; i < a->state_count; i++) {
        if (before->states[i] < 0) continue;
        if (number >= b->state_count || !same_state(a->states[i], before, b->states[number], after)) return refuse(why, "state %s is not the same.", a->states[i]->name);
        number++;
    }
    if (number != b->state_count) return refuse(why, "there are more states than should stay.");
    number = 0;
    for (uint32_t i = 0; i < a->move_count; i++) {
        if (!earlier_move_stays(before, &a->moves[i])) continue;
        if (number >= b->move_count || !same_move(&a->moves[i], a, &b->moves[number], b)) return refuse(why, "move %u from state to state is not the same.", i);
        number++;
    }
    return number == b->move_count || refuse(why, "there are more moves than should stay.");
}

bool compare_character(const struct earlier *before, const struct earlier *defaults, const struct character *after, char why[REASON_ROOM])
{
    struct rest rest = { 0 };
    struct reader r = { after->rest, after->rest_size, why };
    bool right = compare_body(&before->her, after, why) && compare_clips(before, defaults, after, why)
              && rest_read(&rest, after->cloth_count, false, &r) && compare_rest(before, after, &rest, why);
    rest_free(&rest);
    return right;
}

bool compare_dance(const struct earlier *before, const struct character *her, const struct dance *after, char why[REASON_ROOM])
{
    const struct clip *dance = &before->her.clips[before->dance];
    if (!same_clip(dance, &after->clip)) return refuse(why, "the dance has not the same keys.");
    struct pose a = { 0 }, b = { 0 };
    if (!pose_create(&before->her, &a) || !pose_create(her, &b)) { pose_free(&a); return refuse(why, "there is no memory for a pose."); }
    uint32_t frame = 0;
    for (; frame < dance->frames; frame++) {
        double at = frame / (double)dance->rate;
        const struct vector mark = { 0 };
        pose_take(&before->her, dance, at, &a);
        pose_take(her, &after->clip, at, &b);
        pose_place(&before->her, mark, &a);
        pose_place(her, mark, &b);
        if (!same(a.places, b.places, her->bone_count, sizeof *a.places) || !same(a.shapes, b.shapes, her->shape_count, sizeof *a.shapes)) break;
    }
    pose_free(&a);
    pose_free(&b);
    return frame == dance->frames || refuse(why, "in frame %u of the dance she is not as she was.", frame);
}
