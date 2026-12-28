/* put_on.h: the bytes of an outfit's file: the character's own things, with one part changed for the new clothes.
 * In:     a character in her default outfit, what the text of the clothes says, their shape and their textures
 * Out:    the file. All of hers that is not changed is the same in it, bit by bit, or is named as hers
 * Test:   tests/0_dress/test_dress.c */
#pragma once
#include "bytes.h"
#include "character.h"
#include "mesh.h"
#include "pictures.h"

/* What the text says of her, found in her file. */
struct place_of_clothes { uint32_t part, material; bool goes[MOST_THINGS]; };    /* goes: of each part, whether this outfit has it no more */
bool put_on_find(const struct character *her, const struct clothes_text *text, struct place_of_clothes *place, char why[REASON_ROOM]);

void put_on(const struct character *her, const char *outfit, const struct place_of_clothes *place, const struct mesh *mesh, const struct picture pictures[CLOTHES_PICTURES], struct bytes *b);    /* without the head; begin the bytes before. Without memory the program ends */
