/* layout.h: what C hands to the shaders, and where each value lies in it. It is written once, here, and both include it.
 * In:     nothing
 * Out:    the vertices, joints, paint, textures, camera, panels, marks and the video's place, as C fills them in and as the shaders read them
 * Test:   tests/5_play/test_look.c
 *
 * In the constants (camera_values, head_values, panel_values, video_place) no value may cross from one row of 16 bytes into the next, or C and the
 * shaders would look for it in two places. What lies in buffers, as the vertices do, has no such rows. */
#ifndef LAYOUT_H
#define LAYOUT_H

#ifdef __STDC_VERSION__      /* C; the shaders' compiler does not know it */
#include "space.h"
#include <stdint.h>
typedef uint32_t uint;
typedef struct { float x, y; } float2;
typedef struct { int x, y; } int2;
typedef struct vector float3;
typedef struct { float x, y, z, w; } float4;
typedef struct matrix rows;
typedef struct { uint16_t of[4]; } four_of_16_bits;
typedef struct { uint8_t of[4]; } four_of_8_bits;
#else
struct rows { float4 row[3]; };
#define four_of_16_bits uint2
#define four_of_8_bits uint
#endif

struct vertex {              /* it lies so in a character's file too */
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

struct joint { rows to_stage; };    /* from the mesh */

struct head_values {         /* of the head that a part belongs to, on the stage; all 0 if it belongs to none */
    float3 place;  float number;      /* which of the dancers she is, from 0 */
    float3 faces;  float unused_1;    /* the three ways are 1 long */
    float3 left;   float unused_2;    /* hers */
    float3 top;    float unused_3;
};

/* The stage, in m from its middle. All of it lies outside of where the three dance: over the whole song, measured five times a second at
 * everything of them that is shown in the default outfits, they reach from -2.47 to 2.62 m sideways, from 2.71 m behind the middle to 1.39 m
 * before it, and 2.09 m up. So nobody steps over the front edge or through the wall, and no foot comes onto a number.
 * Its light sees just this much (shadow.hlsli): whoever went further out would have no shadow there. */
#define STAGE_SIDE 3.0f      /* to both sides */
#define STAGE_FRONT 2.0f
#define STAGE_WALL (-3.5f)   /* leaves half a metre and more for what swings behind them */
#define STAGE_TOP 2.5f       /* of the wall: 0.4 m above the highest hand */

/* To the light of the stage: along x, up, and towards the audience. */
#define LIGHT_FROM_THE_FRONT 0.470f, 0.470f, 0.747f

/* For each pixel of the stage: what an edge covers of it is told in fourths. */
#define STAGE_SAMPLES 4

/* What glows is spread over so many pictures: one of half the size, one of half that, and so on. */
#define GLOW_SIZES 7

#define STUFFS 5
struct stuff {               /* one of the stuffs that a texture is divided into, as skin and gold; it lies so in the file too */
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

struct paint {               /* of one material */
    float4 color;            /* multiplies the texture */
    float4 piece;            /* the piece of the textures that is used: width and height, left and first row */
    uint has_back;           /* 1: from behind she has another place in the textures */
    uint skin;               /* which of the stuffs is skin; STUFFS for none */
    uint glows;              /* 1: the finish says where it shines by itself, and there no matcap is seen */
    uint matcaps_painted;    /* 1: the finish says where the matcaps are seen */
    float bumps, metallic, glossiness, highlights;    /* how much there is of each */
    float line_width;        /* so many times as thick as the usual outline */
    float line_back;         /* m; so far marks may push it back */
    float2 nose_line;        /* how squarely one must look at her for it, seen from below and from her height; 1 is straight at her */
    struct stuff stuffs[STUFFS];
};

/* The textures of a material, in this order. */
#define TEXTURE_COLORS 0
#define TEXTURE_NORMALS 1       /* red, green: the way it faces; blue: lighter or darker than its place would have it */
#define TEXTURE_MADE_OF 2       /* red: which stuff, the first from 0.8 up; green: metal; blue: where it shines */
#define TEXTURE_FINISH 3        /* green: gloss; blue: where the matcap is seen, or where it shines by itself */
#define TEXTURE_MATCAPS 4       /* of each stuff a picture of a ball made of it */
#define TEXTURE_FACE_MAP 1      /* of faces and eyes, which have no bumps. Red: how far round her head the light may go before a point is in shadow;
                                   green: how softly the shadow begins; blue: the spot on her nose; alpha: 0 where it is the way she faces that counts */
#define TEXTURE_EYE_COLORS 9
#define TEXTURES_OF_MATERIAL 10

struct camera_values {
    float3 eye;      float across;        /* from metres beside the middle, 1 m away, to the picture's edge at 1 */
    float3 right;    float upwards;
    float3 up;       float near_plane;    /* m; nothing nearer to the eye is drawn */
    float3 forward;  float own_0;         /* own_0 to own_3: for each shader's own use */
    float own_1, own_2, own_3;
    float view_share;                     /* the share of the picture's height that the camera's view reaches over; above and below it goes on */
};

struct panel_values {        /* a panel over the picture: the words, and the parts of the timeline */
    float2 corner, size;     /* its upper left, and how large it is; pixels */
    float2 picture;          /* the whole picture's size, in pixels */
    float2 lit;              /* the rest is the timeline's: from where to where the current section goes; pixels from the panel's left */
    float marker;            /* the current moment, in pixels from the panel's left; NO_MARKER for none */
    float marker_top;        /* pixels from the panel's top */
    float unit;              /* how many pixels a pixel of an ordinary screen has here */
    float unused;
};
#define NO_MARKER -1

struct mark_line {           /* a line on the stage */
    float3 from; float width;    /* m */
    float3 to;   float light;    /* how much it covers of what is behind it */
};
#define PAPER_WIDTH 288      /* pixels, of the paper that the numbers are drawn on; the longest takes 220 */
struct mark_number {         /* a number of the stage, in the picture */
    float2 corner, size;     /* pixels */
    float first_row;         /* of its piece of the paper */
    float smaller;           /* so many times as large as on the paper */
};

struct video_place {         /* the rehearsal video's place in the window */
    int2 corner;             /* its upper left; pixels of the window */
    float2 pixels;           /* of the frame, for one of the window */
    int2 size;               /* of the frame */
};

/* What lies at a pixel of the timeline: above the lowest 8 bits, which say how much of it letters cover. */
#define GROUND_PANEL 0
#define GROUND_QUIET 1       /* the panel, under quieter letters */
#define GROUND_SECTION 2
#define GROUND_FINE_LINE 3
#define GROUND_OPEN 4        /* the signs for what is accepted */
#define GROUND_OKAYISH 5
#define GROUND_ACCEPTED 6
#define GROUND_NOTE 7        /* the note at the mouse */

#endif
