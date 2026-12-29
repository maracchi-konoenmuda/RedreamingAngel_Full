/* made_up_dancer.h: a dancer whose chest is soft, made up of some numbers, for the tests of the cage and of what is drawn.
 * In:     src/shared/soft_cage.c and what it needs
 * Out:    her, in the pose in which she was built
 * Test:   tests/shared/test_soft_cage.c, tests/shared/test_soft_lift.c, tests/shared/test_soft_chest.c, and those in tests/4_press that lay a cage */
#pragma once
#include "../../src/shared/soft_cage.c"
#include "../../src/shared/soft_arms.c"
#include "../../src/shared/soft_points.c"
#include "../../src/shared/soft_bones.c"
#include "../../src/shared/soft_whose.c"
#include "../../src/shared/soft_wrap.c"
#include "../../src/shared/soft_lift.c"
#include "../../src/shared/soft_drawn.c"
#include "../../src/shared/pose.c"
#include "../../src/shared/character.c"
#include "../../src/shared/clip.c"
#include "../../src/shared/cloths.c"
#include "../../src/shared/rest.c"
#include "../../src/shared/outfit.c"
#include "../../src/shared/bone_name.c"
#include "../../src/shared/memory.c"
#include "../../src/shared/reader.c"
#include "../../src/shared/in_memory.c"
#include "../../src/shared/reason.c"
#include <stdio.h>

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }

/* ---- The dancer: a trunk with two breasts, clothes over it with a seam, a pendant that swings, and two arms that grow out of it, with sleeves. One of the bones of a breast swings too ---- */

enum { ROOT, PELVIS, SPINE, LEFT_ROOT, LEFT_INNER, LEFT_OUTER, RIGHT_ROOT, RIGHT_INNER, PENDANT_FROM, PENDANT, HEAD, COLLAR, UPPER = COLLAR + 2, FORE = UPPER + 2, SLEEVE = FORE + 2, BONES = SLEEVE + 2 };
#define BONE(x, y, z) { { x, y, z }, { 0, 0, 0, 1 }, { 1, 1, 1 } }
static struct file_bone bones[BONES] = {
    { "Bip001", -1, BONE(0, 0, 0) }, { "Bip001 Pelvis", ROOT, BONE(0, 0.95f, 0) }, { "Bip001 Spine2", PELVIS, BONE(0, 0.30f, 0) },
    { "Skn_L_Chest", SPINE, BONE(-0.045f, 0.05f, 0.005f) }, { "Skn_L_Chest_Cj_01", LEFT_ROOT, BONE(0, 0, 0.05f) }, { "Skn_L_Chest_Cj_04", LEFT_ROOT, BONE(-0.03f, 0, 0.05f) },
    { "Skn_R_Chest", SPINE, BONE(0.045f, 0.05f, 0.005f) }, { "Skn_R_Chest_Cj_01", RIGHT_ROOT, BONE(0, 0, 0.05f) }, { "Ctr_Pendant_01", SPINE, BONE(0, 0.12f, 0.08f) }, { "Ctr_Pendant_02", PENDANT_FROM, BONE(0, -0.04f, 0) },
    { "Bip001 Head", SPINE, BONE(0, 0.4f, 0) },
    { "Bip001 L Clavicle", SPINE, BONE(-0.02f, 0.18f, -0.03f) }, { "Bip001 R Clavicle", SPINE, BONE(0.02f, 0.18f, -0.03f) }, { "Bip001 L UpperArm", COLLAR, BONE(-0.08f, 0, 0) }, { "Bip001 R UpperArm", COLLAR + 1, BONE(0.08f, 0, 0) },
    { "Bip001 L Forearm", UPPER, BONE(-0.17f, -0.17f, 0) }, { "Bip001 R Forearm", UPPER + 1, BONE(0.17f, -0.17f, 0) }, { "Ctr_L_Sleeve_01", FORE, BONE(0, 0, 0) }, { "Ctr_R_Sleeve_01", FORE + 1, BONE(0, 0, 0) } };

enum { ROUND = 81, UP = 61, SKINS = 2, SKIN = 0, CLOTH = 1, ON_TRUNK = ROUND * UP * SKINS, PENDANT_POINTS = 4, ON_HER = ON_TRUNK + PENDANT_POINTS };
enum { ALONG = 33, ABOUT = 12, SLEEVE_FROM = 24, SLEEVE_ALONG = 6, ON_ARM = (ALONG + SLEEVE_ALONG) * (ABOUT + 1) };
static const float PI = 3.14159265f;
static const float CLOTH_OVER = 0.004f;                      /* m; so far before the skin */
static const float ARM_THICK = 0.03f, ARM_STEP = 0.015f, SLEEVE_THICK = 0.05f;    /* m */
static struct vertex on_her[ON_HER], on_arms[SIDES][ON_ARM];
static uint32_t her_corners[SKINS * 6 * (ROUND - 1) * (UP - 1) + 6], arm_corners[6 * (ALONG + SLEEVE_ALONG) * ABOUT];
static struct file_part her_part = { "her", PART_SHOWN, ON_HER, BONES, sizeof her_corners / sizeof *her_corners, 1, NO_BONE }, arm_part = { "arm", PART_SHOWN, ON_ARM, BONES, 0, 1, NO_BONE };
static struct file_joint joints[BONES];
static struct file_patch her_patch = { 0, sizeof her_corners / sizeof *her_corners, 0 }, arm_patch;
static struct file_material material;
static struct file_node nodes[] = { { .bone = LEFT_ROOT, .parent = -1 }, { .bone = LEFT_OUTER, .parent = 0 }, { .bone = PENDANT_FROM, .parent = -1 }, { .bone = PENDANT, .parent = 2 }, { .bone = FORE, .parent = -1 }, { .bone = SLEEVE, .parent = 4 } };
static struct file_cloth cloth_head = { "what swings", sizeof nodes / sizeof *nodes };
static struct cloth cloth;
static struct part parts[3];
static struct character her;
static struct pose pose;

static float breast(float round, float up, float side) { const float x = (round - side * 0.36f) / 0.34f, y = (up - 1.30f) / 0.085f; return fmaxf(1 - x * x - y * y, 0); }
static void corners(uint32_t **to, uint32_t a, uint32_t b, uint32_t c, uint32_t d) { const uint32_t all[6] = { a, b, c, c, b, d }; memcpy(*to, all, sizeof all); *to += 6; }
/* A point that goes with up to three bones, the last with what the others leave. */
static struct vertex point(struct vector at, int one, float by_one, int other, float by_other, int last)
{
    return (struct vertex){ .position = at, .normal = { 0, 0, 1 }, .joints = { { (uint16_t)one, (uint16_t)other, (uint16_t)last, 0 } }, .weights = { by_one, by_other, 1 - by_one - by_other, 0 } };
}

static void make_trunk(void)
{
    uint32_t *to = her_corners;
    for (int l = 0; l < SKINS; l++) for (int y = 0; y < UP; y++) for (int x = 0; x < ROUND; x++) {
        const float round = -1.3f + 2.6f * (float)x / (ROUND - 1), up = 1.08f + 0.44f * (float)y / (UP - 1), left = breast(round, up, -1), right = breast(round, up, 1), soft = fminf(1.6f * sqrtf(left + right), 1);
        const float out = 0.15f + 0.08f * sqrtf(left + right) + (l == CLOTH ? CLOTH_OVER : 0), outer = left > 0 ? fminf(fmaxf((-round - 0.3f) / 0.2f, 0), 1) : 0;
        const uint32_t i = (uint32_t)((l * UP + y) * ROUND + x);
        on_her[i] = point((struct vector){ sinf(round) * out, up, cosf(round) * out - 0.10f }, left > right ? LEFT_INNER : RIGHT_INNER, soft * (1 - outer), LEFT_OUTER, soft * outer, SPINE);
        if (x && y) corners(&to, i - ROUND - 1, i - 1, i - ROUND, i);
    }
    for (int k = 0; k < PENDANT_POINTS; k++) on_her[ON_TRUNK + k] = point((struct vector){ 0.01f * (float)(k % 2), 1.31f + 0.02f * (float)(k / 2), 0.075f }, PENDANT, 1, 0, 0, 0);
    corners(&to, ON_TRUNK, ON_TRUNK + 1, ON_TRUNK + 2, ON_TRUNK + 3);
}
/* From in her trunk outwards and down, the first centimetres half with that; and a sleeve round the forearm. The first and last line of each ring are the same: a seam. */
static void make_arm(int side)
{
    const float aside = side == LEFT ? -1.0f : 1.0f;
    uint32_t *to = arm_corners;
    for (int a = 0; a < ALONG + SLEEVE_ALONG; a++) for (int r = 0; r <= ABOUT; r++) {
        const bool sleeve = a >= ALONG;
        const float about = 2 * PI * (float)(r % ABOUT) / ABOUT, along = ARM_STEP * (float)(sleeve ? SLEEVE_FROM + a - ALONG : a) - 0.02f, thick = sleeve ? SLEEVE_THICK : ARM_THICK, up = thick * cosf(about) * sqrtf(0.5f);
        const uint32_t i = (uint32_t)(a * (ABOUT + 1) + r);
        const struct vector at = { aside * (0.10f + along * sqrtf(0.5f) + up), 1.43f - along * sqrtf(0.5f) + up, -0.03f + thick * sinf(about) };
        const float trunk = fminf(fmaxf(0.6f - along * 12, 0), 1);
        on_arms[side][i] = point(at, COLLAR + side, trunk, sleeve ? SLEEVE + side : along > 0.24f ? FORE + side : UPPER + side, 1 - trunk, 0);
        if (a && a != ALONG && r) corners(&to, i - ABOUT - 2, i - 1, i - ABOUT - 1, i);
    }
    arm_part.indices = arm_patch.count = (uint32_t)(to - arm_corners);
}

static void take_pose(void) { pose_take(&her, &NOTHING_MOVES, 0, &pose); }
static void make_her(void)
{
    make_trunk(), make_arm(LEFT), make_arm(RIGHT);
    parts[0] = (struct part){ &her_part, on_her, joints, her_corners, &her_patch, true };
    for (int side = 0; side < SIDES; side++) parts[1 + side] = (struct part){ &arm_part, on_arms[side], joints, arm_corners, &arm_patch, true };
    cloth = (struct cloth){ .head = &cloth_head, .nodes = nodes };
    her = (struct character){ .bone_count = BONES, .bones = bones, .part_count = 3, .parts = parts, .material_count = 1, .materials = &material, .cloth_count = 1, .rest = { .cloths = &cloth } };
    if (!pose_create(&her, &pose)) stop_for_memory();
    take_pose();
    pose_place(&her, (struct spot){ 0 }, &pose);
    for (int i = 0; i < BONES; i++) joints[i] = (struct file_joint){ (uint32_t)i, undone(&pose.places[i]) };
}
