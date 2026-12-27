/* body.c: opens one dancer in one outfit with her dance, as the viewer does, and finds the joints that the checks ask for.
 * In:     the files that the dance's text names, in the data folder
 * Out:    character, dance and joints, or why she cannot be looked at in that outfit
 * Test:   tests/6_check/test_check.c */
#include "body.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

static const char OF_THE_BODY[] = "Bip";    /* so begins every bone of the body itself; a number follows */

const char *name_on_body(const char *bone)
{
    if (strncmp(bone, OF_THE_BODY, sizeof OF_THE_BODY - 1)) return NULL;
    bone += sizeof OF_THE_BODY - 1;
    bone += strspn(bone, "0123456789");
    return *bone == ' ' ? bone + 1 : NULL;
}

bool is_left(const char *bone) { return strstr(bone, " L ") || strstr(bone, "_L_"); }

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

static bool open_files(const wchar_t *data, const wchar_t *file, const wchar_t *dance, const struct body *defaults, struct body *b)
{
    wchar_t path[2 * MAX_PATH], dance_path[2 * MAX_PATH];
    char why[REASON_ROOM];
    if (_snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s", data, file) < 0 || _snwprintf_s(dance_path, _countof(dance_path), _TRUNCATE, L"%s/%s", data, dance) < 0)
        return refuse(b->why, "the path of %ls is too long.", file);
    if (!(defaults ? character_open_outfit(path, &defaults->character, &b->character, why) : character_open(path, &b->character, why)))
        return refuse(b->why, "%ls: %s", file, why);
    if (!dance_file_open(dance_path, &b->character, defaults ? &defaults->dance : NULL, &b->dance, why)) refuse(b->why, "%ls: %s", dance, why);
    else if (b->dance.clip.rate != FRAMES_A_SECOND) refuse(b->why, "%ls: it has %g frames a second, and %d are needed.", dance, b->dance.clip.rate, FRAMES_A_SECOND);
    else if (find_joints(b)) return true;
    if (b->dance.file) dance_file_close(&b->dance);
    character_close(&b->character);
    return false;
}

void body_open(const wchar_t *data, const wchar_t *file, const wchar_t *dance, const struct body *defaults, struct body *b)
{
    if (defaults && !defaults->is_there) strcpy_s(b->why, REASON_ROOM, defaults->why);    /* she wears it over what is hers in every outfit */
    else b->is_there = open_files(data, file, dance, defaults, b);
}

void body_close(struct body *b)
{
    if (!b->is_there) return;
    dance_file_close(&b->dance);
    character_close(&b->character);
    b->is_there = false;
}
