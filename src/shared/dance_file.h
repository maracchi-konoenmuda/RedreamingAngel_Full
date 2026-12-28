/* dance_file.h: the dance of one character in one outfit. It is a file of its own, so that a new try at a section changes nothing else.
 * In:     a .dance file; form.h says how it is laid out
 * Out:    what moves her, frame by frame
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include "character.h"

struct dance { const uint8_t *file; struct clip clip; };    /* file: NULL if all of it is borrowed */

/* If it cannot be used, or was made for another version of her file, gives back false and says why in plain words.
 * in_default: NULL, or the dance of her default outfit if she wears another one: what it moves is moved here too. It has to stay open as long, and so does she. */
bool dance_file_open(const wchar_t *path, const struct character *her, const struct dance *in_default, struct dance *dance, char why[REASON_ROOM]);
/* Her dance in an outfit that has none of its own: all of that in her default outfit, in memory alone. The same has to stay open as long. */
bool dance_file_borrow(const struct character *her, const struct dance *in_default, struct dance *dance, char why[REASON_ROOM]);
void dance_file_close(struct dance *dance);
