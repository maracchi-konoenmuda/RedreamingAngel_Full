/* outfit.c: puts another outfit's file together with that of the default outfit, with which it shares most.
 * In:     what the file says it shares, and its clips
 * Out:    which of its things are the default outfit's; clips that move what is shared and what is its own
 * Test:   tests/5_play/test_outfits.c */
#include "character_inside.h"
#include <stdlib.h>
#include <string.h>

/* Fills in where each of the default outfit's things is in this one, or -1. */
static bool turn_round(const int32_t *in_default, uint32_t count, uint32_t default_count, int32_t *in_outfit, char *why)
{
    for (uint32_t i = 0; i < default_count; i++) in_outfit[i] = -1;
    for (uint32_t i = 0; i < count; i++) {
        int32_t there = in_default[i];
        if (there == -1) continue;
        if (there < 0 || (uint32_t)there >= default_count || in_outfit[there] != -1)
            return refuse(why, "it shares something with the default outfit that is not there.");
        in_outfit[there] = (int32_t)i;
    }
    return true;
}

bool outfit_read_shared(const struct character *c, struct reader *r)
{
    static int32_t bones[MOST_THINGS], textures[MOST_THINGS], shapes[MOST_THINGS], clips[MOST_THINGS];
    const struct character *d = r->defaults;
    struct shared *s = &r->shared;
    if (!(s->bones = take(r, c->bone_count, sizeof *s->bones, "what it shares"))
        || !(s->textures = take(r, c->texture_count, sizeof *s->textures, "what it shares"))
        || !(s->shapes = take(r, c->shape_count, sizeof *s->shapes, "what it shares"))
        || !(s->clips = take(r, c->clip_count, sizeof *s->clips, "what it shares"))) return false;
    s->bones_here = bones;
    s->shapes_here = shapes;
    return turn_round(s->bones, c->bone_count, d->bone_count, bones, r->why)
        && turn_round(s->textures, c->texture_count, d->texture_count, textures, r->why)
        && turn_round(s->shapes, c->shape_count, d->shape_count, shapes, r->why)
        && turn_round(s->clips, c->clip_count, d->clip_count, clips, r->why);
}

struct clip *outfit_wants(struct character *c, uint32_t clip, const struct reader *r)
{
    int32_t like = r->shared.clips[clip];
    return like == (int32_t)r->defaults->stands.number ? &c->stands : like == (int32_t)r->defaults->dances.number ? &c->dances : NULL;
}

/* The default outfit's tracks, as far as this one has what they move, and after them its own. */
bool outfit_join_clip(const struct character *c, struct clip *own, struct reader *r)
{
    const struct clip *defaults = own == &c->stands ? &r->defaults->stands : &r->defaults->dances;
    const struct file_clip *a = own->head, *b = defaults->head;
    if (strcmp(a->name, b->name) || a->use != b->use || a->goes_round != b->goes_round)
        return refuse(r->why, "clip %s is not that of the default outfit.", a->name);
    if (a->frames != b->frames || a->rate != b->rate || a->length != b->length)
        return refuse(r->why, "clip %s is not as long as that of the default outfit.", a->name);
    struct track *all = calloc((size_t)own->track_count + defaults->track_count + 1, sizeof *all);
    if (!all) return refuse(r->why, "there is no memory for it.");
    uint32_t count = 0;
    for (uint32_t i = 0; i < defaults->track_count; i++) {
        struct track track = defaults->tracks[i];
        int32_t target = (track.head.moves == TRACK_SHAPE ? r->shared.shapes_here : r->shared.bones_here)[track.head.target];
        if (target < 0) continue;
        track.head.target = (uint32_t)target;
        all[count++] = track;
    }
    if (own->track_count) memcpy(all + count, own->tracks, own->track_count * sizeof *all);
    free(own->tracks);
    own->tracks = all;
    own->track_count += count;
    return true;
}
