/* vertex.h: how the vertices and the stuffs of a character lie in her file, and in the graphics card's memory: C and the shaders both include it.
 * In:     nothing
 * Out:    struct vertex and struct stuff, and the names that C gives to the shaders' own types
 * Test:   tests/5_play/test_look.c */
#ifndef VERTEX_H
#define VERTEX_H

#ifdef __STDC_VERSION__      /* C; the shaders' compiler does not know it */
#include "space.h"
#include <stdint.h>
typedef uint32_t uint;
typedef struct { float x, y; } float2;
typedef struct vector float3;
typedef struct { float x, y, z, w; } float4;
typedef struct { uint16_t of[4]; } four_of_16_bits;
typedef struct { uint8_t of[4]; } four_of_8_bits;
#else
#define four_of_16_bits uint2
#define four_of_8_bits uint
#endif

struct vertex {
    float3 position;
    float2 uv, back_uv;      /* into the textures, as seen from the front and from behind */
    four_of_16_bits joints;  /* of its part */
    float4 weights;          /* together 1 */
    float3 normal;
    float4 tangent;          /* the way u grows; the fourth says to which side v does: 1 or -1 */
    four_of_8_bits marks;    /* how thick the outline is; how far it is pushed back, half is not; MARK_HAIR; how far the light goes round.
                                In eyes the first says which of the eye colors; in faces the third says which stuff, and MARK_BY_MAP */
    float2 line_normal;      /* the way the outline is pushed, along tangent and v */
};
#define MARK_HAIR 32
#define MARK_STUFF 3         /* in a face: skin, line, or the last for all others */
#define MARK_BY_MAP 16       /* the face map says how far round the head the light may go here; else back_uv does */

#define STUFFS 5
struct stuff {               /* one of the stuffs that a texture is divided into, as skin and gold */
    float3 half_shadow; float softness;      /* what the two shadows make of the light; how softly they begin */
    float3 shadow;      uint streaks;        /* 1: it shines as painted, as hair does; 0: in a round spot */
    float3 highlight;   float reach;         /* the color it shines in, and how far round */
    float3 glow;        float streak_softness;    /* glow: how much of its own color shines by itself, whatever the light */
    float3 line_color;  float spot;          /* of its outline; how strong the round spot is */
    float3 rim;         float matcap_opacity;     /* rim: the light along its edges */
    float3 sun;         float matcap_strength;    /* sun: the hue of that light */
    float3 matcap_tint; uint matcap_blend;   /* MATCAP_MIXED and so on */
};
#define MATCAP_MIXED 0
#define MATCAP_ADDED 1
#define MATCAP_OVERLAID 2

#endif
