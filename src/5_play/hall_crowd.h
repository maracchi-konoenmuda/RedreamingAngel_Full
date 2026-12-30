/* hall_crowd.h: moves the crowd to the song's beat: calm, arms and light sticks go from side to side; in the bars that the dance's text names, everyone jumps.
 * In:     who stands where, the dance's text, and the moment of the song
 * Out:    where each body, arm and light stick is at that moment, whatever was before
 * Test:   tests/5_play/test_crowd.c */
#pragma once
#include "dance_text.h"
#include "gpu_rays.h"
#include "hall_people.h"

struct hall_beat {
    float beats;                           /* since bar 1 began */
    float jumps;                           /* 0: they are calm; 1: they jump as high as they do */
};
struct hall_beat hall_beat_at(const struct dance_text *text, double at);    /* s of the song */

enum { STAND_FOR_EACH = 3 };               /* body, arm, light stick */
/* shapes: of each kind. to: room for STAND_FOR_EACH of each of the people. */
void hall_crowd_put(const struct hall_list *people, struct hall_beat beat, ID3D12Resource *const shapes[HALL_KINDS], struct gpu_standing *to);
