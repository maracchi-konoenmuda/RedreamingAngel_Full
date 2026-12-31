/* plan.h: which steps make some sections of a dance anew, in which order, and which frames each of them is given.
 * In:     a dance's text, and which sections are asked for
 * Out:    the steps one after another; what stays as it is, in plain words
 * Test:   tests/8_make/test_make.c */
#pragma once
#include "result.h"

enum tool { READ, CARRY, CHANGE, WEIGH, CLEAR, SWING, JOIN, TOOLS };
enum {
    MOST_STRETCHES = 2 * MOST_READINGS + MOST_SECTIONS,    /* that are carried over in a whole dance: a new one begins only with a line "reading", after a line "better-than-read" or with a section */
    MOST_OF_A_SECTION = 10,                                /* steps, with one stretch */
    MOST_OF_A_STRETCH = 3,                                 /* carry, weigh, clear: once more for each further stretch */
    MOST_STEPS = MOST_SECTIONS * (MOST_OF_A_SECTION + 1) + MOST_OF_A_STRETCH * MOST_STRETCHES,
    MOST_SAID = 4096                                       /* letters: some 25 lines on what stays; more are cut off */
};

/* Sections that are made together, from the first of them to the last; mostly it is one. */
struct tied { int first, last; };

struct step {
    enum tool tool;
    int section;                             /* the first of those that are made together */
    int last_section;
    struct frames frames;                    /* of the timeline; its last before its first: those of the section */
    int stretch;                             /* which of the stretches carry, weigh or clear works on, from 0 on */
    bool where_carried;                      /* instead of the frames: where that stretch was carried over at last */
    bool chest, earlier, inside;             /* options of clear, carry and join */
    bool across;                             /* over more than one section */
    bool goes_on;                            /* carries on the stretch of the carry before it, with the next section, made together with it */
    bool kept;                               /* what comes out is needed later on, as the next step changes it */
};
struct plan { int count; bool begins_kept; struct step steps[MOST_STEPS]; char says[MOST_SECTIONS][MOST_SAID]; };    /* says: of each section what stays, and why; "" if nothing does. begins_kept: the first step already changes what the run begins with */

/* By which movement a section is made. The dance's text names frames whose movement is better than their reading: there the bodies stay, unless the reading is asked for. */
enum goes_by { BY_WHAT_IS_BETTER, BY_THE_READING, BY_A_NEW_READING };

/* A line "change" that reaches over the border of two sections can be carried out only if both are made together. Says which these are for one section, and by which line; line: NULL if there is none.
 * One that is accepted is not made anew, and so tied to nothing. */
struct tied plan_tied(const struct dance_text *text, int section, const struct change_text **line);

/* sections: their places in the text. frames: of the whole dance. of: those of the sections that are made anew. False if all of it is accepted, so that nothing may be. */
bool plan_sections(struct plan *plan, const struct dance_text *text, struct tied sections, int frames, enum goes_by by, struct frames *of);

/* Once several sections are made: an arm that is in clothes right where two of them meet can give way only if both do. */
void plan_across_borders(struct plan *plan, const struct dance_text *text, int frames);
