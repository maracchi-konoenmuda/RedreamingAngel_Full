/* words.h: the words that a mouth forms in a movement as it is stored, .motion.
 * In:     the file, and which shapes of the face have the vowels
 * Out:    how far each is formed, from 0 to 1, frame by frame
 * Test:   tests/4_join/test_faces.c */
#pragma once
#include "faces_text.h"

struct words { int frames; float *vowels[MOST_VOWELS]; };
bool words_open(const wchar_t *path, const struct faces_text *text, struct words *words, char why[REASON_ROOM]);
void words_close(struct words *words);
