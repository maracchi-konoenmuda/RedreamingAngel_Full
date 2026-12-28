/* surface.h: the finer surface of a figure on the graphics card: worked out there in the pose of each picture, before anything is drawn.
 * In:     the finer surface as src/shared/finer.h has it, and what the pose does to her parts
 * Out:    vertices that stand on the stage already, and the finer triangles between them
 * Test:   tests/5_play/test_surface.c */
#pragma once
#include "finer.h"
#include "gpu.h"

struct surface;                      /* of one character in one outfit */
struct posed_part {                  /* what a picture brings of one of her parts */
    bool is_there;                   /* the rest says nothing otherwise */
    D3D12_GPU_VIRTUAL_ADDRESS vertices, joints, head;
};

void surface_start(void);
void surface_stop(void);
/* Working it out takes the longest of all that is done when a figure is opened, so each does it on a thread of its own: create begins, finish waits for it.
 * What is given has to stay until then. words, who: see finer_make. */
struct surface *surface_create(const struct character *character, const struct edge_words *words, const char *who);
void surface_finish(struct surface *surface);
void surface_free(struct surface *surface);

/* One after another for all figures of a picture. NULL for one who is not there; parts: of each figure, all of her parts. */
void surfaces_shape(int count, struct surface *const *surfaces, const struct posed_part *const *parts);

/* How a part is drawn from it: these vertices, with these joints, which leave them where they are; and the finer triangles that a stretch of the file's indices became. */
struct posed_part surface_part(const struct surface *surface, uint32_t part, const struct posed_part *as_built);
D3D12_INDEX_BUFFER_VIEW surface_corners(const struct surface *surface);
struct stretch { UINT first, count; };
struct stretch surface_stretch(const struct surface *surface, uint32_t part, uint32_t first, uint32_t count);
