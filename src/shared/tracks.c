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

static uint32_t find_track(const struct clip *clip, int bone, uint32_t moves)    /* as many as there are if it has none of its own */
{
    uint32_t which = clip->borrowed;
    while (which < clip->track_count && (clip->tracks[which].head.moves != moves || (int)clip->tracks[which].head.target != bone)) which++;
    return which;
}
bool tracks_has(const struct tracks *t, int bone, uint32_t moves) { return find_track(&t->dance->clip, bone, moves) < t->dance->clip.track_count; }

float *tracks_keys(struct tracks *t, int bone, uint32_t moves)
{
    struct clip *clip = &t->dance->clip;
    uint32_t which = find_track(clip, bone, moves);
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
        bool stands_still = c->was.head.keys == 1;
        for (uint32_t f = 0; stands_still && f < c->now.head.keys; f++) stands_still = !memcmp(c->keys + f * each, c->was.keys, each * sizeof *c->keys);
        if (stands_still) put_track(t, c->which, c->was);
    }
}

void tracks_end(struct tracks *t)
{
    for (int i = 0; i < t->count; i++) { free(t->changed[i].keys); free(t->changed[i].stood); }
    free(t->changed);
    *t = (struct tracks){ 0 };
}
