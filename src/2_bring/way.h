/* way.h: the way of a body from one movement into another and back: softly, and with no foot that slides where it stands.
 * In:     how one dancer goes in some frames in both movements; how much of the other is there in each of them
 * Out:    how she goes: wholly as in the other movement where all of it is there
 * Test:   tests/2_bring/test_bring.c */
#pragma once
#include "feet.h"

enum { SHORTEST_WAY = 4 };           /* frames; a shorter one would be a jump whatever lies at its ends */

struct way { int count, comes, goes; double *share; };    /* the first of these frames and the last are the last that stay as they were; in so many of them it comes, and goes; share: of each, how much of the other movement is there */
void way_begin(struct way *w, int count, int comes, int goes);
void way_end(struct way *w);

struct way_told { int steps; double short_by; };          /* how many steps of its own a foot takes to go over; m by which a leg is too short somewhere */

/* was, to: both movements, frame by frame; bones that do not go over are the same in both. goes: begun as a copy of was. */
void way_lead(const struct way *w, const struct body *her, const struct small_bones *small_ones, const struct danced *was, const struct danced *to, struct danced *goes, struct way_told told[SIDES]);
