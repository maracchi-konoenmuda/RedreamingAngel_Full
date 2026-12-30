/* hands_file.h: a .hands: the hands of all dancers of the rehearsal video as WiLoR read them from its pictures. src/1_hands writes it.
 * In:     a .hands
 * Out:    what is in it, or why it cannot be used
 * Test:   tests/1_hands/test_read_hands.c
 *
 * .hands, "SUN HAND": file_hands; the dancers' names, NAME_ROOM letters each; and of each dancer, side (left first), frame, size and joint where it is, three numbers of 4 bytes.
 * Little-endian, without gaps, and behind file_head of form.h. Places are metres from the wrist as the camera sees them: x to the right, y down, z away. A left hand is a left one: what the
 * model was shown mirrored is turned back. Where nothing was read all three are not a number. */
#pragma once
#include "reader.h"
#include <stdint.h>

extern const struct file_kind HANDS_FILE;

/* The wrist, and four joints of each finger from the thumb to the little one: its root, two more, and its tip. */
enum { HAND_WRIST, HAND_FINGERS, HAND_FINGER_JOINTS = 4, HAND_JOINTS = HAND_FINGERS + 5 * HAND_FINGER_JOINTS };
enum { HAND_SIZES = 3 };                         /* so many times each hand is cut out, each time wider. How far these answers lie apart says how sure the model is */
struct file_hands { int32_t first, frames, dancers; float wide[HAND_SIZES]; };    /* first: which frame of the video, counted from 0; wide: of each size, how many times as wide as a hand is long */

typedef const float hand_seen[HAND_JOINTS][3];
struct hands { const uint8_t *file; const struct file_hands *head; const char (*names)[NAME_ROOM]; hand_seen *all; };
bool hands_open(const wchar_t *path, struct hands *h, char why[REASON_ROOM]);
void hands_close(struct hands *h);
int hands_whose(const struct hands *h, const char *dancer);                      /* -1 if she is not in it */
/* In a frame of the video; NULL if nothing was read there. */
hand_seen *hands_at(const struct hands *h, int dancer, int side, int frame, int size);
