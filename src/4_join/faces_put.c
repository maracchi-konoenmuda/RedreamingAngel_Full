/* faces_put.c: gives the dancers the faces of the text in some frames of the dance, and turns eyes aside where it says so.
 * In:     dances that are open; the faces; which frames
 * Out:    the same dances with other faces there; no bone is touched but such eyes
 * Test:   tests/4_join/test_faces.c */
#include "faces_put.h"
#include "exact.h"
#include "memory.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

enum { GOES_OVER = 20 };                                     /* frames in which a face goes over into another one around the section: as fast as the game's go */
static const double NOTHING = 1e-3;                          /* of a shape: so little of it is not seen, and a shape of which there is never more is left out */

static const struct track *shape_track(const struct clip *c, int shape)
{
    for (uint32_t i = c->borrowed; i < c->track_count; i++) if (c->tracks[i].head.moves == TRACK_SHAPE && (int)c->tracks[i].head.target == shape) return &c->tracks[i];
    return NULL;
}

/* The face around may be another, if the text was changed and only this section is made anew: then it goes over into that. frame: the one around; step: from there into these frames. */
static bool go_over(float *const *keys, const struct faces *faces, int dancer, const bool *is_free, int shapes, int frame, int step, int count, int begins)
{
    double *would_be = room_for(shapes, sizeof *would_be);
    bool differs = false;
    face_in(faces, dancer, frame + begins, would_be);
    for (int i = 0; i < shapes; i++) {
        double off = keys[i][frame] - would_be[i];
        if (fabs(off) <= NOTHING) continue;
        differs = true;
        for (int k = 1; k <= min(GOES_OVER, count); k++) if (is_free[frame + k * step]) keys[i][frame + k * step] = (float)(keys[i][frame + k * step] + off * (1 - eased((double)k / (GOES_OVER + 1))));
    }
    free(would_be);
    return differs;
}

void faces_put(struct put_faces *to, const struct faces *faces, int dancer, const struct character *her, struct dance *dance, struct frames of, const bool *is_free)
{
    struct clip *clip = &dance->clip;
    int shapes = (int)her->shape_count, frames = (int)clip->frames, begins = dance_text_frame(faces_dance(faces)->begins);
    *to = (struct put_faces){ .shapes = shapes, .keys = room_for(shapes, sizeof *to->keys) };
    for (int i = 0; i < shapes; i++) {
        const struct track *was = shape_track(clip, i);
        to->keys[i] = room_for(frames, sizeof(float));
        for (int f = 0; was && f < frames; f++) to->keys[i][f] = was->keys[was->head.keys == 1 ? 0 : f];
    }
    int f;
#pragma omp parallel
    {
        double *now = room_for(shapes, sizeof *now);
#pragma omp for
        for (f = of.first; f <= of.last; f++) {
            if (!is_free[f]) continue;
            face_in(faces, dancer, f + begins, now);
            for (int i = 0; i < shapes; i++) to->keys[i][f] = (float)now[i];
        }
        free(now);
    }
    int first = of.first, last = of.last;
    while (first <= last && !is_free[first]) first++;
    while (last >= first && !is_free[last]) last--;
    if (first > 0 && first <= last) to->goes_over[0] = go_over(to->keys, faces, dancer, is_free, shapes, first - 1, 1, last - first + 1, begins);
    if (last + 1 < frames && first <= last) to->goes_over[1] = go_over(to->keys, faces, dancer, is_free, shapes, last + 1, -1, last - first + 1, begins);

    /* Bones first, as they were, and then the shapes in order. */
    struct track *tracks = room_for((size_t)clip->track_count + shapes + 1, sizeof *tracks);
    uint32_t count = 0;
    for (uint32_t i = 0; i < clip->track_count; i++) if (clip->tracks[i].head.moves != TRACK_SHAPE) tracks[count++] = clip->tracks[i];
    for (int i = 0; i < shapes; i++) {
        double most = 0, outside = 0;
        for (int k = 0; k < frames; k++) { most = max(most, fabs(to->keys[i][k])); if (k < of.first || k > of.last) outside = max(outside, fabs(to->keys[i][k])); }
        if (most > NOTHING || outside > 0) tracks[count++] = (struct track){ { TRACK_SHAPE, (uint32_t)i, (uint32_t)frames }, to->keys[i] };
    }
    to->other_tracks = clip->tracks;
    to->tracks = tracks;
    clip->tracks = tracks;
    clip->track_count = count;
}

void faces_put_end(struct put_faces *to)
{
    for (int i = 0; i < to->shapes; i++) free(to->keys[i]);
    free(to->keys);
    free(to->other_tracks);                                  /* the new ones go with the clip */
    *to = (struct put_faces){ 0 };
}

/* ---- Eyes that look aside ---- */

/* By how much the text turns them there; always from how they were before, so that it is never laid on twice. */
enum aside eyes_put_aside(const struct faces *faces, const struct faces_text *text, int dancer, const struct character *her, struct tracks *t, struct frames of, const bool *is_free, int begins)
{
    const struct dance *before = faces_before(faces, dancer);
    enum aside done = NOT_ASKED_ASIDE;
    for (int p = 0; before && p < text->part_count; p++) for (int side = 0; side < 2; side++) {
        const struct aside_text *a = &text->parts[p].of[dancer].aside;
        int bone = -1;
        for (uint32_t i = 0; a->bones[side][0] && i < her->bone_count; i++) if (!strcmp(her->bones[i].name, a->bones[side])) bone = (int)i;
        const struct track *was = NULL;
        for (uint32_t i = 0; bone >= 0 && i < before->clip.track_count; i++) if (before->clip.tracks[i].head.moves == TRACK_TURN && (int)before->clip.tracks[i].head.target == bone) was = &before->clip.tracks[i];
        float *keys = was ? tracks_keys(t, bone, TRACK_TURN) : NULL;
        struct vec about = unit_vec(vec_of(a->about));
        for (int f = of.first; keys && f <= of.last; f++) {
            int frame = f + begins;
            double share = eased((frame - a->from) / a->comes) * (1 - eased((frame - a->to) / a->goes));
            if (share <= 0 || !is_free[f]) continue;
            const float *k = was->keys + (was->head.keys == 1 ? 0 : (size_t)f * 4);
            struct quat q = { k[0], k[1], k[2], k[3] }, to = near_to(both(turn_of(times(about, a->degrees * share / DEGREES)), unit_quat(q)), q);
            const float now[4] = { (float)to.x, (float)to.y, (float)to.z, (float)to.w };
            if (memcmp(keys + (size_t)f * 4, k, sizeof now) && memcmp(keys + (size_t)f * 4, now, sizeof now)) { done = CHANGED_BY_ANOTHER; continue; }
            memcpy(keys + (size_t)f * 4, now, sizeof now);
            if (done == NOT_ASKED_ASIDE) done = TURNED_ASIDE;
        }
    }
    return done;
}
