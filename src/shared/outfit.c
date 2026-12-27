/* outfit.c: puts another outfit together with that of the default outfit, with which it shares most.
 * In:     what the file says it shares, and its clips
 * Out:    which of its things are the default outfit's; clips that move what is shared and what is its own
 * Test:   tests/5_play/test_outfits.c */
#include "character_inside.h"
#include <stdlib.h>
#include <string.h>

/* Where each of the default outfit's things is in this one, or -1. NULL if the list is wrong, or there is no memory for it. */
static int32_t *turn_round(const int32_t *in_default, uint32_t count, uint32_t default_count, char *why)
{
    int32_t *in_outfit = malloc(((size_t)default_count + 1) * sizeof *in_outfit);
    if (!in_outfit) { refuse(why, "there is no memory for it."); return NULL; }
    for (uint32_t i = 0; i < default_count; i++) in_outfit[i] = -1;
    for (uint32_t i = 0; i < count; i++) {
        int32_t there = in_default[i];
        if (there == -1) continue;
        if (there < 0 || (uint32_t)there >= default_count || in_outfit[there] != -1) {
            refuse(why, "it shares something with the default outfit that is not there.");
            free(in_outfit);
            return NULL;
        }
        in_outfit[there] = (int32_t)i;
    }
    return in_outfit;
}

static bool is_right(const int32_t *in_default, uint32_t count, uint32_t default_count, char *why)
{
    int32_t *in_outfit = turn_round(in_default, count, default_count, why);
    bool right = in_outfit != NULL;
    free(in_outfit);
    return right;
}

bool outfit_read_shared(struct character *c, struct reader *r)
{
    static const char WHAT[] = "what it shares";
    const struct character *d = c->defaults;
    if (!(c->bones_in_default = take(r, c->bone_count, sizeof(int32_t), WHAT)) || !(c->textures_in_default = take(r, c->texture_count, sizeof(int32_t), WHAT))
        || !(c->shapes_in_default = take(r, c->shape_count, sizeof(int32_t), WHAT)) || !(c->clips_in_default = take(r, c->clip_count, sizeof(int32_t), WHAT))) return false;
    return (c->bones_here = turn_round(c->bones_in_default, c->bone_count, d->bone_count, r->why)) != NULL
        && (c->shapes_here = turn_round(c->shapes_in_default, c->shape_count, d->shape_count, r->why)) != NULL
        && is_right(c->textures_in_default, c->texture_count, d->texture_count, r->why) && is_right(c->clips_in_default, c->clip_count, d->clip_count, r->why);
}

bool outfit_join_clip(const struct character *c, struct clip *own, const struct clip *in_default, const char *what, char *why)
{
    if (!clip_is_as_long(own, in_default)) return refuse(why, "%s is not as long as that of the default outfit.", what);
    struct track *all = calloc((size_t)own->track_count + in_default->track_count + 1, sizeof *all);
    if (!all) return refuse(why, "there is no memory for it.");
    uint32_t count = 0;
    for (uint32_t i = 0; i < in_default->track_count; i++) {
        struct track track = in_default->tracks[i];
        if (track.head.moves >= TRACKS_USED) continue;    /* what it moves cannot be told */
        int32_t target = (track.head.moves == TRACK_SHAPE ? c->shapes_here : c->bones_here)[track.head.target];
        if (target < 0) continue;
        track.head.target = (uint32_t)target;
        all[count++] = track;
    }
    if (own->track_count) memcpy(all + count, own->tracks, own->track_count * sizeof *all);
    free(own->tracks);
    own->tracks = all;
    own->borrowed = count;
    own->track_count += count;
    return true;
}
