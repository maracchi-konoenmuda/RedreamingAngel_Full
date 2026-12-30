/* hall_chance.c: numbers that look like chance and are the same each time: the Mersenne Twister, as Python has it.
 * In:     a number to begin with
 * Out:    the numbers that Python's random gives after random.seed of the same
 * Test:   tests/5_play/test_crowd.c
 *
 * All constants are those of Matsumoto and Nishimura's mt19937ar.c. */
#include "hall_chance.h"

enum { SHIFTED = 397 };

void hall_chance_begin(struct hall_chance *chance, uint32_t seed)
{
    uint32_t *m = chance->of, i = 1;
    m[0] = 19650218u;
    for (uint32_t k = 1; k < CHANCE_NUMBERS; k++) m[k] = 1812433253u * (m[k - 1] ^ (m[k - 1] >> 30)) + k;
    for (int k = 0; k < CHANCE_NUMBERS; k++) {
        m[i] = (m[i] ^ ((m[i - 1] ^ (m[i - 1] >> 30)) * 1664525u)) + seed;
        if (++i == CHANCE_NUMBERS) { m[0] = m[CHANCE_NUMBERS - 1]; i = 1; }
    }
    for (int k = 0; k < CHANCE_NUMBERS - 1; k++) {
        m[i] = (m[i] ^ ((m[i - 1] ^ (m[i - 1] >> 30)) * 1566083941u)) - i;
        if (++i == CHANCE_NUMBERS) { m[0] = m[CHANCE_NUMBERS - 1]; i = 1; }
    }
    m[0] = 0x80000000u;
    chance->next = CHANCE_NUMBERS;
}

static uint32_t bits(struct hall_chance *chance)
{
    uint32_t *m = chance->of;
    if (chance->next == CHANCE_NUMBERS) {
        for (int i = 0; i < CHANCE_NUMBERS; i++) {
            const uint32_t y = (m[i] & 0x80000000u) | (m[(i + 1) % CHANCE_NUMBERS] & 0x7fffffffu);
            m[i] = m[(i + SHIFTED) % CHANCE_NUMBERS] ^ (y >> 1) ^ (y & 1 ? 0x9908b0dfu : 0);
        }
        chance->next = 0;
    }
    uint32_t y = m[chance->next++];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680u;
    y ^= (y << 15) & 0xefc60000u;
    return y ^ (y >> 18);
}

float hall_chance_between(struct hall_chance *chance, double least, double most)
{
    const uint32_t high = bits(chance) >> 5, low = bits(chance) >> 6;    /* 53 bits in all, as many as a double has */
    return (float)(least + (most - least) * ((high * 67108864.0 + low) / 9007199254740992.0));
}
