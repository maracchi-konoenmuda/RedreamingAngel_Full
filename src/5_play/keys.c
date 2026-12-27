/* keys.c: does what a key is for.
 * In:     a table with one line for each, and the keys that are pressed
 * Out:    what the table says is done
 * Test:   tests/5_play/test_review.c */
#include "keys.h"

static const struct key *keys;
static int count;

void keys_start(const struct key *table, int how_many) { keys = table; count = how_many; }

void keys_press(WPARAM key, bool with_shift, bool again)
{
    for (int i = 0; i < count; i++) {
        const struct key *k = &keys[i];
        if (!k->does || k->key != key || (k->how & (with_shift ? KEY_ALONE : KEY_WITH_SHIFT)) || (again && !(k->how & KEY_GOES_ON))) continue;
        k->does();
        return;
    }
}
