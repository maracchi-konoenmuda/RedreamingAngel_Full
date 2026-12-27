/* made_up_swinging.h: what swings on the made-up three, if a test wants that: bones, keys and settings, for made_up_driving.h to put into its files.
 * In:     the number of the first of these bones
 * Out:    their bones, their tracks in a clip, and the cloths that hold them
 *
 * A tail of three bones hangs behind her, and no clip moves it. It is built slanting, so that its weight has it hang elsewhere than as it was built.
 * A cape of two bones is keyed where she runs, sprints and dances: there it is spread. In all other clips it is left to swing.
 * The second bone of a plait is keyed in every clip: so neither of the two swings, though both have settings for it.
 * A bow has no weight, and sways to and fro. Of two flaps side by side the left one is as light as air, and only the tie between them can keep the right one up.
 * In Moonlit all these are the same; and a ribbon, that only this outfit has, swings too. */
#pragma once
#include "made_up_dance.h"
#include <math.h>

#define PI 3.14159265358979

static int swinging;    /* whether made_up_driving.h puts them in */

enum hanging { TAIL_1, TAIL_2, TAIL_3, CAPE_1, CAPE_2, PLAIT_1, PLAIT_2, BOW, FLAP_LEFT, FLAP_RIGHT, HANGING };
static const struct { const char *name; int on; double at[3], end[3]; } HANGS[HANGING] = {    /* on: which of these it hangs on; -1: her hips. end: of its line, as seen from it */
    { "Tail 1", -1, { 0, 0.2, -0.15 }, { 0, -0.16, -0.12 } }, { "Tail 2", TAIL_1, { 0, -0.16, -0.12 }, { 0, -0.16, -0.12 } }, { "Tail 3", TAIL_2, { 0, -0.16, -0.12 }, { 0, -0.16, -0.12 } },
    { "Cape 1", -1, { 0.3, 0.3, -0.1 }, { 0, -0.25, 0 } }, { "Cape 2", CAPE_1, { 0, -0.25, 0 }, { 0, -0.25, 0 } },
    { "Plait 1", -1, { -0.3, 0.3, -0.1 }, { 0, -0.2, -0.1 } }, { "Plait 2", PLAIT_1, { 0, -0.2, -0.1 }, { 0, -0.2, -0.1 } },
    { "Bow", -1, { 0, 0.5, -0.1 }, { 0, -0.1, 0 } },
    { "Flap left", -1, { -0.05, 0.4, 0.2 }, { 0, 0, 0.2 } }, { "Flap right", -1, { 0.05, 0.4, 0.2 }, { 0, 0, 0.2 } },
};
static const double BODY_HALF = 0.12, TAIL_HALF = 0.02;    /* m: what the tail is kept out of is a pillar round her hips' middle; and how thick the tail is */
static const double SPREAD = 60, PLAITED = 25;             /* degrees, round x: how the cape is keyed where it is, and the plait at most */
static const double SWAY_SECONDS = 2, SWAYS_UP = 0.2, SWAYS_SIDEWAYS = 0.1;    /* s; radians to each side */
static double tie_holds = 0.9;                             /* how strongly the flaps are tied together */
static enum hanging_fault { HANGS_RIGHT, NO_SUCH_BONE, HANGS_FROM_LATER, NO_MASS, WHOLE_SHARE, BUMP_ON_NOTHING, TIED_TO_ITSELF, SWAYS_AT_ONCE, FELT_BY_NOTHING, CLOTH_WITHOUT_NAME, WEIGHS_NOTHING_KNOWN, TWICE_AS_FAR } hanging_fault;

static void put_hanging_bones(uint32_t first)
{
    for (int i = 0; i < HANGING; i++) {
        put_words(HANGS[i].name, 64);
        put_number(HANGS[i].on < 0 ? 1 : first + (uint32_t)HANGS[i].on);
        put_floats(10, (double[]){ HANGS[i].at[0], HANGS[i].at[1], HANGS[i].at[2], 0, 0, 0, 1, 1, 1, 1 });
    }
}

static uint32_t hanging_tracks(int cape_is_keyed) { return cape_is_keyed ? 2 : 1; }
static double plaited(uint32_t frame) { return PLAITED * sin(frame * 0.1); }    /* degrees */
static void put_turned_back(double degrees) { double half = degrees * PI / 360; put_floats(4, (double[]){ sin(half), 0, 0, cos(half) }); }
static void put_hanging_tracks(uint32_t first, uint32_t keys, int cape_is_keyed)
{
    put_track(1, first + PLAIT_2, keys);
    for (uint32_t f = 0; f < keys; f++) put_turned_back(plaited(f));
    if (!cape_is_keyed) return;
    put_track(1, first + CAPE_1, keys);
    for (uint32_t f = 0; f < keys; f++) put_turned_back(SPREAD);
}

struct made_up_settings { double drop, to_pose, straight; };
/* A line of so many bones, each hanging on the one before, and its end. from: how many nodes of the cloth stand before it. */
static void put_line(uint32_t bone, uint32_t bones, int from, const double *end, struct made_up_settings s)
{
    for (uint32_t i = 0; i <= bones; i++) {
        int is_end = i == bones;
        double x = is_end ? end[0] : 0, y = is_end ? end[1] : 0, z = is_end ? end[2] : 0;
        uint32_t of = hanging_fault == NO_SUCH_BONE && i == 1 ? 999 : bone + i - is_end;
        put_node(of, i ? from + (int)i - (hanging_fault != HANGS_FROM_LATER) : -1, (uint32_t)is_end,
                 (double[]){ x, y, z, 0, 0, 1, TAIL_HALF, hanging_fault == NO_MASS ? 0 : 1, s.drop, 0.1, 0.5, hanging_fault == WHOLE_SHARE ? 1 : s.to_pose, s.straight, 0.1, 1.2, 0.2 });
    }
}
static void put_a_line(const char *name, uint32_t bone, uint32_t bones, const double *end, struct made_up_settings s, uint32_t bumps, uint32_t sways)
{
    put_cloth(hanging_fault == CLOTH_WITHOUT_NAME ? "a name that has no end: 64 letters and more, where 64 are the most" : name, bones + 1, bumps, 0, sways,
              (double[]){ hanging_fault == WEIGHS_NOTHING_KNOWN ? NAN : 1, hanging_fault == TWICE_AS_FAR ? 2 : 0.2, 0, 0.2 });
    put_line(bone, bones, 0, end, s);
}

/* ribbon: the bone of it, which hangs on her hips; 0 if there is none. */
enum { HANGING_CLOTHS = 5 };
static void put_hanging_cloths(uint32_t first, uint32_t ribbon)
{
    if (hanging_fault == FELT_BY_NOTHING) { put_number(999); put_floats(2, (double[]){ 1, 1 }); }
    else put_no_felt();
    put_a_line("Tail", first + TAIL_1, 3, HANGS[TAIL_3].end, (struct made_up_settings){ 1, 0.05, 0.1 }, 1, 0);
    put_number(hanging_fault == BUMP_ON_NOTHING ? 999 : 1); put_floats(8, (double[]){ 0, 0.3, 0, BODY_HALF, 0, -0.8, 0, BODY_HALF });
    put_a_line("Cape", first + CAPE_1, 2, HANGS[CAPE_2].end, (struct made_up_settings){ 1, 0.1, 0.1 }, 0, 0);
    put_a_line("Plait", first + PLAIT_1, 2, HANGS[PLAIT_2].end, (struct made_up_settings){ 1, 0.1, 0.1 }, 0, 0);
    put_a_line("Bow", first + BOW, 1, HANGS[BOW].end, (struct made_up_settings){ 0, 0.6, 0 }, 0, 1);
    put_number(0); put_float(hanging_fault == SWAYS_AT_ONCE ? 0 : SWAY_SECONDS);
    put_floats(6, (double[]){ -SWAYS_UP, SWAYS_UP, -SWAYS_SIDEWAYS, SWAYS_SIDEWAYS, 0, 0.25 });
    put_cloth("Flaps", 4, 0, 1, 0, (double[]){ 1, 0, 0, 0 });
    put_line(first + FLAP_LEFT, 1, 0, HANGS[FLAP_LEFT].end, (struct made_up_settings){ 0, 0.6, 0 });
    put_line(first + FLAP_RIGHT, 1, 2, HANGS[FLAP_RIGHT].end, (struct made_up_settings){ 1, 0.05, 0 });
    put_number(1); put_number(hanging_fault == TIED_TO_ITSELF ? 1 : 3); put_floats(2, (double[]){ tie_holds, tie_holds });
    if (ribbon) put_a_line("Ribbon", ribbon, 1, (double[]){ 0.2, 0, 0 }, (struct made_up_settings){ 1, 0.05, 0 }, 0, 0);
}
