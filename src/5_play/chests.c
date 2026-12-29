/* chests.c: works out beside the picture how the chests of the dancers give way to their arms, one after another, in all frames of their dance.
 * In:     each dancer whose chest gives way, in each outfit, and her dance in it; which of these are worn
 * Out:    of each how it is drawn, as soon as it is there; and one line that says how long all of them took
 * Test:   tests/5_play/test_chests.c
 *
 * One thread does it, with some cores. At the window all of these come after whatever else runs on the computer; in a hidden run they do not, as there the picture waits for them, and on a crowded computer that
 * would be for minutes. What it has made is not changed any more once done is set, so the picture reads it without waiting. */
#include "chests.h"
#include "card.h"
#include "memory.h"
#include "report.h"
#include "soft_chest.h"
#include "times.h"
#include <windows.h>
#include <omp.h>
#include <process.h>
#include <stdlib.h>

enum { OF_ALL_CORES = 4, MOST_HANDS = 6 };                   /* it works on one core of so many, so that picture and song keep theirs, but on no more than that: only laying the cages and placing the bones go by cores, and gain little from more */
static const size_t ENOUGH = (size_t)64 << 20;               /* bytes, that have to be left before an outfit is begun and before it is made ready to be drawn. Both take less, in many small pieces that end the program if they are not there; for the few large ones between, the solver says so itself */
enum { LONGEST_LEAVE = 500 };                                /* ms; the window is gone by then, and nobody is to wait much longer for the program itself. The card takes up to 2 s for a long dance, and C minutes */

struct wanted {
    const struct character *her;
    const struct clip *clip;
    struct soft_chest *chest;
    struct soft_goes *goes;
    struct dent *dent;
    int nth;                                                 /* 0 until it is done; then the how manieth of all that was */
    bool worn, done;
};
static struct wanted wanted[MOST_DANCERS * OUTFITS_WORN];
static int count, count_done;
static HANDLE thread;                                        /* NULL: nothing is wanted, or it was left */
static bool leaves;
static SRWLOCK one_by_one = SRWLOCK_INIT;                    /* of worn, done, nth and leaves */
static CONDITION_VARIABLE is_done = CONDITION_VARIABLE_INIT;

int chests_add(const struct character *her, const struct clip *clip)
{
    if (count == _countof(wanted)) return NO_CHEST;
    wanted[count] = (struct wanted){ .her = her, .clip = clip };
    return count++;
}

void chests_wear(int number, bool worn)
{
    if (number == NO_CHEST) return;
    AcquireSRWLockExclusive(&one_by_one);
    wanted[number].worn = worn;
    ReleaseSRWLockExclusive(&one_by_one);
}

/* ---- Beside the picture ---- */

static bool is_left(void)
{
    AcquireSRWLockShared(&one_by_one);
    const bool is = leaves;
    ReleaseSRWLockShared(&one_by_one);
    return is;
}
static struct wanted *next_one(bool *worn)                   /* NULL if none is left to do, or nobody wants them any more */
{
    struct wanted *next = NULL;
    AcquireSRWLockShared(&one_by_one);
    for (int i = 0; i < count && !leaves; i++) if (!wanted[i].done && (!next || (wanted[i].worn && !next->worn))) next = &wanted[i];
    *worn = next && next->worn;
    ReleaseSRWLockShared(&one_by_one);
    return next;
}
static bool is_enough_left(void)
{
    void *some = room_if_any(ENOUGH, 1);
    free(some);
    return some != NULL;
}
/* Without memory for it she is drawn as without, and what was taken for it is given back: the picture needs it more. */
static void goes_without(struct wanted *w)
{
    static const char SAYS[] = "no memory for how a chest gives way: %s, %s";
    soft_goes_end(w->goes), soft_chest_end(w->chest);
    w->goes = NULL, w->chest = NULL;
    report_line(SAYS, w->her->name, w->her->name + NAME_ROOM);
    report_say(SAYS, w->her->name, w->her->name + NAME_ROOM);
}
static void work_out(struct wanted *w)
{
    if (!is_enough_left()) { goes_without(w); return; }
    w->chest = soft_chest_begin(w->her);
    if (!w->chest || is_left()) return;
    w->goes = soft_chest_solve(w->chest, w->clip, (struct frames){ 0, (int)w->clip->frames - 1 });
    if (!w->goes || !is_enough_left()) { goes_without(w); return; }
    w->dent = dent_begin(w->chest, w->goes);
}
static void all_hands_come(int priority)                     /* OpenMP keeps the same threads for whoever asks for them again */
{
#pragma omp parallel
    SetThreadPriority(GetCurrentThread(), priority);
}

static unsigned __stdcall work(void *nothing)
{
    const double began = times_now();
    double worn_after = 0;
    int by_card = 0, in_c = 0;                               /* outfits */
    unsigned frames = 0;
    bool worn;
    (void)nothing;
    /* With Microsoft's OpenMP this holds for the whole program and not for this thread alone. So every other loop of the viewer has to say itself how many cores it wants, as they all do. */
    omp_set_num_threads(max(1, min(min(omp_get_num_procs() / OF_ALL_CORES, MOST_HANDS), omp_get_max_threads())));
    if (!report_hidden()) all_hands_come(THREAD_PRIORITY_LOWEST);
    for (struct wanted *w; (w = next_one(&worn)) != NULL;) {
        work_out(w);
        AcquireSRWLockExclusive(&one_by_one);
        w->done = true, w->nth = ++count_done;
        ReleaseSRWLockExclusive(&one_by_one);
        WakeAllConditionVariable(&is_done);
        if (worn) worn_after = times_now() - began;
        if (w->dent) card() ? by_card++ : in_c++, frames = max(frames, w->clip->frames);    /* a card that failed is not there any more */
    }
    if (!report_hidden()) all_hands_come(THREAD_PRIORITY_NORMAL);    /* others may be given these threads next */
    if (by_card + in_c && !is_left())
        report_say("Chests give way in %d outfits, in %u frames: worked out %s in %.1f s, what is worn after %.1f s.", by_card + in_c, frames,
                   !in_c ? "by the graphics card" : !by_card ? "in C" : "by the graphics card, and in C once that failed,", times_now() - began, worn_after);
    return 0;
}

void chests_begin(void)
{
    if (!count) return;
    leaves = false;
    thread = (HANDLE)_beginthreadex(NULL, 0, work, NULL, 0, NULL);
    if (!thread) report_stop("Windows could not begin a thread for how the dancers' chests give way.");
}

/* ---- For the picture ---- */

struct dent *chests_dent(int number)
{
    if (number == NO_CHEST) return NULL;
    AcquireSRWLockShared(&one_by_one);
    struct dent *dent = wanted[number].done ? wanted[number].dent : NULL;
    ReleaseSRWLockShared(&one_by_one);
    return dent;
}
int chests_nth(int number)
{
    if (number == NO_CHEST) return 0;
    AcquireSRWLockShared(&one_by_one);
    const int nth = wanted[number].nth;
    ReleaseSRWLockShared(&one_by_one);
    return nth;
}
bool chests_wait_for(int number)
{
    if (number == NO_CHEST) return false;
    AcquireSRWLockExclusive(&one_by_one);
    while (!wanted[number].done) SleepConditionVariableSRW(&is_done, &one_by_one, INFINITE, 0);
    ReleaseSRWLockExclusive(&one_by_one);
    return wanted[number].dent != NULL;
}

bool chests_end(void)
{
    AcquireSRWLockExclusive(&one_by_one);
    leaves = true;
    ReleaseSRWLockExclusive(&one_by_one);
    if (thread && WaitForSingleObject(thread, LONGEST_LEAVE) != WAIT_OBJECT_0) return false;
    if (thread) CloseHandle(thread);
    thread = NULL;
    for (int i = 0; i < count; i++) {
        dent_end(wanted[i].dent);
        soft_goes_end(wanted[i].goes);
        soft_chest_end(wanted[i].chest);
    }
    count = count_done = 0;
    return true;
}
