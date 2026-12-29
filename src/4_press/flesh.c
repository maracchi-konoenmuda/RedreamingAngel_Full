/* flesh.c: has flesh give way to arms, frame after frame: the graphics card works it out, or all cores do.
 * In:     the cage, the arms, and for one frame after another where both would be
 * Out:    how far each node goes from where it would be, so that nothing went through anything and no cell was turned inside out; and how far an arm that found no room stays before the flesh
 * Test:   tests/4_press/test_flesh.c
 *
 * What a stage does is in src/shared/pressed_steps.h, pressed_far.h and pressed_do.h, and in which order the stages of a step come in pressed_run.h, for C and the card. Here is what is round that: how a
 * stretch begins, in how many steps a frame is done, which triangles of the arms press, and what is told of it. If the card fails, that frame is not done, and the stretch has to begin again, in C. */
#include "flesh.h"
#include "card.h"
#include "flesh_lists.h"
#include "memory.h"
#include "pressed_do.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const float FRAME = 1 / 60.0f;                        /* s */
static const float DRAG = 0.12f;                             /* N s/m; how hard it is for a node to go anywhere: the last of a dent goes slower and slower, a tenth of it left after each frame. That no node leaps is the work of BY_ITSELF */
static const float BY_ITSELF = 0.0025f;                      /* m; so much further than the arm a node may go in a frame at the most, or it is seen to jump, as where her skin slips off an edge */
static const float STEP = 0.0024f;                           /* m; so far an arm near by goes in a step at the most: a little less than it may if something is just beyond where pairs are looked for */
enum { STEPS_LEAST = 2, STEPS_MOST = 24, MORE_STEPS = 4 };   /* in a frame: 24 are 6 cm, 3.5 m/s; and so many more if an arm has not arrived */
enum { OUT_STEPS = 20, SETTLES = 30 };                       /* as a stretch begins: so many steps until the flesh is out again, and so many until it lies still */
static const float DRAWN_BACK = 0.88f;                       /* of the way to her ribs, as a stretch begins */
static const float LESS_BACK = 0.8f;                         /* of that where a cell would be turned inside out by it, once or several times */
enum { TRIES = 30 };                                         /* so many times at the most: then nothing of it is left */
static const float WELL_BEGUN = 0.001f;                      /* m; with more than that left in, a stretch is begun in another way too */
static const float CELL_STARTS = 0.02f;                      /* of its volume at rest: that much each cell has to have then */
static const float STILL = 1e-5f;                            /* m; flesh that nothing touches and that is that near to rest is at rest */
static const float COMES_NEAR = 0.02f;                       /* m; arms that come as near as that are counted for how many steps a frame has */
static int pairs_at_first = 1 << 16;                         /* so many pairs there is room for at first: far more than the arms of any test came near to. Only a test sets another number, to see what happens if that is too little */
enum { FEW = 256 };                                          /* fewer things than that are not worth waking the other cores */

struct flesh {
    struct flesh_at at;                                      /* in C, or as the card was given it */
    const struct card_asks *asks;
    struct card_flesh *there;
    struct near_box *boxes;                                  /* of each patch, over both frames at rest */
    float (*rest)[3], (*arms)[3];                            /* of the frame before */
    float left;                                              /* m; how far an arm had not arrived then */
    bool set, begun, still, failed;                          /* set: the hand of the cage is known, and the card has it; begun: there is a frame before; still: at rest, and nothing kept of where all is */
};

struct flesh *flesh_begin(const struct flesh_of *of)
{
    struct flesh *f = room_for(1, sizeof *f);
    flesh_lists(&f->at, of);
    f->boxes = room_for(f->at.patches, sizeof *f->boxes);
    f->rest = room_for(f->at.nodes, sizeof *f->rest);
    f->arms = room_for(f->at.arm_points, sizeof *f->arms);
    return f;
}
void flesh_end(struct flesh *f)
{
    if (!f) return;
    if (f->there) f->asks->flesh_end(f->there);
#define FREE_ROW(type, name, count) free(f->at.name);
    FLESH_KNOWN(FREE_ROW)
    FLESH_CHANGES(FREE_ROW)
    free(f->at.pairs);
    free(f->boxes);
    free(f->rest);
    free(f->arms);
    free(f);
}

/* ---- One stage ---- */

static void all_of(struct flesh *f, enum flesh_stage stage, int which, float by)
{
    int i;
    const int count = flesh_things(&f->at, stage, which);
    if (f->failed) return;
    if (f->there) { f->failed = !f->asks->flesh_do(f->there, stage, which, by, count); return; }
#pragma omp parallel for schedule(dynamic, 64) if (count >= FEW)
    for (i = 0; i < count; i++) flesh_do_one(&f->at, stage, which, by, i);
}
static struct flesh_counted counted(struct flesh *f)
{
    struct flesh_counted c = { 0 };
    if (f->there && !f->failed) f->failed = !f->asks->flesh_counted(f->there, &c);
    else if (!f->there) { memcpy(c.bits, f->at.bits, sizeof c.bits); memcpy(c.wholes, f->at.wholes, sizeof c.wholes); }
    return c;
}
static void room_for_pairs(struct flesh *f, int room)
{
    f->at.pair_room = room;
    if (f->there) { f->failed = f->failed || !f->asks->flesh_pairs(f->there, room); return; }
    free(f->at.pairs);
    f->at.pairs = room_for(room, sizeof *f->at.pairs);
}
static void frame_is(struct flesh *f, const float (*rest)[3], const float (*arms)[3])
{
    if (f->there) { f->failed = f->failed || !f->asks->flesh_frame(f->there, rest, arms); return; }
    memcpy(f->at.rest_to, rest, f->at.nodes * sizeof *rest);
    if (f->at.arm_points) memcpy(f->at.arm_to, arms, f->at.arm_points * sizeof *arms);
}

/* ---- One step ---- */

static bool makes_room(struct flesh *f)                       /* whether one has to look for pairs again, as there was too little room */
{
    room_for_pairs(f, f->at.pair_count + f->at.pair_count / 2);
    return !f->failed;
}
static bool pairs_have_room(struct flesh *f)
{
    const struct flesh_counted c = counted(f);
    f->at.pair_count = (int)c.bits[BIT_PAIRS];
    return f->failed || f->at.pair_count <= f->at.pair_room;
}
#define RUNS static
#define WITH struct flesh *f
#define GIVEN f
#define ALL_OF(stage, which, by) all_of(f, stage, which, by)
#define FLESH_BIT(bit) (f->at.bits[bit])
#define PAIRS_HAVE_ROOM pairs_have_room(f)
#define LOOK_AGAIN makes_room(f)
#include "pressed_run.h"
static void run(struct flesh *f, struct flesh_run run)
{
    if (!f->there) { one_run(f, &run); return; }
    for (;;) {
        f->failed = f->failed || !f->asks->flesh_run(f->there, &run);
        const struct flesh_counted c = counted(f);
        f->at.pair_count = (int)c.bits[BIT_PAIRS];
        if (f->failed || !c.bits[BIT_NO_ROOM]) return;
        run.from = (int)c.bits[BIT_NO_ROOM] - 1;
        run.looks = true;
        makes_room(f);
    }
}

/* ---- One frame ---- */

static void mark_who_presses(struct flesh *f)
{
    all_of(f, F_MARK_NONE, 0, 0);
    all_of(f, F_MARK_NO_EDGE, 0, 0);
    all_of(f, F_MARK, 0, 0);
}
/* Which of the arms' triangles press: at the start of a stretch all are looked at, later only those that did not. */
static void see_who_presses(struct flesh *f, bool all)
{
    all_of(f, F_BEHIND, 0, 0);
    all_of(f, F_INSIDE, all ? INSIDE_ALL : INSIDE_ASIDE, 0);
    all_of(f, F_PATCHES, 0, 0);
    all_of(f, F_CLEAR, 0, 0);
    mark_who_presses(f);
}
/* What is held back, though there would be room for it, is let go. */
static void let_go(struct flesh *f)
{
    all_of(f, F_BEHIND, 0, 0);
    all_of(f, F_INSIDE, INSIDE_HELD_BACK, 0);
    all_of(f, F_PATCHES, 0, 0);
    all_of(f, F_LET_GO, 0, 0);
    mark_who_presses(f);
    all_of(f, F_ARM_FREE, 0, 0);
}
/* Whether an arm comes near on its way from the frame before to this one; and how far at the most one that is near goes, or the flesh by itself. */
static bool comes_near(struct flesh *f, const struct flesh_asked *asked, float *goes)
{
    const struct flesh_at *a = &f->at;
    const struct vecf *rest = (const struct vecf *)asked->rest, *rest_was = (const struct vecf *)f->rest, *arms = (const struct vecf *)asked->arms, *arms_was = (const struct vecf *)f->arms;
    struct near_box all = box_of_one(rest[0]);
    bool near_by = false;
    float most = 0;
    for (int q = 0; q < a->patches; q++) {
        f->boxes[q] = box_of_one(rest[a->skin_triangle[3 * a->patch_triangles[q]]]);
        for (int k = 3 * a->patch_triangles[q]; k < 3 * a->patch_triangles[q + 1]; k++) { box_takes(&f->boxes[q], rest[a->skin_triangle[k]]); box_takes(&f->boxes[q], rest_was[a->skin_triangle[k]]); }
        box_takes(&all, f->boxes[q].low);
        box_takes(&all, f->boxes[q].high);
    }
    for (int n = 0; n < a->nodes; n++) most = most_float(most, vecf_long(vecf_less(rest[n], rest_was[n])));
    for (int t = 0; t < a->arm_triangles; t++) {
        const int *c = a->arm_triangle + 3 * t;
        struct near_box box = box_of_one(arms[c[0]]);
        float own = 0;
        for (int k = 0; k < 3; k++) { box_takes(&box, arms[c[k]]); box_takes(&box, arms_was[c[k]]); own = most_float(own, vecf_long(vecf_less(arms[c[k]], arms_was[c[k]]))); }
        if (between_boxes(&box, &all) >= COMES_NEAR || (near_by && own <= most)) continue;
        for (int q = 0; q < a->patches; q++) {
            const float between = between_boxes(&box, &f->boxes[q]);
            if (between < COMES_NEAR) most = most_float(most, own);
            near_by = near_by || between < NEAR_LOOKS;
        }
    }
    *goes = most;
    return near_by;
}
static bool nothing_presses(const struct flesh *f, float (*goes)[3], struct flesh_told *told)
{
    memset(goes, 0, f->at.nodes * sizeof *goes);
    *told = (struct flesh_told){ .volume = 1, .smallest = 1 };
    return true;
}
/* What came of the frame. */
static bool tell(struct flesh *f, const struct flesh_asked *asked, bool begins, bool held_back, bool any_aside, float (*goes)[3], struct flesh_told *told)
{
    if (held_back) let_go(f);
    all_of(f, F_NO_COUNT, 0, 0);
    all_of(f, F_LEFT, 0, 0);
    all_of(f, F_STUCK, 0, 0);
    if (begins || held_back || any_aside) see_who_presses(f, begins);
    look_for_pairs(f);
    all_of(f, F_PAIR_PUSHES, ALL_COLOURS, 0);
    all_of(f, F_TOUCHED, 0, 0);
    all_of(f, F_MEASURE_CELLS, 0, 0);
    all_of(f, F_GOES, 0, 0);
    all_of(f, F_WAS, 0, 0);
    all_of(f, F_ARM_WAS, 0, 0);
    const struct flesh_counted c = counted(f);
    if (f->there && !f->failed) f->failed = !f->asks->flesh_goes(f->there, goes);
    else if (!f->there) memcpy(goes, f->at.goes, f->at.nodes * sizeof *goes);
    if (f->failed) return false;
    memcpy(f->rest, asked->rest, f->at.nodes * sizeof *f->rest);
    if (f->at.arm_points) memcpy(f->arms, asked->arms, f->at.arm_points * sizeof *f->arms);
    f->begun = true;
    f->left = float_of(c.bits[BIT_LEFT]);
    f->still = !c.bits[BIT_TOUCHING] && !c.bits[BIT_ASIDE] && float_of(c.bits[BIT_LEFT]) == 0 && float_of(c.bits[BIT_FURTHEST]) < STILL;
    if (f->still) return nothing_presses(f, goes, told);
    told->left_in = most_float(float_of(c.bits[BIT_LEFT]), float_of(c.bits[BIT_DEEP]));
    told->behind = float_of(c.bits[BIT_STUCK]);
    told->pushes = (float)c.wholes[WHOLE_PUSHES] / WHOLE_OF_PULL;
    told->volume = c.wholes[WHOLE_VOLUME_AT_REST] ? (float)((double)c.wholes[WHOLE_VOLUME] / c.wholes[WHOLE_VOLUME_AT_REST]) : 1;
    told->smallest = float_of(c.bits[BIT_SMALLEST]);
    told->touching = (int)c.bits[BIT_TOUCHING];
    return true;
}

static void take_rows(struct flesh_at *f)
{
#define TAKE_ROW(type, name, count) f->name = room_for((size_t)(count), sizeof(type));
    FLESH_CHANGES(TAKE_ROW)
}
/* As a stretch begins: which way round the cage runs shows only now; and room is made for all that changes, on the card or here. */
static void get_ready(struct flesh *f, const struct vecf *rest)
{
    struct flesh_at *a = &f->at;
    double volume = 0;
    if (f->set) return;
    for (int i = 0; i < a->cells; i++) { const int *c = a->cell_nodes + 4 * i; volume += six_volumes(rest[c[0]], rest[c[1]], rest[c[2]], rest[c[3]]); }
    a->hand = volume < 0 ? -1.0f : 1.0f;
    f->set = true;
    f->asks = card();
    if (f->asks) {
        card_is_asked();
        f->there = f->asks->flesh_begin(a);
        card_has_answered();
        if (!f->there) card_failed();
    }
    if (!f->there) take_rows(a);
    room_for_pairs(f, pairs_at_first);
}
/* The card failed: the next stretch is worked out in C. */
static bool give_up_card(struct flesh *f)
{
    card_failed();
    f->asks->flesh_end(f->there);
    f->there = NULL;
    f->set = f->begun = f->failed = false;
    return false;
}

/* Flesh and arms are there, whether that is right or not. */
static void set_all(struct flesh *f, const float (*rest)[3], const float (*arms)[3])
{
    frame_is(f, rest, arms);
    all_of(f, F_SET, 0, 0);
    all_of(f, F_ARM_SET, 0, 0);
    all_of(f, F_SHAPES, 0, 0);
    all_of(f, F_NO_COUNT, 0, 0);
}
/* The flesh as it begins, drawn back towards her ribs: so far that an arm that is to press lies before it. unfolded: each column only so far that no cell is turned inside out by it. */
static struct vecf *drawn_back(const struct flesh_at *a, const struct vecf *rest, bool unfolded)
{
    struct vecf *to = room_for(a->nodes, sizeof *to);
    float *by = room_for(a->columns, sizeof *by);
    bool folds = false, *less = room_for(a->columns, sizeof *less);
    for (int n = 0; n < a->columns; n++) by[n] = DRAWN_BACK;
    for (int k = 0; !k || (folds && k <= TRIES); k++) {
        folds = false;
        for (int n = 0; n < a->nodes; n++) to[n] = clipped_to(rest[n], vecf_towards(rest[n], rest[n % a->columns], k < TRIES ? by[n % a->columns] : 0), a->soft[n] * FLESH_WAY);
        memset(less, 0, a->columns * sizeof *less);
        for (int i = 0; unfolded && i < a->cells; i++) {
            const int *c = a->cell_nodes + 4 * i;
            const float was = six_volumes(rest[c[0]], rest[c[1]], rest[c[2]], rest[c[3]]) * a->hand, is = six_volumes(to[c[0]], to[c[1]], to[c[2]], to[c[3]]) * a->hand;
            if (was <= 0 || is >= CELL_STARTS * was) continue;
            folds = true;
            for (int m = 0; m < 4; m++) less[c[m] % a->columns] = true;
        }
        for (int n = 0; n < a->columns; n++) if (less[n]) by[n] *= LESS_BACK;
    }
    free(by), free(less);
    return to;
}

static bool start_by(struct flesh *f, const struct flesh_asked *asked, bool unfolded, float (*goes)[3], struct flesh_told *told)
{
    struct vecf *back = drawn_back(&f->at, (const struct vecf *)asked->rest, unfolded);
    set_all(f, (const float (*)[3])back, asked->arms);
    free(back);
    see_who_presses(f, true);
    frame_is(f, asked->rest, asked->arms);
    all_of(f, F_MOST, 0, NOTHING_NEAR);
    run(f, (struct flesh_run){ .aims = OUT_STEPS, .again = SETTLES });    /* as if her bones let it come out: so it is never far from its shape at rest */
    return tell(f, asked, true, true, true, goes, told);
}
/* Which way is the right one hangs on how the arms lie: some press only if all of her is out of their way, and folds come undone again as the flesh comes out. Whichever leaves less of an arm in her counts, if no cell stays inside out. */
static bool start(struct flesh *f, const struct flesh_asked *asked, float (*goes)[3], struct flesh_told *told)
{
    get_ready(f, (const struct vecf *)asked->rest);
    if (!start_by(f, asked, true, goes, told)) return false;
    const float left = told->left_in;
    if (left <= WELL_BEGUN) return true;
    if (!start_by(f, asked, false, goes, told)) return false;
    return (told->left_in < left && told->smallest > 0) || start_by(f, asked, true, goes, told);
}
static bool next(struct flesh *f, const struct flesh_asked *asked, float (*goes)[3], struct flesh_told *told)
{
    float far;
    const bool near_by = comes_near(f, asked, &far);
    if (f->still && !near_by) {
        memcpy(f->rest, asked->rest, f->at.nodes * sizeof *f->rest);
        if (f->at.arm_points) memcpy(f->arms, asked->arms, f->at.arm_points * sizeof *f->arms);
        return nothing_presses(f, goes, told);
    }
    if (f->still) { set_all(f, f->rest, f->arms); see_who_presses(f, true); }
    frame_is(f, asked->rest, asked->arms);
    const float all = far + f->left;                          /* what is still to be made up for too */
    const int steps = all > STEP * STEPS_MOST ? STEPS_MOST : all > STEP * STEPS_LEAST ? (int)ceilf(all / STEP) : STEPS_LEAST;
    struct flesh_counted c = { 0 };
    all_of(f, F_MOST, 0, (far + BY_ITSELF) / steps);
    run(f, (struct flesh_run){ .aims = steps, .again = MORE_STEPS, .drag = DRAG * steps / FRAME, .until_there = true });
    c = counted(f);
    return tell(f, asked, false, float_of(c.bits[BIT_LEFT]) > 0, c.bits[BIT_ASIDE] > 0, goes, told);
}

bool flesh_start(struct flesh *f, const struct flesh_asked *asked, float (*goes)[3], struct flesh_told *told)
{
    card_is_asked();
    const bool right = start(f, asked, goes, told);
    card_has_answered();
    return right || give_up_card(f);
}
bool flesh_next(struct flesh *f, const struct flesh_asked *asked, float (*goes)[3], struct flesh_told *told)
{
    if (!f->begun) return flesh_start(f, asked, goes, told);
    card_is_asked();
    const bool right = next(f, asked, goes, told);
    card_has_answered();
    return right || give_up_card(f);
}
