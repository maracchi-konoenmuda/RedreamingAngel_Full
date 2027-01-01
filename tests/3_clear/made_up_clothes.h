/* made_up_clothes.h: a skirt and sleeves for made-up dancers, so that there is something an arm can be in, and an arm that can be in it.
 * In:     MORE_WORN: what else they wear. Before their files are written, hang_clothes is called once
 * Out:    these parts of theirs, which the test's PARTS has behind the usual ones */
#pragma once
#ifndef MORE_WORN
#define MORE_WORN
#endif
#define MORE_PARTS { "Long skirt", SKIRT, 0 }, { "Left sleeve", FOREARM, 0 }, { "Left glove", HAND, 0 }, { "Right sleeve", FOREARM + RIGHT, 0 }, { "Right glove", HAND + RIGHT, 0 }, MORE_WORN
#include "../2_carry/run_carry.h"

enum { LONG_SKIRT = FACE + 1, SLEEVES };                     /* of PARTS; a sleeve and a glove for each side */
static const double SKIRT_WIDE = 0.22, SKIRT_FROM = 0.6, SKIRT_TO = 1.2;    /* m, as the stored figure is built: a tube round the upright line through her hips */

static void hang_clothes(void)
{
    struct hung *skirt = &PARTS[LONG_SKIRT];
    for (double y = SKIRT_FROM; y < SKIRT_TO + 0.001; y += 0.02) for (int way = 0; way < 36; way++) {
        double round = way * 3.14159265358979 / 18;
        skirt->at[skirt->count++] = (struct place){ SKIRT_WIDE * sin(round), y, SKIRT_WIDE * cos(round) };
    }
    for (int i = 0; i < 4; i++) {                            /* tubes round forearm and hand */
        struct hung *part = &PARTS[SLEEVES + i];
        struct place along = { i < 2 ? -0.8 : 0.8, -0.6, 0 }, across = { along.y, -along.x, 0 }, from = BODY[i % 2 ? HAND : FOREARM].at;
        if (i > 1) from.x = -from.x;
        for (int k = 0; k < 15; k++) for (int way = 0; way < 7; way++) {
            double round = way * 2 * 3.14159265358979 / 7, wide = i % 2 ? 0.02 : 0.03;
            struct place on = sum(from, by(along, k * (i % 2 ? 0.1 : 0.24) / 14));
            part->at[part->count++] = sum(on, sum(by(across, wide * cos(round)), (struct place){ 0, 0, wide * sin(round) }));
        }
    }
}
