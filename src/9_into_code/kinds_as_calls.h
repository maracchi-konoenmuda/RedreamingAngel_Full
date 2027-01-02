/* kinds_as_calls.h: what each kind of change is told in a line of a dance's text, put in the words of the calls in C.
 * In:     the kind's own words, one by one, without the options that all kinds have
 * Out:    the same in the words of src/shared/dance_kinds.h; or that this is not what the kind needs
 * Test:   tests/shared/test_dance_code.c */
#pragma once
#include "as_call.h"

enum { WORDS_OF_A_LINE = CHANGE_ROOM / 2 + 1 };
struct said { int count; char is[WORDS_OF_A_LINE][CHANGE_ROOM]; };
struct in_code { const char *said, *code; };                 /* a list of them ends with an empty one */

struct kind_as_call {
    const char *word, *call;
    bool (*put)(char *to, const struct said *s);             /* all with a comma before each */
    const char *goes_by;                                     /* the option for "about"; NULL if the kind goes by no pose */
    bool needs_a_pose;
};
const struct kind_as_call *kind_as_call(const char *word);   /* NULL if there is none */
bool put_fingers(char *to, const struct said *s);            /* how they are bent, without a comma before it */

/* What both files write with. Each adds to what stands in to already; false if there is no room, or the word is no such thing. */
bool put(char to[CALL_ROOM], const char *format, ...);
const char *code_for(const struct in_code *of, const char *word);    /* NULL if it is none of these */
bool put_number(char *to, const char *word);
bool put_count(char *to, const char *word);                  /* a whole number, and nothing else */
bool put_moment(char *to, const char *word);
bool put_when(char *to, const char *word);                   /* a stretch, or a move in quotes */
bool put_dancer(char *to, const char *name);
