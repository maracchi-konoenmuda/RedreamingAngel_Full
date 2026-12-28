/* faces.h: which face each dancer has in any frame, as the text of the faces says. A frame goes by the text alone, so a section can be asked for by itself.
 * In:     the text; the dancers; the dance as it was before it had faces, and the movement whose mouths have the words
 * Out:    how much there is of each shape of a face
 * Test:   tests/4_join/test_faces.c */
#pragma once
#include "anew.h"
#include "face_book.h"

struct faces;
struct faces *faces_open(const struct anew *a, const struct faces_text *text, char why[REASON_ROOM]);    /* NULL if something is missing */
void faces_close(struct faces *faces);
void face_in(const struct faces *faces, int dancer, int frame, double *shapes);    /* frame: of the timeline; shapes: room for all that she has */
const struct dance_text *faces_dance(const struct faces *faces);
const struct dance *faces_before(const struct faces *faces, int dancer);          /* her dance before it had faces; NULL if the text names none */
