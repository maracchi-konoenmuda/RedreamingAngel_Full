/* evened.c: evens over time how flesh gives way, and lets it down before an arm comes, and not only once it is there.
 * In:     one frame of the dance after another: the cage, the arms, and how far each node goes by flesh.h
 * Out:    the same frames, some later: how far each node goes then; and how deep the arms still are in what is drawn
 * Test:   tests/4_press/test_evened.c
 *
 * flesh.c knows what was, but not what comes. So its flesh trembles as an arm rubs along her, and leaps where one slips off a fold. But the whole dance is known. First each node takes the middle of
 * where it goes in the frames around, by which a leap becomes a soft way of a tenth of a second. An arm that comes or goes fast would then be in her for a moment: drawn.c says how far each column has
 * to go down against that, in each frame by itself. Of that the most of the frames around is taken, and then the middle of these: this is as soft in time, and in no frame less than what is needed. */
#include "evened.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const double HALF_TURN = 3.14159265358979;            /* radians */
enum { AROUND = 6 };                                         /* frames before and after, 1/60 s each: what is over in less is a tremble or a leap; flesh that is let go is back in a fifth of a second */
enum { KEPT = 6 * AROUND };                                  /* frames that are not done with: AROUND until one is evened, twice that until it is given, twice that for how far those before it go down; and one that is taken before another is given */

struct frame {
    struct matrix *places;
    float (*rest)[3], (*arms)[3], (*goes)[3], (*even)[3];    /* goes: as it was taken; even: the middle of those around */
    double *down;                                            /* of each column */
    bool still;                                              /* nothing gives way in it: goes is not filled */
    bool all_still;                                          /* nor in those around it */
};
struct evened {
    const struct cage *c;
    struct drawn *drawn;
    struct frame kept[KEPT];
    double shares[2 * AROUND + 1];                           /* how much each frame around counts; 1 in all */
    int nodes, columns, taken, evened, given;                /* frames so far */
    bool over;
};

struct evened *evened_begin(const struct cage *c)
{
    struct evened *e = room_for(1, sizeof *e);
    double all = 0;
    e->c = c, e->drawn = drawn_begin(c), e->nodes = cage_nodes(c->flesh.size), e->columns = drawn_columns(e->drawn);
    for (int k = 0; k <= 2 * AROUND; k++) all += e->shares[k] = 1 + cos(HALF_TURN * (k - AROUND) / (AROUND + 1));    /* a bell that begins and ends at 0 */
    for (int k = 0; k <= 2 * AROUND; k++) e->shares[k] /= all;
    for (int i = 0; i < KEPT; i++) {
        struct frame *f = &e->kept[i];
        f->places = room_for(c->her->bone_count, sizeof *f->places), f->rest = room_for(e->nodes, sizeof *f->rest), f->arms = room_for((size_t)c->flesh.arm_points + 1, sizeof *f->arms);
        f->goes = room_for(e->nodes, sizeof *f->goes), f->even = room_for(e->nodes, sizeof *f->even), f->down = room_for(e->columns, sizeof *f->down);
    }
    return e;
}
void evened_free(struct evened *e)
{
    if (!e) return;
    for (int i = 0; i < KEPT; i++) { struct frame *f = &e->kept[i]; free(f->places), free(f->rest), free(f->arms), free(f->goes), free(f->even), free(f->down); }
    drawn_end(e->drawn);
    free(e);
}

/* Before the first frame, and after the last one, all is as in these. */
static struct frame *kept(struct evened *e, int frame) { return &e->kept[max(min(frame, e->taken - 1), 0) % KEPT]; }

void evened_take(struct evened *e, const struct matrix *places, const float (*rest)[3], const float (*arms)[3], const float (*goes)[3])
{
    struct frame *f = &e->kept[e->taken++ % KEPT];
    f->still = !goes;
    memcpy(f->places, places, e->c->her->bone_count * sizeof *places), memcpy(f->rest, rest, e->nodes * sizeof *rest), memcpy(f->arms, arms, e->c->flesh.arm_points * sizeof *arms);
    if (goes) memcpy(f->goes, goes, e->nodes * sizeof *goes);
}
void evened_over(struct evened *e) { e->over = true; }

static void even_goes(struct evened *e, int frame)
{
    struct frame *f = kept(e, frame);
    bool still = true;
    memset(f->even, 0, e->nodes * sizeof *f->even);
    for (int k = -AROUND; k <= AROUND; k++) {
        const struct frame *by = kept(e, frame + k);
        const float share = (float)e->shares[k + AROUND];
        if (by->still) continue;
        still = false;
        for (int n = 0; n < e->nodes; n++) if (e->c->flesh.soft[n] > 0) for (int m = 0; m < 3; m++) f->even[n][m] += share * by->goes[n][m];    /* what is not soft goes with her bones, even where flesh.h had jammed it */
    }
    memset(f->down, 0, e->columns * sizeof *f->down);
    f->all_still = still;
    if (!still) drawn_look(e->drawn, f->places, f->rest, f->arms, f->even, f->down);
}

bool evened_give(struct evened *e, float (*goes)[3], struct drawn_told *told)
{
    for (; e->evened < e->taken && (e->over || e->evened + AROUND < e->taken); e->evened++) even_goes(e, e->evened);
    if (e->given >= e->evened || (!e->over && e->given + 2 * AROUND >= e->evened)) return false;
    const int frame = e->given++;
    double *down = room_for(e->columns, sizeof *down), *most = room_for(e->columns, sizeof *most);
    for (int k = -AROUND; k <= AROUND; k++) {
        memset(most, 0, e->columns * sizeof *most);
        for (int j = -AROUND; j <= AROUND; j++) { const double *by = kept(e, frame + k + j)->down; for (int n = 0; n < e->columns; n++) most[n] = fmax(most[n], by[n]); }
        for (int n = 0; n < e->columns; n++) down[n] += e->shares[k + AROUND] * most[n];
    }
    const struct frame *f = kept(e, frame);
    memcpy(goes, f->even, e->nodes * sizeof *goes);
    drawn_let_down(e->drawn, f->rest, down, goes);
    *told = f->all_still ? (struct drawn_told){ .volume = 1, .smallest = 1, .point = -1 } : drawn_is(e->drawn, f->places, f->rest, f->arms, goes);
    free(down), free(most);
    return true;
}
