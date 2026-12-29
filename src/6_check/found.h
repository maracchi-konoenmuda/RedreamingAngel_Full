/* found.h: keeps what one check finds in a section, and what it could not look at, and says both.
 * In:     a limit, a section, and what was measured, by dancer, outfit and frame
 * Out:    lines of text: ok only if all of it was looked at and nothing is beyond the limit
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "dance_text.h"
#include <stdbool.h>

enum { IN_BOTH = OUTFITS_WORN };     /* instead of an outfit: in both that have a dance of their own */
enum { WHO_ROOM = 128, WHY_ROOM = 256 };    /* letters */
enum { NEVER = -1 };

struct limit {
    const char *what;                /* is looked for */
    double most;                     /* that there may be; or the least, if at_least */
    const char *unit;                /* in which it is said */
    double units;                    /* how many of those are one of what is measured */
    bool at_least;
    int joins;                       /* frames; two faults of the same with no more than so many between them are told as one. NEVER: each is told */
};

/* Frames are those of the dance, counted from 0. */
struct fault { double much; struct frames frames; int outfit; char who[WHO_ROOM], what[WHO_ROOM]; int others; bool too_short; };
/* what: the bone or the like, or empty; others: so many more of those are told with it; too_short: it is told, but does not count */
struct unseen { struct frames frames; int outfit; char who[WHO_ROOM], why[WHY_ROOM]; };

struct found {
    const struct limit *limit;
    struct frames section;
    long long looked;                /* frames, those of all dancers and outfits together */
    struct fault *faults, most;      /* most: the nearest to the limit, or furthest beyond it, of all that counts; its who is empty if there is none */
    struct unseen *unseen;
    int fault_count, unseen_count;
};

enum verdict { ALL_WELL, FAULTS, NOT_ALL_MEASURED, CANNOT };    /* what the program ends with; CANNOT: it could not begin, or not show a moment or a picture that was asked for */

void found_begin(struct found *f, const struct limit *limit, struct frames section);
void found_end(struct found *f);

/* What does not touch the section may be given too, and is left out. */
void found_looked(struct found *f, int first, int last);
void found_add(struct found *f, double much, int first, int last, int outfit, const char *who, const char *what);
/* Of something that there is in every frame: each stretch beyond the limit, with the most of it. One of fewer frames than least does not count, but is told. */
void found_along(struct found *f, const float *much, int count, int least, int outfit, const char *who);
/* The same of a stretch that begins with frame from, and only in those of its frames in which it is there; NULL: in all. What was looked at has to be told by found_looked.
 * says: more about a fault, such as which way; at: its worst frame, counted in the stretch. */
struct along { const float *much; const bool *there; int from, count; void (*says)(const void *of, int at, char what[WHO_ROOM]); const void *of;
               bool short_is_nothing; };    /* what is beyond the limit for fewer frames than least is not even told */
void found_where(struct found *f, const struct along *along, int least, int outfit, const char *who);
void found_not(struct found *f, int first, int last, int outfit, const char *who, const char *why);    /* it could not be looked at */

enum verdict found_say(struct found *f, const struct dance_text *text);
void say_moment(struct frames frames, const struct dance_text *text, bool with_frames);    /* as the timeline tells it */
