/* look_words.h: the words in which the look of the clothes is written as code: what is never touched in their colors, and what is mended.
 * In:     dances/<dance>/look.c, which includes this and declares the textures that it names
 * Out:    a library that gives out these calls from top to bottom (text_call.h), for src/9_clean/look_text.c
 * Test:   tests/shared/test_text_code.c
 *
 *     static const struct texture SLEEVES = { "Sleeves_D" };
 *
 *     THE_LOOK
 *     {
 *         texture(SLEEVES);
 *         leave(piece(60, 30), "worn round the hips");
 *         mend(ALONG, area(160, 1792, 192, 192), "stairs along an edge");
 *     }
 *
 * What each says is told by src/9_clean/README.md, "The words of the look". */
#pragma once
#include "text_words.h"

struct texture { const char *name; };                            /* as the game calls it */
struct area { int count; struct call_piece pieces[4]; };
struct piece { struct area is; };                                /* only for what is left alone */
struct way_to_mend { const char *name; };

static const struct area ALL = { 1, { { PIECE_NAME, "all", 0 } } };
static const struct way_to_mend ALONG = { "along" }, EVEN = { "even" };

/* Pixels of the texture. */
static __inline struct area area(int left, int top, int wide, int high) { return (struct area){ 4, { a_number(left), a_number(top), a_number(wide), a_number(high) } }; }
static __inline struct piece piece(int x, int y) { return (struct piece){ { 3, { a_name("piece"), a_number(x), a_number(y) } } }; }
static __inline struct area area_itself(struct area a) { return a; }
static __inline struct area area_of_piece(struct piece p) { return p.is; }

static __inline void say_texture(FROM, struct texture which) { SAY(called, "texture", a_name(which.name)); }
static __inline void say_where(FROM, const char *word, const char *first, struct area where, const char *folder, const char *what)
{
    struct call_piece pieces[7];
    int n = 0;
    if (first) pieces[n++] = a_name(first);
    for (int i = 0; i < where.count; i++) pieces[n++] = where.pieces[i];
    if (folder) pieces[n++] = a_name(folder);
    pieces[n++] = some_words(what);
    say(file, line, called, word, n, pieces);
}

static __inline void say_mend(FROM, struct way_to_mend how, struct area where, const char *what) { say_where(file, line, called, "mend", how.name, where, 0, what); }

#define texture(which) say_texture(FROM_HERE, "texture(" #which ")", which)
#define leave(where, why) say_where(FROM_HERE, "leave(" #where ", " #why ")", "leave", 0, _Generic((where), struct area: area_itself, struct piece: area_of_piece)(where), 0, why)
#define mend(how, where, what) say_mend(FROM_HERE, "mend(" #how ", " #where ", " #what ")", how, where, what)
#define painted(where, folder, what) say_where(FROM_HERE, "painted(" #where ", " #folder ", " #what ")", "painted", 0, where, folder, what)

#define THE_LOOK THE_TEXT(the_look_says)
