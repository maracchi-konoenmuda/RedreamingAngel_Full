/* edge_words.h: the text that calls places of the dancers sharp or round, where the angle between their triangles does not tell.
 * In:     a file such as dances/redreaming-angel.edges, which also explains its words
 * Out:    what it says of a bone or a material of somebody, or in plain words what is wrong in it
 * Test:   tests/shared/test_finer.c */
#pragma once
#include "form.h"
#include "reason.h"
#include <wchar.h>

enum edges_are { EDGES_AS_FOUND, EDGES_SHARP, EDGES_ROUND };    /* as found: the angle says it */
enum { MOST_EDGE_LINES = 256 };      /* far more than places that anybody looks at one by one */
struct edge_line { enum edges_are are; bool by_bone; char who[NAME_ROOM], what[NAME_ROOM]; };    /* what: the name of a bone or a material; * stands for any letters, ? for one */
struct edge_words { int count; struct edge_line lines[MOST_EDGE_LINES]; };

bool edge_words_open(const wchar_t *path, struct edge_words *words, char why[REASON_ROOM]);    /* a text that is not there says nothing, and that is no fault */
void edge_words_beside(const wchar_t *dance, wchar_t *path, size_t room);                    /* the dance's text, but ending in .edges */

/* The last line that fits counts. words may be NULL. */
enum edges_are edge_words_of(const struct edge_words *words, bool bone, const char *who, const char *name);
