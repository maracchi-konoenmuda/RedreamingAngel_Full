/* layout.h: what C hands to the shaders, and where each value lies in it. It is written once, here, and both include it.
 * In:     the vertices and stuffs of src/shared/vertex.h, which lie in a character's file as the shaders read them
 * Out:    the joints, paint, textures, camera, panels, marks and the video's place, as C fills them in and as the shaders read them
 * Test:   tests/5_play/test_look.c
 *
 * In the constants (camera_values, head_values, panel_values, video_place) no value may cross from one row of 16 bytes into the next, or C and the
 * shaders would look for it in two places. What lies in buffers, as the vertices do, has no such rows. */
#ifndef LAYOUT_H
#define LAYOUT_H

#include "vertex.h"
#ifdef __STDC_VERSION__      /* C; the shaders' compiler does not know it */
typedef struct { int x, y; } int2;
typedef struct matrix rows;
#else
struct rows { float4 row[3]; };
#endif

/* For the finer surface, surface.hlsl. */
#define SURFACE_GROUP 64     /* points that the graphics card works out together; as many as every card takes at once */
struct surface_values {      /* of one part */
    uint count;              /* of its spots, or of its points */
    uint first_spot;         /* of those that the part says the place of */
    uint shifted;            /* 1: there is a spot_shift for each spot of the figure */
    uint unused;
};
struct spot_shift {          /* what something that touches her does to a spot of her surface; nothing does yet */
    float3 by; float pressed;    /* m on the stage; how much it is pressed, from 0 to 1 */
    float3 tips; float unused;   /* what is added to the way that is out there, which is 1 long */
};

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

struct paint {               /* of one material. What each value says stands in src/shared/form.h, at the one of the same name in file_material */
    float4 color, piece;
    uint has_back;           /* 1: from behind she has another place in the textures. Not from the file: faces and eyes have none */
    uint skin, glows, matcaps_painted;
    float bumps, metallic, glossiness, highlights;
    float line_width, line_back;
    float2 nose_line;
    struct stuff stuffs[STUFFS];
};

/* The textures of a material, in this order. What their colors say stands in src/shared/form.h too. */
#define TEXTURE_COLORS 0
#define TEXTURE_NORMALS 1
#define TEXTURE_MADE_OF 2
#define TEXTURE_FINISH 3
#define TEXTURE_MATCAPS 4       /* one of each stuff */
#define TEXTURE_FACE_MAP 1      /* of faces and eyes, which have no bumps */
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
