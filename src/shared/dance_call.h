/* dance_call.h: a wish of the dance that stands in code, as it goes from the library with that code to the program that reads the dance.
 * In:     what a call such as turn(...) was given
 * Out:    how that is laid out, and how a program asks for it. Both sides are compiled with this file, and FORM_OF_CALLS tells whether it was the same
 * Test:   tests/shared/test_dance_code.c */
#pragma once

struct call_moment { int frame, bar; double beat; };             /* bar: 0 for a frame of the timeline. beat: 2.5 is half a beat after the second */
struct call_when { const char *move; struct call_moment first, last; int is_one; };    /* move: a written move; NULL if it goes from first to last. is_one: a single moment, both are the same */
struct call_word { const char *word; double number; const struct call_when *when; int ends; };    /* one of the three: word and when are NULL for a number. ends: it is none, and the list ends here */
struct call_number { int is_said; double is; };
struct call_frames { int is_said, is; };
enum call_goes_by { BY_NO_POSE, BY_A_MOMENT, BY_THE_KEY_POSE, BY_THE_POSE_BEFORE };
struct call_pose { enum call_goes_by by; struct call_moment at; };
enum { MOST_TOLD = 4 };                                          /* poke is told the most: a spot and three ways */

struct dance_call {
    const char *file, *called;                                   /* where it stands, and how it is worded there */
    int line;
    const char *who, *parts;                                     /* the words of the text for them, with commas between */
    const struct call_when *when;
    const char *kind;
    const struct call_word *told[MOST_TOLD];                     /* what the kind itself is told, one list after another; NULL for none */
    struct call_number by;
    struct call_frames comes, goes;
    struct call_pose about;
    const char *shape;                                           /* of a hand, if what it is told is only the name of one; else NULL */
    const struct call_word *shaped;                              /* how the fingers lie in it */
};

typedef void takes_call(void *to, const struct dance_call *call);
typedef int dance_says(takes_call *take, void *to);              /* gives out all calls, from top to bottom, and then FORM_OF_CALLS, or NO_ROOM_FOR_CALLS. What they point to stays as long as the library is open */
#define DANCE_SAYS "the_dance_says"                              /* what this function is called in the library */
enum { NO_ROOM_FOR_CALLS = -1, FORM_OF_CALLS = 2 << 16 | sizeof(struct dance_call) };    /* the first half goes up if something here means another thing than before */

enum { LONGEST_WAY = 600, MOST_BY = 3 };                         /* frames in which something that is asked for may come or go; times as much as is written: more is surely a slip of the pen */
enum { LOOKED_FOR = 2000000000 };                                /* no number that anybody means: from here on it is the first, second and so on of those that wish.exe is asked to find. It fits into an int, as frames are */
