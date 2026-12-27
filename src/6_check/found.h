/* found.h: keeps what one check finds in a section, and what it could not look at, and says both.
 * In:     a limit, a section, and what was measured, by dancer, outfit and frame
 * Out:    lines of text: ok only if all of it was looked at and nothing is beyond the limit
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "dance_text.h"
#include <stdbool.h>

enum { OUTFIT_DEFAULT, OUTFIT_MOONLIT, OUTFITS, IN_BOTH = OUTFITS };
enum { WHO_ROOM = 128, WHY_ROOM = 256 };    /* letters */
enum { NEVER = -1 };

struct limit {
    const char *what;                /* is looked for */
    double most;                     /* that there may be; or the least, if at_least */
    const char *unit;                /* in which it is said */
    double units;                    /* how many of those are one of what is measured */
    bool at_least;
    int joins;                       /* frames; two faults of the same that are no further apart are told as one. NEVER: each is told */
};

/* Frames are those of the dance, counted from 0. */
struct fault { double much; struct frames frames; int outfit; char who[WHO_ROOM], what[WHO_ROOM]; int others; };    /* what: the bone or the like, or empty; others: so many more of those are told with it */
struct unseen { struct frames frames; int outfit; char who[WHO_ROOM], why[WHY_ROOM]; };

struct found {
    const struct limit *limit;
    struct frames section;
    long long looked;                /* frames, those of all dancers and outfits together */
    struct fault *faults, most;      /* most: the nearest to the limit, or furthest beyond it; its who is empty if nothing was measured */
    struct unseen *unseen;
    int fault_count, unseen_count;
};

enum verdict { ALL_WELL, FAULTS, NOT_ALL_MEASURED, CANNOT };    /* what the program ends with; CANNOT: it could not even begin */

void found_begin(struct found *f, const struct limit *limit, struct frames section);
void found_end(struct found *f);

/* What does not touch the section may be given too, and is left out. */
void found_looked(struct found *f, int first, int last);
void found_add(struct found *f, double much, int first, int last, int outfit, const char *who, const char *what);
/* Of something that there is in every frame: each stretch beyond the limit that is at least so many frames long, with the most of it. */
void found_along(struct found *f, const float *much, int count, int least, int outfit, const char *who);
void found_not(struct found *f, int first, int last, int outfit, const char *who, const char *why);    /* it could not be looked at */

enum verdict found_say(struct found *f, const struct dance_text *text);
void say_moment(struct frames frames, const struct dance_text *text, bool with_frames);    /* as the timeline tells it */

/* A stretch of frames in which something is so. Begin with an empty run; false if there is no further one. */
struct run { int first, after; };
bool next_run(const bool *there, int count, struct run *run);
