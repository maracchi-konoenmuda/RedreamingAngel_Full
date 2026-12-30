/* cut.c: takes a piece out of a frame of the rehearsal video, and enlarges and brightens it.
 * In:     the frame, which piece of it, and where it belongs on a sheet
 * Out:    the piece, there
 * Test:   tests/1_poses/test_poses.c */
#include "cut.h"
#include <math.h>

/* The room was dim. The darkest and the brightest hundredth of a piece become black and white, but it is stretched no further than so many times. What lies
 * between is lifted where most of the piece is dark, and taken down a little where most of it is a white wall, before which a pale hand would lose its fingers. */
static const double OUTERMOST = 0.01, MOST_STRETCHED = 1.8;    /* share of the pixels; times */
static const double LIFTED = 0.75, TAKEN_DOWN = 1.25;          /* powers that all tones are taken to, at most: below 1 they get brighter */
enum { TONES = 256 };

static void brighten(struct canvas *c, const struct tile *t)
{
    int tones[TONES] = { 0 }, dark = 0, bright = TONES - 1, middle = 0, below = 0, above = 0, half = 0;
    const int outer = (int)(OUTERMOST * t->wide * t->high);
    uint8_t to[TONES];
    for (int y = 0; y < t->high; y++) for (int x = 0; x < t->wide; x++) {
        const uint8_t *is = c->pixels + ((size_t)(t->top + y) * c->wide + t->left + x) * 4;
        tones[(is[0] + 2 * is[1] + is[2]) / 4]++;
    }
    while (dark < TONES - 1 && (below += tones[dark]) <= outer) dark++;
    while (bright > 0 && (above += tones[bright]) <= outer) bright--;
    while (middle < TONES - 1 && (half += tones[middle]) < t->wide * t->high / 2) middle++;
    const double stretched = fmin((TONES - 1.0) / fmax(bright - dark, 1), MOST_STRETCHED);
    const double lies = fmin(fmax((middle - dark) * stretched / (TONES - 1), 0.01), 0.99), power = fmin(fmax(log(0.5) / log(lies), LIFTED), TAKEN_DOWN);    /* the power that brings the middle one to half */
    for (int i = 0; i < TONES; i++) to[i] = (uint8_t)lrint((TONES - 1) * pow(fmin(fmax((i - dark) * stretched / (TONES - 1), 0), 1), power));
    for (int y = 0; y < t->high; y++) for (int x = 0; x < t->wide; x++) {
        uint8_t *is = c->pixels + ((size_t)(t->top + y) * c->wide + t->left + x) * 4;
        for (int k = 0; k < 3; k++) is[k] = to[is[k]];
    }
}

void cut_out(struct canvas *c, const struct tile *t, const struct filmed *film, int nth, const struct piece *piece)
{
    int y;
#pragma omp parallel for schedule(static)
    for (y = 0; y < t->high; y++) for (int x = 0; x < t->wide; x++) {
        const double at[2] = { piece->middle[0] + (x + 0.5 - t->wide / 2.0) / piece->by, piece->middle[1] + (y + 0.5 - t->high / 2.0) / piece->by };
        uint8_t *to = c->pixels + ((size_t)(t->top + y) * c->wide + t->left + x) * 4;
        if (at[0] < 0 || at[1] < 0 || at[0] >= film->wide || at[1] >= film->high) to[0] = to[1] = to[2] = 0;    /* beyond the edge of the video */
        else if (piece->by < 1) filmed_color(film, nth, at[0], at[1], 1 / piece->by, to);
        else filmed_smooth(film, nth, at[0], at[1], to);
    }
    brighten(c, t);
}
