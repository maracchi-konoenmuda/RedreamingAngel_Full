/* steady.h: makes one reading of the three ways, by how steady each of them is.
 * In:     a dancer as each of the three ways has them, picture by picture, and where the hips of all three made one are
 * Out:    where the joints are and how they are turned, those made one, in which a way counts the less the more it shakes round that picture
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "seen.h"

void steady_make_one(struct seen *s);    /* all three ways have to be there, with their turns, and one with the middle place of the hips */
