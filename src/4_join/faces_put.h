/* faces_put.h: gives the dancers the faces of the text in some frames of the dance, and turns eyes aside where it says so.
 * In:     dances that are open; the faces; which frames
 * Out:    the same dances with other faces there; no bone is touched but such eyes
 * Test:   tests/4_join/test_faces.c */
#pragma once
#include "faces.h"
#include "tracks.h"

/* Frames of the dance, first to last. is_free: which of them may change. borrows: NULL, or the dance of her other outfit.
 * to: whatever it needs while the dance is open; end it when the dance is kept. */
struct put_faces { struct track *tracks, *other_tracks; float **keys; int shapes; bool goes_over[2]; };    /* goes_over: at the beginning, and at the end, the face around was another */
void faces_put(struct put_faces *to, const struct faces *faces, int dancer, const struct character *her, struct dance *dance, struct frames of, const bool *is_free);
void faces_put_end(struct put_faces *to);

enum aside { NOT_ASKED_ASIDE, TURNED_ASIDE, CHANGED_BY_ANOTHER };
enum aside eyes_put_aside(const struct faces *faces, const struct faces_text *text, int dancer, const struct character *her, struct tracks *t, struct frames of, const bool *is_free, int begins);
