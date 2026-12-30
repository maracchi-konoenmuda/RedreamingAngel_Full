/* hall_rig.h: where the game has the lamps and speakers of its stage.
 * In:     rig.json
 * Out:    both in the dance's axes, from the dance floor up, or in plain words what is wrong in the file
 * Test:   tests/5_play/test_hall_files.c */
#pragma once
#include "hall_layout.h"
#include "reason.h"

#define GAME_FLOOR 3.31f                   /* m; so high the dance floor lies in the game's own files. All that comes out of them goes down by it */

struct rig_lamp {
    float3 at, way;                        /* way: 1 long */
    float3 color;
    float intensity, opens;                /* degrees */
    bool to_all_sides;                     /* a point, and no spot */
    bool behind;                           /* lights the background */
};
enum { MOST_RIG_LAMPS = 128, MOST_SPEAKERS = 32 };    /* the game has 38 and 14 */
struct hall_rig {
    int lamp_count, speaker_count;
    struct rig_lamp lamps[MOST_RIG_LAMPS];
    struct matrix speakers[MOST_SPEAKERS];    /* from the speaker's own part, as hall_part.c turned it, into the hall */
};

bool hall_rig_read(const wchar_t *folder, const char *name, struct hall_rig *rig, char why[REASON_ROOM]);
