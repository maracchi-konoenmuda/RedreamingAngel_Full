/* files.h: what this step and its launcher hand to each other: hands.c writes the one file and reads the other, hands.py the other way round.
 * In:     nothing
 * Out:    how both files are laid out
 * Test:   tests/1_hands/test_read_hands.c
 *
 * What is to be cut out, "SUN CUTS": file_cuts; so many file_cut, those of an earlier frame first.
 * What was read,         "SUN CUTR": how many, 4 bytes; and of each cut-out, in the same order, HAND_JOINTS places of three numbers, 4 bytes each: metres as the model has them, in the cut-out as
 *                        it saw it: x to the right, y down, z away; a left hand is still mirrored.
 * Little-endian, without gaps, and behind file_head of form.h. */
#pragma once
#include <stdint.h>

struct file_cuts { int32_t first, frames, count; };                            /* first: which frame of the video, counted from 0 */
struct file_cut { int32_t frame, is_left; float x, y, wide; };                 /* frame: counted from first; its middle and how wide it is, pixels of the video's picture. A left hand is to be mirrored, as the model knows only right ones */
