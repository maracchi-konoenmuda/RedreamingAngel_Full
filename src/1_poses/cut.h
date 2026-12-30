/* cut.h: a piece of a frame of the rehearsal video, enlarged and brightened so that a hand can be read.
 * In:     the frame, which piece of it, and where it belongs on a sheet
 * Out:    the piece, there
 * Test:   tests/1_poses/test_poses.c */
#pragma once
#include "canvas.h"
#include "filmed.h"

struct tile { int left, top, wide, high; };  /* pixels of the sheet */
struct piece { double middle[2], by; };      /* pixels of the video; by: so many pixels of the sheet for each */

void cut_out(struct canvas *canvas, const struct tile *tile, const struct filmed *film, int nth, const struct piece *piece);
