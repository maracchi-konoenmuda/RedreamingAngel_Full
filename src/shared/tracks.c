/* tracks.c: the keys of a dance that is open, to be changed in place, so that whoever asks for a pose of it sees the change at once.
 * In:     a dance, and that of another outfit which borrows from it
 * Out:    the same dance with other keys. What was not changed is the same, bit by bit
 * Test:   tests/3_clear/test_clear.c */
#include "tracks.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

enum { MOST_NUMBERS = 4 };                           /* of a key of a place, a turn, a size or a shape */
struct one_key { float numbers[MOST_NUMBERS]; };
struct changed_track { struct track was, now; uint32_t which; float *keys; struct one_key *stood; };    /* stood: NULL, or its one key from before somebody changed it */

void tracks_begin(struct tracks *t, struct dance *dance, struct dance *borrows) { *t = (struct tracks){ .dance = dance, .borrows = borrows }; }

static void put_track(struct tracks *t, uint32_t which, struct track track)
{
    const float *had = t->dance->clip.tracks[which].keys;
    for (uint32_t i = 0; t->borrows && i < t->borrows->clip.borrowed; i++) {
        struct track *other = &t->borrows->clip.tracks[i];
        if (other->keys == had) { other->keys = track.keys; other->head.keys = track.head.keys; }
    }
    t->dance->clip.tracks[which] = track;
}

uint32_t track_of(const struct clip *clip, int bone, uint32_t moves)
{
    uint32_t which = clip->borrowed;
    while (which < clip->track_count && (clip->tracks[which].head.moves != moves || (int)clip->tracks[which].head.target != bone)) which++;
    return which;
}
bool tracks_has(const struct tracks *t, int bone, uint32_t moves) { return track_of(&t->dance->clip, bone, moves) < t->dance->clip.track_count; }

float *tracks_keys(struct tracks *t, int bone, uint32_t moves)
{
    struct clip *clip = &t->dance->clip;
    uint32_t which = track_of(clip, bone, moves);
    if (which == clip->track_count) return NULL;
    for (int i = 0; i < t->count; i++) if (t->changed[i].which == which) return t->changed[i].keys;
    struct track was = clip->tracks[which], now = was;
    size_t each = track_numbers(moves);
    float *keys = room_for(clip->frames, each * sizeof *keys);
    for (uint32_t f = 0; f < clip->frames; f++) memcpy(keys + f * each, was.keys + (was.head.keys == 1 ? 0 : f * each), each * sizeof *keys);
    now.keys = keys;
    now.head.keys = clip->frames;
    t->changed = more_room(t->changed, t->count, sizeof *t->changed);
    t->changed[t->count++] = (struct changed_track){ was, now, which, keys, NULL };
    put_track(t, which, now);
    return keys;
}

void tracks_note(const struct tracks *t, int first, int count, float **noted)
{
    size_t numbers = 0;
    for (int i = 0; i < t->count; i++) numbers += (size_t)count * track_numbers(t->changed[i].now.head.moves);
    free(*noted);
    float *to = *noted = room_for(numbers, sizeof *to);
    for (int i = 0; i < t->count; i++) {
        size_t each = track_numbers(t->changed[i].now.head.moves);
        memcpy(to, t->changed[i].keys + first * each, count * each * sizeof *to);
        to += count * each;
    }
}

void tracks_put_back(struct tracks *t, int first, int count, const float *noted)
{
    for (int i = 0; i < t->count; i++) {
        size_t each = track_numbers(t->changed[i].now.head.moves);
        memcpy(t->changed[i].keys + first * each, noted, count * each * sizeof *noted);
        noted += count * each;
    }
}

void tracks_stood(struct tracks *t, int bone, uint32_t moves, const float *key)
{
    float *keys = tracks_keys(t, bone, moves);
    for (int i = 0; keys && i < t->count; i++) {
        struct changed_track *c = &t->changed[i];
        if (c->keys != keys || c->was.head.keys == 1) continue;
        c->stood = room_for(1, sizeof *c->stood);
        memcpy(c->stood, key, track_numbers(moves) * sizeof *key);
        c->was.head.keys = 1;
        c->was.keys = c->stood->numbers;
    }
}

void tracks_settle(struct tracks *t)
{
    for (int i = 0; i < t->count; i++) {
        struct changed_track *c = &t->changed[i];
        size_t each = track_numbers(c->was.head.moves);
        bool stands_still = c->was.head.keys == 1 && c->which < t->dance->clip.track_count;    /* a shape may be gone */
        for (uint32_t f = 0; stands_still && f < c->now.head.keys; f++) stands_still = !memcmp(c->keys + f * each, c->was.keys, each * sizeof *c->keys);
        if (stands_still) put_track(t, c->which, c->was);
    }
}

/* ---- Shapes that come and go ---- */

static bool all_nothing(const float *keys, uint32_t count) { uint32_t f = 0; while (f < count && keys[f] == 0) f++; return f == count; }
static bool has_shape(const struct clip *clip, uint32_t shape) { return track_of(clip, (int)shape, TRACK_SHAPE) < clip->track_count; }
static bool is_own_shape(const struct clip *clip, uint32_t i) { return i >= clip->borrowed && clip->tracks[i].head.moves == TRACK_SHAPE; }

static struct track shape_that_comes(struct tracks *t, const struct track *was, int first, int last)
{
    const uint32_t frames = t->dance->clip.frames;
    float *keys = room_for(frames, sizeof *keys);
    bool as_it_was = true;
    for (int f = 0; f < (int)frames; f++) {
        float key = was->keys[was->head.keys == 1 ? 0 : f];
        if (f >= first && f <= last) keys[f] = key; else as_it_was = as_it_was && key == 0;
    }
    t->come = more_room(t->come, t->come_count, sizeof *t->come);
    t->come[t->come_count++] = keys;
    return (struct track){ { TRACK_SHAPE, was->head.target, as_it_was ? was->head.keys : frames }, keys };
}

void tracks_shapes_of(struct tracks *t, const struct clip *other, int first, int last)
{
    struct clip *clip = &t->dance->clip;
    bool same = true;
    uint32_t count = 0, shapes;
    for (uint32_t i = 0; i < other->track_count; i++) same = same && (!is_own_shape(other, i) || has_shape(clip, other->tracks[i].head.target));
    for (uint32_t i = 0; i < clip->track_count; i++) if (is_own_shape(clip, i) && !has_shape(other, clip->tracks[i].head.target)) {
        float *keys = tracks_keys(t, (int)clip->tracks[i].head.target, TRACK_SHAPE);
        for (int f = first; f <= last; f++) keys[f] = 0;
        same = false;
    }
    if (same) return;

    /* Bones as they were, then the shapes in the order of that dance, and what only this one has among them by its number. */
    struct track *now = room_for((size_t)clip->track_count + other->track_count, sizeof *now);
    for (uint32_t i = 0; i < clip->track_count; i++) if (!is_own_shape(clip, i)) now[count++] = clip->tracks[i];
    shapes = count;
    for (uint32_t i = 0; i < other->track_count; i++) {
        const uint32_t shape = other->tracks[i].head.target;
        if (is_own_shape(other, i)) now[count++] = has_shape(clip, shape) ? clip->tracks[track_of(clip, (int)shape, TRACK_SHAPE)] : shape_that_comes(t, &other->tracks[i], first, last);
    }
    for (uint32_t i = 0; i < clip->track_count; i++) {
        const struct track *only_here = &clip->tracks[i];
        if (!is_own_shape(clip, i) || has_shape(other, only_here->head.target) || all_nothing(only_here->keys, only_here->head.keys)) continue;
        uint32_t at = count++;
        for (; at > shapes && now[at - 1].head.target > only_here->head.target; at--) now[at] = now[at - 1];
        now[at] = *only_here;
    }
    free(clip->tracks);
    clip->tracks = now;
    clip->track_count = count;
    for (int i = 0; i < t->count; i++) t->changed[i].which = track_of(clip, (int)t->changed[i].was.head.target, t->changed[i].was.head.moves);
}

void tracks_end(struct tracks *t)
{
    for (int i = 0; i < t->come_count; i++) free(t->come[i]);
    free(t->come);
    for (int i = 0; i < t->count; i++) { free(t->changed[i].keys); free(t->changed[i].stood); }
    free(t->changed);
    *t = (struct tracks){ 0 };
}
