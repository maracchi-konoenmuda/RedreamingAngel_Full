/* picture.c: the steps that a picture of the stage is put together from.
 * In:     who is on the stage, how each stands, and the camera
 * Out:    the picture, ready to be shown
 * Test:   tests/5_play/test_smooth.c */
#include "picture.h"
#include "floor.h"

typedef ID3D12GraphicsCommandList List;

static float width_by_height(const struct picture *p) { return (float)p->width / (float)p->height; }
static bool from_below(const struct picture *p)
{
    struct camera_view v = camera_look(p->camera);
    return v.eye[1] < 0;
}


static void draw_floor(List *list, const struct picture *p) { floor_draw(list, p->camera, width_by_height(p)); }
static void draw_floor_behind(List *list, const struct picture *p) { if (!from_below(p)) draw_floor(list, p); }
static void draw_floor_before(List *list, const struct picture *p) { if (from_below(p)) draw_floor(list, p); }
static void draw_marks(List *list, const struct picture *p) { if (p->with_marks) marks_draw(list, p->camera, p->marks); }
static void draw_writing(List *list, const struct picture *p) { p->write(list, p->with); }

/* In this order. Each reads what those before it have written; gpu_pictures.c makes ready what it reads and writes.
 * What a step only compares its own depth with, it reads too. */
static const struct step {
    const char *what;
    unsigned reads, writes;
    enum figure_layer layer;                              /* of the dancers; or, if it is NO_LAYER: */
    void (*draw)(List *list, const struct picture *p);    /* NULL: what it writes is what it reads, made smooth */
} STEPS[] = {
    { "how far from the light the dancers are", 0, GPU_SHADOW, SHADOW_THROWN },
    { "the floor, seen from above, with the shadows on it", GPU_SHADOW, GPU_STAGE, NO_LAYER, draw_floor_behind },
    { "lines and numbers, which hide no dancer", 0, GPU_STAGE, NO_LAYER, draw_marks },
    { "how far away the dancers are, for the light along their edges", 0, GPU_DEPTH, DEPTH },
    { "where hair shades a face", 0, GPU_HAIR_ROUGH, HAIR_SHADE },
    { "the same, smooth", GPU_HAIR_ROUGH, GPU_HAIR_SHADE, NO_LAYER, NULL },
    { "faces; what shows through bangs leaves her mark", GPU_DEPTH | GPU_HAIR_SHADE, GPU_STAGE | GPU_LEFT_MARKS, FACES },
    { "eyes", GPU_DEPTH, GPU_STAGE, EYES },
    { "how far away the bangs are: only now, or they would hide the brows", 0, GPU_DEPTH, BANGS_DEPTH },
    { "bodies, clothes and hair, with the shadows on them", GPU_SHADOW | GPU_DEPTH | GPU_LEFT_MARKS, GPU_STAGE, SOLID },
    { "bangs over what shows through them", GPU_SHADOW | GPU_DEPTH | GPU_LEFT_MARKS, GPU_STAGE, SEE_THROUGH },
    { "outlines", 0, GPU_STAGE | GPU_DEPTH, OUTLINES },
    { "what is laid over a dancer: last, or there would be nothing yet for it to lie over", GPU_SHADOW | GPU_DEPTH, GPU_STAGE, LAID_OVER },
    { "the floor's dots, seen from below, before the dancers", 0, GPU_STAGE, NO_LAYER, draw_floor_before },
    { "the stage into the window, with smooth edges", GPU_STAGE, GPU_WINDOW, NO_LAYER, NULL },
    { "timeline and writing, as sharp as they are drawn", 0, GPU_WINDOW, NO_LAYER, draw_writing },
};

void picture_draw(const struct picture *p)
{
    ID3D12GraphicsCommandList *list = gpu_begin(p->width, p->height);
    figures_place(p->dancers, p->figures, p->poses);
    for (int i = 0; i < _countof(STEPS); i++) {
        const struct step *s = &STEPS[i];
        if (s->layer == NO_LAYER && !s->draw) {
            gpu_smooth(s->reads, s->writes);
            continue;
        }
        gpu_step(s->reads, s->writes);
        if (s->draw) s->draw(list, p);
        else figures_draw(list, s->layer, p->dancers, p->figures, p->camera, width_by_height(p));
    }
}
