/* propose.c: proposes the moves of a section for which none are written: from where the bodies are slowest to where they are so again, as in a key pose.
 * In:     the dancers, and the section's frames
 * Out:    moves without what she does and what the key pose tells
 * Test:   tests/7_flow/test_flow.c */
#include "propose.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const double SHORTEST = 0.7;          /* beats; what is shorter is a part of a move: key poses lie a beat apart or more, but not to the frame */
static const double STANDS_OUT = 0.06;       /* legs a second; so much slower than between it and the next slower moment she has to be in a key pose */

/* How fast the bodies of all are, frame by frame: the mean of them. */
static bool bodies_go(const struct cast *cast, struct frames in, double *fast)
{
    int seen = 0;
    for (int i = 0; i < cast->text->dancer_count; i++) {
        struct rows r;
        const struct dancer *d = &cast->dancers[i][OUTFIT_DEFAULT];
        if (!d->is_there || !rows_take(d, cast->begins, in, &r)) continue;
        for (int k = 0; k < r.count; k++) fast[r.frames.first - in.first + k] += r.whole[k];
        seen++;
        rows_free(&r);
    }
    for (int k = 0; seen && k <= in.last - in.first; k++) fast[k] /= seen;
    return seen > 0;
}

static double highest(const double *fast, int from, int to)
{
    double most = 0;
    for (int i = from; i <= to; i++) most = fmax(most, fast[i]);
    return most;
}

/* The slowest moments, with the first and the last frame. One after another those go that stand out least, until all do and none are too near to each other. */
static int slowest(const double *fast, int count, double beat, int *cuts)
{
    int n = 0;
    cuts[n++] = 0;
    for (int i = 1; i + 1 < count; i++) if (fast[i] < fast[i - 1] && fast[i] <= fast[i + 1]) cuts[n++] = i;
    cuts[n++] = count - 1;
    for (;;) {
        int worst = 0;
        double least = INFINITY;
        for (int i = 1; i + 1 < n; i++) {
            double out = fmin(highest(fast, cuts[i - 1], cuts[i]), highest(fast, cuts[i], cuts[i + 1])) - fast[cuts[i]];
            bool near_by = min(cuts[i] - cuts[i - 1], cuts[i + 1] - cuts[i]) < SHORTEST * beat;
            if ((near_by || out < STANDS_OUT) && out < least) { least = out; worst = i; }
        }
        if (!worst) return n;
        memmove(&cuts[worst], &cuts[worst + 1], (size_t)(n - worst - 1) * sizeof *cuts);
        n--;
    }
}

static int middle_one(int *of, int count)    /* NO_FRAME if there is none */
{
    for (int i = 1; i < count; i++) for (int k = i; k && of[k] < of[k - 1]; k--) { int t = of[k]; of[k] = of[k - 1]; of[k - 1] = t; }
    return count ? of[count / 2] : NO_FRAME;
}

/* What most of them do: the lead, and the frames of a moving hold. False if nobody moves. */
static bool most_do(const struct cast *cast, struct move_text *move, struct frames *hold)
{
    struct flow_matrix m;
    int leads[BODY_PARTS] = { 0 }, settled[MOST_DANCERS], holds[MOST_DANCERS], held = 0, best = 0;
    matrix_take(cast, move, &m);
    for (int i = 0; i < cast->text->dancer_count; i++) {
        const struct column *c = &m.columns[i][OUTFIT_DEFAULT];
        if (!c->is_there || c->body.lead_at == NO_FRAME) continue;
        leads[c->body.lead]++;
        if (c->body.quiet.first != NO_FRAME) { settled[held] = c->body.quiet.first; holds[held++] = c->body.quiet.last; }
    }
    matrix_free(&m);
    for (int part = 1; part < BODY_PARTS; part++) if (leads[part] > leads[best]) best = part;
    move->lead = (enum body_part)best;
    *hold = (struct frames){ middle_one(settled, held), middle_one(holds, held) };
    return leads[best] > 0;
}

static bool as_measured(const struct cast *cast, struct move_text *move)
{
    struct frames hold, again;
    if (!most_do(cast, move, &hold)) return false;
    int settled = max(hold.first, move->frames.first + (int)ceil(SHORTEST * cast->beat));    /* later in the hold she is in the key pose still */
    if (hold.first > move->frames.first && settled < move->frames.last) {    /* the key pose is where the moving hold begins, not where she is slowest in it; and the shorter move may have another lead */
        move->frames.last = settled;
        if (!most_do(cast, move, &again)) return false;
    }
    if (hold.last > move->frames.last) move->held = hold.last;
    return true;
}

int propose(const struct cast *cast, struct frames in, struct move_text moves[MOST_MOVES])
{
    int count = in.last - in.first + 1, n = 0;
    if (count < 2) return 0;
    double *fast = room_for(count, sizeof *fast);
    int *cuts = room_for((size_t)count + 1, sizeof *cuts);
    int all = bodies_go(cast, in, fast) ? slowest(fast, count, cast->beat, cuts) : 0;
    for (int i = 0; i + 1 < all && n < MOST_MOVES; i++) {
        int begins = in.first + cuts[i], ends = in.first + cuts[i + 1];
        if (n) {    /* it begins where the one before it ends, or its moving hold; one that is done while she is quiet has that hold itself */
            if (moves[n - 1].held >= ends) moves[n - 1].held = NO_FRAME;
            begins = max(moves[n - 1].frames.last, moves[n - 1].held);
        }
        if (ends - begins < SHORTEST * cast->beat) continue;    /* the move after it goes on from there */
        moves[n] = (struct move_text){ .frames = { begins, ends }, .held = NO_FRAME, .like = NO_MOVE };
        strcpy_s(moves[n].name, MOVE_ROOM, LEFT_OPEN);
        strcpy_s(moves[n].tells, MOVE_ROOM, LEFT_OPEN);
        if (as_measured(cast, &moves[n])) n++;
    }
    free(cuts);
    free(fast);
    return n;
}
