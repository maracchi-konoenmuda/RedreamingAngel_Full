/* hips.h: where the hips of a dancer are, as they were read, evened out: the way of sight and how far away each by itself, and calm while both feet stand.
 * In:     a reading of a dancer, picture by picture; the studio's camera; frames in which nobody can see them
 * Out:    where the hips are from the camera, in m
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "dance_text.h"
#include "exact.h"
#include "seen.h"

int hips_first_frame(const struct seen *s);          /* of the timeline: that of the reading's first picture */
/* hips: which joint they are; lost: frames of the timeline; to: one for each picture. */
void hips_take(const struct seen *s, const struct studio *studio, int hips, const struct frames *lost, int lost_count, struct vec *to);
