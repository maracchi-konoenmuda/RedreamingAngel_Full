/* test_block.c: holds a bone's three views against each other, and all bones of made-up dancers, as the graphics card and C work them out at once, against what the skeleton gives bone by bone.
 * In:     src/shared/bone.h, block.c and what they need; build/card.dll if it was built, and a card if there is one
 * Out:    ends with 1 if anything is wrong. Where there is no card it says so, and only C is tested */
#include <windows.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#undef far                                                   /* words of 16-bit Windows */
#undef near
#define CARD_LIBRARY L"..\\card.dll"                         /* a test lies one folder deeper than the programs */
#include "../../src/shared/card.c"
void in_memory_asked_card(double seconds) { (void)seconds; }    /* in place of the memory of make.exe */
#include "../../src/shared/block.c"
#include "../../src/shared/memory.c"
#include "../../src/shared/exact.h"

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }
static double by_chance(void) { static unsigned long long is = 20261231; is = is * 6364136223846793005ull + 1442695040888963407ull; return (double)(is >> 40) / (1 << 23) - 1; }    /* the same each time; from -1 to 1 */
static struct vec any_vec(double far) { const struct vec v = { by_chance() * far, by_chance() * far, by_chance() * far }; return v; }
static struct quat any_quat(void) { return unit_quat((struct quat){ by_chance(), by_chance(), by_chance(), by_chance() }); }
static double off(struct vec a, struct vec b) { return long_is(minus(a, b)); }
static const struct vec AS_BUILT = { 1, 1, 1 };
static const double SAME = 1e-14;                            /* m, at places some metres away */

static void three_views(void)
{
    union bone_matrix b;
    for (int i = 0; i < 3; i++) for (int k = 0; k < 4; k++) b.row[i][k] = 10 * i + k;
    double register_has[4];
    _mm256_storeu_pd(register_has, b.registers[2]);
    check(b.rows[1].way.x == 10 && b.rows[1].way.z == 12 && b.rows[1].at == 13 && register_has[0] == 20 && register_has[3] == 23, "matrix, vectors and registers are the same numbers");
    check(off(bone_is_at(&b), (struct vec){ 3, 13, 23 }) == 0, "where the bone is stands in the last column");
}

static void as_a_group(void)
{
    double worst = 0;
    for (int n = 0; n < 1000; n++) {
        const struct vec outer_at = any_vec(2), inner_at = any_vec(2), v = any_vec(1), size = { 1.5, 0.5, 2 };
        const struct quat outer_turn = any_quat(), inner_turn = any_quat();
        union bone_matrix outer, inner, all, way_back, nothing, larger;
        bone_make(&outer, outer_at, outer_turn, AS_BUILT);
        bone_make(&inner, inner_at, inner_turn, AS_BUILT);
        bone_both(&all, &outer, &inner);
        const struct vec by_turns = plus(outer_at, turn_vec(outer_turn, plus(inner_at, turn_vec(inner_turn, v))));
        worst = fmax(worst, off(bone_carries(&all, v), by_turns));
        bone_back(&way_back, &all);
        worst = fmax(worst, off(bone_carries(&way_back, by_turns), v));
        bone_both(&nothing, &way_back, &all);
        worst = fmax(worst, off(bone_carries(&nothing, v), v));
        worst = fmax(worst, ends_apart(bone_turn(&all), both(outer_turn, inner_turn)));
        bone_make(&larger, inner_at, inner_turn, size);
        worst = fmax(worst, off(bone_carries(&larger, v), plus(inner_at, turn_vec(inner_turn, (struct vec){ v.x * size.x, v.y * size.y, v.z * size.z }))));
    }
    printf("  a thousand bones: off by %.2g at most\n", worst);
    check(worst < SAME, "two combined carry a point as one after the other does, the way back undoes it, and the turn comes out again");
}

/* What makes bones a group, of a million threes of them: whatever is worked out in this order or that is the same but for rounding, and what carries nothing changes no bit. */
static void a_million_bones(void)
{
    enum { MANY = 1000000 };
    static const double ROUNDS_TO = 2e-14;                   /* m, and of a turn's columns; at places up to 9 m away, where a last bit is 1.8e-15 */
    const struct vec nowhere = { 0, 0, 0 };
    double worst = 0;
    bool still = true, by_the_words = true;
    union bone_matrix a, b, c, ab, bc, first, last, way_back, nothing;
    bone_make(&nothing, nowhere, NO_TURN, AS_BUILT);
    for (int n = 0; n < MANY; n++) {
        bone_make(&a, any_vec(3), any_quat(), AS_BUILT);
        bone_make(&b, any_vec(3), any_quat(), AS_BUILT);
        bone_make(&c, any_vec(3), any_quat(), AS_BUILT);
        bone_both(&ab, &a, &b);
        bone_both(&bc, &b, &c);
        bone_both(&first, &ab, &c);
        bone_both(&last, &a, &bc);
        for (int i = 0; i < 12; i++) worst = fmax(worst, fabs(first.row[0][i] - last.row[0][i]));
        bone_back(&way_back, &a);
        bone_both(&first, &way_back, &a);
        bone_both(&last, &a, &way_back);
        for (int i = 0; i < 12; i++) worst = fmax(worst, fmax(fabs(first.row[0][i] - nothing.row[0][i]), fabs(last.row[0][i] - nothing.row[0][i])));
        bone_both(&first, &nothing, &a);
        bone_both(&last, &a, &nothing);
        for (int i = 0; i < 12; i++) still &= first.row[0][i] == a.row[0][i] && last.row[0][i] == a.row[0][i];
        for (int i = 0; i < 3; i++) for (int k = 0; k < 4; k++) {    /* the registers against the sums as they are written for the card */
            const double sum = a.row[i][0] * b.row[0][k] + a.row[i][1] * b.row[1][k] + a.row[i][2] * b.row[2][k] + (k == 3 ? a.row[i][3] : 0);
            by_the_words &= !memcmp(&sum, &ab.row[i][k], sizeof sum);
        }
    }
    printf("  a million threes of bones: off by %.2g at most\n", worst);
    check(worst < ROUNDS_TO, "of three the first two may be combined first or the last two, and the way back undoes a bone from either side");
    check(still, "a bone that changes nothing changes no number of another, before it or behind it");
    check(by_the_words, "four sums at a time in a register are those sums one by one, to the last bit");
}

/* ---- Blocks ---- */

enum { DANCERS = 3, FRAMES = 700 };
static const int BONES_OF[DANCERS] = { 40, 7, 111 };
static int parents[DANCERS][128];
static struct on_parent any_hung(void) { return (struct on_parent){ any_vec(0.4), any_quat(), AS_BUILT }; }

static void add_all(struct block *b, bool as_built)
{
    for (int d = 0; d < DANCERS; d++) {
        for (int k = 0; k < BONES_OF[d]; k++) parents[d][k] = k ? (int)(fabs(by_chance()) * k * 0.999) : -1;
        block_add(b, BONES_OF[d], parents[d], as_built, FRAMES - 13 * d);
    }
}
static double by_the_skeleton(const struct block *b, bool *same_turns)    /* m; the most by which a bone is elsewhere than bone after bone gives it */
{
    double worst = 0;
    static struct vec at[128];
    static struct quat round[128];
    for (int p = 0; p < b->part_count; p++) for (int f = 0; f < b->parts[p].frames; f++) {
        const long long from = block_at(b, p, f);
        for (int k = 0; k < b->parts[p].bones; k++) {
            const struct on_parent *h = &b->hung[from + k];
            const int on = b->parents[b->parts[p].parents + k];
            at[k] = on < 0 ? h->place : plus(at[on], turn_vec(round[on], h->place));    /* as skeleton.c has it */
            round[k] = on < 0 ? h->turn : unit_quat(both(round[on], h->turn));
            worst = fmax(worst, off(at[k], bone_is_at(&b->is[from + k])));
            *same_turns &= !memcmp(&round[k], &b->round[from + k], sizeof *round);
        }
    }
    return worst;
}

static void all_at_once(bool as_built)    /* as_built: whether it is said that nobody is made larger or smaller, though nobody is in either */
{
    struct block on_card = { 0 }, here = { 0 };
    bool same_turns = true;
    add_all(&on_card, as_built);
    for (int d = 0; d < DANCERS; d++) block_add(&here, BONES_OF[d], parents[d], as_built, FRAMES - 13 * d);
    block_room(&on_card, true);
    block_room(&here, false);
    for (long long i = 0; i < here.bones; i++) on_card.hung[i] = here.hung[i] = any_hung();
    block_work(&on_card);
    block_work(&here);
    printf("  %lld bones, %s\n", here.bones, on_card.on_card ? "on the card and in C" : "in C alone");
    check(!memcmp(on_card.is, here.is, here.bones * sizeof *here.is) && !memcmp(on_card.round, here.round, here.bones * sizeof *here.round), "the card and C give the same bytes");
    const double off_by = by_the_skeleton(&here, &same_turns);
    check(as_built ? off_by == 0 : off_by < SAME, "every bone is where it is bone after bone, to the last bit if nobody is made larger or smaller");
    check(same_turns, "and turned as there to the last bit");
    block_end(&on_card);
    block_end(&here);
}

/* Whatever a file could say of a bone, and more: turns that are not 1 long, sizes from nothing to a thousand and below 0, a zero with a sign, numbers near the least there are. */
static double anything(double far)
{
    static const double ODD[] = { 0, -0.0, 1, -1, 1e-300, 5e-324, 1e-9, 1000, 0.1, -1e-160 };
    const int which = (int)(fabs(by_chance()) * 5 * _countof(ODD));
    return which < _countof(ODD) ? ODD[which] : by_chance() * far;
}
static void any_bones_at_all(void)
{
    enum { PEOPLE = 6, LONG_FOR = 1500, MOST_BONES = 320 };    /* as many bones as the largest of the three has */
    struct block on_card = { 0 }, here = { 0 };
    static int on[PEOPLE][MOST_BONES];
    for (int p = 0; p < PEOPLE; p++) {
        const int bones = MOST_BONES - 50 * p;
        for (int k = 0; k < bones; k++) on[p][k] = k ? (int)(fabs(by_chance()) * min(k, 9)) + k - min(k, 9) : -1;    /* long chains, as hair is */
        block_add(&on_card, bones, on[p], p % 2, LONG_FOR);
        block_add(&here, bones, on[p], p % 2, LONG_FOR);
    }
    block_room(&on_card, true);
    block_room(&here, false);
    for (int p = 0; p < PEOPLE; p++) for (long long i = block_at(&here, p, 0); i < block_at(&here, p, LONG_FOR); i++) {
        struct on_parent *h = &here.hung[i];
        h->place = (struct vec){ anything(0.5), anything(0.5), anything(0.5) };
        h->turn = (struct quat){ anything(1), anything(1), anything(1), anything(1) };
        h->size = p % 2 ? AS_BUILT : (struct vec){ by_chance() < 0.9 ? 1 : anything(2), 1, by_chance() < 0.9 ? 1 : anything(2) };
        on_card.hung[i] = *h;
    }
    block_work(&on_card);
    block_work(&here);
    long long apart = 0, no_numbers = 0;
    for (long long i = 0; i < here.bones; i++) {
        bool is_number = true;
        for (int k = 0; k < 12; k++) is_number &= isfinite(here.is[i].row[0][k]);
        no_numbers += !is_number;
        apart += is_number && (memcmp(&on_card.is[i], &here.is[i], sizeof *here.is) || memcmp(&on_card.round[i], &here.round[i], sizeof *here.round));
    }
    printf("  %lld bones of any kind, %lld of them beyond all numbers, %s\n", here.bones, no_numbers, on_card.on_card ? "on the card by the plain sums and in C by registers" : "in C alone: no card");
    check(!apart, "the card and C give the same bytes, whatever a bone is");
    check(no_numbers < here.bones / 100, "and nearly all of them are numbers");
    block_end(&on_card);
    block_end(&here);
}

static void against_each_other(bool asks_card)
{
    enum { BONE = 6, FRAME = 311 };
    struct block b = { 0 };
    int chain[BONE + 2];
    for (int k = 0; k < BONE + 2; k++) chain[k] = k - 1;
    for (int part = 0; part < 4; part++) block_add(&b, BONE + 2, chain, false, FRAMES);
    block_room(&b, asks_card);
    for (long long i = 0; i < b.bones / 2; i++) b.hung[i] = b.hung[i + b.bones / 2] = any_hung();
    struct on_parent *of = &b.hung[block_at(&b, 3, FRAME) + BONE];    /* of the second dancer in the other dance */
    of->place.x += 0.002;
    of[1].turn = both(turn_of((struct vec){ 0, 0.01, 0 }), of[1].turn);
    struct frame_apart *apart = room_for(2 * FRAMES, sizeof *apart);
    block_apart(&b, apart);
    int others = 0;
    for (int i = 0; i < 2 * FRAMES; i++) others += i != FRAMES + FRAME && (apart[i].off || apart[i].askew || apart[i].others);
    const struct frame_apart *a = &apart[FRAMES + FRAME];
    check(!others, "frames that are alike are alike to the last bit");
    check(fabs(a->off - 0.002) < 1e-12 && a->off_bone == BONE && fabs(4 * asin(a->askew / 2) - 0.01) < 1e-12 && a->askew_bone == BONE + 1, "the one that is not says which bone is elsewhere, which is turned, and how far");
    check(a->others == 5 && fabs(a->off_sum - 0.004) < 1e-12, "and how many numbers differ: one of the place, four of the turn; the bone that hangs on it goes along");
    free(apart);
    block_end(&b);
}

int main(void)
{
    three_views();
    as_a_group();
    all_at_once(false);
    all_at_once(true);
    against_each_other(true);
    against_each_other(false);
    a_million_bones();
    any_bones_at_all();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
