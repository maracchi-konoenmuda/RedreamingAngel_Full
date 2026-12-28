/* plan.h: which steps make some sections of a dance anew, in which order, and which frames each of them is given.
 * In:     a dance's text, and which sections are asked for
 * Out:    the steps one after another; what stays as it is, in plain words
 * Test:   tests/8_make/test_make.c */
#pragma once
#include "result.h"

enum tool { READ, CARRY, CHANGE, WEIGH, CLEAR, SWING, JOIN, TOOLS };
enum { MOST_OF_A_SECTION = 10, MOST_STEPS = MOST_SECTIONS * (MOST_OF_A_SECTION + 1), MOST_SAID = 1024 };

struct step {
    enum tool tool;
    int section;
    struct frames frames;                    /* of the timeline; its last before its first: those of the section */
    bool where_carried;                      /* instead of these: where the section was carried over at last */
    bool chest, earlier, inside;             /* options of clear, carry and join */
    bool across;                             /* over more than one section */
    bool kept;                               /* what comes out is needed later on, as the next step changes it */
};
struct plan { int count; bool begins_kept; struct step steps[MOST_STEPS]; char says[MOST_SECTIONS][MOST_SAID]; };    /* says: of each section what stays, and why; "" if nothing does. begins_kept: the first step already changes what the run begins with */

/* By which movement a section is made. The dance's text names frames whose movement is better than their reading: there the bodies stay, unless the reading is asked for. */
enum goes_by { BY_WHAT_IS_BETTER, BY_THE_READING, BY_A_NEW_READING };

/* section: its place in the text. frames: of the whole dance. of: those of the section that are made anew. False if all of it is accepted, so that nothing may be. */
bool plan_section(struct plan *plan, const struct dance_text *text, int section, int frames, enum goes_by by, struct frames *of);

/* Once several sections are made: an arm that is in clothes right where two of them meet can give way only if both do. */
void plan_across_borders(struct plan *plan, const struct dance_text *text, int frames);
