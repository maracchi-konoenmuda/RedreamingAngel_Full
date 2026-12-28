/* work.h: the programs of the steps, started one after another: each is given what the one before it made, which is deleted as soon as nobody needs it.
 *         The large files of what is on the way lie in memory (src/shared/in_memory.h), and only the texts beside them in a folder.
 * In:     a step's program and options; the dance's text it all begins with
 * Out:    what the program said, how long it took and how much of that the graphics card; at the end one folder with the result, and none of those on the way
 * Test:   tests/8_make/test_make.c */
#pragma once
#include "result.h"

/* What a step leaves behind. All but what is passed on and what comes out of nothing lies beside the result, and stays with it. */
enum comes_out { NOTHING_COMES_OUT, IT_IS_PASSED_ON, IT_IS_KEPT, IT_IS_A_READING, IT_IS_THE_RESULT };
struct work {
    wchar_t data[MOST_PATH], into[MOST_PATH], room[MOST_PATH], programs[MOST_PATH];    /* into: the result; room: a folder for all that is on the way; programs: where they lie */
    wchar_t dance[PATH_ROOM], log[PATH_ROOM];                  /* the dance's text that the next step begins with; what all said */
    wchar_t on_the_way[PATH_ROOM], file[MOST_PATH];            /* the folder of that dance if it is one to be deleted, else empty; how its text is called */
    wchar_t reading[PATH_ROOM];                                /* the last that was read */
    int steps, kept, readings;                                 /* how many folders of each kind this run has made */
    double seconds, card_seconds;                              /* of the last program; how much of that it waited for the graphics card */
    unsigned long code;                                        /* what it ended with */
    bool ran;                                                  /* whether it could be started at all */
    char *said;                                                /* what it said */
    bool begun, result_is_ours, done;                          /* result_is_ours: a step has begun to write it; done: it is there */
};

/* kept, readings: how many folders of these kinds the run will need. Refused if any folder that it will need is there already, whole or not. */
bool work_begin(struct work *w, const wchar_t *data, const wchar_t *dance, const wchar_t *into, int kept, int readings, char why[REASON_ROOM]);

/* The folder that comes next, which is not there yet; from now on it is ours, and goes if the run fails. */
bool work_folder(struct work *w, enum comes_out what, wchar_t to[PATH_ROOM], char why[REASON_ROOM]);
void work_hand_on(struct work *w, enum comes_out what, const wchar_t *to);    /* it is whole: what comes next begins with it, and the one before it goes */

/* why: the last words of the program, if it ended badly. */
bool work_do(struct work *w, const wchar_t *program, const wchar_t *options, const char *section, enum comes_out what, char why[REASON_ROOM]);
void work_say_where(const struct work *w, double seconds);
bool work_end(struct work *w, char why[REASON_ROOM]);    /* deletes what this run left on the way. True if there is a result; why: "" or what went wrong at the very end */
