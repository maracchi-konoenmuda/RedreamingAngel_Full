/* card_asks.h: what can be asked of the graphics card: the one thing that our programs in C and the library in CUDA have to agree on.
 * In:     nothing
 * Out:    the questions, as functions that the library gives out in one table
 * Test:   tests/shared/test_in_body.c
 *
 * Read by C and by CUDA, which is C++. Whoever changes anything here, in what the functions are given, or in what decides (both_ways.h, bone.h, block_frame.h, held_off.h, weighed*.h, soft_*.h, line_fit.h, and those of pictures below), counts CARD_ASKS_AS up: a library with
 * another number is not used. How to add a question: src/card/README.md. */
#pragma once
#include "block_frame.h"
#include "both_ways.h"
#include "came_back.h"
#include "flaws.h"
#include "held_off.h"
#include "line_fit.h"
#include "light_asks.h"
#include "on_texture.h"
#include "painted.h"
#include "sheet_asks.h"
#include "soft_at.h"

enum { CARD_ASKS_AS = 16 };

/* Of places in somebody's poses: whether they are in her, and which triangle of her surface is nearest (in_body.h). One pose after another; a body and its places
 * have as many points in each. The room is the library's own, from where the card fetches things fastest. */
struct card_body;
struct card_poses { float (*body)[3], (*places)[3]; struct ahead_of *of; };

/* Of long hair in many frames: pushes the points of its locks, one after another, off the surfaces that it lies on (held_off.h). First each surface is laid there in every frame; then each
 * question says in which frames, where the bones are that carry the points, and where the pieces end; and gets back where they end after that push. Several may have hair there at a time. */
struct card_hair;
struct card_hair_size { int frames, surfaces, points, bones, pieces; double off; };    /* bones: only those that carry points. off: m; so far the points are kept off */
struct card_surface { int points, spots, triangles; const int (*corners)[3], *spot; const bool *border, *neck; };    /* spot: of each point; border, neck: of each spot */
struct card_laid { float (*points)[3]; struct vec *out, *low; };    /* of one frame after another: its points, which way is out at each spot, and the least corner of the box round all triangles */
struct card_hung { int *frames; struct vec *at; struct quat *round; struct vec *ends; };    /* frames: counted from the first that was laid, none twice; and of one after another its bones and pieces */
struct card_pushed { const struct vec *ends; const int *any; };    /* any: of each frame, whether anything was pushed */

/* Of dancers who are given their weight (weighed.h): one stage of the work after another (weighed_solve.h), all pieces of a stage at once. What is known of them is copied when it begins. */
struct card_weighed;
struct weighed;

struct card_figure;

/* Of the depth maps of all frames (line_fit.h), at the spots of the picture that show the room: what they are is copied when it begins. */
struct card_level;

/* Of all bones of some dancers in all frames (block_frame.h), by one launch. */
struct card_block;

/* Of pictures (painted.h, on_texture.h, flaws.h, came_back.h): each asks for all pixels, triangles or tiles of one, and waits for the answer. All give back false if it did not work. */
struct card_paints {
    bool (*cover)(const rgba *on_black, const rgba *on_white, size_t pixels, rgba *to);
    bool (*nearest)(const uint8_t *marked, int wide, int high, struct way_there *to);
    bool (*triangles)(const struct flat_triangle *those, int count, int wide, int high, int *first, int *how_many, uint8_t *turned);    /* of each pixel: the first that lies on it or INT_MAX, how many do, and which ways these turn */
    bool (*along)(const struct painted *of, rgba *to);
    bool (*even)(const struct painted *of, rgba *to);
    bool (*flaws)(const struct painted *of, const rgba *smoothed, struct tile_flaws *to);                                              /* of each tile, those at the lower and right edge that are cut off too */
    bool (*moved)(const struct painted *before, const struct painted *after, int64_t (*apart)[WAYS_MOVED]);                            /* the same */
    bool (*tones)(const struct painted *before, const struct painted *after, const uint8_t *asked, int side, struct tile_tones *to);   /* the same, in tiles of that side */
    bool (*smaller)(const rgba *was_large, const rgba *is_large, const rgba *was_small, const uint16_t light[256], struct sizes of, rgba *to);
};

struct card_asks {
    const char *(*begin)(void);              /* NULL, or why there is no card to ask */
    const char *(*went_wrong)(void);         /* why a function gave back NULL or false: the first thing that went wrong */

    struct card_body *(*body_begin)(int points, int triangles, const int (*corners)[3], const bool *outer, int places, double within);
    struct card_poses (*body_room)(struct card_body *body, int poses);    /* to be filled in before asking; all NULL if there is none */
    const int *(*body_ask)(struct card_body *body, int poses);            /* of each place in each pose: the triangle, or -1. NULL if it did not work */
    void (*body_end)(struct card_body *body);

    struct card_hair *(*hair_begin)(const struct card_hair_size *size, const struct card_surface *surfaces, const struct lock_point *points);
    struct card_laid (*hair_lay_room)(struct card_hair *hair, int surface, int frames);    /* to be filled in before these are laid; all NULL if there is none */
    bool (*hair_lay)(struct card_hair *hair, int surface, int first, int frames);
    struct card_hung (*hair_room)(struct card_hair *hair, int count);                      /* to be filled in before a push */
    struct card_pushed (*hair_push)(struct card_hair *hair, int count);                    /* both NULL if it did not work */
    void (*hair_end)(struct card_hair *hair);

    struct card_weighed *(*weighed_begin)(const struct weighed *w);                       /* NULL if there is no room */
    bool (*weighed_do)(struct card_weighed *there, int stage, double by);                 /* does not wait for it */
    bool (*weighed_scalars)(struct card_weighed *there, double *scalars);                 /* waits for all before it */
    bool (*weighed_numbers)(struct card_weighed *there, double *is);                      /* NUMBERS for each frame of each dancer */
    void (*weighed_end)(struct card_weighed *there);

    struct card_paints paints;

    bool (*chest_solve)(const struct soft_at *s);                                         /* a soft chest that gives way to arms (soft_run.h), in all frames at once: fills its steps and left, and waits for them */

    struct card_figure *(*figure_begin)(const struct sheet_figure *of);                   /* a dancer to be drawn (sheet_asks.h), who stays on the card. NULL if there is no room */
    const uint8_t *(*figures_draw)(struct card_figure *const *figures, const struct sheet_asked *asked);    /* one tile after another, four bytes a pixel; there until the next time. NULL if it did not work */
    void (*figure_end)(struct card_figure *figure);

    struct card_level *(*level_begin)(const float *seen, int frames, int spots);          /* one frame after another; NAN where there is nothing. NULL if there is no room */
    bool (*level_fit)(struct card_level *there, int first, int count, const float *targets, struct line_fit *to);    /* targets: as seen, of these frames; NULL: what level_agree found last, for each */
    bool (*level_agree)(struct card_level *there, const int *frames, int count, const struct line_fit *by, int least, float *to);    /* of each spot the middle of what these frames say, each by its line; NAN where fewer than least do */
    bool (*level_apart)(struct card_level *there, const struct line_fit *by, float *to);  /* by: of all frames. Of each but the last: by how much half of the spots have moved in the next */
    void (*level_end)(struct card_level *there);

    struct card_block *(*block_begin)(long long bones, struct on_parent **hung, union bone_matrix **is, struct quat **round);    /* gives out the rooms beside the card: hung is to be filled in, is and round come back. NULL if there is no room */
    bool (*block_work)(struct card_block *b, const struct block_part *parts, int part_count, const int *parents, int parent_count, struct frame_apart *apart);    /* apart: NULL, or the second half of the parts is held against the first, and only this comes back */
    void (*block_end)(struct card_block *b);

    /* The light of the ray-traced stage (light_asks.h). No version in C (docs/adr/0014). Each gives back false if it did not work. */
    bool (*light_begin)(const void *luid, void *fence);                                   /* luid: 8 bytes, by which Windows knows the card that Direct3D draws on. fence: a handle, which stays the caller's */
    bool (*light_room)(int wide, int high, void *const handles[LIGHT_BUFFERS]);           /* so large are its buffers from now on; those of before are let go. Nothing may be under way */
    bool (*light_clean)(const struct light_asked *asked);                                 /* does not wait for it */
    void (*light_end)(void);                                                              /* nothing may be under way */
};

/* The one function that the library gives out, by this name. NULL if it goes by another number. */
typedef const struct card_asks *card_asks_function(int asks_as);
#define CARD_ASKS_FUNCTION "card_asks"
