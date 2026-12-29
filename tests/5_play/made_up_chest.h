/* made_up_chest.h: a chest that is soft, and a forearm that lies across it in the dance, if a test wants that: bones and parts for made_up_driving.h to put into its files.
 * In:     the number of the first of these bones; how deep the arm lies in her chest
 * Out:    their bones, their parts, and the track by which the dance lays the arm there
 *
 * Her trunk stands on her hips: a shell with two breasts, of which each half goes with a bone of its own. As she was built her left forearm is held out to the side, a bar as long as her chest is wide.
 * In the dance it lies level across both, but for its beginning, without any turn. It is of glass, so that from her side it is seen how far her chest goes in under it.
 * She has a right arm too, as whoever has a chest has both, but nothing of it is drawn. */
#pragma once
#include "made_up_dance.h"
#include <math.h>

static int soft;    /* whether made_up_driving.h puts them in; not together with what swings */

enum { SPINE, CHEST_LEFT, FLESH_LEFT, CHEST_RIGHT, FLESH_RIGHT, UPPER_LEFT, FORE_LEFT, UPPER_RIGHT, FORE_RIGHT, CHEST_BONES };
static const struct { const char *name; int on; double at[3]; } ON_SPINE[CHEST_BONES] = {    /* on: which of these it hangs on; -1: her hips. at: m */
    { "Bip001 Spine2", -1, { 0, 0.5, 0 } },
    { "Skn_L_Chest", SPINE, { -0.045, 0.05, 0.005 } }, { "Skn_L_Chest_Cj_01", CHEST_LEFT, { 0, 0, 0.05 } }, { "Skn_R_Chest", SPINE, { 0.045, 0.05, 0.005 } }, { "Skn_R_Chest_Cj_01", CHEST_RIGHT, { 0, 0, 0.05 } },
    { "Bip001 L UpperArm", SPINE, { -0.2, 0.15, 0 } }, { "Bip001 L Forearm", UPPER_LEFT, { -0.25, 0, 0 } }, { "Bip001 R UpperArm", SPINE, { 0.2, 0.15, 0 } }, { "Bip001 R Forearm", UPPER_RIGHT, { 0.25, 0, 0 } },
};

enum { CHEST_PARTS = 2, ROUND_HER = 81, UP_HER = 61, ALONG_ARM = 25, ROUND_ARM = 12 };
static const double ARM_LONG = 0.36, ARM_THICK = 0.03, ARM_UP = 0.05;    /* m; the last: over the bone of her spine, where her chest is furthest out */
static const double PRESSES = 0.03;    /* m; so deep the arm lies in her chest */

static void put_chest_bones(uint32_t first)
{
    for (int i = 0; i < CHEST_BONES; i++) {
        put_words(ON_SPINE[i].name, 64);
        put_number(ON_SPINE[i].on < 0 ? 1 : first + (uint32_t)ON_SPINE[i].on);
        put_floats(10, (double[]){ ON_SPINE[i].at[0], ON_SPINE[i].at[1], ON_SPINE[i].at[2], 0, 0, 0, 1, 1, 1, 1 });
    }
}
static void put_glass(uint32_t texture)    /* a material of which nothing is seen */
{
    put_words("glass", 64);
    put_number(texture); put_number(1); put_number(1);
    put_floats(8, (double[]){ 1, 1, 1, 0, 1, 1, 0, 0 });
    for (size_t i = 0; i < (876 - 108) / 4; i++) put_number(0);
}

/* As the bone of her spine sees it; round: radians from straight ahead to her right. */
static double breast_at(double round, double up, double side)
{
    const double x = (round - side * 0.36) / 0.34, y = (up - ARM_UP) / 0.085;
    return fmax(1 - x * x - y * y, 0);
}
static double out_at(double round, double up) { return 0.15 + 0.08 * sqrt(breast_at(round, up, -1) + breast_at(round, up, 1)); }
static double front_at(double round, double up) { return cos(round) * out_at(round, up) - 0.1; }
static double chest_front(void)    /* m; how far before the bone of her spine her chest is, at the height of the arm */
{
    double most = 0;
    for (double round = 0; round < 0.7; round += 0.001) most = fmax(most, front_at(round, ARM_UP));
    return most;
}

static void put_point_of(const double at[3], const uint16_t joints[4], const double weights[4], const double normal[3], double u)
{
    put_floats(3, at);
    put_floats(4, (double[]){ u, 0.25, u, 0.25 });
    put(joints, 4 * sizeof *joints);
    put_floats(4, weights);
    put_floats(3, normal);
    put_floats(4, (double[]){ 1, 0, 0, 1 });
    put_number(0);
    put_floats(2, (double[]){ 0, 0 });
}
static void put_joint_at(uint32_t bone, double x, double y, double z) { put_number(bone); put_floats(12, (double[]){ 1, 0, 0, -x, 0, 1, 0, -y, 0, 0, 1, -z }); }    /* as seen from where the part's points are told: so far away */
static void put_part_of(const char *name, uint32_t across, uint32_t up, uint32_t joints)
{
    put_words(name, 64);
    put_number(1); put_number(across * up); put_number(joints); put_number(6 * (across - 1) * (up - 1)); put_number(1); put_number(UINT32_MAX);
    put_floats(6, (double[]){ 0, 0, 1, 0, 1, 0 });
}
static void put_sheet_of(uint32_t across, uint32_t up, uint32_t material)    /* its triangles, and what it is made of */
{
    for (uint32_t y = 1; y < up; y++) for (uint32_t x = 1; x < across; x++) {
        const uint32_t i = y * across + x;
        put((uint32_t[]){ i - across - 1, i - 1, i - across, i - across, i - 1, i }, 6 * sizeof i);
    }
    put_number(0); put_number(6 * (across - 1) * (up - 1)); put_number(material);
}

static void put_chest_parts(uint32_t first, uint32_t glass)
{
    put_part_of("Trunk", ROUND_HER, UP_HER, 3);
    for (int y = 0; y < UP_HER; y++) for (int x = 0; x < ROUND_HER; x++) {
        const double round = -1.3 + 2.6 * x / (ROUND_HER - 1), up = -0.17 + 0.44 * y / (UP_HER - 1), out = out_at(round, up);
        const double left = breast_at(round, up, -1), right = breast_at(round, up, 1), flesh = fmin(1.6 * sqrt(left + right), 1);
        put_point_of((double[]){ sin(round) * out, up, front_at(round, up) }, (uint16_t[]){ 0, left > right ? 1 : 2, 0, 0 }, (double[]){ 1 - flesh, flesh, 0, 0 }, (double[]){ sin(round), 0, cos(round) }, 0.25);
    }
    put_joint_at(first + SPINE, 0, 0, 0);
    for (int side = 0; side < 2; side++) { const double *at = ON_SPINE[side ? CHEST_RIGHT : CHEST_LEFT].at; put_joint_at(first + (side ? FLESH_RIGHT : FLESH_LEFT), at[0], at[1], at[2] + 0.05); }
    put_sheet_of(ROUND_HER, UP_HER, 0);

    put_part_of("Arm", ROUND_ARM + 1, ALONG_ARM, 1);
    for (int a = 0; a < ALONG_ARM; a++) for (int r = 0; r <= ROUND_ARM; r++) {
        const double about = 2 * 3.14159265358979 * (r % ROUND_ARM) / ROUND_ARM;
        put_point_of((double[]){ -ARM_LONG * a / (ALONG_ARM - 1), ARM_THICK * sin(about), ARM_THICK * cos(about) }, (uint16_t[]){ 0, 0, 0, 0 }, (double[]){ 1, 0, 0, 0 }, (double[]){ 0, sin(about), cos(about) }, 0.25);
    }
    put_joint_at(first + FORE_LEFT, 0, 0, 0);
    put_sheet_of(ROUND_ARM + 1, ALONG_ARM, glass);
}

/* The back of the arm lies PRESSES behind where her chest is furthest out, but for the first frames of the dance: then it is held before her. */
enum { LIES_FROM = 40 };
static uint32_t still_for;    /* frames; if it is not 0 her dance is so long and nothing moves in it, which takes no more room in the file */
static const double HELD_OFF = 0.3;    /* m */
static void put_arm_on_chest(uint32_t first)
{
    const int keys = still_for ? 1 : DANCE_FRAMES;
    const double *upper = ON_SPINE[UPPER_LEFT].at;
    put_track(0, first + FORE_LEFT, (uint32_t)keys);
    for (int i = 0; i < keys; i++) put_floats(3, (double[]){ ARM_LONG / 2 - upper[0], ARM_UP - upper[1], chest_front() - PRESSES + ARM_THICK + (i < LIES_FROM && !still_for ? HELD_OFF : 0) - upper[2] });
}
