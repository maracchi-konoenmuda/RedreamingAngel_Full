/* bone.h: one type for how a bone is: the same 96 bytes as a matrix of 3 rows by 4 columns, as three vectors and as three registers of the processor.
 * In:     metres, in doubles; a place, a turn and a size
 * Out:    what they come to as a matrix; two of them one after the other, the way back, a point carried along, and the turn as a quaternion
 * Test:   tests/shared/test_block.c
 *
 * Bones are a group, as mathematics has it: two that come one after the other are again one, one of them changes nothing, and each that is not made larger or smaller has a way back. So whatever
 * is seen from the stage can be seen from a bone too, by the way back of that bone. Turns are combined and eased as quaternions, 1 long: a mean of two matrices is no turn. Matrices carry the points.
 *
 * Read by C and by CUDA, and the same to the last digit from either, as both_ways.h says. Only C has registers; on the card the same bytes are four numbers. */
#pragma once
#include "both_ways.h"
#include <assert.h>
#include <stddef.h>

#ifdef __CUDACC__
struct alignas(32) four_numbers { double number[4]; };
#else
#include <immintrin.h>
typedef __m256d four_numbers;                /* a register of AVX, which every processor since 2011 has. No product and sum in one step */
#endif

struct bone_row { struct vec way; double at; };    /* what of (x, y, z) goes into one of the new x, y and z, and what is added */
union bone_matrix {
    double row[3][4];                        /* each row times (x, y, z, 1) gives one of the new x, y and z */
    struct bone_row rows[3];
    four_numbers registers[3];
};

/* The card gets these bytes as they are, and both sides read this. */
static_assert(sizeof(union bone_matrix) == 96 && sizeof(four_numbers) == 32 && sizeof(struct bone_row) == 32, "a bone is three rows of four doubles, without a gap");
static_assert(offsetof(struct bone_row, way) == 0 && offsetof(struct bone_row, at) == 24 && offsetof(struct vec, x) == 0 && offsetof(struct vec, y) == 8 && offsetof(struct vec, z) == 16, "a vector lies on the first three numbers of its row, and what is added on the fourth");
static_assert(offsetof(union bone_matrix, row) == 0 && offsetof(union bone_matrix, rows) == 0 && offsetof(union bone_matrix, registers) == 0, "all three views begin at the same byte");
#ifdef __CUDACC__
static_assert(alignof(union bone_matrix) == 32, "a bone begins where a register may be read");
#else
static_assert(_Alignof(union bone_matrix) == 32, "a bone begins where a register may be read");
#endif

BOTH_WAYS struct vec bone_is_at(const union bone_matrix *b) { return vec_is(b->rows[0].at, b->rows[1].at, b->rows[2].at); }
BOTH_WAYS struct vec bone_carries(const union bone_matrix *b, struct vec v)    /* a point seen from the bone, as it is seen from where the bone is */
{
    return vec_is(inner(b->rows[0].way, v) + b->rows[0].at, inner(b->rows[1].way, v) + b->rows[1].at, inner(b->rows[2].way, v) + b->rows[2].at);
}

/* turn: 1 long. size: how much larger along her own x, y and z; 1 for nearly all. */
BOTH_WAYS void bone_make(union bone_matrix *b, struct vec place, struct quat q, struct vec size)
{
    b->rows[0].way = vec_is((1 - 2 * (q.y * q.y + q.z * q.z)) * size.x, 2 * (q.x * q.y - q.z * q.w) * size.y, 2 * (q.x * q.z + q.y * q.w) * size.z);
    b->rows[1].way = vec_is(2 * (q.x * q.y + q.z * q.w) * size.x, (1 - 2 * (q.x * q.x + q.z * q.z)) * size.y, 2 * (q.y * q.z - q.x * q.w) * size.z);
    b->rows[2].way = vec_is(2 * (q.x * q.z - q.y * q.w) * size.x, 2 * (q.y * q.z + q.x * q.w) * size.y, (1 - 2 * (q.x * q.x + q.y * q.y)) * size.z);
    b->rows[0].at = place.x;
    b->rows[1].at = place.y;
    b->rows[2].at = place.z;
}

/* First the inner one, then the outer one. to is neither of them. */
BOTH_WAYS void bone_both(union bone_matrix *to, const union bone_matrix *outer, const union bone_matrix *inner)
{
#ifdef __CUDACC__
    for (int i = 0; i < 3; i++) for (int k = 0; k < 4; k++)
        to->row[i][k] = outer->row[i][0] * inner->row[0][k] + outer->row[i][1] * inner->row[1][k] + outer->row[i][2] * inner->row[2][k] + (k == 3 ? outer->row[i][3] : 0);
#else
    for (int i = 0; i < 3; i++) {            /* the same sums in the same order, four at a time */
        const four_numbers two = _mm256_add_pd(_mm256_mul_pd(_mm256_set1_pd(outer->row[i][0]), inner->registers[0]), _mm256_mul_pd(_mm256_set1_pd(outer->row[i][1]), inner->registers[1]));
        const four_numbers three = _mm256_add_pd(two, _mm256_mul_pd(_mm256_set1_pd(outer->row[i][2]), inner->registers[2]));
        to->registers[i] = _mm256_add_pd(three, _mm256_set_pd(outer->row[i][3], 0, 0, 0));
    }
#endif
}

/* The way back, of one that is made no larger or smaller: both of them together change nothing. to is not b. */
BOTH_WAYS void bone_back(union bone_matrix *to, const union bone_matrix *b)
{
    for (int i = 0; i < 3; i++) {
        to->rows[i].way = vec_is(b->row[0][i], b->row[1][i], b->row[2][i]);
        to->rows[i].at = -inner(to->rows[i].way, bone_is_at(b));
    }
}
BOTH_WAYS struct quat bone_turn(const union bone_matrix *b)         /* the same */
{
    return turn_of_axes(vec_is(b->row[0][0], b->row[1][0], b->row[2][0]), vec_is(b->row[0][1], b->row[1][1], b->row[2][1]), vec_is(b->row[0][2], b->row[1][2], b->row[2][2]));
}
