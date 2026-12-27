/* inflate.c: unpacks what was packed by "deflate" (RFC 1951), as in .zip and .npz files.
 * In:     the packed bytes
 * Out:    the bytes as they were
 * Test:   tests/6_check/test_check.c */
#include "inflate.h"
#include <string.h>

/* The numbers here are those of RFC 1951. A symbol below ENDS_BLOCK is a byte; one above says to repeat what came before: how much, and from how far back. */
enum { LONGEST_CODE = 15, SYMBOLS = 288, DISTANCES = 32, LENGTH_CODES = 19, ENDS_BLOCK = 256, LENGTHS = 29, DISTANCES_USED = 30 };

struct packed { const uint8_t *next, *end; uint32_t held; int count; bool is_wrong; };    /* held: bits taken from the bytes and not used yet */
struct unpacked { uint8_t *all; size_t size, room; };
struct codes { uint16_t so_long[LONGEST_CODE + 1], symbols[SYMBOLS]; };                   /* how many codes are so long; their symbols in the order of the codes */

static uint32_t bits(struct packed *p, int count)
{
    while (p->count < count) {
        if (p->next == p->end) { p->is_wrong = true; return 0; }
        p->held |= (uint32_t)*p->next++ << p->count;
        p->count += 8;
    }
    uint32_t value = p->held & ((1u << count) - 1);
    p->held >>= count;
    p->count -= count;
    return value;
}

static void codes_from(const uint8_t *lengths, int count, struct codes *c)
{
    uint16_t at[LONGEST_CODE + 2] = { 0 };
    memset(c, 0, sizeof *c);
    for (int i = 0; i < count; i++) c->so_long[lengths[i]]++;
    c->so_long[0] = 0;
    for (int n = 1; n <= LONGEST_CODE; n++) at[n + 1] = at[n] + c->so_long[n];
    for (int i = 0; i < count; i++) if (lengths[i]) c->symbols[at[lengths[i]]++] = (uint16_t)i;
}

/* Codes of one length follow each other, and those of the next go on behind them. */
static int symbol(struct packed *p, const struct codes *c)
{
    int code = 0, first = 0, before = 0;
    for (int n = 1; n <= LONGEST_CODE && !p->is_wrong; n++) {
        code |= (int)bits(p, 1);
        if (code - first < c->so_long[n]) return c->symbols[before + code - first];
        before += c->so_long[n];
        first = (first + c->so_long[n]) << 1;
        code <<= 1;
    }
    p->is_wrong = true;
    return ENDS_BLOCK;
}

static bool repeat(struct unpacked *u, size_t length, size_t back)
{
    if (back > u->size || length > u->room - u->size) return false;
    uint8_t *to = u->all + u->size;
    if (back == 1) memset(to, to[-1], length);    /* so nearly all of an outline is packed */
    else for (size_t i = 0; i < length; i++) to[i] = to[i - back];
    u->size += length;
    return true;
}

static bool take_coded(struct packed *p, const struct codes *symbols, const struct codes *distances, struct unpacked *u)
{
    static const uint16_t LENGTH[LENGTHS] = { 3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258 };
    static const uint8_t LENGTH_BITS[LENGTHS] = { 0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0 };
    static const uint16_t DISTANCE[DISTANCES_USED] = { 1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577 };
    static const uint8_t DISTANCE_BITS[DISTANCES_USED] = { 0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13 };
    for (;;) {
        int s = symbol(p, symbols);
        if (p->is_wrong) return false;
        if (s == ENDS_BLOCK) return true;
        if (s < ENDS_BLOCK) {
            if (u->size == u->room) return false;
            u->all[u->size++] = (uint8_t)s;
            continue;
        }
        s -= ENDS_BLOCK + 1;
        if (s >= LENGTHS) return false;
        size_t length = LENGTH[s] + bits(p, LENGTH_BITS[s]);
        int d = symbol(p, distances);
        if (p->is_wrong || d >= DISTANCES_USED) return false;
        size_t back = DISTANCE[d] + bits(p, DISTANCE_BITS[d]);
        if (p->is_wrong || !repeat(u, length, back)) return false;
    }
}

static bool take_stored(struct packed *p, struct unpacked *u)    /* as it is, from the next whole byte on */
{
    p->held = 0;
    p->count = 0;
    if (p->end - p->next < 4) return false;
    size_t size = p->next[0] | (size_t)p->next[1] << 8, turned_round = p->next[2] | (size_t)p->next[3] << 8;
    p->next += 4;
    if (size != (turned_round ^ 0xFFFF) || size > (size_t)(p->end - p->next) || size > u->room - u->size) return false;
    memcpy(u->all + u->size, p->next, size);
    p->next += size;
    u->size += size;
    return true;
}

static bool take_fixed(struct packed *p, struct unpacked *u)
{
    uint8_t lengths[SYMBOLS];
    struct codes symbols, distances;
    for (int i = 0; i < SYMBOLS; i++) lengths[i] = i < 144 ? 8 : i < 256 ? 9 : i < 280 ? 7 : 8;
    codes_from(lengths, SYMBOLS, &symbols);
    for (int i = 0; i < DISTANCES_USED; i++) lengths[i] = 5;
    codes_from(lengths, DISTANCES_USED, &distances);
    return take_coded(p, &symbols, &distances, u);
}

static bool take_with_own_codes(struct packed *p, struct unpacked *u)
{
    static const uint8_t ORDER[LENGTH_CODES] = { 16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15 };
    enum { SAME_AGAIN = 16, FEW_WITHOUT = 17, MANY_WITHOUT = 18 };
    uint8_t lengths[SYMBOLS + DISTANCES] = { 0 };
    struct codes of_lengths, symbols, distances;
    int symbol_count = (int)bits(p, 5) + 257, all = symbol_count + (int)bits(p, 5) + 1, length_count = (int)bits(p, 4) + 4, i = 0;
    if (symbol_count > SYMBOLS || p->is_wrong) return false;
    for (int k = 0; k < length_count; k++) lengths[ORDER[k]] = (uint8_t)bits(p, 3);
    codes_from(lengths, LENGTH_CODES, &of_lengths);
    memset(lengths, 0, sizeof lengths);
    while (i < all) {
        int s = symbol(p, &of_lengths), times = 1;
        uint8_t length = (uint8_t)s;
        if (s == SAME_AGAIN) { if (!i) return false; length = lengths[i - 1]; times = 3 + (int)bits(p, 2); }
        else if (s == FEW_WITHOUT) { length = 0; times = 3 + (int)bits(p, 3); }
        else if (s == MANY_WITHOUT) { length = 0; times = 11 + (int)bits(p, 7); }
        if (p->is_wrong || i + times > all) return false;
        while (times--) lengths[i++] = length;
    }
    codes_from(lengths, symbol_count, &symbols);
    codes_from(lengths + symbol_count, all - symbol_count, &distances);
    return take_coded(p, &symbols, &distances, u);
}

bool inflate(const uint8_t *packed, size_t size, uint8_t *to, size_t room)
{
    struct packed p = { packed, packed + size, 0, 0, false };
    struct unpacked u = { to, 0, room };
    for (bool is_last = false; !is_last;) {
        is_last = bits(&p, 1) == 1;
        uint32_t kind = bits(&p, 2);
        if (p.is_wrong || kind == 3) return false;
        if (!(kind == 0 ? take_stored(&p, &u) : kind == 1 ? take_fixed(&p, &u) : take_with_own_codes(&p, &u))) return false;
    }
    return u.size == room;
}
