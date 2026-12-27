/* earlier.h: the readings of the earlier project, as they lie in data/2_readings.
 * In:     the folder of one of them: <dancer>-joints.npz, -mirror-joints.npz and -wide-joints.npz of each dancer, and outlines-sam2.npz
 * Out:    the same as this step has it: outlines, and a dancer's body in each of the three ways
 * Test:   tests/1_read/test_like.c */
#pragma once
#include "body.h"
#include "bytes.h"
#include "dance_text.h"
#include "work.h"

struct earlier {
    wchar_t folder[PATH_ROOM];
    wchar_t room[PATH_ROOM];                  /* a folder in which the files may be unpacked */
    wchar_t log[PATH_ROOM];
    int first;                                /* the frame of the video that it begins with; the files do not say */
    int order[MOST_DANCERS], count;           /* whose outline comes first, second and so on; nor that */
};

bool earlier_outlines(const struct earlier *e, const struct dance_text *text, struct bytes *outlines, char why[REASON_ROOM]);
bool earlier_body(const struct earlier *e, const char *dancer, enum way way, struct body *b, char why[REASON_ROOM]);
