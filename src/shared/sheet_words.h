/* sheet_words.h: the words in which the reference sheet is written as code: its titles, who stands on it, what is pointed at, and whose colors are shown.
 * In:     dances/<dance>/sheet.c, which includes this and declares the dancers and textures that it names
 * Out:    a library that gives out these calls from top to bottom (text_call.h), for src/9_sheet/sheet_text.c
 * Test:   tests/shared/test_text_code.c
 *
 *     static const struct who SOMEBODY = { "Somebody" };
 *     static const struct texture SLEEVES = { "Sleeves_D" };
 *
 *     THE_SHEET
 *     {
 *         outfit(DEFAULT);
 *         dancer(SOMEBODY);
 *         color(SLEEVES, 649, 986, "suit, blue half");
 *         point(0.03, 1.78, "horns");
 *     }
 *
 * What each says is told by src/9_sheet/README.md, "The words of the sheet". */
#pragma once
#include "text_words.h"

struct who { const char *name; };
struct texture { const char *name; };                            /* as the game calls it */
struct one_outfit { const char *name; };

static const struct one_outfit DEFAULT = { "default" }, MOONLIT = { "moonlit" };

static __inline void say_words(FROM, const char *word, const char *are) { SAY(called, word, some_words(are)); }
static __inline void say_dancer(FROM, struct who who) { SAY(called, "dancer", some_words(who.name)); }
static __inline void say_outfit(FROM, struct one_outfit which) { SAY(called, "outfit", a_name(which.name)); }
static __inline void say_color(FROM, struct texture of, int x, int y, const char *what) { SAY(called, "color", a_name(of.name), a_number(x), a_number(y), some_words(what)); }
static __inline void say_point(FROM, double aside, double up, const char *what) { SAY(called, "point", a_number(aside), a_number(up), some_words(what)); }

#define title(are) say_words(FROM_HERE, "title(" #are ")", "title", are)
#define outfit(which) say_outfit(FROM_HERE, "outfit(" #which ")", which)
#define about(are) say_words(FROM_HERE, "about(" #are ")", "about", are)
#define dancer(who_) say_dancer(FROM_HERE, "dancer(" #who_ ")", who_)
#define height(are) say_words(FROM_HERE, "height(" #are ")", "height", are)
#define color(of, x, y, what) say_color(FROM_HERE, "color(" #of ", " #x ", " #y ", " #what ")", of, x, y, what)
#define point(aside, up, what) say_point(FROM_HERE, "point(" #aside ", " #up ", " #what ")", aside, up, what)

#define THE_SHEET THE_TEXT(the_sheet_says)
