/* learned.c: what a dancer does in all that the game's animators made for her: how far her joints bend, and how deep her limbs press into her.
 * In:     her clips, and the frames of her dance that are accepted
 * Out:    the limits of her figure
 * Test:   tests/2_weigh/test_weigh.c */
#include "learned.h"
#include "even.h"
#include "memory.h"
#include "weighed_pulls.h"
#include <stdlib.h>
#include <string.h>

/* One clip, or the frames of her dance that are accepted, as rows of all that is learned. */
struct seen_clip { int frames; struct quat (*turns)[WEIGHED_BONES]; double (*deep)[W_PAIRS]; };

static void see(const struct body *b, const struct w_figure *f, const struct clip *clip, int first, int count, struct seen_clip *to)
{
    struct body there = *b;
    struct danced m;
    struct posed p;
    struct w_given *g = room_for(1, sizeof *g);
    struct w_pose *now = room_for(1, sizeof *now);
    double nothing[NUMBERS] = { 0 };
    there.clip = clip;
    body_take(&there, first, count, &m);
    posed_begin(&p, &b->s);
    to->frames = count;
    to->turns = room_for(count, sizeof *to->turns);
    to->deep = room_for(count, sizeof *to->deep);
    for (int k = 0; k < count; k++) {
        struct weighed one = { .dancers = 1, .frames = 1, .figures = f, .given = g, .is = nothing, .poses = now };
        posed_anew(&p, &m, k);
        figure_seen(b, f, &p, (struct vec){ 0 }, g->place, g->turn);
        w_take_pose(&one, 0);
        memcpy(to->turns[k], g->turn, sizeof g->turn);
        for (int n = 0; n < f->pair_count; n++) {
            const struct w_round *r = &f->rounds[f->pairs[n].one], *o = &f->rounds[f->pairs[n].other];
            struct vec at, there_at;
            w_nearest(w_on(now, r->bone, r->from), w_on(now, r->bone, r->to), w_on(now, o->bone, o->from), w_on(now, o->bone, o->to), &at, &there_at);
            to->deep[k][n] = r->thick + o->thick - long_is(minus(at, there_at));
        }
    }
    posed_end(&p);
    danced_free(&m);
    free(g);
    free(now);
}

/* The middle of all turns of a joint, and how far it goes from there. */
static void learn_joint(const struct seen_clip *all, int count, int bone, struct w_figure *f)
{
    static const double MORE = 0.12, AT_LEAST = 0.3;         /* radians: a little further than she ever went; and nobody's joints are stiffer than that */
    enum { FEW = 600 };                                      /* frames; fewer than these do not say what she can: then only what nobody's joint does is wrong */
    struct quat first = all[0].turns[0][bone], sum = { 0 };
    for (int c = 0; c < count; c++) for (int k = 0; k < all[c].frames; k++) { struct quat q = near_to(all[c].turns[k][bone], first); sum = (struct quat){ sum.x + q.x, sum.y + q.y, sum.z + q.z, sum.w + q.w }; }
    f->straight[bone] = unit_quat(sum);
    double least[3] = { 0 }, most[3] = { 0 };
    for (int c = 0; c < count; c++) for (int k = 0; k < all[c].frames; k++) {
        struct quat q = near_to(both(back(f->straight[bone]), all[c].turns[k][bone]), NO_TURN);
        const double at[3] = { 2 * q.x, 2 * q.y, 2 * q.z };
        for (int n = 0; n < 3; n++) { least[n] = fmin(least[n], at[n]); most[n] = fmax(most[n], at[n]); }
    }
    int frames = 0;
    for (int c = 0; c < count; c++) frames += all[c].frames;
    const double at_least = frames < FEW ? 1.7 : AT_LEAST;
    for (int n = 0; n < 3; n++) { least[n] = fmin(least[n] - MORE, -at_least); most[n] = fmax(most[n] + MORE, at_least); }
    f->least[bone] = vec_of(least);
    f->most[bone] = vec_of(most);
}

/* How deep one limb presses into another in nine of ten frames of her clips, whose poses are many; or, if it is deeper, at the most in her dance. */
static double learn_pair(const struct seen_clip *all, int clips, int count, int pair)
{
    static const double MOSTLY = 0.9;
    int total = 0, k = 0;
    double most = -INFINITY;
    for (int c = 0; c < clips; c++) total += all[c].frames;
    double *row = room_for(total, sizeof *row);
    for (int c = 0; c < count; c++) for (int i = 0; i < all[c].frames; i++) if (c < clips) row[k++] = all[c].deep[i][pair]; else most = fmax(most, all[c].deep[i][pair]);
    if (total) most = fmax(most, share_of(row, total, MOSTLY));
    free(row);
    return most;
}

void learned_take(const struct body *b, const bool *accepted, struct w_figure *f)
{
    const int clips = (int)b->her->clip_count, frames = (int)b->clip->frames;
    int count = clips, c;
    struct run run = { 0 }, runs[MOST_SECTIONS];
    while (count < clips + MOST_SECTIONS && next_run(accepted, frames, &run)) runs[count++ - clips] = run;
    struct seen_clip *all = room_for(count + 1, sizeof *all);
#pragma omp parallel for schedule(dynamic, 1)
    for (c = 0; c < count; c++) {
        if (c < clips) see(b, f, &b->her->clips[c], 0, (int)b->her->clips[c].frames, &all[c]);
        else see(b, f, b->clip, runs[c - clips].first, runs[c - clips].after - runs[c - clips].first, &all[c]);
    }
    if (!count) see(b, f, b->clip, 0, 1, &all[count++]);
    for (int bone = 0; bone < WEIGHED_BONES; bone++) learn_joint(all, count, bone, f);
    for (int n = 0; n < f->pair_count; n++) f->pairs[n].may = fmax(f->pairs[n].may, learn_pair(all, clips, count, n) + 0.003);    /* m; a hair more than that */
    for (c = 0; c < count; c++) { free(all[c].turns); free(all[c].deep); }
    free(all);
}
