/* picture.c: the steps that a picture of the stage is put together from.
 * In:     who is on the stage, how each stands, and the camera
 * Out:    the picture, ready to be shown
 * Test:   tests/5_play/test_smooth.c */
#include "picture.h"
#include "floor.h"
#include "glow.h"
#include "hall_draw.h"
#include "video.h"

typedef ID3D12GraphicsCommandList List;

static bool from_below(const struct picture *p)
{
    struct camera_view v = camera_look(p->camera);
    return v.eye[1] < 0;
}

enum kind {
    DANCERS,     /* one layer of them */
    DRAWN,       /* by a function */
    SMOOTHED,    /* what it reads goes smooth into what it writes */
    GLOW,        /* the light of what glows goes from one size to the next */
};
/* Where in the window a step writes, if it writes that. */
enum where { ALL_OVER, IN_DANCE_AREA, IN_VIDEO_AREA };
struct step {
    const char *what;
    unsigned reads, writes;
    enum kind kind;
    enum where where;
    union {
        enum figure_layer layer;
        void (*draw)(List *list, const struct picture *p);
        struct glow_step glow;
    };
};

static void draw_floor(List *list, const struct picture *p) { floor_draw(list, p->camera, areas_picture(p->areas)); }
static void draw_floor_behind(List *list, const struct picture *p) { if (!from_below(p)) draw_floor(list, p); }
static void draw_floor_before(List *list, const struct picture *p) { if (from_below(p)) draw_floor(list, p); }
static void draw_marks(List *list, const struct picture *p) { if (p->with_marks) marks_draw(list, p->camera, p->window, p->areas); }
static void draw_hall(List *list, const struct picture *p)
{
    hall_draw(list, p->camera, &(struct hall_who){ p->dancers, p->figures, p->poses, p->dents }, areas_picture(p->areas), p->areas.dance, p->beat);
}
static void draw_video(List *list, const struct picture *p) { video_draw(list, p->areas.video); }
static void draw_writing(List *list, const struct picture *p) { p->write(list, p->with); }

/* The sizes of what glows, from half the stage's on. */
enum { GLOW_1 = GPU_GLOW, GLOW_2 = GPU_GLOW << 1, GLOW_3 = GPU_GLOW << 2, GLOW_4 = GPU_GLOW << 3, GLOW_5 = GPU_GLOW << 4, GLOW_6 = GPU_GLOW << 5, GLOW_7 = GPU_GLOW << 6 };

/* On the plain floor, in this order. Each reads what those before it have written; gpu_pictures.c makes ready what it reads and writes.
 * What a step only compares its own depth with, it reads too. */
static const struct step ON_PLAIN_FLOOR[] = {
    { "how far from the light the dancers are", 0, GPU_SHADOW, DANCERS, .layer = SHADOW_THROWN },
    { "the floor, seen from above, with the shadows on it", GPU_SHADOW, GPU_STAGE, DRAWN, .draw = draw_floor_behind },
    { "lines and numbers, which hide no dancer", 0, GPU_STAGE, DRAWN, .draw = draw_marks },
    { "how far away the dancers are, for the light along their edges", 0, GPU_DEPTH, DANCERS, .layer = DEPTH },
    { "where hair shades a face", 0, GPU_HAIR_ROUGH, DANCERS, .layer = HAIR_SHADE },
    { "the same, smooth", GPU_HAIR_ROUGH, GPU_HAIR_SHADE, SMOOTHED },
    { "faces; what shows through bangs leaves her mark", GPU_DEPTH | GPU_HAIR_SHADE, GPU_STAGE | GPU_LEFT_MARKS, DANCERS, .layer = FACES },
    { "eyes", GPU_DEPTH, GPU_STAGE, DANCERS, .layer = EYES },
    { "how far away the bangs are: only now, or they would hide the brows", 0, GPU_DEPTH, DANCERS, .layer = BANGS_DEPTH },
    { "bodies, clothes and hair, with the shadows on them", GPU_SHADOW | GPU_DEPTH | GPU_LEFT_MARKS, GPU_STAGE, DANCERS, .layer = SOLID },
    { "bangs over what shows through them", GPU_SHADOW | GPU_DEPTH | GPU_LEFT_MARKS, GPU_STAGE, DANCERS, .layer = SEE_THROUGH },
    { "outlines", 0, GPU_STAGE | GPU_DEPTH, DANCERS, .layer = OUTLINES },
    { "what is laid over a dancer: last, or there would be nothing yet for it to lie over", GPU_DEPTH, GPU_STAGE, DANCERS, .layer = LAID_OVER },
    { "the floor's dots, seen from below, before the dancers", 0, GPU_STAGE, DRAWN, .draw = draw_floor_before },
    { "the stage into the window, with smooth edges", GPU_STAGE, GPU_WINDOW, SMOOTHED, IN_DANCE_AREA },
    { "what glows on the stage, at half the size", GPU_STAGE, GLOW_1, GLOW, .glow = { GLOW_TAKEN } },
    { "its light, at half that size", GLOW_1, GLOW_2, GLOW, .glow = { GLOW_SMALLER, 0 } },
    { "and so on", GLOW_2, GLOW_3, GLOW, .glow = { GLOW_SMALLER, 1 } },
    { "and so on", GLOW_3, GLOW_4, GLOW, .glow = { GLOW_SMALLER, 2 } },
    { "and so on", GLOW_4, GLOW_5, GLOW, .glow = { GLOW_SMALLER, 3 } },
    { "and so on", GLOW_5, GLOW_6, GLOW, .glow = { GLOW_SMALLER, 4 } },
    { "and so on", GLOW_6, GLOW_7, GLOW, .glow = { GLOW_SMALLER, 5 } },
    { "back: the light of the smallest added to that of the next", GLOW_7, GLOW_6, GLOW, .glow = { GLOW_LARGER, 6 } },
    { "and so on", GLOW_6, GLOW_5, GLOW, .glow = { GLOW_LARGER, 5 } },
    { "and so on", GLOW_5, GLOW_4, GLOW, .glow = { GLOW_LARGER, 4 } },
    { "and so on", GLOW_4, GLOW_3, GLOW, .glow = { GLOW_LARGER, 3 } },
    { "and so on", GLOW_3, GLOW_2, GLOW, .glow = { GLOW_LARGER, 2 } },
    { "and so on", GLOW_2, GLOW_1, GLOW, .glow = { GLOW_LARGER, 1 } },
    { "all of that light over the stage in the window", GLOW_1, GPU_WINDOW, GLOW, IN_DANCE_AREA, .glow = { GLOW_LAID, 0 } },
    { "the rehearsal video beside it", 0, GPU_WINDOW, DRAWN, IN_VIDEO_AREA, .draw = draw_video },
    { "timeline and writing, as sharp as they are drawn", 0, GPU_WINDOW, DRAWN, .draw = draw_writing },
};
/* And on the ray-traced stage, whose own steps are in hall_draw.c. */
static const struct step IN_HALL[] = {
    { "the hall, by rays, with its glow", 0, GPU_WINDOW, DRAWN, IN_DANCE_AREA, .draw = draw_hall },
    { "the rehearsal video beside it", 0, GPU_WINDOW, DRAWN, IN_VIDEO_AREA, .draw = draw_video },
    { "timeline and writing, as sharp as they are drawn", 0, GPU_WINDOW, DRAWN, .draw = draw_writing },
};

static struct area area_of(enum where where, const struct picture *p)
{
    return where == IN_DANCE_AREA ? p->areas.dance : where == IN_VIDEO_AREA ? p->areas.video : (struct area){ 0, 0, p->window.width, p->window.height };
}

/* False: the graphics card could not draw the hall, and all of the picture is still to be drawn. */
static bool draw_steps(List *list, const struct picture *p, struct picture_size stage, const struct step *steps, int count)
{
    for (int i = 0; i < count; i++) {
        const struct step *s = &steps[i];
        if (p->only_dancers && (s->kind == DRAWN || s->kind == GLOW)) continue;
        struct area area = area_of(s->where, p);
        if (!area.width) continue;    /* no video is shown */
        if (s->kind == SMOOTHED) { gpu_smooth(s->reads, s->writes, area.left, area.top); continue; }
        gpu_step(s->reads, s->writes);
        if (s->writes == GPU_WINDOW) gpu_draw_into(area.left, area.top, area.width, area.height);
        switch (s->kind) {
        case DANCERS: figures_draw(list, s->layer, p->dancers, p->figures, p->camera, stage); break;
        case DRAWN: s->draw(list, p); break;
        case GLOW: glow_draw(list, s->glow, stage.width, stage.height); break;
        }
        if (steps == IN_HALL && hall_draw_went_wrong()) return false;
    }
    return true;
}

void picture_draw(const struct picture *p)
{
    struct picture_size stage = areas_picture(p->areas);
    ID3D12GraphicsCommandList *list = gpu_begin((struct gpu_size){ p->window.width, p->window.height }, (struct gpu_size){ stage.width, stage.height });
    if (p->in_hall && draw_steps(list, p, stage, IN_HALL, _countof(IN_HALL))) return;
    figures_place(p->dancers, p->figures, p->poses, p->dents);
    draw_steps(list, p, stage, ON_PLAIN_FLOOR, _countof(ON_PLAIN_FLOOR));
}
