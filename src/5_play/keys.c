/* keys.c: does what a key is for, and shows them all.
 * In:     a table with one line for each, and the keys that are pressed
 * Out:    what the table says is done; the list, drawn into the picture
 * Test:   tests/5_play/test_review.c */
#include "keys.h"
#include "report.h"
#include "words.h"

/* In units, as in the timeline: a pixel of an ordinary screen, and more on a higher window. */
enum { LETTERS = 15, SMALLEST_LETTERS = 8, EDGE = 14 };    /* smaller ones cannot be read, and are cut off by the timeline instead */
enum { LIST_ROOM = 8192 };                                 /* letters in a column; some hundred lines */

static const struct key *keys;
static int count;
static bool shown;

/* What it was drawn for; it is made anew only when that changes. */
static struct words list_of_keys;
static struct size { int width, height, picture_height; UINT dots_per_inch; } made_for;

void keys_start(const struct key *table, int how_many) { keys = table; count = how_many; }

static void forget(void)
{
    if (list_of_keys.letters) gpu_finish();
    words_free(&list_of_keys);
}
void keys_stop(void) { forget(); }

void keys_press(WPARAM key, bool with_shift, bool again)
{
    for (int i = 0; i < count; i++) {
        const struct key *k = &keys[i];
        if (!k->does || k->key != key || (k->how & (with_shift ? KEY_ALONE : KEY_WITH_SHIFT)) || (again && !(k->how & KEY_GOES_ON))) continue;
        k->does();
        return;
    }
}

void keys_show_or_not(void) { shown = !shown; }
bool keys_shown(void) { return shown; }

static void make(struct size size)
{
    static wchar_t pressed[LIST_ROOM], what[LIST_ROOM];
    pressed[0] = what[0] = 0;
    for (int i = 0; i < count; i++) {
        if (!keys[i].what[0]) continue;
        const wchar_t *before = i > 0 ? L"\n" : L"";
        size_t in_pressed = wcslen(pressed), in_what = wcslen(what);
        _snwprintf_s(pressed + in_pressed, LIST_ROOM - in_pressed, _TRUNCATE, L"%s%s", before, keys[i].pressed);
        _snwprintf_s(what + in_what, LIST_ROOM - in_what, _TRUNCATE, L"%s%s", before, keys[i].what);
    }
    forget();
    list_of_keys = words_that_fit((const wchar_t *const[]){ pressed, what }, 2, LETTERS, SMALLEST_LETTERS, EDGE, words_unit(size.picture_height, size.dots_per_inch),
                                  size.width, size.height);
    made_for = size;
}

void keys_draw(ID3D12GraphicsCommandList *list, int width, int height, int picture_width, int picture_height, UINT dots_per_inch)
{
    struct size size = { width, height, picture_height, dots_per_inch };
    if (!list_of_keys.letters || memcmp(&size, &made_for, sizeof size)) make(size);
    words_draw(&list_of_keys, list, picture_width, picture_height);
}

void keys_write_down(void)
{
    for (int i = 0; i < count; i++) if (keys[i].what[0]) report_line("key %ls: %ls", keys[i].pressed, keys[i].what);
}
