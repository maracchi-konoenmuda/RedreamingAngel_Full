/* seen_dance.h: what the tests of the dance share: where each is by what the viewer wrote, and which colors are seen where in a picture.
 * In:     shown.txt and pictures of a hidden run with the three that are made up
 * Out:    the moment that each dances, and the color at a place on the stage */
#pragma once
#include "hidden_viewer.h"

static const double FRAME = 1 / 60.0;
enum color { RED, CYAN, GREEN, YELLOW, NONE };

struct moment { char song[16], clock[16]; double at, heard; struct { char does[16]; double hips[3]; } her[THREE]; };

/* What was written down the nth time, counted from 0. */
static struct moment moment_written(int nth)
{
    struct moment m = { 0 };
    const char *at = nth_shown("\nsong ", nth);
    int read = at ? sscanf(at, "\nsong %15s %lf heard %lf by %15s", m.song, &m.at, &m.heard, m.clock) : 0;
    for (int who = 0; who < THREE; who++) {
        char line[32];
        sprintf_s(line, sizeof line, "\n%s ", MADE_UP[who].name);
        const char *found = at ? strstr(at, line) : NULL;
        double *hips = m.her[who].hips;
        read += found ? sscanf(found + strlen(line), "%15s hips %lf %lf %lf", m.her[who].does, &hips[0], &hips[1], &hips[2]) : 0;
    }
    check(read == 4 + 4 * THREE, "the song and all three are written down");
    return m;
}

static int near_to(double a, double b, double by) { return fabs(a - b) <= by; }

/* The moment of the dance that she shows, in seconds of the song, by how far her hips are on her own way; not a number if she is beside it. */
static double danced(const struct moment *m, int who)
{
    const struct made_up *her = &MADE_UP[who];
    double x = m->her[who].hips[0] - her->mark[0] - her->from[0], z = m->her[who].hips[2] - her->mark[1] - her->from[1];
    double since = (x * her->goes[0] + z * her->goes[1]) / (her->goes[0] * her->goes[0] + her->goes[1] * her->goes[1]);
    return near_to(x, her->goes[0] * since, 0.001) && near_to(z, her->goes[1] * since, 0.001) ? DANCED_FROM + since : NAN;
}
static int all_dance_at(const struct moment *m, double at, double by)
{
    int count = 0;
    for (int who = 0; who < THREE; who++) count += !strcmp(m->her[who].does, "dances") && near_to(danced(m, who), at, by);
    return count == THREE;
}
static int all_stand_on_marks(const struct moment *m)
{
    int count = 0;
    for (int who = 0; who < THREE; who++) {
        const double *hips = m->her[who].hips, *mark = MADE_UP[who].mark;
        count += !strcmp(m->her[who].does, "stands") && near_to(hips[0], mark[0], 0.001) && near_to(hips[1], 1, 0.001) && near_to(hips[2], mark[1], 0.001);
    }
    return count == THREE;
}

/* Where her dance has her hips at a moment of the song, in metres on the stage. */
static double hips_x(int who, double at) { return MADE_UP[who].mark[0] + MADE_UP[who].from[0] + MADE_UP[who].goes[0] * (at - DANCED_FROM); }
static double hips_z(int who, double at) { return MADE_UP[who].mark[1] + MADE_UP[who].from[1] + MADE_UP[who].goes[1] * (at - DANCED_FROM); }

/* Which of the texture's colors is seen at a place on the stage. */
static enum color color_at(const struct picture *p, const struct seen_camera *c, double x, double y, double z)
{
    double across, below;
    project(p, c, (double[3]){ x, y, z }, &across, &below);
    int right = (int)across, down = (int)below;
    if (right < 0 || down < 0 || right >= p->width || down >= p->height) return NONE;
    const unsigned char *at = pixel(p, right, down);
    int blue = at[0] > 180, green = at[1] > 180, red = at[2] > 180, dark = (at[0] < 75) + (at[1] < 75) + (at[2] < 75);
    if (dark + blue + green + red != 3) return NONE;
    return red && !green && !blue ? RED : !red && green && blue ? CYAN : !red && green && !blue ? GREEN : red && green && !blue ? YELLOW : NONE;
}
