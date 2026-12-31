/* dance_told.h: one thing that a dance in code says of itself, as it goes from the library with that code to the program that reads the dance: a section, a foot, what hangs. Its wishes go by dance_call.h.
 * In:     what a call such as section(...) was given
 * Out:    how that is laid out, and how a program asks for all of it. Both sides are compiled with this file, and FORM_OF_TOLD tells whether it was the same
 * Test:   tests/shared/test_whole_dance.c */
#pragma once
#include "dance_call.h"
#include "dance_choices.h"

/* Behind each: what of struct told it uses. */
enum told_word {
    TOLD_NAME, TOLD_SONG, TOLD_VIDEO, TOLD_STUDIO, TOLD_STORED_ON, TOLD_MOVEMENT, TOLD_STRETCHES, TOLD_CLEAN_COLORS, TOLD_HANDS_READ,    /* said */
    TOLD_TEMPO, TOLD_BEATS, TOLD_FIRST_BAR, TOLD_BEGINS,             /* number 0 */
    TOLD_STUDIO_FLOOR,                                               /* numbers 0 to 2: how many times as large, x, z */
    TOLD_SECTION,                                                    /* first, last: bars; which: enum accepted; said: its name */
    TOLD_HOLD_HANDS, TOLD_BETTER, TOLD_OPEN_AGAIN,                   /* first, last */
    TOLD_READING,                                                    /* first, last; number 0: the second of its first picture; said: its folder; more: the outlines */
    TOLD_MOVE,                                                       /* first, last; which: enum body_part; said: its name; more: what it tells; third: like which; number 0, if given: until when it is held */
    TOLD_DANCER,                                                     /* who */
    /* Of a dancer, who: */
    TOLD_FILE, TOLD_DANCE, TOLD_OUTFIT, TOLD_OUTFIT_DANCE, TOLD_FURTHER_OUTFIT, TOLD_CLIPS, TOLD_OUTFIT_CLIPS, TOLD_TAKES_OFF,           /* said */
    TOLD_MARK,                                                       /* numbers 0 and 1: x, z */
    TOLD_OUTLINE, TOLD_SHOULDERS, TOLD_CHEST_GIVES,                  /* number 0 */
    TOLD_LOST,                                                       /* first, last */
    TOLD_ELSEWHERE,                                                  /* first, last; numbers 0 and 1: x, z */
    TOLD_FOOT,                                                       /* first, last; side; which: enum foot_is; number 0: how high */
    TOLD_REACH,                                                      /* first, last; side; which: enum reaches; other_side, said: the hand of whom */
    TOLD_HANGS,                                                      /* said: settings; which: enum lies; numbers 0 to 4: back, calmed, air, down, off */
    TOLD_HANGS_TOO,                                                  /* said: bones; more: like which settings; third: whose bodies, or NULL */
    TOLD_TURNS_WITH,                                                 /* said: a bone; more: the one it lies on */
    TOLD_LIES_ON, TOLD_LIES_ON_BACK_OF,                              /* said: bones */
    TOLD_SWAYS,                                                      /* said: a clip; first, last; numbers 0 to 3: the frame it begins in, by, comes, goes */
    TOLD_KEPT_OFF,                                                   /* said: settings; more: a bone; numbers 0 to 7: from, to, how thick at each */
    TOLD_GOES_TOGETHER, TOLD_TURNS_AT_MOST,                          /* said: settings or bones; number 0 */
    TOLD_STILL_AS_TEXT,                                              /* said: a file beside the code whose lines are no code yet */
    TOLD_WORDS
};

enum { MOST_TOLD_NUMBERS = 8 };
struct told {
    const char *file, *called;                                       /* where it stands, and how it is worded there */
    int line;
    enum told_word word;
    const char *who, *said, *more, *third;                           /* NULL for what is not said */
    int first, last, which, side, other_side;
    double number[MOST_TOLD_NUMBERS];
    unsigned given;                                                  /* a bit for each number that was said */
};
typedef void takes_told(void *to, const struct told *told);

/* What a program hands to the library, and what it gets back beside all that is said. told: NULL if only the form is asked for. */
struct dance_asks { void *to; takes_told *told; takes_call *call; int form_of_calls, no_room; };    /* no_room: there was none for all that a call was told */
typedef int whole_dance_says(struct dance_asks *asks);                /* gives out all that the dance says, from top to bottom, and then FORM_OF_TOLD */
#define WHOLE_DANCE_SAYS "the_whole_dance_says"                        /* what this function is called in the library */
enum { FORM_OF_TOLD = 1 << 16 | sizeof(struct told) };               /* the first half goes up if something here means another thing than before */
