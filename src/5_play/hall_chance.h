/* hall_chance.h: numbers that look like chance and are the same each time: the Mersenne Twister, as Python has it.
 * In:     a number to begin with
 * Out:    the numbers that Python's random gives after random.seed of the same
 * Test:   tests/5_play/test_crowd.c
 *
 * The crowd of the accepted design was placed by a Python script. Only by the same numbers does everyone stand where they stood there. */
#pragma once
#include <stdint.h>

enum { CHANCE_NUMBERS = 624 };
struct hall_chance { uint32_t of[CHANCE_NUMBERS]; int next; };

void hall_chance_begin(struct hall_chance *chance, uint32_t seed);
float hall_chance_between(struct hall_chance *chance, double least, double most);
