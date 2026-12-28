/* unpack.c: turns packed textures into plain pixels, exactly as every graphics card does.
 * In:     blocks of 16 bytes, each for 4 by 4 pixels: BC7 for colors, BC6H for what a cloth is made of
 * Out:    red, green, blue and alpha of each pixel, a byte each; of BC6H the red alone, which says the stuff
 * Test:   tests/9_clean/test_clean.c
 *
 * As Microsoft writes down both forms ("BC7 Format", "BC6H Format"). A block has two or more colors as its ends, and says of each pixel how far it lies between them;
 * it can have two or three pairs of them, and then a table says which pixels go by which. */
#include "unpack.h"
#include <string.h>

struct bits { const uint8_t *from; int at; };
static int take_bits(struct bits *b, int count)
{
    int value = 0;
    for (int i = 0; i < count; i++, b->at++) value |= (b->from[b->at / 8] >> b->at % 8 & 1) << i;
    return value;
}

/* ---- Which pixel goes by which pair ---- */

/* With two pairs: a bit for each pixel, the first the lowest. */
static const uint16_t BY_TWO[64] = {
    0xcccc, 0x8888, 0xeeee, 0xecc8, 0xc880, 0xfeec, 0xfec8, 0xec80, 0xc800, 0xffec, 0xfe80, 0xe800, 0xffe8, 0xff00, 0xfff0, 0xf000,
    0xf710, 0x008e, 0x7100, 0x08ce, 0x008c, 0x7310, 0x3100, 0x8cce, 0x088c, 0x3110, 0x6666, 0x366c, 0x17e8, 0x0ff0, 0x718e, 0x399c,
    0xaaaa, 0xf0f0, 0x5a5a, 0x33cc, 0x3c3c, 0x55aa, 0x9696, 0xa55a, 0x73ce, 0x13c8, 0x324c, 0x3bdc, 0x6996, 0xc33c, 0x9966, 0x0660,
    0x0272, 0x04e4, 0x4e40, 0x2720, 0xc936, 0x936c, 0x39c6, 0x639c, 0x9336, 0x9cc6, 0x817e, 0xe718, 0xccf0, 0x0fcc, 0x7744, 0xee22,
};
/* With three: two bits for each. */
static const uint32_t BY_THREE[64] = {
    0xaa685050, 0x6a5a5040, 0x5a5a4200, 0x5450a0a8, 0xa5a50000, 0xa0a05050, 0x5555a0a0, 0x5a5a5050, 0xaa550000, 0xaa555500, 0xaaaa5500, 0x90909090, 0x94949494, 0xa4a4a4a4, 0xa9a59450, 0x2a0a4250,
    0xa5945040, 0x0a425054, 0xa5a5a500, 0x55a0a0a0, 0xa8a85454, 0x6a6a4040, 0xa4a45000, 0x1a1a0500, 0x0050a4a4, 0xaaa59090, 0x14696914, 0x69691400, 0xa08585a0, 0xaa821414, 0x50a4a450, 0x6a5a0200,
    0xa9a58000, 0x5090a0a8, 0xa8a09050, 0x24242424, 0x00aa5500, 0x24924924, 0x24499224, 0x50a50a50, 0x500aa550, 0xaaaa4444, 0x66660000, 0xa5a0a5a0, 0x50a050a0, 0x69286928, 0x44aaaa44, 0x66666600,
    0xaa444444, 0x54a854a8, 0x95809580, 0x96969600, 0xa85454a8, 0x80959580, 0xaa141414, 0x96960000, 0xaaaa1414, 0xa05050a0, 0xa0a5a5a0, 0x96000000, 0x40804080, 0xa9a8a9a8, 0xaaaaaa44, 0x2a4a5254,
};
/* The pixels whose number has one bit less, as it is known to be 0: always the first, and one more for each further pair. */
static const uint8_t SHORT_OF_TWO[64] = {
    15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 2, 8, 2, 2, 8, 8, 15, 2, 8, 2, 2, 8, 8, 2, 2,
    15, 15, 6, 8, 2, 8, 15, 15, 2, 8, 2, 2, 2, 15, 15, 6, 6, 2, 6, 8, 15, 15, 2, 2, 15, 15, 15, 15, 15, 2, 2, 15,
};
static const uint8_t SHORT_OF_THREE[2][64] = {
    { 3, 3, 15, 15, 8, 3, 15, 15, 8, 8, 6, 6, 6, 5, 3, 3, 3, 3, 8, 15, 3, 3, 6, 10, 5, 8, 8, 6, 8, 5, 15, 15,
      8, 15, 3, 5, 6, 10, 8, 15, 15, 3, 15, 5, 15, 15, 15, 15, 3, 15, 5, 5, 5, 8, 5, 10, 5, 10, 8, 13, 15, 12, 3, 3 },
    { 15, 8, 8, 3, 15, 15, 3, 8, 15, 15, 15, 15, 15, 15, 15, 8, 15, 8, 15, 3, 15, 8, 15, 8, 3, 15, 6, 10, 15, 15, 10, 8,
      15, 3, 15, 10, 10, 8, 9, 10, 6, 15, 8, 15, 3, 6, 6, 8, 15, 3, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 3, 15, 15, 8 },
};
static int pair_of(int pairs, int by, int pixel) { return pairs == 1 ? 0 : pairs == 2 ? BY_TWO[by] >> pixel & 1 : (int)(BY_THREE[by] >> 2 * pixel & 3); }
static bool is_short(int pairs, int by, int pixel) { return !pixel || (pairs == 2 && pixel == SHORT_OF_TWO[by]) || (pairs == 3 && (pixel == SHORT_OF_THREE[0][by] || pixel == SHORT_OF_THREE[1][by])); }

/* How far a pixel lies from the one end to the other, in 64 parts, by its number of 2, 3 or 4 bits. */
static const uint8_t PARTS_OF_2[4] = { 0, 21, 43, 64 }, PARTS_OF_3[8] = { 0, 9, 18, 27, 37, 46, 55, 64 }, PARTS_OF_4[16] = { 0, 4, 9, 13, 17, 21, 26, 30, 34, 38, 43, 47, 51, 55, 60, 64 };
static int between_two(int a, int b, int number, int bits) { const int part = bits == 2 ? PARTS_OF_2[number] : bits == 3 ? PARTS_OF_3[number] : PARTS_OF_4[number]; return (a * (64 - part) + b * part + 32) >> 6; }

/* ---- BC7 ---- */

static const struct { int pairs, by_bits, turn_bits, choice_bits, color_bits, alpha_bits, last_bits, shared_last, bits, more_bits; } MODES[8] = {
    { 3, 4, 0, 0, 4, 0, 1, 0, 3, 0 }, { 2, 6, 0, 0, 6, 0, 0, 1, 3, 0 }, { 3, 6, 0, 0, 5, 0, 0, 0, 2, 0 }, { 2, 6, 0, 0, 7, 0, 1, 0, 2, 0 },
    { 1, 0, 2, 1, 5, 6, 0, 0, 2, 3 }, { 1, 0, 2, 0, 7, 8, 0, 0, 2, 2 }, { 1, 0, 0, 0, 7, 7, 1, 0, 4, 0 }, { 2, 6, 0, 0, 5, 5, 1, 0, 2, 0 },
};
static int to_8_bits(int value, int bits) { value <<= 8 - bits; return value | value >> bits; }

static void unpack_color_block(const uint8_t *block, rgba to[16])
{
    struct bits b = { block, 0 };
    int mode = 0;
    while (mode < 8 && !take_bits(&b, 1)) mode++;
    if (mode == 8) { memset(to, 0, 16 * sizeof *to); return; }    /* no such block is ever written */
    const int pairs = MODES[mode].pairs, by = take_bits(&b, MODES[mode].by_bits), turned = take_bits(&b, MODES[mode].turn_bits), choice = take_bits(&b, MODES[mode].choice_bits);
    int ends[6][4], color_bits = MODES[mode].color_bits, alpha_bits = MODES[mode].alpha_bits;
    for (int k = 0; k < 3; k++) for (int e = 0; e < 2 * pairs; e++) ends[e][k] = take_bits(&b, color_bits);
    for (int e = 0; e < 2 * pairs; e++) ends[e][3] = alpha_bits ? take_bits(&b, alpha_bits) : 255;
    if (MODES[mode].last_bits || MODES[mode].shared_last) {
        int last[6];
        for (int e = 0; e < 2 * pairs; e++) last[e] = MODES[mode].shared_last && e % 2 ? last[e - 1] : take_bits(&b, 1);
        for (int e = 0; e < 2 * pairs; e++) for (int k = 0; k < (alpha_bits ? 4 : 3); k++) ends[e][k] = ends[e][k] << 1 | last[e];
        color_bits++;
        if (alpha_bits) alpha_bits++;
    }
    for (int e = 0; e < 2 * pairs; e++) for (int k = 0; k < 4; k++) if (k < 3 || alpha_bits) ends[e][k] = to_8_bits(ends[e][k], k < 3 ? color_bits : alpha_bits);

    int numbers[2][16];
    const int bits[2] = { MODES[mode].bits, MODES[mode].more_bits };
    for (int list = 0; list < 2; list++) for (int i = 0; i < 16; i++) numbers[list][i] = bits[list] ? take_bits(&b, bits[list] - (list ? !i : is_short(pairs, by, i))) : 0;
    for (int i = 0; i < 16; i++) {
        const int *one = ends[2 * pair_of(pairs, by, i)], *other = one + 4;
        const int for_color = bits[1] && choice, for_alpha = bits[1] && !choice;    /* which of the two lists */
        for (int k = 0; k < 4; k++) { const int list = k < 3 ? for_color : for_alpha; to[i][k] = (uint8_t)between_two(one[k], other[k], numbers[list][i], bits[list]); }
        if (turned) { const uint8_t alpha = to[i][3]; to[i][3] = to[i][turned - 1]; to[i][turned - 1] = alpha; }
    }
}

static int at_least_one(int n) { return n < 1 ? 1 : n; }
void unpack_colors(const uint8_t *blocks, int wide, int high, rgba *to)
{
    const int across = at_least_one((wide + 3) / 4), down = at_least_one((high + 3) / 4);
    int row;
#pragma omp parallel for
    for (row = 0; row < down; row++) for (int column = 0; column < across; column++) {
        rgba is[16];
        unpack_color_block(blocks + ((size_t)row * across + column) * 16, is);
        for (int i = 0; i < 16; i++) if (row * 4 + i / 4 < high && column * 4 + i % 4 < wide) memcpy(to[(size_t)(row * 4 + i / 4) * wide + column * 4 + i % 4], is[i], sizeof *is);
    }
}

/* ---- BC6H ---- */

/* Each kind of block: the bits by which it is known, how many bits its first end has, how many the others have in red, whether these are only how far they are from the first, how many
 * pairs, and where the bits of red lie: r0 to r3 are the four ends, with the number of the bit; a stretch of bits from the lowest up, or down from the highest; and _ for so many of others. */
static const struct { int known_by, known_bits, first_bits, other_bits, pairs; bool from_first; const char *lies; } KINDS[14] = {
    { 0x00, 2, 10, 5, 2, true, "_3 r0:0-9 _20 r1:0-4 _25 r2:0-4 _1 r3:0-4 _1" },
    { 0x01, 2, 7, 6, 2, true, "_3 r0:0-6 _23 r1:0-5 _24 r2:0-5 r3:0-5" },
    { 0x02, 5, 11, 5, 2, true, "r0:0-9 _20 r1:0-4 r0:10 _24 r2:0-4 _1 r3:0-4 _1" },
    { 0x06, 5, 11, 4, 2, true, "r0:0-9 _20 r1:0-3 r0:10 _25 r2:0-3 _2 r3:0-3 _2" },
    { 0x0a, 5, 11, 4, 2, true, "r0:0-9 _20 r1:0-3 r0:10 _25 r2:0-3 _2 r3:0-3 _2" },
    { 0x0e, 5, 9, 5, 2, true, "r0:0-8 _21 r1:0-4 _25 r2:0-4 _1 r3:0-4 _1" },
    { 0x12, 5, 8, 6, 2, true, "r0:0-7 _22 r1:0-5 _24 r2:0-5 r3:0-5" },
    { 0x16, 5, 8, 5, 2, true, "r0:0-7 _22 r1:0-4 _25 r2:0-4 _1 r3:0-4 _1" },
    { 0x1a, 5, 8, 5, 2, true, "r0:0-7 _22 r1:0-4 _25 r2:0-4 _1 r3:0-4 _1" },
    { 0x1e, 5, 6, 6, 2, false, "r0:0-5 _24 r1:0-5 _24 r2:0-5 r3:0-5" },
    { 0x03, 5, 10, 10, 1, false, "r0:0-9 _20 r1:0-9 _20" },
    { 0x07, 5, 11, 9, 1, true, "r0:0-9 _20 r1:0-8 r0:10 _20" },
    { 0x0b, 5, 12, 8, 1, true, "r0:0-9 _20 r1:0-7 r0:11-10 _20" },
    { 0x0f, 5, 16, 4, 1, true, "r0:0-9 _20 r1:0-3 r0:15-10 _20" },
};

static int with_sign(int value, int bits) { return value & 1 << (bits - 1) ? value - (1 << bits) : value; }
static int full_size(int value, int bits) { return bits >= 15 || !value ? value : value == (1 << bits) - 1 ? 0xFFFF : ((value << 16) + 0x8000) >> bits; }

static void unpack_bright_block(const uint8_t *block, float to[16])
{
    struct bits b = { block, 0 };
    int known = take_bits(&b, 2), kind = 0, ends[4] = { 0 };
    if (known > 1) known |= take_bits(&b, 3) << 2;
    while (kind < 14 && KINDS[kind].known_by != known) kind++;
    if (kind == 14) { memset(to, 0, 16 * sizeof *to); return; }
    for (const char *p = KINDS[kind].lies; *p; p += strcspn(p, " "), p += *p == ' ') {
        if (*p == '_') { take_bits(&b, atoi(p + 1)); continue; }
        const int end = p[1] - '0', from = atoi(p + 3), dash = (int)strcspn(p, "- "), until = p[dash] == '-' ? atoi(p + dash + 1) : from;
        for (int bit = from;; bit += until > from ? 1 : -1) { ends[end] |= take_bits(&b, 1) << bit; if (bit == until) break; }
    }
    const int pairs = KINDS[kind].pairs, by = pairs == 2 ? take_bits(&b, 5) : 0, bits = pairs == 2 ? 3 : 4, first_bits = KINDS[kind].first_bits;
    for (int e = 1; e < 2 * pairs && KINDS[kind].from_first; e++) ends[e] = (ends[0] + with_sign(ends[e], KINDS[kind].other_bits)) & ((1 << first_bits) - 1);
    for (int e = 0; e < 2 * pairs; e++) ends[e] = full_size(ends[e], first_bits);
    for (int i = 0; i < 16; i++) {
        const int *one = ends + 2 * pair_of(pairs, by, i), number = take_bits(&b, bits - is_short(pairs, by, i));
        const int half = between_two(one[0], one[1], number, bits) * 31 >> 6;    /* a number of 16 bits: 5 for how large it is, 10 for its digits */
        to[i] = half >> 10 ? ldexpf((float)(1024 + (half & 1023)), (half >> 10) - 25) : ldexpf((float)(half & 1023), -24);
    }
}

void unpack_brightness(const uint8_t *blocks, int wide, int high, float *red)
{
    const int across = at_least_one((wide + 3) / 4), down = at_least_one((high + 3) / 4);
    int row;
#pragma omp parallel for
    for (row = 0; row < down; row++) for (int column = 0; column < across; column++) {
        float is[16];
        unpack_bright_block(blocks + ((size_t)row * across + column) * 16, is);
        for (int i = 0; i < 16; i++) if (row * 4 + i / 4 < high && column * 4 + i % 4 < wide) red[(size_t)(row * 4 + i / 4) * wide + column * 4 + i % 4] = is[i];
    }
}
