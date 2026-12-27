/* head.h: which way a head looks.
 * In:     a part of a character, and where her bones are
 * Out:    where the head is that the part belongs to, and where its front, left and top are
 * Test:   tests/5_play/test_face.c */
#pragma once
#include "character.h"
#include "layout.h"

struct head_values head_of(const struct part *part, const struct matrix *places);
