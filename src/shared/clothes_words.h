/* clothes_words.h: the words in which it is written as code what an outfit is made of that somebody made as a mod of the game.
 * In:     a file such as those in dances/outfits/, which includes this
 * Out:    a library that gives out these calls from top to bottom (text_call.h), for src/0_dress/clothes_text.c
 * Test:   tests/shared/test_text_code.c
 *
 *     THE_CLOTHES
 *     {
 *         outfit("Black");
 *         instead_of("Body_1");
 *         places("Position.buf");
 *         piece(43230, 1356, "belt 1");
 *     }
 *
 * What each says is told by src/0_dress/README.md, "The words of the clothes". A name stands here once only, so none has a type of its own. */
#pragma once
#include "text_words.h"

static __inline void say_words(FROM, const char *word, const char *are) { SAY(called, word, some_words(are)); }
static __inline void say_piece(FROM, long long first, long long count, const char *what) { SAY(called, "piece", a_number((double)first), a_number((double)count), some_words(what)); }

#define outfit(name) say_words(FROM_HERE, "outfit(" #name ")", "outfit", name)
#define character(file) say_words(FROM_HERE, "character(" #file ")", "character", file)
#define folder(name) say_words(FROM_HERE, "folder(" #name ")", "folder", name)
#define into(file) say_words(FROM_HERE, "into(" #file ")", "into", file)
#define instead_of(part) say_words(FROM_HERE, "instead_of(" #part ")", "instead-of", part)
#define leaves_off(part) say_words(FROM_HERE, "leaves_off(" #part ")", "leaves-off", part)
#define places(file) say_words(FROM_HERE, "places(" #file ")", "places", file)
#define weights(file) say_words(FROM_HERE, "weights(" #file ")", "weights", file)
#define uvs(file) say_words(FROM_HERE, "uvs(" #file ")", "uvs", file)
#define triangles(file) say_words(FROM_HERE, "triangles(" #file ")", "triangles", file)
#define colors(file) say_words(FROM_HERE, "colors(" #file ")", "colors", file)
#define normals(file) say_words(FROM_HERE, "normals(" #file ")", "normals", file)
#define made_of(file) say_words(FROM_HERE, "made_of(" #file ")", "made-of", file)
#define finish(file) say_words(FROM_HERE, "finish(" #file ")", "finish", file)
#define piece(first, count, what) say_piece(FROM_HERE, "piece(" #first ", " #count ", " #what ")", first, count, what)

#define THE_CLOTHES THE_TEXT(the_clothes_say)
