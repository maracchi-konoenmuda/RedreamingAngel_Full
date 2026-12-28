/* clip.c: reads the tracks of a clip or a dance, and checks that they move only what is there.
 * In:     a file, read up to its tracks
 * Out:    the tracks, checked
 * Test:   tests/5_play/test_dance.c */
#include "clip.h"
#include <stdio.h>
#include <stdlib.h>

const struct clip NOTHING_MOVES = { .rate = 1, .length = 1 };

_Static_assert(sizeof(struct file_clip) == 288 && sizeof(struct file_dance) == 24 && sizeof(struct file_track) == 12, "as in the file");

uint32_t track_numbers(uint32_t moves)
{
    /* place, turn, size, shape; way, turn as a whole; and what nothing here has a use for: blink, seen, camera */
    static const uint8_t NUMBERS[TRACKS_KNOWN] = { 3, 4, 3, 1, 3, 4, 1, 1, 9 };
    return moves < TRACKS_KNOWN ? NUMBERS[moves] : 0;
}

void clip_call(char what[CALLED_ROOM], const char *name) { sprintf_s(what, CALLED_ROOM, "clip %s", name); }

bool track_take(struct track *track, const char *what, struct reader *r)
{
    const struct file_track *head = take(r, 1, sizeof *head, what);
    if (!head) return false;
    uint32_t numbers = track_numbers(head->moves);
    if (!numbers) return refuse(r->why, "%s moves something that is not known.", what);
    *track = (struct track){ *head, take(r, head->keys, numbers * sizeof *track->keys, what) };
    return track->keys != NULL;
}

static bool can_be_used(const struct track *track, uint32_t frames, uint32_t bones, uint32_t shapes, const char *what, char *why)
{
    if (track->head.moves >= TRACKS_USED) return true;    /* what it means is not known here */
    if (track->head.target >= (track->head.moves == TRACK_SHAPE ? shapes : bones)) return refuse(why, "%s moves what is not there.", what);
    if (track->head.keys != 1 && track->head.keys != frames) return refuse(why, "%s has not a key for each of its frames.", what);
    return true;
}

bool clip_read_tracks(struct clip *clip, uint32_t count, uint32_t bones, uint32_t shapes, const char *what, struct reader *r)
{
    if (!clip->frames || !(clip->rate > 0) || !(clip->length > 0) || count > r->left / sizeof(struct file_track)) return refuse(r->why, "%s makes no sense.", what);
    if (!(clip->tracks = calloc((size_t)count + 1, sizeof *clip->tracks))) return refuse(r->why, "there is no memory for it.");
    for (; clip->track_count < count; clip->track_count++) {
        struct track *track = &clip->tracks[clip->track_count];
        if (!track_take(track, what, r) || !can_be_used(track, clip->frames, bones, shapes, what, r->why)) return false;
    }
    return true;
}

bool clip_is_as_long(const struct clip *a, const struct clip *b) { return a->frames == b->frames && a->rate == b->rate && a->length == b->length; }

void clip_free(struct clip *clip)
{
    free(clip->tracks);
    *clip = (struct clip){ 0 };
}
