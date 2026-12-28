/* work.h: the programs of the steps, started one after another: each is given what the one before it made, which is deleted as soon as nobody needs it.
 * In:     a step's program and options; the dance's text it all begins with
 * Out:    what the program said and how long it took; at the end one folder with the result, and none of those on the way
 * Test:   tests/8_make/test_make.c */
#pragma once
#include "result.h"

enum comes_out { NOTHING_COMES_OUT, IT_IS_PASSED_ON, IT_IS_KEPT, IT_IS_THE_RESULT };
struct work {
    wchar_t data[260], into[260], room[260], programs[260];    /* into: the result; room: a folder for all that is on the way; programs: where they lie */
    wchar_t dance[PATH_ROOM], log[PATH_ROOM];                  /* the dance's text that the next step begins with; what all said */
    wchar_t on_the_way[PATH_ROOM], file[260];                  /* the folder of that dance if it is one to be deleted, else empty; how its text is called */
    int steps, kept;
    double seconds;                                            /* of the last program */
    unsigned long code;                                        /* what it ended with */
    char *said;                                                /* what it said */
    bool begun, done;                                          /* done: the result is there */
};

bool work_begin(struct work *w, const wchar_t *data, const wchar_t *dance, const wchar_t *into, char why[REASON_ROOM]);
/* why: the last words of the program, if it ended badly. */
bool work_do(struct work *w, const wchar_t *program, const wchar_t *options, const char *section, enum comes_out what, char why[REASON_ROOM]);
void work_say_where(const struct work *w, double seconds);
bool work_end(struct work *w);    /* deletes what is left on the way. True if there is a result */
