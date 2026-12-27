/* own_clips.c: how the bones of a dancer's chest go in the clips that the game's animators made for her, those of combat among them. They lie in her file of the
 *              earlier project; the files of the review room have combat taken out of them, and in what is left her chest goes only half as far.
 * In:     her file of the earlier project in the default outfit, and in the other one
 * Out:    the keys of these bones, clip by clip
 * Test:   tests/3_clear/test_chest.c */
#include "own_clips.h"
#include "character_inside.h"
#include "earlier_form.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int chest_bone(const struct character *her, int side, int which)    /* Skn_L_Chest_Cj_01 with one and Skn_Abc_L_Chest_Cj_01 with another */
{
    char ends_in[NAME_ROOM];
    sprintf_s(ends_in, sizeof ends_in, "_%c_Chest_Cj_%02d", side == LEFT ? 'L' : 'R', which + 1);
    for (uint32_t i = 0; i < her->bone_count; i++) {
        size_t length = strlen(her->bones[i].name), end = strlen(ends_in);
        if (length > end && !strcmp(her->bones[i].name + length - end, ends_in)) return (int)i;
    }
    return -1;
}

static void keep_track(struct chest_clip *clip, const int bones[SIDES][CHEST_BONES], const struct track *t)
{
    if ((t->head.moves != TRACK_POSITION && t->head.moves != TRACK_TURN) || (t->head.keys != 1 && t->head.keys != clip->frames)) return;
    for (int side = 0; side < SIDES; side++) for (int k = 0; k < CHEST_BONES; k++)
        if (bones[side][k] == (int)t->head.target) clip->of[side][k][t->head.moves == TRACK_TURN ? CHEST_TURN : CHEST_PLACE] = (struct chest_keys){ t->keys, t->head.keys };
}

/* A clip of another outfit holds only what is different in it. */
static void add_shared(struct chest_clip *clip, const struct chest_clip *in_default)
{
    for (int side = 0; side < SIDES; side++) for (int k = 0; k < CHEST_BONES; k++) for (int m = 0; m < CHEST_MOVES; m++)
        if (!clip->of[side][k][m].keys && clip->frames == in_default->frames) clip->of[side][k][m] = in_default->of[side][k][m];
}

static bool read_clips(struct own_clips *own, const struct own_clips *defaults, struct reader *r)
{
    const struct character *her = &own->her;
    int bones[SIDES][CHEST_BONES];
    for (int side = 0; side < SIDES; side++) for (int k = 0; k < CHEST_BONES; k++) bones[side][k] = chest_bone(her, side, k);
    own->clips = room_for(her->clip_count, sizeof *own->clips);
    for (own->count = 0; own->count < (int)her->clip_count; own->count++) {
        const struct file_earlier_clip *head = take(r, 1, sizeof *head, "a clip");
        if (!head) return false;
        struct chest_clip *clip = &own->clips[own->count];
        struct track track;
        clip->frames = head->frames;
        for (uint32_t i = 0; i < head->tracks; i++) {
            if (!track_take(&track, "a clip", r)) return false;
            keep_track(clip, bones, &track);
        }
        int like = defaults ? her->clips_in_default[own->count] : -1;
        if (like >= 0) add_shared(clip, &defaults->clips[like]);
    }
    return true;
}

static bool read_it(struct own_clips *own, const struct own_clips *defaults, struct reader *r)
{
    struct character *her = &own->her;
    const uint32_t *goes_with;
    if (!(her->name = take(r, 2, NAME_ROOM, "its name")) || !(goes_with = take(r, 1, sizeof *goes_with, "its first numbers"))) return false;
    if (*goes_with != (defaults ? checksum_in_head(defaults->her.file) : 0))
        return refuse(r->why, defaults ? "it was not made together with the file that is named before it." : "it is an outfit's file, and not that of the character it belongs to.");
    her->defaults = defaults ? &defaults->her : NULL;
    return character_read_body(her, r) && read_clips(own, defaults, r);
}

bool own_clips_open(const wchar_t *path, const struct own_clips *defaults, struct own_clips *own, char why[REASON_ROOM])
{
    struct reader r = { .why = why };
    *own = (struct own_clips){ .her.file = file_open(path, &EARLIER_FILE, &r) };
    if (own->her.file && read_it(own, defaults, &r)) return true;
    own_clips_close(own);
    return false;
}

void own_clips_close(struct own_clips *own)
{
    character_close(&own->her);
    free(own->clips);
    *own = (struct own_clips){ 0 };
}
