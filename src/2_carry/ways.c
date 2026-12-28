/* ways.c: where each dancer goes on our stage: her own way as read, and what is added slowly, so that each is on the whole where the studio's floor has her there,
 *         and none comes too near to another.
 * In:     where the hips of all of them are, frame by frame; where the present movement has them at both ends; the lines "elsewhere" of the dance's text
 * Out:    what is added for each
 * Test:   tests/2_carry/test_carry.c */
#include "ways.h"
#include "even.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

/* All these numbers are those of the earlier project, which gives no reason for their size; the accepted sections were made with them. */
enum { LEAVES = 200 };                               /* frames in which they go over from where they are to the studio's places, and back at the end: the fewer, the faster they slide there */
static const double ADDED_EVENED = 60;               /* frames: a second, longer than a step */
enum { GOES_ELSEWHERE = 40 };                        /* frames in which she goes where a line "elsewhere" has her, and back: a step or two. The fewer, the longer her steps */
static const double NEAREST = 0.80;                  /* m from hips to hips for two who are as large as the stored figure; larger ones need more. The check of faults calls less than 0.70 a fault */
/* Times; frames before and after. Each time a little of what is missing is made up for, so with fewer more stays missing; the second is three times PUSH_EVENED, where hardly anything of a bell curve is left. */
enum { PUSHES = 120, PUSH_REACHES = 60 };
static const double PUSH_EVENED = 20;                /* frames: the fewer, the more suddenly they are pushed apart */

static struct vec over_floor(struct vec v) { return (struct vec){ v.x, 0, v.z }; }

/* The studio's floor on our stage; at both ends where she is. */
static void first_try(struct way *w, struct stretch of, const struct dance_text *text)
{
    struct vec *raw = room_for(of.count, sizeof *raw), middle = { text->studio_x, 0, text->studio_z };
    double larger = w->legs * text->studio_larger, leaves = min(LEAVES, of.count);
    struct vec first = plus(times(over_floor(w->hips[0]), larger), middle), last = plus(times(over_floor(w->hips[of.count - 1]), larger), middle);
    for (int f = 0; f < of.count; f++) {
        struct vec to = plus(times(over_floor(w->hips[f]), larger), middle);
        if (!of.free_in) to = plus_times(to, minus(over_floor(w->before), first), 1 - eased(f / leaves));
        if (!of.free_out) to = plus_times(to, minus(over_floor(w->after), last), eased((f - (of.count - leaves)) / leaves));
        raw[f] = plus_times(to, over_floor(w->hips[f]), -w->strides);
    }
    even_columns(&raw->x, of.count, 3, ADDED_EVENED, true, &w->added->x);
    free(raw);
}

/* What the dance's text has her go off the studio's place. At an end where the dance around it stays as it is, nothing. Where one line follows soon after another she goes over from the one to the other. */
static void go_elsewhere(struct way *w, struct stretch of, const struct dance_text *text)
{
    double *all = room_for(of.count, sizeof *all);
    for (int i = 0; i < text->elsewhere_count; i++) {
        const struct elsewhere_text *e = &text->elsewheres[i];
        if (e->dancer != w->dancer) continue;
        for (int f = 0; f < of.count; f++) {
            double outside = max(max(e->frames.first - (of.first + f), of.first + f - e->frames.last), 0), there = 1 - eased(outside / GOES_ELSEWHERE);
            if (!of.free_in) there = fmin(there, eased((double)f / GOES_ELSEWHERE));
            if (!of.free_out) there = fmin(there, eased((double)(of.count - f) / GOES_ELSEWHERE));
            w->elsewhere[f] = plus_times(w->elsewhere[f], (struct vec){ e->x, 0, e->z }, there);
            all[f] += there;
        }
    }
    for (int f = 0; f < of.count; f++) {
        if (all[f] > 1) w->elsewhere[f] = times(w->elsewhere[f], 1 / all[f]);
        w->added[f] = plus(w->added[f], w->elsewhere[f]);
    }
    free(all);
}

static struct vec on_stage(const struct way *w, int f) { return plus_times(w->added[f], over_floor(w->hips[f]), w->strides); }

void ways_find(struct way *ways, int count, struct stretch of, const struct dance_text *text)
{
    double weights[2 * PUSH_REACHES + 1];
    struct vec *push[MOST_DANCERS], *even = room_for(of.count, sizeof *even);
    for (int k = -PUSH_REACHES; k <= PUSH_REACHES; k++) weights[k + PUSH_REACHES] = exp(-0.5 * (k / PUSH_EVENED) * (k / PUSH_EVENED));
    for (int i = 0; i < count; i++) {
        ways[i].added = room_for(of.count, sizeof *ways[i].added);
        ways[i].elsewhere = room_for(of.count, sizeof *ways[i].elsewhere);
        push[i] = room_for(of.count, sizeof *push[i]);
        first_try(&ways[i], of, text);
        go_elsewhere(&ways[i], of, text);
    }
    for (int time = 0; time < PUSHES; time++) {
        for (int i = 0; i < count; i++) memset(push[i], 0, of.count * sizeof *push[i]);
        for (int a = 0; a < count; a++) for (int b = a + 1; b < count; b++) for (int f = 0; f < of.count; f++) {
            struct vec apart = minus(on_stage(&ways[a], f), on_stage(&ways[b], f));
            double far = long_is(apart), lacks = fmax(NEAREST * (ways[a].larger + ways[b].larger) / 2 - far, 0) / 2 / fmax(far, 1e-6);
            push[a][f] = plus_times(push[a][f], apart, lacks);
            push[b][f] = plus_times(push[b][f], apart, -lacks);
        }
        for (int i = 0; i < count; i++) {
            even_by(&push[i]->x, of.count, 3, weights, PUSH_REACHES, true, &even->x);
            for (int f = 0; f < of.count; f++) ways[i].added[f] = plus(ways[i].added[f], even[f]);
        }
    }
    for (int i = 0; i < count; i++) free(push[i]);
    free(even);
}
