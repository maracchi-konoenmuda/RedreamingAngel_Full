/* list.c: writes the list of the clips that are gone, clip by clip, and of those that are left.
 * In:     earlier files
 * Out:    a text for the owner. It holds the game's names, so it is private
 * Test:   tests/0_separate/test_separate.c */
#include "list.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

enum { LONGEST_LINE = 2048 };    /* bytes; three names and a file's name take less */

static bool say(struct list *list, const char *format, ...)
{
    if (list->room - list->used < LONGEST_LINE) {
        size_t room = 2 * list->room + LONGEST_LINE;
        char *larger = realloc(list->text, room);
        if (!larger) return false;
        list->text = larger;
        list->room = room;
    }
    va_list values;
    va_start(values, format);
    int length = _vsnprintf_s(list->text + list->used, LONGEST_LINE, _TRUNCATE, format, values);
    va_end(values);
    if (length > 0) list->used += (size_t)length;
    return length >= 0;
}

static bool say_those(struct list *list, const struct earlier *e, enum fate fate, const char *what)
{
    if (!say(list, "\n%s: %u\n", what, e->count[fate])) return false;
    for (uint32_t i = 0; i < e->her.clip_count; i++) {
        const struct file_earlier_clip *clip = e->clips[i].head;
        if (e->clips[i].fate == fate && !say(list, "  %s  (%.*s: %.*s)%s\n", clip->name, NAME_ROOM - 1, clip->group, NAME_ROOM - 1, clip->plain,
                                             fate == STAYS && clip->fights ? ", though marked as fighting" : "")) return false;
    }
    return true;
}

bool list_add(struct list *list, const struct earlier *e, const wchar_t *file, const wchar_t *dance)
{
    return say(list, "%s==== %ls: %u clips before, %u now ====\n", list->used ? "\n\n" : "", file, e->her.clip_count, e->count[STAYS])
        && say_those(list, e, FIGHTS, "Gone, as they fight")
        && say_those(list, e, HOLDS_NOTHING, "Gone, as they hold no movement")
        && say_those(list, e, STAYS, "Kept")
        && say(list, "\nThe dance, now in %ls:\n  %s\n", dance, e->clips[e->dance].head->name);
}

void list_free(struct list *list)
{
    free(list->text);
    *list = (struct list){ 0 };
}
