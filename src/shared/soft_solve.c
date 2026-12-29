/* soft_solve.c: works out how a soft chest gives way to arms, in all frames at once: the graphics card does it, or all cores do.
 * In:     the rows of soft_at.h that are given, and how many there are of each
 * Out:    of each frame and column how far it goes, in SOFT_FINEST; and of each frame how deep an arm is still in her (soft_left)
 * Test:   tests/shared/test_soft_chest.c
 *
 * What decides stands in soft_deep.h, soft_spread.h and soft_behind.h, and in which order it comes in soft_run.h: the card reads them too (src/card/chest.cu). */
#include "soft_solve.h"
#include "card.h"
#include "memory.h"
#include "soft_run.h"
#include <stdlib.h>
#include <string.h>

enum { FRAMES_IN_C = 256 };                                  /* in a part: some 40 MB. Each core has one frame after another of them */

static void find_near(const struct soft_at *s, int f)
{
    const struct vecf *at = soft_points_of(s, f);
    struct soft_box cage = soft_no_box();
    for (int n = 0; n < 2 * s->columns; n++) if (soft_node_counts(s, n)) cage = soft_box_and(cage, at[n]);
    cage = soft_box_wider(cage, SOFT_SEES);
    s->near_count[f] = 0;
    for (int run = 0; run < soft_runs(s); run++) {
        const struct soft_box box = soft_run_box(s, f, run);
        if (!soft_apart(&box, &cage)) soft_keep_run(s, f, s->near_count[f]++, run, box);
    }
}
static void do_frame(const struct soft_at *s, int stage, int f)    /* f: of the part */
{
    const int columns = s->columns;
    float *need = s->need + soft_row(s, f), *goes = s->goes + soft_row_of_all(s, f);
    const float *most = s->most + soft_row_of_all(s, f);
    switch (stage) {
    case SOFT_PLACES: for (int p = 0; p < s->points; p++) soft_place(s, f, p); break;
    case SOFT_COLUMNS: for (int n = 0; n < columns; n++) soft_column(s, f, n); break;
    case SOFT_NEAR: find_near(s, f); break;
    case SOFT_NEEDS: for (int n = 0; n < columns; n++) soft_needs(s, f, n); break;
    case SOFT_SLOPES: for (int turn = 0; turn < SOFT_SLOPE_TURNS; turn++) for (int n = 0; n < columns; n++) soft_slope(s->size, soft_points_of(s, f) + columns, need, most, n, turn); break;
    case SOFT_SPREAD_OUT:
        for (int n = 0; n < columns; n++) goes[n] = most_float(goes[n], need[n]);
        for (int turn = 0; turn < SOFT_SPREADS; turn++) for (int n = 0; n < columns; n++) soft_spread(s->size, goes, need, most, n, turn);
        break;
    case SOFT_BEHIND: case SOFT_TELLS: for (int t = 0; t < s->hers; t++) soft_behind(s, f, t, stage == SOFT_TELLS); break;
    case SOFT_TELLS_FAR: for (int n = 0; n < columns; n++) soft_far_behind(s, f, n); break;
    }
}
static void begin_part(void *with, int first, int count) { struct soft_at *s = with; s->first = first, s->count = count; }
static bool do_stage(void *with, int stage, int which)
{
    struct soft_at *s = with;
    const bool of_all = stage == SOFT_IN_TIME || stage == SOFT_IN_STEPS;
    const int frames = of_all ? s->frames : s->count;
    int f;                                                   /* OpenMP wants it from outside the loop, in C */
#pragma omp parallel for schedule(dynamic, 4)
    for (f = 0; f < frames; f++) {
        const size_t row = (size_t)f * s->columns;
        if (!of_all) do_frame(s, stage, f);
        else for (int n = 0; n < s->columns; n++) {
            if (stage == SOFT_IN_TIME) s->spare[row + n] = soft_in_time(s, which, s->goes, f, n);
            else s->steps[row + n] = soft_steps(s->goes[row + n]);
        }
    }
    if (stage == SOFT_IN_TIME) { float *was = s->goes; s->goes = s->spare, s->spare = was; }
    return true;
}
static bool solve_in_c(struct soft_at of)                    /* false if there is no memory for it */
{
    struct soft_at *s = &of;
    const int part = s->frames < FRAMES_IN_C ? s->frames : FRAMES_IN_C;
    uint64_t *left = s->left;
    uint16_t *steps = s->steps;
    const size_t all = (size_t)s->frames * s->columns;
    bool room = true;
#define MAKE_ROOM(type, name, count) room = (s->name = room_if_any(count, sizeof *s->name)) != NULL && room;
    SOFT_OF_PART(MAKE_ROOM, part)
    MAKE_ROOM(float, goes, all)
    MAKE_ROOM(float, spare, all)
    MAKE_ROOM(float, most, all)
    if (room) {
        memset(left, 0, s->frames * sizeof *left), memset(steps, 0, all * sizeof *steps);
        soft_run(begin_part, do_stage, s, s->frames, part);
    }
#define GIVE_BACK(type, name, count) free(s->name);
    SOFT_OF_PART(GIVE_BACK, part)
    free(s->goes), free(s->spare), free(s->most);
    return room;
}

bool soft_solve(struct soft_at *s)
{
    const struct card_asks *asks = s->columns <= SOFT_COLUMNS_ON_CARD ? card() : NULL;
    if (asks) {
        card_is_asked();
        const bool right = asks->chest_solve(s);
        card_has_answered();
        if (right) return true;
        card_failed();
    }
    return solve_in_c(*s);
}
