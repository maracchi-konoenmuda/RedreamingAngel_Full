/* drawing.cu: draws dancers in many frames and from several places at once, one layer of the work after another, each for all tiles in one launch.
 * In:     dancers, which stay on the card; how their bones go in each frame; and of each tile the frame and the camera
 * Out:    all tiles, one behind the other
 * Test:   tests/2_wish/test_pictures.c
 *
 * The layers: where the points of the skin are in every frame; which triangle is the nearest at every spot of every tile; and what color that has. They are pictures to look at, in floats and with a simple light:
 * how she looks is the review room's to show. */
#include "drawing.h"
#include "kept_room.h"
#include <string.h>

enum { FINER = 2, SPOTS = FINER * FINER };    /* spots across and down in each pixel */
enum { FIGURE_AT = 28 };                     /* the number of a triangle has that of its dancer above these bits */
static constexpr float NEAREST = 0.05f;          /* m from the camera; nothing nearer is drawn */
static constexpr float FURTHEST = 64;            /* m; as far as anything is seen */

struct placed { float3 at, faces; };
struct there_figure {                        /* what the card knows of a dancer */
    int points, triangles, joints, shapes;
    const struct sheet_point *point;
    const struct sheet_triangle *triangle;
    const struct sheet_material *material;
    const cudaTextureObject_t *texture;
    const int *first_shift;
    const struct sheet_shift *shift;
    const sheet_matrix *joint;               /* of these poses */
    const float *shape;
    struct placed *placed;
};
struct card_figure {
    struct there_figure there;
    struct sheet_figure size;
    cudaMipmappedArray_t *arrays;
    cudaTextureObject_t *textures;
    kept_room<sheet_matrix, ON_CARD> joints;
    kept_room<float, ON_CARD> shapes;
    kept_room<struct placed, ON_CARD> placed;
};

template <typename Q> __global__ static void draw_each(size_t count, Q question)
{
    const size_t i = (size_t)blockIdx.x * THREADS + threadIdx.x;
    if (i < count) question.of(i);
}
template <typename Q> static bool draw_all(size_t count, Q question)
{
    if (!count) return true;
    draw_each<<<teams_for(count), THREADS>>>(count, question);
    return !failed(cudaGetLastError());
}

/* ---- Small sums ---- */

static __device__ float3 of_three(const float *v) { return make_float3(v[0], v[1], v[2]); }
static __device__ float3 operator+(float3 a, float3 b) { return make_float3(a.x + b.x, a.y + b.y, a.z + b.z); }
static __device__ float3 operator-(float3 a, float3 b) { return make_float3(a.x - b.x, a.y - b.y, a.z - b.z); }
static __device__ float3 operator*(float3 a, float by) { return make_float3(a.x * by, a.y * by, a.z * by); }
static __device__ float dot(float3 a, float3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static __device__ float3 cross(float3 a, float3 b) { return make_float3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x); }
static __device__ float3 unit(float3 a) { const float square = dot(a, a); return square > 0 ? a * (1 / sqrtf(square)) : a; }
static __device__ float along(const float *row, float3 v) { return row[0] * v.x + row[1] * v.y + row[2] * v.z; }

/* ---- Layer by layer ---- */

struct place_question {
    struct there_figure f;
    __device__ void of(size_t i) const
    {
        const int pose = (int)(i / f.points), k = (int)(i % f.points);
        const struct sheet_point *p = &f.point[k];
        const sheet_matrix *joints = f.joint + (size_t)pose * f.joints;
        const float *shapes = f.shape + (size_t)pose * f.shapes;
        float3 built = of_three(p->at), at = make_float3(0, 0, 0), faces = at;
        for (int s = f.first_shift[k]; s < f.first_shift[k + 1]; s++) built = built + of_three(f.shift[s].by) * shapes[f.shift[s].shape];
        for (int j = 0; j < 4; j++) {
            if (!(p->weights[j] > 0)) continue;
            const sheet_matrix &m = joints[p->joints[j]];
            at = at + make_float3(along(m[0], built) + m[0][3], along(m[1], built) + m[1][3], along(m[2], built) + m[2][3]) * p->weights[j];
            faces = faces + make_float3(along(m[0], of_three(p->faces)), along(m[1], of_three(p->faces)), along(m[2], of_three(p->faces))) * p->weights[j];
        }
        f.placed[i] = { at, unit(faces) };
    }
};

/* A triangle as a tile sees it: its corners there in spots, and one over how far away each is. */
struct seen_triangle { float x[3], y[3], near[3], area; bool is_seen; };
static __device__ struct seen_triangle see(const struct there_figure &f, const struct sheet_tile &tile, const struct sheet_triangle &t)
{
    struct seen_triangle s;
    s.is_seen = false;
    for (int k = 0; k < 3; k++) {
        const float3 at = f.placed[(size_t)tile.pose * f.points + t.corners[k]].at;
        const float far = along(tile.camera[2], at) + tile.camera[2][3];
        if (!(far > NEAREST && far < FURTHEST)) return s;
        s.near[k] = 1 / far;
        s.x[k] = (along(tile.camera[0], at) + tile.camera[0][3]) * s.near[k] * FINER;
        s.y[k] = (along(tile.camera[1], at) + tile.camera[1][3]) * s.near[k] * FINER;
    }
    s.area = (s.x[1] - s.x[0]) * (s.y[2] - s.y[0]) - (s.x[2] - s.x[0]) * (s.y[1] - s.y[0]);
    s.is_seen = s.area != 0;
    return s;
}
/* The shares of the three corners in a spot of the picture; false if it lies beside the triangle. */
static __device__ bool shares_at(const struct seen_triangle &s, float x, float y, float share[3])
{
    for (int k = 0; k < 3; k++) {
        const int a = (k + 1) % 3, b = (k + 2) % 3;
        share[k] = ((s.x[b] - s.x[a]) * (y - s.y[a]) - (x - s.x[a]) * (s.y[b] - s.y[a])) / s.area;
        if (share[k] < 0) return false;
    }
    return true;
}
/* The same on the triangle itself, as what is further away is smaller; gives back how far away it is. */
static __device__ float on_it(const struct seen_triangle &s, float share[3])
{
    float near = 0;
    for (int k = 0; k < 3; k++) { share[k] *= s.near[k]; near += share[k]; }
    for (int k = 0; k < 3; k++) share[k] /= near;
    return 1 / near;
}

/* What is painted there: red, green, blue as light, and alpha. */
static __device__ float4 painted_at(const struct there_figure &f, const struct sheet_triangle &t, const struct seen_triangle &s, const float share[3], bool from_behind)
{
    const struct sheet_material &m = f.material[t.material];
    float4 seen = make_float4(1, 1, 1, 1);
    if (m.colors >= 0) {
        float uv[3][2], at[2] = { 0, 0 };
        for (int k = 0; k < 3; k++) for (int i = 0; i < 2; i++) {
            const struct sheet_point &p = f.point[t.corners[k]];
            uv[k][i] = (from_behind && m.has_back ? p.back_uv[i] : p.uv[i]) * m.piece[i] + m.piece[i + 2];
            at[i] += uv[k][i] * share[k];
        }
        const float covers = fabsf((uv[1][0] - uv[0][0]) * (uv[2][1] - uv[0][1]) - (uv[2][0] - uv[0][0]) * (uv[1][1] - uv[0][1]));

        const float size = 0.5f * log2f(fmaxf(covers / fabsf(s.area) * SPOTS, 1e-20f));    /* how large a pixel is on the texture, against all of it; the texture's own size comes to it below */
        seen = tex2DLod<float4>(f.texture[2 * m.colors], at[0], at[1], size + (float)f.texture[2 * m.colors + 1]);
    }
    if (m.tints >= 0) {
        const uint32_t tint = f.point[t.corners[0]].tint;
        const float4 by = tex2DLod<float4>(f.texture[2 * m.tints], ((tint & 15) + 0.5f) / 16, (15 - (tint >> 4) + 0.5f) / 16, 0);
        seen = make_float4(seen.x * 2 * by.x, seen.y * 2 * by.y, seen.z * 2 * by.z, seen.w * by.w);
    }
    return make_float4(seen.x * m.color[0], seen.y * m.color[1], seen.z * m.color[2], seen.w * m.color[3]);
}

struct nearest_question {
    struct there_figure f;
    const struct sheet_tile *tiles;
    int wide, high, number;                  /* of spots */
    unsigned long long *nearest;
    __device__ void of(size_t i) const
    {
        const int tile = (int)(i / f.triangles), k = (int)(i % f.triangles);
        const struct sheet_triangle t = f.triangle[k];
        const struct seen_triangle s = see(f, tiles[tile], t);
        if (!s.is_seen) return;
        const int left = max((int)ceilf(fminf(fminf(s.x[0], s.x[1]), s.x[2]) - 0.5f), 0), right = min((int)floorf(fmaxf(fmaxf(s.x[0], s.x[1]), s.x[2]) - 0.5f), wide - 1);
        const int top = max((int)ceilf(fminf(fminf(s.y[0], s.y[1]), s.y[2]) - 0.5f), 0), bottom = min((int)floorf(fmaxf(fmaxf(s.y[0], s.y[1]), s.y[2]) - 0.5f), high - 1);
        for (int y = top; y <= bottom; y++) for (int x = left; x <= right; x++) {
            float share[3];
            if (!shares_at(s, x + 0.5f, y + 0.5f, share)) continue;
            const float far = on_it(s, share);
            if (f.material[t.material].cut && painted_at(f, t, s, share, false).w < 0.5f) continue;
            atomicMin(&nearest[((size_t)tile * high + y) * wide + x], (unsigned long long)(far / FURTHEST * 4294967040.0f) << 32 | (unsigned)(number << FIGURE_AT | k));
        }
    }
};

static __device__ unsigned char as_byte(float light)    /* as a screen wants it */
{
    const float is = fminf(fmaxf(light, 0), 1);
    return (unsigned char)((is <= 0.0031308f ? 12.92f * is : 1.055f * powf(is, 1 / 2.4f) - 0.055f) * 255 + 0.5f);
}

struct color_question {
    struct there_figure figures[8];          /* more than ever dance; figures_draw refuses if there are more */
    const struct sheet_tile *tiles;
    int wide, high;                          /* of pixels */
    const unsigned long long *nearest;
    uchar4 *to;

    __device__ float far_at(int tile, int x, int y) const
    {
        const int w = wide * FINER, h = high * FINER;
        return x < 0 || y < 0 || x >= w || y >= h ? FURTHEST : (float)(nearest[((size_t)tile * h + y) * w + x] >> 32) / 4294967040.0f * FURTHEST;
    }
    __device__ float3 color_at(int tile, int x, int y) const
    {
        constexpr float EDGE = 0.05f;      /* m; what is so much nearer than what is seen beside it gets a dark line there, so that an arm is told from the body behind it */
        const unsigned long long is = nearest[((size_t)tile * high * FINER + y) * wide * FINER + x];
        const float3 paper = make_float3(0.72f, 0.74f, 0.78f);
        if (is == ~0ull) return paper;
        const struct there_figure &f = figures[(unsigned)is >> FIGURE_AT];
        const struct sheet_triangle t = f.triangle[(unsigned)is & ((1u << FIGURE_AT) - 1)];
        const struct seen_triangle s = see(f, tiles[tile], t);
        float share[3];
        if (!s.is_seen || !shares_at(s, x + 0.5f, y + 0.5f, share)) return paper;
        const float far = on_it(s, share);
        float3 at = make_float3(0, 0, 0), faces = at;
        for (int k = 0; k < 3; k++) {
            const struct placed &p = f.placed[(size_t)tiles[tile].pose * f.points + t.corners[k]];
            at = at + p.at * share[k];
            faces = faces + p.faces * share[k];
        }
        const float3 to_eye = unit(of_three(tiles[tile].eye) - at), up = make_float3(0, 1, 0);
        const bool from_behind = dot(faces, to_eye) < 0;
        faces = unit(from_behind ? faces * -1 : faces);
        /* The light comes from above and beside whoever looks, so that a form is seen from every side; it falls off softly, and never to nothing, as all has to be told apart. */
        const float3 to_light = unit(to_eye + up * 0.8f + cross(up, to_eye) * 0.5f);
        const float falls = fminf(fmaxf((dot(faces, to_light) - 0.25f) / 0.2f, 0), 1);
        float light = 0.55f + 0.45f * falls * falls * (3 - 2 * falls);
        const float beside = fmaxf(fmaxf(far_at(tile, x - 1, y), far_at(tile, x + 1, y)), fmaxf(far_at(tile, x, y - 1), far_at(tile, x, y + 1)));
        if (beside > far + EDGE) light *= 0.12f;
        const float4 seen = painted_at(f, t, s, share, from_behind);
        return make_float3(seen.x, seen.y, seen.z) * light;
    }
    __device__ void of(size_t i) const
    {
        const int tile = (int)(i / ((size_t)wide * high)), y = (int)(i / wide % high), x = (int)(i % wide);
        float3 sum = make_float3(0, 0, 0);
        for (int down = 0; down < FINER; down++) for (int across = 0; across < FINER; across++) sum = sum + color_at(tile, x * FINER + across, y * FINER + down);
        to[i] = make_uchar4(as_byte(sum.x / SPOTS), as_byte(sum.y / SPOTS), as_byte(sum.z / SPOTS), 255);
    }
};

/* ---- A dancer comes onto the card, and leaves it ---- */

template <typename T> static const T *bring(const T *from, size_t count)    /* NULL if there is no room */
{
    void *to = NULL;
    if (failed(cudaMalloc(&to, (count + 1) * sizeof(T))) || (count && failed(cudaMemcpy(to, from, count * sizeof(T), cudaMemcpyHostToDevice)))) return NULL;
    return (const T *)to;
}

static bool bring_texture(const struct sheet_texture *t, cudaMipmappedArray_t *array, cudaTextureObject_t *texture)
{
    const cudaChannelFormatDesc four = t->packed ? t->by_eye ? cudaCreateChannelDesc<cudaChannelFormatKindUnsignedBlockCompressed7SRGB>() : cudaCreateChannelDesc<cudaChannelFormatKindUnsignedBlockCompressed7>() : cudaCreateChannelDesc<uchar4>();
    const uint8_t *from = t->bytes;
    int sizes = 1;
    while (sizes < t->sizes && min(t->wide, t->high) >> sizes >= 4) sizes++;    /* smaller ones are no whole pieces of 4 by 4 any more, and nobody sees them */
    if (failed(cudaMallocMipmappedArray(array, &four, make_cudaExtent(t->wide, t->high, 0), sizes))) return false;
    for (int size = 0; size < sizes; size++) {
        const int wide = t->wide >> size, high = t->high >> size;
        const size_t row = t->packed ? (size_t)((wide + 3) / 4) * 16 : (size_t)wide * 4, rows = t->packed ? (high + 3) / 4 : high;
        cudaArray_t level;
        if (failed(cudaGetMipmappedArrayLevel(&level, *array, size)) || failed(cudaMemcpy2DToArray(level, 0, 0, from, row, row, rows, cudaMemcpyHostToDevice))) return false;
        from += row * rows;
    }
    cudaResourceDesc what;
    cudaTextureDesc how;
    memset(&what, 0, sizeof what);
    memset(&how, 0, sizeof how);
    what.resType = cudaResourceTypeMipmappedArray;
    what.res.mipmap.mipmap = *array;
    how.addressMode[0] = how.addressMode[1] = cudaAddressModeWrap;
    how.filterMode = how.mipmapFilterMode = cudaFilterModeLinear;
    how.readMode = cudaReadModeNormalizedFloat;
    how.sRGB = t->by_eye;    /* what is packed wants to hear it here too */
    how.normalizedCoords = 1;
    how.maxMipmapLevelClamp = (float)(sizes - 1);
    return !failed(cudaCreateTextureObject(texture, &what, &how, NULL));
}

struct card_figure *figure_begin(const struct sheet_figure *of)
{
    struct card_figure *f = new card_figure();
    struct there_figure *t = &f->there;
    f->size = *of;
    f->arrays = new cudaMipmappedArray_t[of->textures + 1]();
    f->textures = new cudaTextureObject_t[2 * of->textures + 1]();    /* of each: itself, and behind it how many times its size can be halved */
    bool right = true;
    for (int i = 0; right && i < of->textures; i++) {
        int halves = 0;
        while (max(of->texture[i].wide, of->texture[i].high) >> halves > 1) halves++;
        right = bring_texture(&of->texture[i], &f->arrays[i], &f->textures[2 * i]);
        f->textures[2 * i + 1] = halves;
    }
    t->points = of->points, t->triangles = of->triangles, t->joints = of->joints, t->shapes = of->shapes;
    right = right && (t->point = bring(of->point, of->points)) && (t->triangle = bring(of->triangle, of->triangles)) && (t->material = bring(of->material, of->materials))
         && (t->texture = bring(f->textures, 2 * (size_t)of->textures)) && (t->first_shift = bring(of->first_shift, (size_t)of->points + 1)) && (t->shift = bring(of->shift, of->first_shift[of->points]));
    if (right) return f;
    figure_end(f);
    return NULL;
}

void figure_end(struct card_figure *f)
{
    for (int i = 0; i < f->size.textures; i++) { if (f->textures[2 * i]) cudaDestroyTextureObject(f->textures[2 * i]); if (f->arrays[i]) cudaFreeMipmappedArray(f->arrays[i]); }
    for (const void *at : { (const void *)f->there.point, (const void *)f->there.triangle, (const void *)f->there.material, (const void *)f->there.texture, (const void *)f->there.first_shift, (const void *)f->there.shift }) cudaFree((void *)at);
    f->joints.leave();
    f->shapes.leave();
    f->placed.leave();
    delete[] f->arrays;
    delete[] f->textures;
    delete f;
}

/* ---- All tiles ---- */

template <typename T> static bool take(kept_room<T, ON_CARD> &to, const T *from, size_t count) { return to.for_so_many(count + 1) && (!count || !failed(cudaMemcpy(to.at, from, count * sizeof(T), cudaMemcpyHostToDevice))); }

const uint8_t *figures_draw(struct card_figure *const *figures, const struct sheet_asked *a)
{
    static kept_room<unsigned long long, ON_CARD> nearest;
    static kept_room<uchar4, ON_CARD> made;
    static kept_room<uchar4, FETCHED> back;
    static kept_room<struct sheet_tile, ON_CARD> tiles;
    const size_t pixels = (size_t)a->tiles * a->wide * a->high;
    struct color_question colors;
    memset((void *)&colors, 0, sizeof colors);
    if (a->figures > (int)(sizeof colors.figures / sizeof *colors.figures)) return NULL;
    if (!take(tiles, a->tile, a->tiles) || !nearest.for_so_many(pixels * SPOTS) || !made.for_so_many(pixels) || !back.for_so_many(pixels)) return NULL;
    if (failed(cudaMemset(nearest.at, 255, pixels * SPOTS * sizeof *nearest.at))) return NULL;
    for (int i = 0; i < a->figures; i++) {
        struct card_figure *f = figures[i];
        const size_t points = (size_t)a->poses * f->there.points;
        if (!take(f->joints, a->of[i].joints, (size_t)a->poses * f->there.joints) || !take(f->shapes, a->of[i].shapes, (size_t)a->poses * f->there.shapes) || !f->placed.for_so_many(points)) return NULL;
        f->there.joint = f->joints.at;
        f->there.shape = f->shapes.at;
        f->there.placed = f->placed.at;
        colors.figures[i] = f->there;
        if (!draw_all(points, place_question{ f->there })) return NULL;
        if (!draw_all((size_t)a->tiles * f->there.triangles, nearest_question{ f->there, tiles.at, a->wide * FINER, a->high * FINER, i, nearest.at })) return NULL;
    }
    colors.tiles = tiles.at;
    colors.wide = a->wide;
    colors.high = a->high;
    colors.nearest = nearest.at;
    colors.to = made.at;
    if (!draw_all(pixels, colors) || failed(cudaMemcpy(back.at, made.at, pixels * sizeof *made.at, cudaMemcpyDeviceToHost))) return NULL;
    return (const uint8_t *)back.at;
}
