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

struct between { const float *a, *b; float share; };    /* two keys, and how far from the one to the other */
static struct between keys_at(const struct track *track, double frame)
{
    uint32_t numbers = track_numbers(track->head.moves), last = track->head.keys - 1;
    uint32_t before = frame < last ? (uint32_t)frame : last, after = before < last ? before + 1 : last;
    return (struct between){ &track->keys[(size_t)before * numbers], &track->keys[(size_t)after * numbers], before < last ? (float)(frame - before) : 0 };
}

static void take_track(const struct track *track, double frame, struct pose *pose)
{
    if (track->head.moves >= TRACKS_OF_POSE) return;
    uint32_t target = track->head.target;
    struct between k = keys_at(track, frame);
    const float *a = k.a, *b = k.b, share = k.share;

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

uint32_t pose_hips(const struct character *c)
{
    uint32_t i = 1;
    while (i + 1 < c->bone_count && c->bones[i].parent != 0) i++;
    return i;
}

struct spot clip_went(const struct clip *clip, double seconds)
{
    struct spot spot = { 0 };
    double frame = fmin(fmax(seconds, 0), clip->length) * clip->rate;
    for (uint32_t i = 0; i < clip->track_count; i++) {
        const struct track *track = &clip->tracks[i];
        if (track->head.moves != TRACK_WAY && track->head.moves != TRACK_WAY_TURN) continue;
        struct between k = keys_at(track, frame);
        if (track->head.moves == TRACK_WAY) { spot.x = mix(k.a[0], k.b[0], k.share); spot.z = mix(k.a[2], k.b[2], k.share); }
        else spot.turn = turned_by(mix_turns((struct turn){ k.a[0], k.a[1], k.a[2], k.a[3] }, (struct turn){ k.b[0], k.b[1], k.b[2], k.b[3] }, k.share));
    }
    return spot;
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

static struct matrix stage_at(struct spot spot)
{
    const struct placement there = { { spot.x, 0, spot.z }, turn_round_up(spot.turn), { 1, 1, 1 } };
    return matrix_of(&there);
}

void pose_place(const struct character *c, struct spot spot, struct pose *pose)
{
    const struct matrix stage = stage_at(spot);
    for (uint32_t i = 0; i < c->bone_count; i++) {
        int32_t parent = c->bones[i].parent;
        struct matrix own = matrix_of(&pose->placed[i]);
        pose->places[i] = combine(parent < 0 ? &stage : &pose->places[parent], &own);
    }
}

void pose_place_moved(const struct character *c, struct spot spot, uint32_t first, bool *moved, struct pose *pose)
{
    const struct matrix stage = stage_at(spot);
    for (uint32_t i = first; i < c->bone_count; i++) {
        int32_t parent = c->bones[i].parent;
        moved[i] |= parent >= 0 && moved[parent];
        if (!moved[i]) continue;
        struct matrix own = matrix_of(&pose->placed[i]);
        pose->places[i] = combine(parent < 0 ? &stage : &pose->places[parent], &own);
    }
}

struct turn pose_turned_on_stage(const struct character *c, struct spot spot, const struct pose *pose, int32_t bone)
{
    struct turn t = { .w = 1 };
    for (; bone >= 0; bone = c->bones[bone].parent) t = combine_turns(pose->placed[bone].turn, t);
    return combine_turns(turn_round_up(spot.turn), t);
}
