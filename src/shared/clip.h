/* clip.h: a clip, or a dance: for each frame, where bones go and what the face does.
 * In:     a file, read up to its tracks
 * Out:    the tracks, checked
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include "reader.h"

struct track { struct file_track head; const float *keys; };
struct clip {
    const struct file_clip *head;    /* NULL for a dance */
    uint32_t frames;
    float rate, length;              /* frames a second; seconds */
    bool goes_round, leaves_outfit;
    uint32_t track_count, borrowed;  /* so many of them, the first, are those of the default outfit; the others stand in the file */
    struct track *tracks;
};

uint32_t track_numbers(uint32_t moves);    /* how many a key has; 0 if there is no such track */

enum { CALLED_ROOM = sizeof "clip " - 1 + CLIP_NAME_ROOM };
void clip_call(char what[CALLED_ROOM], const char *name);    /* how a clip of that name is called in a sentence */

/* The next track with all its keys, wherever it leads. what: as below. */
bool track_take(struct track *track, const char *what, struct reader *r);

/* Reads so many tracks of a clip that has its frames, rate and length already. bones, shapes: how many there are to be moved.
 * what: how the clip is called in a sentence. False if there is something wrong; the reader then says why. */
bool clip_read_tracks(struct clip *clip, uint32_t count, uint32_t bones, uint32_t shapes, const char *what, struct reader *r);
extern const struct clip NOTHING_MOVES;      /* one frame in which she is as she was built */

/* Another outfit's clip that is not as long as the default outfit's holds the whole movement of that outfit, and borrows nothing. The dance and the
 * clip in which she stands may not differ so. */
bool clip_is_as_long(const struct clip *one, const struct clip *other);
void clip_free(struct clip *clip);
