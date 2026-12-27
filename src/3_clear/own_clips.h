/* own_clips.h: how the bones of a dancer's chest go in the clips that the game's animators made for her, those of combat among them. They lie in her file of the
 *              earlier project; the files of the review room have combat taken out of them, and in what is left her chest goes only half as far.
 * In:     her file of the earlier project in the default outfit, and in the other one
 * Out:    the keys of these bones, clip by clip
 * Test:   tests/3_clear/test_chest.c */
#pragma once
#include "bone_name.h"
#include "character.h"

enum { CHEST_BONES = 4 };                    /* on each side; the first turns, and the others go with it */
enum chest_moves { CHEST_PLACE, CHEST_TURN, CHEST_MOVES };

struct chest_keys { const float *keys; uint32_t count; };    /* NULL: the clip does not move it so. count: 1, or as many as there are frames */
struct chest_clip { uint32_t frames; struct chest_keys of[SIDES][CHEST_BONES][CHEST_MOVES]; };
struct own_clips { struct character her; int count; struct chest_clip *clips; };    /* one for each of her clips, whatever it holds */

int chest_bone(const struct character *her, int side, int which);    /* -1 if she has none */
/* defaults: NULL, or those of her default outfit if this is another: they have to stay open as long. */
bool own_clips_open(const wchar_t *path, const struct own_clips *defaults, struct own_clips *own, char why[REASON_ROOM]);
void own_clips_close(struct own_clips *own);
