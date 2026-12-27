/* character_inside.h: what character.c and outfit.c share while they read a file.
 * In:     the file, as far as it is not read yet
 * Out:    its things one after another, or in plain words why it cannot be used
 * Test:   tests/5_play/test_outfits.c */
#pragma once
#include "character.h"

enum { MOST_THINGS = 4096 };                 /* of each kind; no character of the game has a tenth of it */

/* Of an outfit: which of the default outfit's each of its things is, or -1; and the other way round. */
struct shared { const int32_t *bones, *textures, *shapes, *clips, *bones_here, *shapes_here; };

/* defaults: NULL while a default outfit is read. */
struct reader { const uint8_t *next; size_t left; char *why; const char *dance; const struct character *defaults; struct shared shared; };

bool refuse(char *why, const char *format, ...);                                           /* always gives back false */
const void *take(struct reader *r, size_t count, size_t size, const char *what);    /* the next so many things, or NULL if the file ends before */

bool outfit_read_shared(const struct character *c, struct reader *r);        /* after the counts: what it shares with the default outfit */
struct clip *outfit_wants(struct character *c, uint32_t clip, const struct reader *r);    /* where this clip belongs; NULL if she does not use it in her default outfit */
bool outfit_join_clip(const struct character *c, struct clip *own, struct reader *r);     /* adds what the default outfit's clip moves */
