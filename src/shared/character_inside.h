/* character_inside.h: what those who read a character or her dance share: character.c, outfit.c, cloths.c, dance_file.c, and src/0_separate for the earlier files.
 * In:     the file, as far as it is not read yet
 * Out:    its things one after another, or in plain words why it cannot be used
 * Test:   tests/5_play/test_outfits.c */
#pragma once
#include "character.h"

enum { COUNTS = 7 };                         /* bones, textures, materials, parts, shapes, clips, cloths */

/* From the counts to the shapes: all that is seen of her. It is laid out alike in the earlier files. c->defaults is set before, if this is another
 * outfit. Makes room for the clips, and reads none. */
bool character_read_body(struct character *c, struct reader *r);

bool outfit_read_shared(struct character *c, struct reader *r);      /* after the counts: what it shares with the default outfit */

bool cloths_check(const struct character *c, char *why);             /* what swings on her can swing by its settings; why has REASON_ROOM letters */

/* Puts the tracks of the default outfit's clip before its own, as far as this outfit has what they move. what: as for clip_read_tracks. */
bool outfit_join_clip(const struct character *c, struct clip *own, const struct clip *in_default, const char *what, char *why);
