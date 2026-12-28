/* edge_words.h: the text that calls places of the dancers sharp, ridged or round, where the angle between their triangles does not tell.
 * In:     a file such as dances/redreaming-angel.edges, which also explains its words
 * Out:    what it says of a bone, a thing or a material of somebody, or in plain words what is wrong in it
 * Test:   tests/shared/test_finer.c */
#pragma once
#include "form.h"
#include "reason.h"
#include <wchar.h>

enum edges_are { EDGES_AS_FOUND, EDGES_SHARP, EDGES_RIDGED, EDGES_ROUND };    /* as found: the angle says it; ridged: a smaller angle is enough */
enum edges_by { BY_BONE, BY_THING, BY_MATERIAL };    /* a thing: all triangles that hang together and are of one material. It goes by the bone that carries most of it */
enum { MOST_EDGE_LINES = 256 };      /* far more than places that anybody looks at one by one */
struct edge_line { enum edges_are are; enum edges_by by; char who[NAME_ROOM], what[NAME_ROOM], of[NAME_ROOM]; };    /* what: the name of a bone or a material; of: the material, if a line about a bone or a thing names one. * stands for any letters, ? for one */
struct edge_words { int count; struct edge_line lines[MOST_EDGE_LINES]; };

bool edge_words_open(const wchar_t *path, struct edge_words *words, char why[REASON_ROOM]);    /* a text that is not there says nothing, and that is no fault */
void edge_words_beside(const wchar_t *dance, wchar_t *path, size_t room);                    /* the dance's text, but ending in .edges */

/* The last line that fits counts. words may be NULL. name: of the bone, or once more the material */
enum edges_are edge_words_of(const struct edge_words *words, enum edges_by by, const char *who, const char *name, const char *material);
