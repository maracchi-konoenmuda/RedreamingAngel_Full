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

static int no_rays(const char *name, const wchar_t *data)
{
    show(name, data, "0 key F8\n0 write\n");
    return strstr(shown, "cannot trace rays") != NULL;
}
