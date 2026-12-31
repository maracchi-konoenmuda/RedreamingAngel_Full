/* test_hall_memory.c: has the graphics card run out of memory at each thing that the ray-traced stage asks it for, and looks whether the plain floor goes on.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. Where no card traces rays, a line says that it was left out
 *
 * The card is not really filled up: the script's word "memory" has it refuse whatever is asked for after so many things. */
#include "hidden_viewer.h"
#include "made_up_hall.h"

#define SMALL "0 size 480 270\n0 key H\n"
enum { MOST_THINGS = 200 };                /* more than the made-up stage asks for until its first picture is there */
enum { WRITTEN = 1 << 16 };
static char script[WRITTEN];
static size_t used;

static void say(const char *format, ...)
{
    va_list values;
    va_start(values, format);
    used += (size_t)vsprintf_s(script + used, WRITTEN - used, format, values);
    va_end(values);
}
static double picture_at(int nth) { return nth / 60.0; }    /* s; the made-up clock's */

static int is_hall(int nth)
{
    const char *view = nth_shown("\nview ", nth);
    return view && !strncmp(view, "\nview ray-traced stage", 22);
}
/* Of the nth time that it was written down: the plain floor, and why it is no other. */
static int says_it_is_full(int nth)
{
    const char *view = nth_shown("\nview ", nth), *next = view ? strstr(view + 1, "\nview ") : NULL, *why = view ? strstr(view, "\nno ray-traced stage: ") : NULL;
    return why && !strncmp(view, "\nview plain floor", 17) && (!next || why < next) && strstr(why, "memory");
}

/* F8 with a card that gives nothing, then one thing, then two, and so on until the stage is there. */
static int until_it_is_there(const wchar_t *data)
{
    used = 0;
    say(SMALL "0 picture floor\n");
    for (int i = 0; i < MOST_THINGS; i++) say("%.6f memory %d\n%.6f key F8\n%.6f write\n%.6f key F8\n", picture_at(2 * i), i, picture_at(2 * i), picture_at(2 * i + 1), picture_at(2 * i + 1));
    show("hall-memory", data, script);
    int needs = 0;
    while (needs < MOST_THINGS && says_it_is_full(needs)) needs++;
    int there = 1;
    for (int i = needs; i < MOST_THINGS; i++) there = there && is_hall(i);
    printf("the stage asks the card for %d things until its first picture is there\n", needs);
    check(needs > 40 && needs < MOST_THINGS && there, "whatever the card refuses, F8 says that its memory is full and the plain floor goes on; and with enough the stage is shown");
    return needs;
}

static double holds(int nth)               /* MB of the card's memory */
{
    double mb = -1;
    const char *at = nth_shown("\nholds ", nth);
    if (at) sscanf(at, "\nholds %lf", &mb);
    check(mb > 0, "it is written down how much of the card's memory the viewer has");
    return mb;
}

/* What a refusal leaves behind: nothing, or it would grow from one to the next. And F8 brings the stage as if nothing had been. */
static void nothing_is_left(const wchar_t *data, int needs)
{
    enum { TIMES = 12 };
    used = 0;
    say("0 size 1280 720\n0 key H\n0 key F8\n0 picture never-refused\n0.5 key F8\n0.5 picture floor\n");
    show("hall-memory-kept", data, script);
    struct picture never = open_picture("never-refused");
    used = 0;
    say("0 size 1280 720\n0 key H\n");
    for (int i = 0; i < TIMES; i++) {
        const double at = i / 10.0;
        /* The first two before the pictures of the window's size are asked for, the others among these, which are the largest things. What the driver keeps for itself once rays were sorted, some 165 MB
         * whatever the size, is there after the first already. */
        say("%.6f memory %d\n%.6f key F8\n%.6f write\n%.6f times\n", at, i < 2 ? needs - 20 : needs - 1 - i % 6, at, at + 0.05, at + 0.05);
    }
    say("10 memory all\n10 key F8\n10 picture at-last\n10 write\n");
    show("hall-memory-kept", data, script);
    int full = 0;
    for (int i = 0; i < TIMES; i++) full += says_it_is_full(i);
    const double early = holds(1), late = holds(TIMES - 1);
    if (late - early > 4) printf("the viewer had %.1f MB of the card after 2 refusals, and %.1f after %d\n", early, late, TIMES);
    check(full == TIMES && late - early <= 4, "a stage that was refused gives back all that it had");
    struct picture at_last = open_picture("at-last");
    check(is_hall(TIMES) && same_picture(&never, &at_last), "and once the card has memory again, F8 shows the stage as if nothing had been");
}

/* The stage is shown, and then the window grows, or CUDA has its turn, while the card is full. */
static void while_it_is_shown(const wchar_t *data)
{
    enum { TIMES = 30 };                   /* more than all pictures of the two stages that go by the window's size, and CUDA's turns */
    show("hall-memory-floor", data, "0 size 960 540\n0 key H\n0 picture floor\n");
    struct picture floor = open_picture("floor");
    used = 0;
    say("0 key H\n");
    for (int i = 0; i < TIMES; i++) {
        const double at = 10 * i;          /* s; what was said before is gone by then */
        say("%.6f size 480 270\n%.6f memory all\n%.6f key F8\n%.6f write\n%.6f size 960 540\n%.6f memory %d\n%.6f picture grown-%d\n%.6f memory 0\n%.6f write\n", at, at, at, at + 0.1, at + 0.1, at + 0.1, i, at + 0.1, i, at + 0.1, at + 0.2);
    }
    show("hall-memory-grown", data, script);
    int before = 1, after = 1, same = 0;
    for (int i = 0; i < TIMES; i++) {
        before = before && is_hall(2 * i);
        after = after && says_it_is_full(2 * i + 1);
        char name[32];
        sprintf_s(name, sizeof name, "grown-%d", i);
        struct picture grown = open_picture(name);
        same += same_picture(&grown, &floor);
        free(grown.pixels);
    }
    /* The window's own pictures come first, and for them the stage has to make way; nothing is asked of itself then. */
    const char *first = nth_shown("\nno ray-traced stage: ", 0);
    check(first && strstr(first, "in a window of this size") && strstr(first, "in a window of this size") < strchr(first + 1, '\n'), "a stage makes way for the pictures that the window itself needs");
    printf("%d of %d windows that grew showed the plain floor at once\n", same, TIMES);
    check(before && after, "if the card is full while the stage is shown, the plain floor goes on and it is said why, and F8 brings the stage back each time");
    check(same > 20 && same < TIMES, "the very picture that it was refused in is one of the plain floor, whole and right; and with enough memory the stage stays");
}

static int no_rays(const wchar_t *data)
{
    show("hall-able", data, "0 key F8\n0 write\n");
    return strstr(shown, "cannot trace rays") != NULL;
}

int main(void)
{
    const wchar_t *data = made_up_data("hall-memory");
    write_hall(data);
    if (no_rays(data)) {
        printf("Left out: no graphics card here traces rays.\n");
        return finish();
    }
    const int needs = until_it_is_there(data);
    nothing_is_left(data, needs);
    while_it_is_shown(data);
    return finish();
}
