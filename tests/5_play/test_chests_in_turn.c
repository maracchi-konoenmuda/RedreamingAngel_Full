/* test_chests_in_turn.c: has chests be worked out one after another where the test itself says how long each takes, and looks which comes next, what is left as the viewer is left, and what is said.
 * In:     src/5_play/chests.c; all that it calls is made up here
 * Out:    what was wrong; ends with 1 if anything was. How it is seen in the viewer is looked at in test_chests.c */
#define _OMPIMP                                              /* or omp.h would have its functions come out of a library, and here they are made up */
#include "../../src/5_play/chests.c"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }

/* ---- What it calls ---- */

enum { CHESTS = 4, LONG_ENOUGH = 20000 };                    /* ms, for a thread to come to where it is waited for, on a busy computer */
struct soft_chest { int nth; };
struct soft_goes { int nth; };
struct dent { int nth; };
static struct character hers[CHESTS];
static struct clip dance = { .frames = 100 };
static struct soft_chest its_chest[CHESTS];
static struct soft_goes its_goes[CHESTS];
static struct dent its_dent[CHESTS];
static HANDLE has_begun, may_end;                            /* of the one that is being worked out */
static volatile LONG begun, ended, working_on = -1;          /* how many were begun and given back; and which is being worked out */
static int lacks_memory = -1, card_fails_at = -1, takes;     /* for which there is none; at which the card fails; ms that each takes, if above 0 instead of waiting for may_end */
static char said[1024], line[1024];
static struct card_asks its_card;
static const struct card_asks *there = &its_card;

const struct card_asks *card(void) { return there; }
void *room_if_any(size_t things, size_t size) { return calloc(things, size); }
double times_now(void) { return 0; }
bool report_hidden(void) { return true; }
void report_say(const char *format, ...) { va_list values; va_start(values, format); vsprintf_s(said, sizeof said, format, values); va_end(values); }
void report_line(const char *format, ...) { va_list values; va_start(values, format); vsprintf_s(line, sizeof line, format, values); va_end(values); }
void report_stop(const char *format, ...) { printf("stopped: %s\n", format); exit(1); }
int omp_get_num_procs(void) { return 4; }
int omp_get_max_threads(void) { return 4; }
void omp_set_num_threads(int hands) { (void)hands; }

struct soft_chest *soft_chest_begin(const struct character *her) { const int i = (int)(her - hers); its_chest[i].nth = i, InterlockedIncrement(&begun); return &its_chest[i]; }
struct soft_goes *soft_chest_solve(const struct soft_chest *c, const struct clip *clip, struct frames of)
{
    (void)clip, (void)of;
    InterlockedExchange(&working_on, c->nth);
    SetEvent(has_begun);
    if (takes) Sleep((DWORD)takes); else WaitForSingleObject(may_end, INFINITE);
    if (c->nth == card_fails_at) there = NULL;
    return c->nth == lacks_memory ? NULL : &its_goes[c->nth];
}
struct dent *dent_begin(const struct soft_chest *chest, const struct soft_goes *goes) { (void)goes; return &its_dent[chest->nth]; }
void soft_chest_end(struct soft_chest *c) { if (c) InterlockedIncrement(&ended); }
void soft_goes_end(struct soft_goes *g) { (void)g; }
void dent_end(struct dent *d) { (void)d; }

/* ---- What is looked at ---- */

static int comes_next(void) { return WaitForSingleObject(has_begun, LONG_ENOUGH) == WAIT_OBJECT_0 ? (int)working_on : -1; }
static void all_four(void)
{
    begun = ended = 0, said[0] = line[0] = 0, takes = 0, lacks_memory = card_fails_at = -1, there = &its_card;
    ResetEvent(has_begun), ResetEvent(may_end);
    for (int i = 0; i < CHESTS; i++) hers[i].name = "Somebody\0                                                       in something", check(chests_add(&hers[i], &dance) == i, "each has a number of its own");
}

static void what_is_worn_comes_first(void)
{
    all_four();
    chests_wear(2, true);
    chests_begin();
    check(comes_next() == 2, "what is worn is worked out first");
    check(!chests_dent(2) && !chests_nth(2), "and it is not there before it is done");
    chests_wear(2, false), chests_wear(3, true);
    SetEvent(may_end);
    check(comes_next() == 3 && chests_dent(2) == &its_dent[2], "as soon as others are worn these come next");
    SetEvent(may_end);
    check(comes_next() == 0, "and then the rest, in their order");
    SetEvent(may_end);
    check(comes_next() == 1, "to the last");
    SetEvent(may_end);
    check(chests_wait_for(1) && chests_nth(2) == 1 && chests_nth(3) == 2 && chests_nth(0) == 3 && chests_nth(1) == 4, "and of each it is told the how manieth it was");
    check(WaitForSingleObject(thread, LONG_ENOUGH) == WAIT_OBJECT_0, "the thread ends by itself once all are done");    /* what it says comes last, and not at all if she is left before */
    check(chests_end() && ended == CHESTS, "in the end all are given back");
    check(!strncmp(said, "Chests give way in 4 outfits, in 100 frames: worked out by the graphics card in ", 80), "it says how many there were, and by what");
}
static void left_meanwhile(void)
{
    all_four();
    chests_begin();
    comes_next();
    check(!chests_end() && !ended, "who leaves while one is still being worked out is told so, and nothing that it looks at is given back");
    HANDLE its = thread;
    SetEvent(may_end);
    check(WaitForSingleObject(its, LONG_ENOUGH) == WAIT_OBJECT_0 && begun == 1 && !said[0], "no other is begun after that");
    check(chests_end() && ended == 1, "and then it can be left");

    all_four();
    takes = LONGEST_LEAVE / 5;
    chests_begin();
    comes_next();
    check(chests_end() && begun == 1 && ended == 1, "for one that is nearly done it is waited");
}
static void as_the_card_fails(void)
{
    all_four();
    takes = 1, card_fails_at = 2;
    chests_begin();
    check(chests_wait_for(3), "without the card it goes on");
    WaitForSingleObject(thread, LONG_ENOUGH);
    check(strstr(said, "in 4 outfits") && strstr(said, "worked out by the graphics card, and in C once that failed, in"), "and says that both had a part in it");
    chests_end();
}
static void without_memory(void)
{
    all_four();
    takes = 1, lacks_memory = 1;
    chests_begin();
    check(chests_wait_for(3) && chests_dent(0) && chests_dent(2), "if there is no memory for one, all others are worked out");
    check(!chests_wait_for(1) && !chests_dent(1) && chests_nth(1), "and that one is drawn as without");
    check(strstr(line, "no memory") && strstr(line, "Somebody") && ended == 1, "it says whose it was, and gives back what it took");
    WaitForSingleObject(thread, LONG_ENOUGH);
    check(strstr(said, "in 3 outfits") != NULL, "and does not count it");
    chests_end();
}

int main(void)
{
    has_begun = CreateEventW(NULL, FALSE, FALSE, NULL), may_end = CreateEventW(NULL, FALSE, FALSE, NULL);
    what_is_worn_comes_first();
    left_meanwhile();
    as_the_card_fails();
    without_memory();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
