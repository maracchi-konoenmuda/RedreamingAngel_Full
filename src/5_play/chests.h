/* chests.h: works out beside the picture how the chests of the dancers give way to their arms, one after another, in all frames of their dance.
 * In:     each dancer whose chest gives way, in each outfit, and her dance in it; which of these are worn
 * Out:    of each how it is drawn, as soon as it is there; and one line that says how long all of them took
 * Test:   tests/5_play/test_chests.c */
#pragma once
#include "dance_text.h"
#include "dent.h"

enum { NO_CHEST = -1 };
int chests_add(const struct character *her, const struct clip *clip);    /* before they begin: which number it has. Both have to stay as they are until chests_end gives back true */
void chests_wear(int number, bool worn);                     /* those that are worn come first, whenever that changes */
void chests_begin(void);

struct dent *chests_dent(int number);                        /* NULL as long as it is not there; and for good if she has no chest that gives way */
bool chests_wait_for(int number);                            /* until it is there. False if she has no such chest, or if there was no memory for it: then she is drawn as without */
int chests_nth(int number);                                  /* the how manieth of all it was that was done; 0: it is not yet */

/* What is not there yet is no longer wanted. False if the one that is being worked out just now cannot be left in time: then what was added has to stay, and so has the program to end by report_leave. */
bool chests_end(void);
