/* tell.c: tells the ways of the joints: as a table, as a list, and as a file for other programs.
 * In:     the ways, and the names of the dancers
 * Out:    lines on the console, and lines for a file; README.md says what each column holds
 * Test:   tests/7_ways/test_ways.c */
#include "tell.h"
#include "even.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const double LONG_ENOUGH = 0.15;      /* legs; in a shorter way nobody sees whether it is straight */
static const double FLAT = 0.10, EVEN = 1.3; /* a way that bows by less than this share of its chord, and one whose pace is below this. One that only eases out and in has 1.57 */
static const double SHORTEST = 0.03;          /* a way of an elbow or a knee that bows by no more than so much above the shortest turn goes by that turn, to the eye */
enum { ANY = -1 };
static const char *const SIDE_WORDS[SIDES] = { "left", "right" };

/* Of each kind of number one row, for the middle of it. */
enum { BOW, PACE, SLOW, TSUME, SETTLE, NUMBERS };
static void tell_row(const char *who, const char *side, const struct joint_ways *ways, int dancer, int joint, int one_side)
{
    double *rows[NUMBERS];
    int count = 0, flat = 0, even = 0, tame = 0, shortest = 0;
    double over = 0;
    for (int n = 0; n < NUMBERS; n++) rows[n] = room_for(ways->count, sizeof(double));
    for (int i = 0; i < ways->count; i++) {
        const struct joint_way *w = &ways->all[i];
        if (w->joint != joint || (dancer != ANY && w->dancer != dancer) || (one_side != ANY && w->side != one_side) || w->length <= LONG_ENOUGH) continue;
        const double is[NUMBERS] = { w->bow, w->pace, w->slow, w->tsume_time, w->settle };
        for (int n = 0; n < NUMBERS; n++) rows[n][count] = is[n];
        flat += w->bow < FLAT;
        over += w->over;
        shortest += w->over <= SHORTEST;
        even += w->pace < EVEN;
        tame += w->tame > 0;
        count++;
    }
    printf("%-10s %-5s %-5s %5d", who, side, JOINT_WORDS[joint], count);
    if (count) printf("  %5.2f  %4.0f%%", middle_of(rows[BOW], count), 100.0 * flat / count);
    if (count && goes_round_one(joint)) printf("  %6.3f  %8.0f%%", over / count, 100.0 * shortest / count);
    else if (count) printf("  %6s  %9s", "-", "-");
    if (count) printf("  %5.2f  %4.0f%%  %5.1f  %4.0f%%  %4.0f%%  %6.1f", middle_of(rows[PACE], count), 100.0 * even / count,
                      middle_of(rows[SLOW], count), 100.0 * tame / count, 100 * middle_of(rows[TSUME], count), middle_of(rows[SETTLE], count));
    printf("\n");
    for (int n = 0; n < NUMBERS; n++) free(rows[n]);
}

void tell_table(const struct dance_text *text, const struct joint_ways *ways)
{
    printf("Ways longer than %.2f legs. Bow, pace, slow, tsume and settle: the middle one of them all; over: the mean; flat, shortest, even and tame: how many of them\n\n", LONG_ENOUGH);
    printf("%-10s %-11s %5s  %5s  %5s  %6s  %9s  %5s  %5s  %5s  %5s  %5s  %6s\n", "", "", "ways", "bow", "flat", "over", "shortest", "pace", "even", "slow", "tame", "tsume", "settle");
    for (int i = 0; i < text->dancer_count; i++) for (int joint = 0; joint < JOINTS; joint++) for (int side = 0; side < SIDES; side++) tell_row(text->dancers[i].name, SIDE_WORDS[side], ways, i, joint, side);
    printf("\n");
    for (int joint = 0; joint < JOINTS; joint++) tell_row("all", "both", ways, ANY, joint, ANY);
}

enum { OVER_ROOM = 16 };
static const char *over_words(const struct joint_way *w, int digits, char to[OVER_ROOM])    /* a wrist and an ankle go round no one joint: they have none */
{
    if (goes_round_one(w->joint)) sprintf_s(to, OVER_ROOM, "%.*f", digits, w->over); else strcpy_s(to, OVER_ROOM, "-");
    return to;
}

void tell_all(const struct dance_text *text, const struct joint_ways *ways)
{
    printf("%-10s %-11s %-9s  %6s  %5s  %6s  %6s  %5s  %4s  %4s  %4s  %5s  %-9s  %4s  %5s  %6s\n", "", "", "frames", "length", "chord", "bow", "over", "pace", "at", "slow", "tame", "least", "tsume", "time", "way", "settle");
    for (int i = 0; i < ways->count; i++) {
        const struct joint_way *w = &ways->all[i];
        char over[OVER_ROOM];
        printf("%-10s %-5s %-5s %4d-%-4d  %6.2f  %5.2f  %6.2f  %6s  %5.2f  %3.0f%%  %4d  %4d  %4.0f%%  %4d-%-4d  %3.0f%%  %4.0f%%  %6d\n", text->dancers[w->dancer].name, SIDE_WORDS[w->side], JOINT_WORDS[w->joint],
               w->frames.first, w->frames.last, w->length, w->chord, w->bow, over_words(w, 2, over), w->pace, 100 * w->fastest_at, w->slow, w->tame, 100 * w->slowest, w->tsume.first, w->tsume.last, 100 * w->tsume_time, 100 * w->tsume_length, w->settle);
    }
    printf("\n");
}

void put_all(struct bytes *to, const struct dance_text *text, const struct joint_ways *ways)
{
    bytes_say(to, "dancer\tside\tjoint\tfirst\tlast\tlength, legs\tchord, legs\tbow\tpace\tfastest at\tslow, frames\ttame, frames\tslowest before the tsume\ttsume from\ttsume until\ttsume, time\ttsume, way\tsettle, frames\tbow above the shortest turn\n");
    for (int i = 0; i < ways->count; i++) {
        const struct joint_way *w = &ways->all[i];
        char over[OVER_ROOM];
        bytes_say(to, "%s\t%s\t%s\t%d\t%d\t%.4f\t%.4f\t%.4f\t%.4f\t%.4f\t%d\t%d\t%.4f\t%d\t%d\t%.4f\t%.4f\t%d\t%s\n", text->dancers[w->dancer].name, SIDE_WORDS[w->side], JOINT_WORDS[w->joint], w->frames.first, w->frames.last,
                  w->length, w->chord, w->bow, w->pace, w->fastest_at, w->slow, w->tame, w->slowest, w->tsume.first, w->tsume.last, w->tsume_time, w->tsume_length, w->settle, over_words(w, 4, over));
    }
}
