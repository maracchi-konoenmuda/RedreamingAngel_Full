/* in_chest.c: how deep an arm is still in a dancer's chest once that has given way as far as it can, in every frame of her dance.
 * In:     a dancer in one outfit with her dance
 * Out:    of each frame how deep, by which bone and of which arm
 * Test:   tests/6_check/test_check_chest.c
 *
 * The review room draws her as src/shared/soft_chest.c has her give way, and that says what is left of an arm in what is drawn. It is always asked for the whole dance: how she gives way is evened over time. */
#include "in_chest.h"
#include "memory.h"
#include "soft_chest.h"
#include <stdlib.h>
#include <string.h>

/* Which arm a bone of hers is of, or hangs on. The name is one out of her file. */
static int side_of(const struct body *b, const char *name)
{
    const struct file_bone *bones = b->character.bones;
    int bone = 0;
    while (bones[bone].name != name) bone++;
    for (; bone >= 0; bone = bones[bone].parent) for (int side = 0; side < SIDES; side++) if (bone == (int)b->joints[joint_of(UPPER_ARM, side)]) return side;
    return -1;
}

void in_chest_measure(const struct body *b, struct in_chest *in)
{
    *in = (struct in_chest){ 0 };
    struct soft_chest *chest = soft_chest_begin(&b->character);
    if (!chest) return;
    in->frames = (int)b->dance.clip.frames;
    in->deep = room_for(in->frames, sizeof *in->deep);
    in->bone = room_for(in->frames, sizeof *in->bone);
    in->side = room_for(in->frames, sizeof *in->side);
    struct soft_goes *goes = soft_chest_solve(chest, &b->dance.clip, (struct frames){ 0, in->frames - 1 });
    if (!goes) stop_for_memory();
    for (int f = 0; f < in->frames; f++) {
        const struct soft_still still = soft_still_in(goes, f);
        in->deep[f] = still.deep, in->bone[f] = still.bone;
        in->side[f] = (int8_t)(still.bone ? side_of(b, still.bone) : -1);
    }
    soft_goes_end(goes);
    soft_chest_end(chest);
}

void in_chest_take_over(const struct in_chest *from, struct in_chest *in)
{
    *in = (struct in_chest){ .frames = from->frames };
    if (!in->frames) return;
    in->deep = room_for(in->frames, sizeof *in->deep);
    in->bone = room_for(in->frames, sizeof *in->bone);
    in->side = room_for(in->frames, sizeof *in->side);
    memcpy(in->deep, from->deep, in->frames * sizeof *in->deep);
    memcpy(in->bone, from->bone, in->frames * sizeof *in->bone);
    memcpy(in->side, from->side, in->frames * sizeof *in->side);
}

void in_chest_free(struct in_chest *in)
{
    free(in->deep), free((void *)in->bone), free(in->side);
    *in = (struct in_chest){ 0 };
}
