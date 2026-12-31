/* hall_layout.h: what C hands to the shaders of the ray-traced stage, and where each value lies in it. It is written once, here, and both include it.
 * In:     the names that vertex.h gives to the shaders' own types; hall_dancers_layout.h, which says the same of the dancers
 * Out:    the set, its materials and lamps, and what is asked of one picture, as C fills them in and as the shaders read them
 * Test:   tests/5_play/test_hall.c
 *
 * All of it is in the dance's axes: x to the audience's left, y up, z towards the audience; metres.
 * In the constants (hall_frame) no value may cross from one row of 16 bytes into the next. What lies in buffers has no such rows. */
#ifndef HALL_LAYOUT_H
#define HALL_LAYOUT_H
#include "hall_dancers_layout.h"

/* What a ray may meet, by the InstanceID that it finds. Whatever joins the set later gets its own number here, after these and below HALL_DANCERS, where the dancers' begin. */
#define HALL_SET 0
#define HALL_DARK 1          /* the dark all round, so that no ray goes on for ever */
#define HALL_BODY 2          /* one of the crowd, whose arm and light stick are kinds of their own, as they move by themselves */
#define HALL_ARM 3
#define HALL_STICK 4         /* the first of HALL_STICKS, one for each color */
#define HALL_STICKS 4
#define HALL_KINDS (HALL_STICK + HALL_STICKS)

/* And which of them it looks for: a bit for each, of the 8 that an instance has. */
#define SEES_SET 1           /* the crowd too: it throws shadows, and its light sticks shine into the haze */
#define SEES_DARK 2          /* it throws no shadow */
#define SEES_DANCER 4        /* the first of them; the next two bits are those of the others */
#define SEES_DANCERS (SEES_DANCER * ((1 << HALL_MOST_DANCERS) - 1))
#define SEES_BUT_BANGS 32    /* all of a dancer but her bangs, which have only her own bit */
#define SEES_OUTLINES 64     /* they throw no shadow, and no edge ends before them */
#define SEES_LAID 128        /* what lets a ray through: the shapes from HERS_EYES on */
#define STOPS_LIGHT (SEES_SET | SEES_DANCERS)

struct hall_frame {          /* one picture */
    float3 eye;       float half_height;     /* of what is seen, 1 m before the eye, in m */
    float3 right;     float shape;           /* width by height */
    float3 up;        float haze_density;    /* so much of the light is scattered in a metre */
    float3 forward;   float haze_forward;    /* how much of that goes on nearly the way it came, from 0 to 1 */
    float3 haze_from; uint lamps;            /* the haze fills a box */
    float3 haze_to;   uint numbers_from;     /* the first sample has this number, and each number gives another way of the light: so each picture takes others than the one before */
    float3 sky;       uint first_sample;     /* sky: what a ray sees that meets nothing. first_sample: so many were gathered before */
    uint samples;                            /* that this piece of work adds, for each pixel */
    uint width, height, handed;              /* handed: the number of the first of the pictures that DLSS is given, which are HANDED_LIGHT and so on */
    /* Of the samples so many, the first ones, are followed on into the haze and to what lights the place; the others only see what is there. Counted by themselves, as samples, first_sample and numbers_from are. */
    uint followed, first_followed, followed_from;
    float beats;                             /* of the song, since bar 1 began. No shader reads it: with it another moment, at which the crowd stands otherwise, is another picture */
    /* The same of the picture before, so that what was seen there can be found again. */
    float3 eye_before;     float half_height_before;
    float3 right_before;   float shape_before;
    float3 up_before;      float aside_x;    /* for DLSS: how far beside the middle of its pixel every sample of this picture lies, to the right and down, in pixels */
    float3 forward_before; float aside_y;
    float finer; float3 unused;              /* for DLSS too: how many sizes finer textures are taken than each pixel needs, below 0 */
};
struct hall_stood { float4 x, y, z; };       /* where something that stands in the hall stood in the picture before: each row times (x, y, z, 1) of its own shape */

struct hall_vertex { float3 at, normal; float2 uv; };
#define NO_TEXTURE -1
struct hall_material {
    int colors, made_of, normals, screen;    /* textures, or NO_TEXTURE. made_of: red says metal, green smooth, blue what shines by itself. screen: a picture that shines */
    float3 color; float rough;               /* where there is no texture; rough below 0: made_of says it */
    float3 glow;  float power;
};
struct hall_lamp {
    float3 at;       float radius;
    float3 way;      float cos_half;         /* of the angle that it opens by; below -1 it shines to all sides */
    float3 strength; float edge;             /* strength: W/sr of each color. edge: 1 by the width of the soft edge of its cone */
    float mirrored;                          /* 0: it is not seen in the floor, or it would be a white blob there */
    float3 unused;
};

/* The hall in cells, each a cube, and for each of them the shares that the lamps have in its light: two of 16 bits in a number, each the sum of its own and all before it. All that a ray can meet
 * lies in them; hall_set.c puts a dark drum of 95 m round it, from -7 to 83 m. */
#define HALL_CELL 2                  /* m */
#define HALL_CELLS_FROM -96          /* m, across: of x and of z */
#define HALL_CELLS_LOW -8            /* m, up */
#define HALL_CELLS_ACROSS 96
#define HALL_CELLS_UP 46
#define HALL_CELLS (HALL_CELLS_ACROSS * HALL_CELLS_UP * HALL_CELLS_ACROSS)
#define HALL_REACH_WORDS(lamps) (((lamps) + 1) / 2)
#define HALL_MOST_LAMPS 160          /* hall_rig.h lets the game have 128, and ours are 24 */

/* So many pixels each way, or of the cells so many lamps, a group of a shader's threads works on: C asks for as many groups as that makes. */
#define HALL_GROUP 8                 /* pixels */
#define HALL_LAMPS_AT_ONCE 64

/* What DLSS is given, each a picture as large as the one that rays draw. The guide of NVIDIA's kit asks for them. */
#define HANDED_LIGHT 0       /* before the finish, brighter than 1 too */
#define HANDED_DEPTH 1       /* m along the way the camera looks */
#define HANDED_MOTION 2      /* where it was in the picture before, less where it is, in pixels to the right and down */
#define HANDED_COLORS 3      /* that light of all sides is sent back in */
#define HANDED_MIRRORED 4    /* the share of the light that is mirrored to the eye */
#define HANDED_WAYS 5        /* xyz: which way it faces; w: how rough it is */
#define HANDED_MIRRORED_MOTION 6    /* as HANDED_MOTION, but of what is seen in it as in a mirror */
#define HANDED_ALL 7

/* What the shaders ask for as t0 and so on, u0, b0 and b1. */
#define HALL_ROOTS "RootFlags(CBV_SRV_UAV_HEAP_DIRECTLY_INDEXED), CBV(b0), RootConstants(num32BitConstants=6, b1), " \
                   "SRV(t0), SRV(t1), SRV(t2), SRV(t3), SRV(t4), SRV(t5), SRV(t6), SRV(t7), SRV(t8), SRV(t9), UAV(u0), UAV(u3), UAV(u4), UAV(u5), UAV(u6), " HALL_DANCERS_ROOTS \
                   "StaticSampler(s0, filter=FILTER_MIN_MAG_MIP_LINEAR), " \
                   "StaticSampler(s1, filter=FILTER_MIN_MAG_MIP_LINEAR, addressU=TEXTURE_ADDRESS_CLAMP, addressV=TEXTURE_ADDRESS_CLAMP)"
struct hall_finish { uint width, height, from, to, glows, light; };    /* from, to: numbers of pictures in the heap; light: of the one that holds the light, or 0 if it lies in u0; glows: how many sizes of glow there are */
#endif
