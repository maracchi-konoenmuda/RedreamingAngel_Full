/* soft_at.h: all that is known of a soft chest and of the arms while it is worked out, for all frames of a dance at once, how far the one gives way to the other.
 * In:     nothing
 * Out:    the rows, each told once, so that C and the graphics card make the same room for them
 * Test:   tests/shared/test_soft_chest.c
 *
 * Her chest is a cage of columns that stand on her ribs (soft_layout.h). In each frame each column gives way by one number: so far its outermost node goes down along it, and those below it evenly less. */
#pragma once
#include "in_floats.h"
#include "soft_layout.h"

struct seen_by { float row[3][4]; };                         /* as struct matrix of space.h, which the card does not read */
struct soft_corners { int of[3]; };
struct soft_box { struct vecf low, high; };

/* What comes before and after is of a part of the frames: those from first on, count of them. The others are of all. */
struct soft_at {
    struct cage_size size;
    int columns, bones, points, pulls, arm_triangles, hers;  /* hers: her drawn triangles that the cage carries; bones: only those that any point goes with */
    int arm_first, drawn_first, drawn_points;                /* points: first the node of each column on her ribs, then the outermost ones, then those of her arms, then what is drawn of her */
    int frames, first, count;
/* Each row: its type, its name, and how many there are. First those that are given; */
#define SOFT_GIVEN(ROW) \
    ROW(struct seen_by, seen, (size_t)s->frames * s->bones)  /* of each frame, its bones as the bone of her spine sees them */ \
    ROW(int, pulls_from, s->points + 1)                      /* of each point its first pull */ \
    ROW(struct pull, all_pulls, s->pulls) \
    ROW(struct soft_corners, arms, s->arm_triangles) \
    ROW(struct soft_corners, drawn, s->hers)                 /* counted from drawn_first */ \
    ROW(struct pressed_point, lies, s->drawn_points)         /* where in the cage */ \
    ROW(float, soft, s->columns)                             /* 0 to 1 */
/* then those of a part of the frames, for so many frames as a part may have; */
#define SOFT_OF_PART(ROW, part) \
    ROW(struct vecf, at, (size_t)(part) * s->points) \
    ROW(struct vecf, up, (size_t)(part) * s->columns)        /* which way each column goes, 1 long, */ \
    ROW(float, thick, (size_t)(part) * s->columns)           /* m; and how long it is */ \
    ROW(float, need, (size_t)(part) * s->columns)            /* m; so far it has to go at least */ \
    ROW(int, near_count, part)                               /* runs of an arm's triangles that are near her, */ \
    ROW(int, near_which, (size_t)(part) * soft_runs(s))      /* which, in their order, */ \
    ROW(struct soft_box, near_box, (size_t)(part) * soft_runs(s))    /* and what each lies in */
/* and those of all frames that something is written into. */
#define SOFT_OF_ALL(ROW) \
    ROW(float, goes, (size_t)s->frames * s->columns)         /* m; 0 at first */ \
    ROW(float, most, (size_t)s->frames * s->columns)         /* m; so far it may go */ \
    ROW(float, spare, (size_t)s->frames * s->columns)        /* what is evened over time goes from goes to spare, and then both change places */ \
    ROW(uint64_t, left, s->frames)                           /* soft_left */ \
    ROW(uint16_t, steps, (size_t)s->frames * s->columns)     /* goes, in SOFT_FINEST */
#define SOFT_KNOWN_POINTER(type, name, count) const type *name;
#define SOFT_POINTER(type, name, count) type *name;
    SOFT_GIVEN(SOFT_KNOWN_POINTER)
    SOFT_OF_PART(SOFT_POINTER, 0)
    SOFT_OF_ALL(SOFT_POINTER)
};
#define SOFT_FINEST 0.000005f                                  /* m; a two-hundredth of a millimetre: nobody sees it, and with it 16 bits reach 32 cm, further than flesh gives way */

#define SOFT_COLUMNS_ON_CARD 3072                            /* so many a team of the card has room for beside it; hers are some 1600 */
#define SOFT_RUN 16                                          /* triangles of an arm that are passed over together if they are far off */
BOTH_WAYS int soft_runs(const struct soft_at *s) { return (s->arm_triangles + SOFT_RUN - 1) / SOFT_RUN; }

/* The rows of a frame f, counted from the first of its part. */
BOTH_WAYS struct vecf *soft_points_of(const struct soft_at *s, int f) { return s->at + (size_t)f * s->points; }
BOTH_WAYS size_t soft_row(const struct soft_at *s, int f) { return (size_t)f * s->columns; }
BOTH_WAYS size_t soft_row_of_all(const struct soft_at *s, int f) { return (size_t)(s->first + f) * s->columns; }

/* ---- Many at once: only the greatest counts, so it does not matter who comes first ---- */

BOTH_WAYS void soft_raise(float *at, float to)               /* neither is below 0 */
{
#if defined(__CUDA_ARCH__)
    atomicMax((unsigned int *)at, bits_of(to));
#else
    *at = most_float(*at, to);                               /* in C one core has a frame to itself */
#endif
}
/* How deep an arm is still in her in a frame, and which of its triangles: the deeper one is the greater number, and of two that are equally deep the first. 0: none is. */
BOTH_WAYS uint64_t soft_left(float deep, int triangle) { return (uint64_t)bits_of(deep) << 32 | (0xffffffffu - (uint32_t)triangle); }
BOTH_WAYS float soft_left_deep(uint64_t left) { return float_of((uint32_t)(left >> 32)); }
BOTH_WAYS int soft_left_triangle(uint64_t left) { return (int)(0xffffffffu - (uint32_t)left); }
BOTH_WAYS void soft_tell(const struct soft_at *s, int f, float deep, int triangle)
{
    uint64_t *to = &s->left[s->first + f], is = soft_left(deep, triangle);
#if defined(__CUDA_ARCH__)
    atomicMax((unsigned long long *)to, (unsigned long long)is);
#else
    if (is > *to) *to = is;
#endif
}
