/* hall_set.h: the hall as numbers: the set, what it is made of, its lamps, and who stands in it.
 * In:     the stage's files, and the picture on the big screen
 * Out:    lists that hall_draw.c hands to the graphics card, or in plain words why the stage cannot be shown
 * Test:   tests/5_play/test_hall_files.c */
#pragma once
#include "hall_list.h"
#include "hall_layout.h"
#include "reason.h"
#include <windows.h>

#define HALL_FOLDER L"16_stage"            /* in the folder of the private files */

struct hall_texture {
    wchar_t name[MAX_PATH];                /* as seen from the folder of the private files */
    bool colors;                           /* its numbers are colors, and not measures as bumps are */
    unsigned char *pixels;                 /* four bytes each, and all smaller sizes one after another */
    UINT wide, high, sizes;
};
struct hall_set {
    struct hall_list textures, vertices, corners, materials_of, materials, lamps, reach, people;    /* of struct hall_texture, hall_vertex, uint, uint, hall_material, hall_lamp, uint (hall_reach.h) and hall_person */
    uint first_triangles[HALL_KINDS], triangles[HALL_KINDS];
};

/* big_screen: as seen from the folder of the private files; NULL for the game's own pattern. */
bool hall_set_read(struct hall_set *set, const wchar_t *data, const wchar_t *big_screen, char why[REASON_ROOM]);
void hall_set_free(struct hall_set *set);
