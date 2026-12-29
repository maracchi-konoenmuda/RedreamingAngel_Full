/* in_floats.h: places in the cage round a soft chest, in floats, by the same words for C and for the graphics card.
 * In:     metres, in floats
 * Out:    the same. The card is 64 times as quick in floats, and a place in the cage is told to 0.00003 mm by them
 * Test:   tests/shared/test_soft_chest.c */
#pragma once
#include "both_ways.h"
#include <stdint.h>

struct vecf { float x, y, z; };
BOTH_WAYS struct vecf vecf_is(float x, float y, float z) { struct vecf s; s.x = x; s.y = y; s.z = z; return s; }
BOTH_WAYS struct vecf vecf_plus(struct vecf a, struct vecf b) { return vecf_is(a.x + b.x, a.y + b.y, a.z + b.z); }
BOTH_WAYS struct vecf vecf_less(struct vecf a, struct vecf b) { return vecf_is(a.x - b.x, a.y - b.y, a.z - b.z); }
BOTH_WAYS struct vecf vecf_by(struct vecf a, float by) { return vecf_is(a.x * by, a.y * by, a.z * by); }
BOTH_WAYS float vecf_inner(struct vecf a, struct vecf b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
BOTH_WAYS struct vecf vecf_across(struct vecf a, struct vecf b) { return vecf_is(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
BOTH_WAYS float vecf_long(struct vecf a) { return sqrtf(vecf_inner(a, a)); }
BOTH_WAYS struct vecf vecf_towards(struct vecf a, struct vecf b, float share) { return vecf_plus(a, vecf_by(vecf_less(b, a), share)); }
BOTH_WAYS struct vecf vecf_unit(struct vecf a) { const float l = vecf_long(a); return l > 0 ? vecf_by(a, 1 / l) : a; }
BOTH_WAYS float least_float(float a, float b) { return a < b ? a : b; }
BOTH_WAYS float most_float(float a, float b) { return a > b ? a : b; }

/* What is 0 or more stands in the same order as its bits do as a whole number. */
BOTH_WAYS uint32_t bits_of(float f) { union { float f; uint32_t u; } both; both.f = f; return both.u; }
BOTH_WAYS float float_of(uint32_t u) { union { float f; uint32_t u; } both; both.u = u; return both.f; }
