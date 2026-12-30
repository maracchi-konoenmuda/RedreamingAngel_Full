/* body.c: opens one dancer in one outfit with her dance, as the viewer does, and finds the joints that the checks ask for.
 * In:     the files that the dance's text names, in the data folder
 * Out:    character, dance and joints, or why she cannot be looked at in that outfit
 * Test:   tests/6_check/test_check.c */
#include "body.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

static bool find_joints(struct body *b)
{
    static const char *const NAMES[JOINTS] = {
        "Pelvis", "Spine1", "Spine2", "Neck", "Head",
        "L Thigh", "L Calf", "L Foot", "L Toe0", "L UpperArm", "L Forearm", "L Hand", "L Finger2",
        "R Thigh", "R Calf", "R Foot", "R Toe0", "R UpperArm", "R Forearm", "R Hand", "R Finger2",
    };
    for (int joint = 0; joint < JOINTS; joint++) {
        uint32_t i = 0;
        for (; i < b->character.bone_count; i++) {
            const char *name = name_on_body(b->character.bones[i].name);
            if (name && !strcmp(name, NAMES[joint])) break;
        }
        if (i == b->character.bone_count) return refuse(b->why, "she has no bone \"%s\".", NAMES[joint]);
        b->joints[joint] = i;
    }
    return true;
}

/* With one they are called Skn_L_Eye, with another Skn_Abc_L_Eye. */
static void find_eyes(struct body *b)
{
    static const char *const NAMES[SIDES] = { "Skn*_L_Eye", "Skn*_R_Eye" };
    bool is[SIDES] = { false };
    for (int side = 0; side < SIDES; side++)
        for (uint32_t i = 0; i < b->character.bone_count && !is[side]; i++) if (name_fits(b->character.bones[i].name, NAMES[side])) { b->eyes[side] = i; is[side] = true; }
    b->has_eyes = is[LEFT] && is[RIGHT];
}

/* L Finger1, L Finger11 and L Finger12 are the joints of the index finger; the thumb is L Finger0. */
static void find_fingers(struct body *b)
{
    for (int side = 0; side < SIDES; side++) {
        int found = 0;
        for (uint32_t i = 0; i < b->character.bone_count; i++) {
            const char *name = name_on_body(b->character.bones[i].name);
            for (int k = 0; name && k < FINGERS * FINGER_JOINTS; k++) {
                char asked[16];
                const int finger = k / FINGER_JOINTS, joint = k % FINGER_JOINTS;
                sprintf_s(asked, sizeof asked, joint ? "%c Finger%d%d" : "%c Finger%d", side == LEFT ? 'L' : 'R', finger + 1, joint);
                if (!strcmp(name, asked)) { b->fingers[side][finger][joint] = i; found++; }
            }
        }
        b->has_fingers[side] = found == FINGERS * FINGER_JOINTS;
    }
}

static bool open_files(const wchar_t *data, const wchar_t *file, const wchar_t *dance, const char *takes_off, const struct body *defaults, struct body *b)
{
    wchar_t path[2 * MAX_PATH], dance_path[2 * MAX_PATH];
    char why[REASON_ROOM];
    if (_snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s", data, file) < 0 || (dance && _snwprintf_s(dance_path, _countof(dance_path), _TRUNCATE, L"%s/%s", data, dance) < 0))
        return refuse(b->why, "the path of %ls is too long.", file);
    if (!(defaults ? character_open_outfit(path, &defaults->character, &b->character, why) : character_open_without(path, takes_off, &b->character, why)))
        return refuse(b->why, "%ls: %s", file, why);
    const struct dance *in_default = defaults ? &defaults->dance : NULL;
    if (!(dance ? dance_file_open(dance_path, &b->character, in_default, &b->dance, why) : dance_file_borrow(&b->character, in_default, &b->dance, why))) refuse(b->why, "%ls: %s", dance ? dance : file, why);
    else if (b->dance.clip.rate != FRAMES_A_SECOND) refuse(b->why, "%ls: it has %g frames a second, and %d are needed.", dance ? dance : file, b->dance.clip.rate, FRAMES_A_SECOND);
    else if (find_joints(b)) { find_eyes(b); find_fingers(b); return true; }
    dance_file_close(&b->dance);
    character_close(&b->character);
    return false;
}

void body_open(const wchar_t *data, const wchar_t *file, const wchar_t *dance, const char *takes_off, const struct body *defaults, struct body *b)
{
    if (defaults && !defaults->is_there) strcpy_s(b->why, REASON_ROOM, defaults->why);    /* she wears it over what is hers in every outfit */
    else b->is_there = open_files(data, file, dance, takes_off, defaults, b);
}

void body_close(struct body *b)
{
    if (!b->is_there) return;
    dance_file_close(&b->dance);
    character_close(&b->character);
    b->is_there = false;
}
