/* film.c: keeps what a film asks for, and lays pictures from all over a lens into one, so that only what lies in the focus is sharp.
 * In:     the words of a script, and what draws one picture
 * Out:    a picture as a file
 * Test:   tests/5_play/test_film.c */
#include "film.h"
#include "controls.h"
#include "gpu_inside.h"
#include "report.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static float stage[3];
static bool has_stage;
static struct film_look now = { .focus = 3, .samples = 1 };

void film_stage(const float color[3]) { memcpy(stage, color, sizeof stage); has_stage = true; }
const float *film_stage_color(void) { return has_stage ? stage : NULL; }
void film_look(struct film_look look) { now = look; }
const struct film_look *film_now(void) { return &now; }

static unsigned only;
void film_only(unsigned dancers) { only = dancers; }
bool film_leaves_out(int dancer) { return only && !(only >> dancer & 1); }

/* Light is added up as light, not as the numbers of a picture: so a bright spot out of focus stays bright. */
enum { STEPS = 4096, THREADS = 4 };
static const float GAMMA = 2.2f;
static float *sum, linear[256];
static unsigned char *mean, back[STEPS + 1];

static void add_up(const unsigned char *pixels, int width, int height, UINT row)
{
    int y;
#pragma omp parallel for num_threads(THREADS)
    for (y = 0; y < height; y++) {
        const unsigned char *from = pixels + (size_t)y * row;
        float *to = sum + (size_t)y * width * 4;
        for (int x = 0; x < width * 4; x++) to[x] += linear[from[x]];
    }
}

void film_picture(struct window_size size, const wchar_t *path, void (*draw)(struct window_size size))
{
    static size_t room;
    size_t count = (size_t)size.width * size.height * 4;
    if (count > room) {
        free(sum); free(mean);
        sum = malloc(count * sizeof *sum); mean = malloc(count);
        if (!sum || !mean) report_stop("There is no memory for a picture through a lens.");
        room = count;
        for (int i = 0; i < 256; i++) linear[i] = powf(i / 255.0f, GAMMA);
        for (int i = 0; i <= STEPS; i++) back[i] = (unsigned char)(255 * powf((float)i / STEPS, 1 / GAMMA) + 0.5f);
    }
    memset(sum, 0, count * sizeof *sum);
    for (int k = 0; k < now.samples; k++) {    /* spread evenly over a disc */
        float r = now.aperture / 2 * sqrtf((k + 0.5f) / now.samples), turn = k * 2.39996323f;
        controls_shift(r * cosf(turn), r * sinf(turn), now.focus);
        draw(size);
        gpu_end_unseen(add_up);
    }
    int y;
#pragma omp parallel for num_threads(THREADS)
    for (y = 0; y < size.height; y++)
        for (size_t x = (size_t)y * size.width * 4, end = x + (size_t)size.width * 4; x < end; x++)
            mean[x] = back[(int)(min(sum[x] / now.samples, 1.0f) * STEPS + 0.5f)];
    gpu_write_file(path, mean, size.width, size.height, (UINT)size.width * 4);
    controls_shift(0, 0, now.focus);
}
