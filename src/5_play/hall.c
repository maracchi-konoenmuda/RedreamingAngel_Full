/* hall.c: the ray-traced stage beside the plain floor: which of the two is seen, and why there is no ray-traced one.
 * In:     the dance's text, the stage's files, and that F8 is pressed
 * Out:    whether it is shown; words for the window if it cannot be
 * Test:   tests/5_play/test_hall.c
 *
 * Its files are read when it is asked for the first time, beside the dance, which goes on: who never presses F8 waits for nothing and loses no memory. */
#include "hall.h"
#include "card.h"
#include "gpu_rays.h"
#include "hall_grain.h"
#include "hall_draw.h"
#include "hall_layout.h"
#include "notice.h"
#include "report.h"
#include <process.h>

enum state { NOT_READ, BEING_READ, BEING_TAKEN, READY };    /* read by the thread, and then taken over by the card */

static const struct dance_text *text;
static const wchar_t *data;
static struct figure *const (*figures)[OUTFITS_WORN];
static enum state state;
static bool wanted;                        /* it is shown as soon as it is ready */
static char why_not[REASON_ROOM];          /* empty, or why it could not be shown when it was asked for last */
static bool to_say_cleaner;                /* F9 was pressed */
static bool filming;                       /* F9 has to wait */
static bool to_say;                        /* the window does not know that yet */
static struct hall_set set;
static HANDLE thread;
static bool was_read;                      /* by the thread, before it ended; if not, why_not says what is wrong */

static void cannot(void)
{
    state = NOT_READ;                      /* once what is missing is there, F8 finds it */
    wanted = false;
    to_say = true;
}

/* All that was taken of it. The next F8 begins from its files. */
static void let_go(void)
{
    gpu_finish();
    hall_draw_free();
    hall_set_free(&set);
    gpu_rays_stop();
    state = NOT_READ;
}

/* The window's own pictures come first: they are asked for while the hall may still hold most of the memory. */
static bool make_way(void)
{
    if (state != BEING_TAKEN && state != READY) return false;
    let_go();
    if (!wanted) return true;              /* nobody sees it go, and the next F8 reads it again */
    refuse(why_not, "The graphics card has not enough memory for it in a window of this size. Close other programs that use the card, or make the window smaller, and press F8 again.");
    cannot();
    return true;
}

void hall_start(const struct dance_text *of, const wchar_t *from, struct figure *const (*worn)[OUTFITS_WORN])
{
    text = of; data = from; figures = worn;
    gpu_when_full(make_way);
}

static unsigned __stdcall read_set(void *nothing)
{
    (void)nothing;
    card();                                /* it takes a moment to open */
    was_read = hall_set_read(&set, data, text->big_screen[0] ? text->big_screen : NULL, why_not);
    return 0;
}

static void begin(void)
{
    why_not[0] = 0;
    if (text->dancer_count > HALL_MOST_DANCERS) { refuse(why_not, "It holds %d dancers, and this dance has %d.", HALL_MOST_DANCERS, text->dancer_count); cannot(); return; }
    if (!gpu_rays_start(why_not)) { cannot(); return; }
    thread = (HANDLE)_beginthreadex(NULL, 0, read_set, NULL, 0, NULL);
    if (!thread) { refuse(why_not, "Windows could not begin a thread that reads it."); cannot(); return; }
    state = BEING_READ;
}

void hall_show_or_not(void)
{
    wanted = !wanted;
    notice_end();
    if (!wanted) return;
    if (state == NOT_READ) begin();
    else if (state == READY) hall_draw_anew();
}

static void go_on(bool waits)
{
    if (state == BEING_READ) {
        if (WaitForSingleObject(thread, waits ? INFINITE : 0) != WAIT_OBJECT_0) return;
        CloseHandle(thread);
        thread = NULL;
        if (!was_read) { cannot(); return; }
        if (!hall_grain_start(why_not)) { let_go(); cannot(); return; }
        state = BEING_TAKEN;
    }
    while (state == BEING_TAKEN) {
        const enum hall_taken taken = hall_draw_take(&set, figures, text->dancer_count, why_not);
        if (taken == HALL_REFUSED) { let_go(); cannot(); return; }
        if (taken == HALL_ALL_TAKEN) { state = READY; notice_end(); }
        if (!waits) return;
    }
    if (state == READY && hall_draw_went_wrong()) {
        strcpy_s(why_not, sizeof why_not, hall_draw_went_wrong());
        let_go();
        cannot();
    }
}

void hall_clean_otherwise(void)
{
    if (!wanted || filming) return;
    hall_draw_clean_by((hall_draw_cleaned_by() + 1) % DLSS_WAYS);
    to_say_cleaner = true;
}

/* Who takes the grain out, or why DLSS does not. */
static void say_cleaner(struct window_size window)
{
    wchar_t says[REASON_ROOM + 128];
    if (hall_draw_why_no_dlss()[0]) {
        swprintf_s(says, _countof(says), L"DLSS cannot be used, and our own cleaning goes on.\n%hs", hall_draw_why_no_dlss());
        hall_draw_clean_by(DLSS_NOT);      /* with this it has been said */
    } else if (to_say_cleaner) swprintf_s(says, _countof(says), L"Cleaned by: %s", dlss_name(hall_draw_cleaned_by()));
    else return;
    to_say_cleaner = false;
    notice_say(says, window);
}

void hall_pass(struct window_size window, bool waits)
{
    go_on(waits);
    say_cleaner(window);
    if (to_say) {
        wchar_t says[REASON_ROOM + 64];
        swprintf_s(says, _countof(says), L"The ray-traced stage cannot be shown.\n%hs", why_not);
        notice_say(says, window);
        to_say = false;
    } else if (wanted && state != READY && !notice_words()) notice_say(L"The ray-traced stage is being read.", window);
}

/* A film has time for our own cleaning with many samples, which is the cleaner one: so it looks the same whatever F9 says. */
void hall_for_film(bool is)
{
    static enum dlss_way chosen;           /* before the film, and again after it */
    if (is) chosen = hall_draw_cleaned_by();
    hall_draw_clean_by(is ? DLSS_NOT : chosen);
    hall_draw_for_film(is);
    filming = is;
}

bool hall_shown(void) { return wanted && state == READY && !hall_draw_went_wrong(); }
const char *hall_why_not(void) { return state == NOT_READ && why_not[0] ? why_not : state == READY && wanted ? hall_draw_went_wrong() : NULL; }

bool hall_fits(struct window_size window, struct picture_size picture)
{
    if (!hall_shown()) return false;
    gpu_fit((struct gpu_size){ window.width, window.height }, (struct gpu_size){ picture.width, picture.height });
    if (!hall_shown()) return false;       /* it had to make way */
    if (hall_draw_fit(picture, why_not)) return true;
    let_go();
    cannot();
    return false;
}

void hall_write_down(void)
{
    if (hall_shown() && hall_draw_cleaned_by() != DLSS_NOT) report_line("view ray-traced stage, %u samples, %ls", hall_draw_samples(), dlss_name(hall_draw_cleaned_by()));
    else if (hall_shown()) report_line("view ray-traced stage, %u samples", hall_draw_samples());
    else report_line("view plain floor");
    if (hall_why_not()) report_line("no ray-traced stage: %s", hall_why_not());
}

void hall_stop(void)
{
    if (thread) { WaitForSingleObject(thread, INFINITE); CloseHandle(thread); }
    hall_draw_free();
    hall_set_free(&set);
    gpu_rays_stop();
}
