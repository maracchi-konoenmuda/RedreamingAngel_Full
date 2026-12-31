/* tsume.h: which stretch of a move is its tsume, by how fast something goes: the whole body, or one joint.
 * In:     how fast it is in each frame of the move
 * Out:    the first and the last frame of the tsume, and how long the tame before it is
 * Test:   tests/7_flow/test_flow.c
 *         Of single joints it is tested by tests/7_ways/test_ways.c. */
#pragma once

static const double OF_THE_FASTEST = 0.5;             /* in the tsume it is faster than this share of its fastest */
static const double SHORTEST_TAME = 0.25;             /* beats; what is shorter is only how a tsume begins */

struct tsume { int fastest, first, last; };           /* frames of the move, counted from 0 */
int fastest_in(const double *speeds, int count);
/* ends: the frame, at or after the last one, until which the tsume may go on. */
struct tsume tsume_of(const double *speeds, int count, int ends);
static inline int tame_of(int slow_frames, double beat) { return slow_frames >= SHORTEST_TAME * beat ? slow_frames : 0; }    /* slow_frames: right before the tsume */
