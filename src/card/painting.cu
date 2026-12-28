/* painting.cu: works on all pixels of painted pictures at once: color and cover, the nearest border, triangles on the texture, smoothing, faults, whether something moved, smaller sizes.
 * In:     pictures of up to 16 million pixels, a byte for each color
 * Out:    the same as src/shared/on_pixels.c gives, bit by bit
 * Test:   tests/9_clean/test_pixels.c
 *
 * What is worked out for a pixel stands in painted.h, which both read. Here is only who does which pixel. Sums of many are whole numbers, so it does not matter which thread adds first. */
#include "painting.h"
#include "kept_room.h"
#include <limits.h>

/* Each question is a struct with what it needs on the card, and what it does with the thing of a number. */
template <typename Q> __global__ static void ask_each(size_t count, Q question)
{
    const size_t i = (size_t)blockIdx.x * THREADS + threadIdx.x;
    if (i < count) question.of(i);
}
template <typename Q> static bool ask_all(size_t count, Q question)
{
    if (!count) return true;                 /* the card refuses to begin with nobody */
    ask_each<<<teams_for(count), THREADS>>>(count, question);
    return !failed(cudaGetLastError());
}

/* Room on the card for one question at a time, kept for the next. */
template <typename T> static bool take_over(kept_room<T, ON_CARD> &to, const T *from, size_t count) { return !count || (to.for_so_many(count) && !failed(cudaMemcpy(to.at, from, count * sizeof(T), cudaMemcpyHostToDevice))); }
template <typename T> static bool give_back(T *to, const kept_room<T, ON_CARD> &from, size_t count) { return !failed(cudaMemcpy(to, from.at, count * sizeof(T), cudaMemcpyDeviceToHost)); }
template <typename T> static bool begin_with(kept_room<T, ON_CARD> &to, int byte, size_t count) { return to.for_so_many(count) && !failed(cudaMemset(to.at, byte, count * sizeof(T))); }

struct pixel { uint8_t of[4]; };             /* an rgba that can be copied as one thing */
static const pixel *pixels_of(const rgba *p) { return (const pixel *)p; }
static pixel *pixels_of(rgba *p) { return (pixel *)p; }
static size_t pixels_in(const struct painted *p) { return (size_t)p->wide * p->high; }
static int tiles_across(const struct painted *p) { return (p->wide + TILE - 1) / TILE; }
static size_t tiles_in(const struct painted *p) { return (size_t)tiles_across(p) * ((p->high + TILE - 1) / TILE); }

static kept_room<pixel, ON_CARD> first_picture, second_picture, third_picture, made_picture;
static kept_room<uint16_t, ON_CARD> pieces;
static kept_room<uint8_t, ON_CARD> marks, turned_there;

static bool take_painted(struct painted *there, const struct painted *p, kept_room<pixel, ON_CARD> &colors)    /* only one of the pictures of a question has pieces */
{
    if (!take_over(colors, pixels_of(p->colors), pixels_in(p)) || (p->pieces && !take_over(pieces, p->pieces, pixels_in(p)))) return false;
    *there = { (const rgba *)colors.at, p->pieces ? pieces.at : NULL, p->wide, p->high };
    return true;
}

/* ---- The questions, one after another ---- */

struct cover_question {
    const pixel *black, *white;
    pixel *to;
    __device__ void of(size_t i) const { color_and_cover(black[i].of, white[i].of, to[i].of); }
};
static bool cover(const rgba *on_black, const rgba *on_white, size_t pixels, rgba *to)
{
    return take_over(first_picture, pixels_of(on_black), pixels) && take_over(second_picture, pixels_of(on_white), pixels) && made_picture.for_so_many(pixels)
        && ask_all(pixels, cover_question{ first_picture.at, second_picture.at, made_picture.at }) && give_back(pixels_of(to), made_picture, pixels);
}

struct nearest_question {
    const uint8_t *marked;
    int wide, high;
    struct way_there *to;
    __device__ void of(size_t i) const { to[i] = nearest_marked(marked, wide, high, (int)(i % wide), (int)(i / wide)); }
};
static bool nearest(const uint8_t *marked, int wide, int high, struct way_there *to)
{
    static kept_room<struct way_there, ON_CARD> ways;
    const size_t pixels = (size_t)wide * high;
    return take_over(marks, marked, pixels) && ways.for_so_many(pixels) && ask_all(pixels, nearest_question{ marks.at, wide, high, ways.at }) && give_back(to, ways, pixels);
}

struct triangle_question {
    const struct flat_triangle *those;
    int wide, high, *first, *how_many;
    unsigned *turned;                        /* four pixels in each */
    __device__ void of(size_t i) const
    {
        const struct flat_triangle t = those[i];
        const int way = way_it_turns(&t);
        const int left = pixel_under(min(min(t.at[0][0], t.at[1][0]), t.at[2][0])), right = pixel_under(max(max(t.at[0][0], t.at[1][0]), t.at[2][0]));
        const int top = pixel_under(min(min(t.at[0][1], t.at[1][1]), t.at[2][1])), bottom = pixel_under(max(max(t.at[0][1], t.at[1][1]), t.at[2][1]));
        for (int y = top; y <= bottom; y++) for (int x = left; x <= right; x++) {
            if (!lies_on(&t, x, y)) continue;
            const size_t at = (size_t)come_in_again(y, high) * wide + come_in_again(x, wide);
            atomicMin(first + at, (int)i);
            atomicAdd(how_many + at, 1);
            atomicOr(turned + at / 4, (unsigned)way << (at % 4 * 8));
        }
    }
};
struct nobody_question { int *first; __device__ void of(size_t i) const { first[i] = INT_MAX; } };
static bool triangles(const struct flat_triangle *those, int count, int wide, int high, int *first, int *how_many, uint8_t *turned)
{
    static kept_room<struct flat_triangle, ON_CARD> triangles_there;
    static kept_room<int, ON_CARD> first_there, how_many_there;
    const size_t pixels = (size_t)wide * high;
    if (!take_over(triangles_there, those, count) || !first_there.for_so_many(pixels) || !ask_all(pixels, nobody_question{ first_there.at })) return false;
    if (!begin_with(how_many_there, 0, pixels) || !begin_with(turned_there, 0, pixels + 4)) return false;
    return ask_all(count, triangle_question{ triangles_there.at, wide, high, first_there.at, how_many_there.at, (unsigned *)turned_there.at })
        && give_back(first, first_there, pixels) && give_back(how_many, how_many_there, pixels) && give_back(turned, turned_there, pixels);
}

struct way_question { struct painted p; struct edge_way *ways; __device__ void of(size_t i) const { ways[i] = way_of_edge(&p, (int)(i % p.wide), (int)(i / p.wide)); } };
struct along_question { struct painted p; const struct edge_way *ways; pixel *to; __device__ void of(size_t i) const { smooth_along(&p, ways, (int)(i % p.wide), (int)(i / p.wide), to[i].of); } };
static bool along(const struct painted *of, rgba *to)
{
    static kept_room<struct edge_way, ON_CARD> ways;
    struct painted p;
    const size_t pixels = pixels_in(of);
    return take_painted(&p, of, first_picture) && ways.for_so_many(pixels) && made_picture.for_so_many(pixels)
        && ask_all(pixels, way_question{ p, ways.at }) && ask_all(pixels, along_question{ p, ways.at, made_picture.at }) && give_back(pixels_of(to), made_picture, pixels);
}

struct even_question { struct painted p; pixel *to; __device__ void of(size_t i) const { smooth_even(&p, (int)(i % p.wide), (int)(i / p.wide), to[i].of); } };
static bool even(const struct painted *of, rgba *to)
{
    struct painted p;
    const size_t pixels = pixels_in(of);
    return take_painted(&p, of, first_picture) && made_picture.for_so_many(pixels) && ask_all(pixels, even_question{ p, made_picture.at }) && give_back(pixels_of(to), made_picture, pixels);
}

/* Each row of a tile is one thread's, which adds what it has found at last. */
struct flaws_question {
    struct painted p;
    const pixel *smoothed;
    int across;
    struct tile_flaws *to;
    __device__ void of(size_t i) const
    {
        const int y = (int)(i / across), tile_x = (int)(i % across);
        struct tile_flaws found = { 0 };
        for (int x = tile_x * TILE; x < min((tile_x + 1) * TILE, p.wide); x++) add_flaws(&p, (const rgba *)smoothed, x, y, &found);
        int *all = (int *)(to + (size_t)(y / TILE) * across + tile_x);
        for (int k = 0; k < (int)(sizeof found / sizeof(int)); k++) atomicAdd(all + k, ((const int *)&found)[k]);
    }
};
static bool flaws(const struct painted *of, const rgba *smoothed, struct tile_flaws *to)
{
    static kept_room<struct tile_flaws, ON_CARD> found;
    struct painted p;
    const int across = tiles_across(of);
    return take_painted(&p, of, first_picture) && take_over(second_picture, pixels_of(smoothed), pixels_in(of)) && begin_with(found, 0, tiles_in(of))
        && ask_all((size_t)across * of->high, flaws_question{ p, second_picture.at, across, found.at }) && give_back(to, found, tiles_in(of));
}

struct moved_question {
    struct painted before, after;
    int across;
    int64_t (*apart)[WAYS_MOVED];
    __device__ void of(size_t i) const { const int tile = (int)(i / WAYS_MOVED), way = (int)(i % WAYS_MOVED); apart[tile][way] = apart_if_moved(&before, &after, tile % across, tile / across, way); }
};
struct moved_tile { int64_t of[WAYS_MOVED]; };
static bool moved(const struct painted *before, const struct painted *after, int64_t (*apart)[WAYS_MOVED])
{
    static kept_room<struct moved_tile, ON_CARD> found;
    struct painted a, b;
    return take_painted(&a, before, first_picture) && take_painted(&b, after, second_picture) && found.for_so_many(tiles_in(before))
        && ask_all(tiles_in(before) * WAYS_MOVED, moved_question{ a, b, tiles_across(before), (int64_t (*)[WAYS_MOVED])found.at }) && give_back((struct moved_tile *)apart, found, tiles_in(before));
}

struct tones_question {
    struct painted before, after;
    const uint8_t *asked;
    int across;
    struct tile_tones *to;
    __device__ void of(size_t i) const { to[i] = tones_of_tile(&before, &after, asked, (int)(i % across), (int)(i / across)); }
};
static bool tones(const struct painted *before, const struct painted *after, const uint8_t *asked, struct tile_tones *to)
{
    static kept_room<struct tile_tones, ON_CARD> found;
    struct painted a, b;
    return take_painted(&a, before, first_picture) && take_painted(&b, after, second_picture) && take_over(marks, asked, pixels_in(before)) && found.for_so_many(tiles_in(before))
        && ask_all(tiles_in(before), tones_question{ a, b, marks.at, tiles_across(before), found.at }) && give_back(to, found, tiles_in(before));
}

struct smaller_question {
    const pixel *was_large, *is_large, *was_small;
    const uint16_t *light;
    struct sizes sizes;
    pixel *to;
    __device__ void of(size_t i) const { make_smaller((const rgba *)was_large, (const rgba *)is_large, (const rgba *)was_small, light, sizes, (int)(i % sizes.wide), (int)(i / sizes.wide), to[i].of); }
};
static bool smaller(const rgba *was_large, const rgba *is_large, const rgba *was_small, const uint16_t light[256], struct sizes of, rgba *to)
{
    static kept_room<uint16_t, ON_CARD> light_there;
    const size_t large = (size_t)of.large_wide * of.large_high, small_ones = (size_t)of.wide * of.high;
    return take_over(first_picture, pixels_of(was_large), large) && take_over(second_picture, pixels_of(is_large), large) && take_over(third_picture, pixels_of(was_small), small_ones)
        && take_over(light_there, light, 256) && made_picture.for_so_many(small_ones)
        && ask_all(small_ones, smaller_question{ first_picture.at, second_picture.at, third_picture.at, light_there.at, of, made_picture.at }) && give_back(pixels_of(to), made_picture, small_ones);
}

const struct card_paints PAINTS = { cover, nearest, triangles, along, even, flaws, moved, tones, smaller };
