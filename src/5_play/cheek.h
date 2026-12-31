/* cheek.h: draws a face as a cheek gives way to the tip of an index finger, her own left or right one.
 * In:     a character, where her bones are now, and the points of the part her face is in, with what the face does already in them
 * Out:    these points, moved so that the skin lies round the finger; how deep the finger is
 * Test:   tests/5_play/test_cheek.c */
#pragma once
#include "bone_name.h"
#include "character.h"

struct cheek { int head, tips[SIDES]; float reach[SIDES]; };    /* head: the joint of the part that her head moves; tips: bones, or -1; reach: m, how far a finger goes on beyond its last joint */

bool cheek_find(const struct character *her, uint32_t part, struct cheek *cheek);    /* false if that part has no face, or she has no such fingers */
void cheek_lay(const struct character *her, uint32_t part, const struct cheek *cheek, const struct matrix *places, struct vertex *vertices, float deep[SIDES]);    /* deep: m, 0 if it does not touch */
