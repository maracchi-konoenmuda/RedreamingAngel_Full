/* made_up_moves.h: a dance of three of different size, in which every part of the body goes when a test says so, and things hang on them.
 * In:     where to write it, and what a test has changed in way and tilts
 * Out:    the three dancers' files in both outfits, their dances, and dance.txt
 *
 * All joints hang on the hips' bone and nothing else, so a test moves one without moving another. Lindverne and all her ways are 1.5 times as large, and
 * Dracaene's 0.8 times: so all three do the same, each by the length of her own legs.
 * Two capes hang on the chest: each tilts as the chest does, the slow one later. A tassel has settings for swinging but is not keyed. In Moonlit a ribbon is keyed too. */
#pragma once
#include "../5_play/made_up_dance.h"
#include <math.h>

#ifndef OWN_FOLDER                                   /* each test that takes this dance has a folder of its own, and may want a longer one */
#define OWN_FOLDER "flow"
#endif
#ifndef MADE_UP_FRAMES
#define MADE_UP_FRAMES 720
#endif
#define HERE_NARROW "build\\tests\\" OWN_FOLDER
static const wchar_t *const HERE = L"build\\tests\\" OWN_FOLDER;
enum { FRAMES = MADE_UP_FRAMES, BEGINS_IN = 30 };              /* 12 s; which frame of the timeline its first one is */
#define BEGINS "0.5069"                             /* s of the song: in the middle of a frame, as in the real dance */
static const double PI = 3.14159265358979;

enum bone { ROOT, ALL_OF_HER, PELVIS, SPINE2, HEAD, L_THIGH, L_CALF, L_FOOT, L_TOE, L_UPPER_ARM, L_FOREARM, L_HAND, R_THIGH, R_CALF, R_FOOT, R_TOE, R_UPPER_ARM, R_FOREARM, R_HAND,
            CAPE_1, CAPE_2, SLOW_CAPE, TASSEL, BONES, RIBBON = BONES, MOONLIT_BONES };
static const struct { const char *name; enum bone on; double at[3]; } HERS[MOONLIT_BONES] = {    /* a name of the body follows on Bip001 and so on */
    { "Bone_Root", ROOT, { 0, 0, 0 } }, { "", ROOT, { 0, 0, 0 } }, { " Pelvis", ALL_OF_HER, { 0, 0.95, 0 } }, { " Spine2", ALL_OF_HER, { 0, 1.25, 0 } }, { " Head", ALL_OF_HER, { 0, 1.5, 0 } },
    { " L Thigh", ALL_OF_HER, { -0.1, 0.9, 0 } }, { " L Calf", ALL_OF_HER, { -0.1, 0.5, 0 } }, { " L Foot", ALL_OF_HER, { -0.1, 0.1, 0 } }, { " L Toe0", ALL_OF_HER, { -0.1, 0, 0.12 } },
    { " L UpperArm", ALL_OF_HER, { -0.18, 1.35, 0 } }, { " L Forearm", ALL_OF_HER, { -0.35, 1.1, 0 } }, { " L Hand", ALL_OF_HER, { -0.45, 0.9, 0 } },
    { " R Thigh", ALL_OF_HER, { 0.1, 0.9, 0 } }, { " R Calf", ALL_OF_HER, { 0.1, 0.5, 0 } }, { " R Foot", ALL_OF_HER, { 0.1, 0.1, 0 } }, { " R Toe0", ALL_OF_HER, { 0.1, 0, 0.12 } },
    { " R UpperArm", ALL_OF_HER, { 0.18, 1.35, 0 } }, { " R Forearm", ALL_OF_HER, { 0.35, 1.1, 0 } }, { " R Hand", ALL_OF_HER, { 0.45, 0.9, 0 } },
    { "Cape_1", SPINE2, { 0, 0, -0.1 } }, { "Cape_2", CAPE_1, { 0, -0.3, 0 } }, { "Slow_1", SPINE2, { 0, 0, -0.2 } }, { "Tassel_1", PELVIS, { 0.2, 0, 0 } }, { "Ribbon_1", HEAD, { 0, 0, -0.1 } },
};
static const double LEG = 0.8, LARGE[THREE] = { 1, 1.5, 0.8 };    /* m, from hip to ankle; and how large each is */

enum { CHEST_TILTS, CAPE_TILTS, SLOW_TILTS, RIBBON_TILTS, HEAD_NODS, TILTS };
static double way[THREE][BONES][FRAMES][3];         /* m, before she is made larger or smaller; as seen from what the bone hangs on */
static double tilts[THREE][TILTS][FRAMES];          /* degrees round z, as seen from the stage; the nods go round x */

static double eased(double at, double middle, double half) { double x = (at - middle + half) / (2 * half); return x <= 0 ? 0 : x >= 1 ? 1 : (1 - cos(PI * x)) / 2; }

/* All in frames of the timeline. It goes from half before the middle until half after it, fastest in the middle, and by PI / 2 faster than on the average. */
enum { HALF = 8 };
static double fastest(double metres) { return metres * PI / 2 / (2 * HALF / 60.0) / LEG; }    /* legs a second */
static void go(int who, enum bone bone, double middle, double x, double y, double z)
{
    for (int f = 0; f < FRAMES; f++) {
        double s = eased(f + BEGINS_IN, middle, HALF);
        way[who][bone][f][0] += x * s; way[who][bone][f][1] += y * s; way[who][bone][f][2] += z * s;
    }
}
static void tilt(int who, int which, double middle, double degrees) { for (int f = 0; f < FRAMES; f++) tilts[who][which][f] += degrees * eased(f + BEGINS_IN, middle, HALF); }

static void stand_still(void)
{
    memset(tilts, 0, sizeof tilts);
    for (int who = 0; who < THREE; who++) for (int b = 0; b < BONES; b++) for (int f = 0; f < FRAMES; f++) for (int k = 0; k < 3; k++) way[who][b][f][k] = HERS[b].at[k];
}

/* ---- The files ---- */

static void put_hanging(const char *name, const uint32_t *bones, uint32_t count, double end)
{
    put_cloth(name, count + 1, 0, 0, 0, (double[]){ 1, 0, 0, 0 });
    for (uint32_t i = 0; i <= count; i++)
        put_node(bones[i < count ? i : count - 1], (int)i - 1, i == count, (double[]){ 0, i == count ? -end : 0, 0, 0, 0, 1, 0.01, 1, 1, 0.1, 0.5, 0.2, 0.2, 0.2, 1, 0.1 });
}
static uint32_t build_hers(int who, int moonlit, uint32_t goes_with)
{
    double large = LARGE[who];
    uint32_t bones = moonlit ? MOONLIT_BONES : BONES;
    file_size = 20;
    put_names(who, moonlit ? "Moonlit" : "Default");
    if (moonlit) put_number(goes_with);
    put_number(bones); put_number(1); put_number(1); put_number(1); put_number(0); put_number(CLIPS); put_number(moonlit ? 4 : 3);
    if (moonlit) {
        for (uint32_t b = 0; b < BONES; b++) put_number(b);
        put_number(UINT32_MAX);
        put_number(0);
        for (uint32_t c = 0; c < CLIPS; c++) put_number(c);
    }
    for (uint32_t b = 0; b < bones; b++) {
        char name[64];
        sprintf_s(name, sizeof name, "%s%s", b >= ALL_OF_HER && b <= R_HAND ? MADE_UP[who].hips : "", HERS[b].name);
        put_words(name, 64);
        put_number(b == ROOT ? UINT32_MAX : (uint32_t)HERS[b].on);
        for (int k = 0; k < 3; k++) put_float(HERS[b].at[k] * large);
        put_floats(7, (double[]){ 0, 0, 0, 1, 1, 1, 1 });
    }
    if (!moonlit) put_colors("colors", 0);
    put_paint(0);
    put_box("Body", 1, PELVIS, (double[]){ 0, 0, 0 }, (double[]){ 0.1, 0.1, 0.1 }, 0.25, 0.25, 0.75, 0);
    for (int i = 0; i < CLIPS; i++) {
        enum made_up_clip c = IN_DEFAULT[i];
        put_clip(HER_CLIPS[c].name, HER_CLIPS[c].use, HER_CLIPS[c].goes_round, UINT32_MAX, 2, 0, 0);
    }
    put_no_felt();
    put_hanging("Cape", (uint32_t[]){ CAPE_1, CAPE_2 }, 2, 0.3 * large);
    put_hanging("Slow cape", (uint32_t[]){ SLOW_CAPE }, 1, 0.4 * large);
    put_hanging("Tassel", (uint32_t[]){ TASSEL }, 1, 0.1 * large);
    if (moonlit) put_hanging("Ribbon", (uint32_t[]){ RIBBON }, 1, 0.3 * large);
    put_looking();
    put_number(0); put_number(0);
    put_steps();
    return close_file(moonlit ? OUTFIT_MARK : HER_MARK, MADE_UP_VERSION);
}

static uint32_t made_for[THREE][2];                 /* the checksums of her files */
static void write_dancers(void)
{
    for (int who = 0; who < THREE; who++) for (int moonlit = 0; moonlit < 2; moonlit++) {
        made_for[who][moonlit] = build_hers(who, moonlit, made_for[who][0]);
        write_file(HERE, moonlit ? MADE_UP[who].moonlit : MADE_UP[who].file, file_bytes, file_size);
    }
}
enum { ROUND_X, ROUND_Z };
static void put_tilts(uint32_t bone, const double *own, const double *under, int round)    /* under: how what it hangs on is tilted, or NULL */
{
    put_track(1, bone, FRAMES);
    for (int f = 0; f < FRAMES; f++) {
        double half = (own[f] - (under ? under[f] : 0)) * PI / 360;
        put_floats(4, (double[]){ round == ROUND_X ? sin(half) : 0, 0, round == ROUND_Z ? sin(half) : 0, cos(half) });
    }
}
static const char *folder = "6_characters_and_dance";    /* where the dances go */
static void write_dances(void)
{
    for (int who = 0; who < THREE; who++) {
        wchar_t name[MAX_PATH];
        begin_dance(made_for[who][0], FRAMES, R_HAND + 4, 0);
        for (uint32_t b = 1; b <= R_HAND; b++) {
            put_track(0, b, FRAMES);
            for (int f = 0; f < FRAMES; f++) for (int k = 0; k < 3; k++) put_float(way[who][b][f][k] * LARGE[who]);
        }
        put_tilts(SPINE2, tilts[who][CHEST_TILTS], NULL, ROUND_Z);
        put_tilts(HEAD, tilts[who][HEAD_NODS], NULL, ROUND_X);
        put_tilts(CAPE_1, tilts[who][CAPE_TILTS], tilts[who][CHEST_TILTS], ROUND_Z);
        put_tilts(SLOW_CAPE, tilts[who][SLOW_TILTS], tilts[who][CHEST_TILTS], ROUND_Z);
        close_file(DANCE_MARK, MADE_UP_VERSION);
        swprintf_s(name, MAX_PATH, L"%hs\\%hs.dance", folder, MADE_UP[who].name);
        write_file(HERE, name, file_bytes, file_size);
        begin_dance(made_for[who][1], FRAMES, 1, 0);
        put_tilts(RIBBON, tilts[who][RIBBON_TILTS], NULL, ROUND_Z);
        close_file(DANCE_MARK, MADE_UP_VERSION);
        swprintf_s(name, MAX_PATH, L"%hs\\%hs.Moonlit.dance", folder, MADE_UP[who].name);
        write_file(HERE, name, file_bytes, file_size);
    }
}

/* Three sections of two bars each: from frame 30, 270 and 510 of the timeline on. */
static void write_moves(const char *name, const char *tempo, const char *moves)
{
    static const char *const MARKS[THREE] = { "1 -0.85", "-1 -0.85", "0 0" };
    char text[8192];
    wchar_t file[64];
    int at = sprintf_s(text, sizeof text, "name Made up\nsong 1_source/song.wav\nvideo 1_source/rehearsal.mp4\ntempo %s\nbeats 4\nfirst-bar 0.5\nbegins " BEGINS "\n"
                       "section 1-2 open One\nsection 3-4 okayish Two\nsection 5-6 open Three\n%s", tempo, moves);
    for (int who = 0; who < THREE; who++) {
        const char *her = MADE_UP[who].name;
        at += sprintf_s(text + at, sizeof text - at, "dancer %s\nmark %s\nfile 6_characters_and_dance/%s.character\ndance %s/%s.dance\noutfit 6_characters_and_dance/%s.Moonlit.outfit\noutfit-dance %s/%s.Moonlit.dance\n",
                        her, MARKS[who], her, folder, her, her, folder, her);
    }
    swprintf_s(file, 64, L"%hs", name);
    write_file(HERE, file, text, at);
}
