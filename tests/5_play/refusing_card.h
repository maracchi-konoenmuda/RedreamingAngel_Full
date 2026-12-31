/* refusing_card.h: a script for a graphics card that says it is full, and what is seen of it.
 * In:     hidden_viewer.h, which has to come first
 * Out:    the script that say writes; and whether the ray-traced stage or the plain floor was seen, and why
 * Test:   tests/5_play/test_hall_memory.c, tests/5_play/test_hall_memory_shown.c
 *
 * The card is not really filled up: the script's word "memory" has it refuse whatever is asked for after so many things. */
#pragma once
#include <stdarg.h>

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

/* F8 with a card that gives so many things, 0 or 1, then two more, and so on until the stage is there. Two tests share them, and each asks in several runs, as all of them at once take too long on a busy computer.
 * Out: with so many it was there; with one less it may have been too. */
static int until_it_is_there(const char *name, const wchar_t *data, int first)
{
    enum { MOST_THINGS = 200, IN_A_RUN = 25 };    /* MOST_THINGS: more than the made-up stage asks for until its first picture is there */
    int given = first, full = IN_A_RUN, there = 1;
    while (full == IN_A_RUN && given < MOST_THINGS) {
        used = 0;
        say("0 size 480 270\n0 key H\n");
        for (int i = 0; i < IN_A_RUN; i++) {
            const double at = 2 * i / 60.0, next = (2 * i + 1) / 60.0;    /* s; a picture each, by the made-up clock */
            say("%.6f memory %d\n%.6f key F8\n%.6f write\n%.6f key F8\n", at, given + 2 * i, at, next, next);
        }
        show(name, data, script);
        full = 0;
        while (full < IN_A_RUN && says_it_is_full(full)) full++;
        for (int i = full; i < IN_A_RUN; i++) there = there && is_hall(i);
        given += 2 * full;
    }
    printf("the stage is there once the card gives %d things\n", given);
    check(given > 40 && given < MOST_THINGS && there, "whatever the card refuses, F8 says that its memory is full and the plain floor goes on; and with enough the stage is shown");
    return given;
}

static int no_rays(const char *name, const wchar_t *data)
{
    show(name, data, "0 key F8\n0 write\n");
    return strstr(shown, "cannot trace rays") != NULL;
}
