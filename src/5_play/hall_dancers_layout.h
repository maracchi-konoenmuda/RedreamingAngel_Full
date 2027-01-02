/* hall_dancers_layout.h: what C hands to the shaders of the ray-traced stage of the dancers on it, and where each value lies in it. It is written once, here, and both include it.
 * In:     the vertices, joints and paint of layout.h
 * Out:    their finished vertices and outlines, what they are painted with, and which triangles are whose
 * Test:   tests/5_play/test_hall_dancers.c */
#ifndef HALL_DANCERS_LAYOUT_H
#define HALL_DANCERS_LAYOUT_H
#include "layout.h"

#define HALL_MOST_DANCERS 3          /* each has a bit of her own in SEES_DANCERS, of the 8 that there are, so that she alone throws a shadow on herself */

/* What of a dancer a ray may meet, each a shape of its own. What more of her there comes to be gets its number here. */
#define HERS_ONE_SIDE 0              /* cloth, skin and hair that are not seen from behind */
#define HERS_BOTH_SIDES 1
#define HERS_BANGS 2                 /* through which brows and eyes are seen; the next ones are those of both sides */
#define HERS_OUTLINE 4
#define HERS_EYES 5                  /* it lets a ray through, which only takes note of it: it lies over the face, as much as its alpha says */
#define HERS_HAIR_SHADE 6            /* so does this. It is never seen: its shadow falls on the face */
#define HERS_LAID_OVER 7             /* as HERS_EYES, but it lies over whatever of her is behind it, and last of all: over hair, clothes, bangs and eyes */
#define HERS_ALL 8
/* The InstanceID that a ray finds: this, HERS_ALL more for each dancer, and which of these it is. The set and the crowd have the numbers below. */
#define HALL_DANCERS 64

#define HALL_DANCERS_TEXTURES 256    /* gpu_texture's number n has the number n more than this among those that the shaders find; the hall's own are below */

struct hall_placed {                 /* a vertex, finished: where it is on the stage. Beside it what no pose changes */
    float3 at, normal, tangent;
    float v_goes;                    /* 1 or -1: v grows along that times cross(normal, tangent) */
    float2 uv, back_uv;
    uint marks;                      /* as in struct vertex */
};
struct hall_pushed { float3 at, normal; };    /* the same vertex where the outline has it, and the way it is pushed there; or, of HERS_HAIR_SHADE, where its shadow falls */
struct hall_placing { uint first, count, pushed_as, head; };    /* one part: the first of its finished vertices, how many, which place in pushed_as the first has, and the number of its head */
#define HALL_PLACED_AT_ONCE 64       /* vertices, that a group of its threads works on */
/* What pushed_as says of a vertex: the number of the material whose outline it is in, or one of these. */
#define PUSHED_NOT 0xFFFFFFFF
#define PUSHED_AS_SHADE 0xFFFFFFFE

struct hall_painted {                /* a material */
    struct paint paint;
    int textures[TEXTURES_OF_MATERIAL];
    int cleaned_colors;              /* in place of TEXTURE_COLORS, once the cleaned ones are asked for */
    uint look;                       /* enum look of form.h, as the next lines say it to the shaders */
    uint shows_through, both_sides;  /* as in file_material */
};
#define PAINTED_DRAWN 1
#define PAINTED_FACE 2
struct hall_belongs { uint material, head; };    /* a triangle: what it is painted with, and the number of the head that its part belongs to */

struct hall_hers { uint first_triangle, first_vertex, unused_1, unused_2; };    /* of one shape */
struct hall_dancing {                /* one picture; no value may cross from one row of 16 bytes into the next */
    float3 to_light;                 /* the way to the light that they are drawn in: it goes round with the camera */
    uint cleaned;                    /* 1: the cleaned colors are seen */
    float3 eye;      float half_height;    /* of what the camera's view takes in 1 m before it, in m: outlines go by it */
    float3 right;    uint unused_1;
    float3 up;       uint unused_2;
    float3 forward;  uint unused_3;
    struct hall_hers hers[HALL_MOST_DANCERS * HERS_ALL];
};

/* The last of HALL_ROOTS, in the order of the enum at the top of hall_dancers.c. */
#define HALL_DANCERS_ROOTS "CBV(b2), SRV(t20), SRV(t21), SRV(t22), SRV(t23), SRV(t24), SRV(t25), UAV(u1), SRV(t26), SRV(t27), SRV(t28), UAV(u2), "
#endif
