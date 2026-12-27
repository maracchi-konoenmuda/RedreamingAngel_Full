/* over.h: a reading laid over the video, to be looked at before anybody wears it.
 * In:     the readings and outlines of a stretch, the video and the song
 * Out:    a video of that stretch: each dancer's outline and joints in her color; pale, and with a red mark over her, where the reading is in doubt
 * Test:   tests/1_read/test_read.c */
#pragma once
#include "people.h"
#include "reading.h"

struct over {
    const struct outlines *outlines;
    const struct reading *readings;                 /* one of each dancer, in the order of the outlines */
    const wchar_t *video, *song, *into, *log;       /* into: the new file, written over one of that name */
};
bool over_make(const struct over *o, char why[REASON_ROOM]);
