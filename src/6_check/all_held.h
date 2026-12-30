/* all_held.h: one of the three held against her dancer in all frames of a stretch, for the checks that compare them.
 * In:     the scene, and a stretch that goes by readings of the rehearsal video
 * Out:    frame by frame both as held_against.h has them, and whether the dancer is seen; and what is wrong of it, told to found
 * Test:   tests/6_check/test_place.c */
#pragma once
#include "held_against.h"
#include "stretches.h"

struct all_held { struct held *at; bool *there; float *much; int count; };    /* there: whether the dancer is seen in that frame; much: room for what is measured */

/* False if she cannot be compared anywhere in it; that is told then. */
bool all_held_take(const struct scene *s, const struct stretch *t, const struct measured *m, int outfit, int dancer, struct found *found, struct all_held *all);
void all_held_free(struct all_held *all);
/* Whether the foot of a dancer who is there is planted. */
bool all_held_planted(const struct stretch *t, const struct all_held *all, int i, int side);

/* The angle at the middle one of three joints, degrees, frame by frame, of both and evened alike. In space; or flat, as the picture has them: that is seen better than depth, and what nobody sees from
 * the front is no fault. shown: where it can be told, so flat only where the picture shows all three. */
struct bent { int from, at, to; };
void all_held_bends(const struct all_held *all, const struct stretch *goes, struct bent joints, bool flat, double *hers, double *theirs, bool *shown);    /* goes: as below */

/* Makes a row whole before it is evened or the frames around are looked at. each: so many numbers for each frame. Where there is no reading it stays as it is beside that. goes: the stretch, if it is only
 * asked how the row changes, else NULL: two readings do not agree to the centimetre, so from the one to the other it then goes on as it went. */
void all_held_whole(const struct all_held *all, const struct stretch *goes, int each, double *row);

typedef void (*says)(const void *of, int at, char what[WHO_ROOM]);
/* Says in how many frames of the section the dancer is there and this part of theirs is not shown. */
void all_held_hidden(const struct scene *s, const struct stretch *t, const struct all_held *all, const bool *shown, struct found *found, int outfit, const char *who);
/* What is beyond the limit for so many frames or more; words are given all. */
void all_held_tell(const struct stretch *t, const struct all_held *all, struct found *found, int least, int outfit, const char *who, says words);
