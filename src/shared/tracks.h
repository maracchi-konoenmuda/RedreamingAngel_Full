/* tracks.h: the keys of a dance that is open, to be changed in place, so that whoever asks for a pose of it sees the change at once.
 * In:     a dance, and that of another outfit which borrows from it
 * Out:    the same dance with other keys. What was not changed is the same, bit by bit
 * Test:   tests/3_clear/test_clear.c */
#pragma once
#include "dance_file.h"

struct tracks { struct dance *dance, *borrows; int count, come_count; struct changed_track *changed; float **come; };    /* borrows: NULL, or the dance of the other outfit; come: the keys of shapes that came back */

uint32_t track_of(const struct clip *clip, int bone, uint32_t moves);    /* which of its own tracks moves that bone so; as many as there are if none does */
void tracks_begin(struct tracks *t, struct dance *dance, struct dance *borrows);
bool tracks_has(const struct tracks *t, int bone, uint32_t moves);    /* whether this dance itself moves that bone so, and does not borrow it */
/* The keys of what moves that bone so, one for each frame; NULL if this dance has nothing for it, or borrows it. Not to be asked for by two cores at once. */
float *tracks_keys(struct tracks *t, int bone, uint32_t moves);
/* How all keys that were asked for are in some frames, so that they can be put back. */
void tracks_note(const struct tracks *t, int first, int count, float **noted);    /* noted: NULL at first; to be freed at the end */
void tracks_put_back(struct tracks *t, int first, int count, const float *noted);
/* What stood still and still does has one key again. After that the keys are not to be changed any more. */
void tracks_stood(struct tracks *t, int bone, uint32_t moves, const float *key);    /* so that a bone that stood still before somebody changed it has one key again, if it now stands so all the time */
void tracks_settle(struct tracks *t);
/* A face may have come to have other shapes, or to have lost some. Now it has those of another dance of hers in some frames: one that is there but not in that dance is nothing
 * there, and goes if it is nothing anywhere; one that only that dance has comes back with what it was in these frames. */
void tracks_shapes_of(struct tracks *t, const struct clip *other, int first, int last);
void tracks_end(struct tracks *t);               /* before the dances are closed */
