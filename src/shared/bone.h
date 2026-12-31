/* bone.h: how a bone is in the room. One type, three views of the same 96 bytes: twelve numbers, three rows, and three registers of the processor.
 * In:     metres, in doubles; a place, a turn and a size
 * Out:    what they come to as a matrix; two of them one after the other, the way back, a point carried along, and the turn as a quaternion
 * Test:   tests/shared/test_block.c
 *
 *                  her own x, y and z      where she is
 *
 *                |  a      b      c    |       l    |          a point (x, y, z) of the bone lies in the room at
 *     a bone  =  |  d      e      f    |       m    |              ( a x + b y + c z + l,
 *                |  g      h      i    |       n    |                d x + e y + f z + m,
 *                                                                    g x + h y + i z + n )
 *
 * Read down, the first three columns are the bone's own x, y and z as the room sees them, each as long as the bone is made larger that way, and the last is its
 * place. Read across, each row is what is asked of a point to give its new x, y or z.
 *
 * Bones are a group, as mathematics has it. Each of its laws is a function here and a test there:
 *
 *     bone_both       two, one after the other, are again one               (A B) p = A (B p)
 *                     and of three it is all the same which two go first    (A B) C = A (B C)
 *     bone_make       the one at no place, with no turn, changes nothing    1 A = A 1 = A
 *     bone_back       each has a way back, and with it changes nothing      A^-1 A = A A^-1 = 1       if it is made no larger or smaller
 *     bone_carries    what all this is done to: a point                     p  ->  A p
 *
 * So whatever is seen from the stage can be seen from a bone too, by the way back of that bone. A textbook calls the bones that are made no larger or smaller
 * SE(3), the turns and shifts of space.
 *
 * Turns are combined and eased as quaternions, 1 long: a mean of two matrices is no turn. Matrices carry the points.
 *
 * Read by C and by CUDA, and the same to the last digit from either, as both_ways.h says. Only C has registers; on the card the same bytes are four numbers. */
#pragma once
#include "both_ways.h"
#include <assert.h>
#include <stddef.h>

/* ---- One bone, three views ---- */

#ifdef __CUDACC__
struct alignas(32) four_numbers { double number[4]; };
#else
#include <immintrin.h>
#include <stdalign.h>
typedef __m256d four_numbers;                /* a register of AVX, which every processor since 2011 has. No product and sum in one step */
#endif

struct bone_row { struct vec way; double at; };    /* a new x, y or z: way times the point, plus at */

union bone_matrix {
    double          number[3][4];            /* twelve numbers:   number[row][column] */
    struct bone_row rows[3];                 /* three rows:       rows[0] gives the new x, rows[1] the new y, rows[2] the new z */
    four_numbers    registers[3];            /* three registers:  a whole row in each, for four sums at a time */
};

/* The card gets these bytes as they are, and both sides read this. */
static_assert(sizeof(union bone_matrix) == 96,       "a bone is three rows of four doubles, without a gap");
static_assert(alignof(union bone_matrix) == 32,      "a bone begins where a register may be read");
static_assert(sizeof(four_numbers) == 32,            "a register holds one row");
static_assert(sizeof(struct bone_row) == 32,         "a row is four doubles, without a gap");
static_assert(offsetof(struct bone_row, way) == 0,   "a row begins with its vector");
static_assert(offsetof(struct vec, x) == 0 && offsetof(struct vec, y) == 8 && offsetof(struct vec, z) == 16, "a vector is the first three numbers of its row");
static_assert(offsetof(struct bone_row, at) == 24,   "what is added is the fourth number of its row");

/* ---- What a bone says ---- */

/* One column, read down. 0, 1 and 2: her own x, y and z as the room sees them. 3: where she is. */
BOTH_WAYS struct vec bone_column(const union bone_matrix *b, int k) { return vec_is(b->number[0][k], b->number[1][k], b->number[2][k]); }
BOTH_WAYS struct vec bone_is_at(const union bone_matrix *b) { return bone_column(b, 3); }

/* A point seen from the bone, as it is seen from where the bone is:  p  ->  A p */
BOTH_WAYS struct vec bone_carries(const union bone_matrix *b, struct vec p)
{
    return vec_is(inner(b->rows[0].way, p) + b->rows[0].at,
                  inner(b->rows[1].way, p) + b->rows[1].at,
                  inner(b->rows[2].way, p) + b->rows[2].at);
}

/* How it is turned, if it is made no larger or smaller. */
BOTH_WAYS struct quat bone_turn(const union bone_matrix *b) { return turn_of_axes(bone_column(b, 0), bone_column(b, 1), bone_column(b, 2)); }

/* ---- The group ---- */

/* The bone at that place, with that turn and of that size: a point is made larger along the bone's own x, y and z, then turned, then put in its place.
 * q: 1 long. size: 1, 1, 1 for nearly all. At no place, with no turn and of size 1 it is the bone that changes nothing. */
BOTH_WAYS void bone_make(union bone_matrix *b, struct vec place, struct quat q, struct vec size)
{
    const double xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z;
    const double xy = q.x * q.y, xz = q.x * q.z, yz = q.y * q.z;
    const double xw = q.x * q.w, yw = q.y * q.w, zw = q.z * q.w;
    b->rows[0].way = vec_is((1 - 2 * (yy + zz)) * size.x,       2 * (xy - zw)  * size.y,       2 * (xz + yw)  * size.z);
    b->rows[1].way = vec_is(     2 * (xy + zw)  * size.x,  (1 - 2 * (xx + zz)) * size.y,       2 * (yz - xw)  * size.z);
    b->rows[2].way = vec_is(     2 * (xz - yw)  * size.x,       2 * (yz + xw)  * size.y,  (1 - 2 * (xx + yy)) * size.z);
    b->rows[0].at = place.x;
    b->rows[1].at = place.y;
    b->rows[2].at = place.z;
}

/* Two as one: first the inner one, then the outer one. Each row of the outer one is asked of all three rows of the inner one. to is neither of them. */
BOTH_WAYS void bone_both(union bone_matrix *to, const union bone_matrix *outer, const union bone_matrix *inner)
{
    for (int i = 0; i < 3; i++) {
        const double *row = outer->number[i];
#ifdef __CUDACC__
        for (int k = 0; k < 4; k++) to->number[i][k] = row[0] * inner->number[0][k] + row[1] * inner->number[1][k] + row[2] * inner->number[2][k] + (k == 3 ? row[3] : 0);
#else                                        /* the same sums in the same order, four at a time */
        const four_numbers x = _mm256_mul_pd(_mm256_set1_pd(row[0]), inner->registers[0]);
        const four_numbers y = _mm256_mul_pd(_mm256_set1_pd(row[1]), inner->registers[1]);
        const four_numbers z = _mm256_mul_pd(_mm256_set1_pd(row[2]), inner->registers[2]);
        to->registers[i] = _mm256_add_pd(_mm256_add_pd(_mm256_add_pd(x, y), z), _mm256_set_pd(row[3], 0, 0, 0));
#endif
    }
}

/* The way back, of one that is made no larger or smaller: its columns become the rows, and its place is seen from them. Both together change nothing. to is not b. */
BOTH_WAYS void bone_back(union bone_matrix *to, const union bone_matrix *b)
{
    for (int i = 0; i < 3; i++) {
        to->rows[i].way = bone_column(b, i);
        to->rows[i].at = -inner(to->rows[i].way, bone_is_at(b));
    }
}
