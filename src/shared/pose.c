/* pose.c: takes a character's pose from a clip, and works out where her bones are.
 * In:     a character, one of her clips or her dance, and a moment of it
 * Out:    the place of each bone, and how much there is of each face shape
 * Test:   tests/5_play/test_dance.c */
#include "pose.h"
#include <stdlib.h>
#include <string.h>

bool pose_create(const struct character *c, struct pose *pose)
{
    *pose = (struct pose){
        .placed = calloc(c->bone_count, sizeof *pose->placed),
        .places = calloc(c->bone_count, sizeof *pose->places),
        .shapes = calloc((size_t)c->shape_count + 1, sizeof *pose->shapes),
    };
    if (pose->placed && pose->places && pose->shapes) return true;
    pose_free(pose);
    return false;
}

void pose_free(struct pose *pose)
{
    free(pose->placed);
    free(pose->places);
    free(pose->shapes);
    *pose = (struct pose){ 0 };
}

static void take_track(const struct track *track, double frame, struct pose *pose)
{
    if (track->head.moves >= TRACKS_USED) return;
    uint32_t target = track->head.target, numbers = track_numbers(track->head.moves), last = track->head.keys - 1;
    uint32_t before = frame < last ? (uint32_t)frame : last, after = before < last ? before + 1 : last;
    float share = before < last ? (float)(frame - before) : 0;
    const float *a = &track->keys[(size_t)before * numbers], *b = &track->keys[(size_t)after * numbers];

    switch (track->head.moves) {
    case TRACK_POSITION:
        pose->placed[target].position = mix_vectors((struct vector){ a[0], a[1], a[2] }, (struct vector){ b[0], b[1], b[2] }, share);
        break;
    case TRACK_TURN:
        pose->placed[target].turn = mix_turns((struct turn){ a[0], a[1], a[2], a[3] }, (struct turn){ b[0], b[1], b[2], b[3] }, share);
        break;
    case TRACK_SCALE:
        pose->placed[target].scale = mix_vectors((struct vector){ a[0], a[1], a[2] }, (struct vector){ b[0], b[1], b[2] }, share);
        break;
    case TRACK_SHAPE:    /* some keys go beyond 0 and 1, to no effect in the game */
        pose->shapes[target] = fminf(fmaxf(mix(a[0], b[0], share), 0), 1);
        break;
    }
}

void pose_take(const struct character *c, const struct clip *clip, double seconds, struct pose *pose)
{
    for (uint32_t i = 0; i < c->bone_count; i++) pose->placed[i] = c->bones[i].built;
    memset(pose->shapes, 0, c->shape_count * sizeof *pose->shapes);
    double inside = clip->goes_round ? fmod(seconds, clip->length) : fmin(seconds, clip->length);
    for (uint32_t i = 0; i < clip->track_count; i++) take_track(&clip->tracks[i], fmax(inside, 0) * clip->rate, pose);
}

void pose_mix(const struct character *c, struct pose *pose, const struct pose *to, float share)
{
    for (uint32_t i = 0; i < c->bone_count; i++) {
        struct placement *a = &pose->placed[i];
        const struct placement *b = &to->placed[i];
        *a = (struct placement){ mix_vectors(a->position, b->position, share), mix_turns(a->turn, b->turn, share), mix_vectors(a->scale, b->scale, share) };
    }
    for (uint32_t i = 0; i < c->shape_count; i++) pose->shapes[i] = mix(pose->shapes[i], to->shapes[i], share);
}

void pose_place(const struct character *c, struct vector mark, struct pose *pose)
{
    const struct matrix stage = { { { 1, 0, 0, mark.x }, { 0, 1, 0, mark.y }, { 0, 0, 1, mark.z } } };
    for (uint32_t i = 0; i < c->bone_count; i++) {
        int32_t parent = c->bones[i].parent;
        struct matrix own = matrix_of(&pose->placed[i]);
        pose->places[i] = combine(parent < 0 ? &stage : &pose->places[parent], &own);
    }
}
