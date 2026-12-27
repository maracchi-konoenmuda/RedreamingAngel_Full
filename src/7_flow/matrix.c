/* matrix.c: takes the matrix of a move: how the body goes and how all that hangs answers, for each dancer in each outfit.
 * In:     the dancers, and a move
 * Out:    the matrix. The move's own frames are looked at, and a little beyond them for its key pose, its moving hold, and where things come to rest
 * Test:   tests/7_flow/test_flow.c */
#include "matrix.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>

enum { AROUND = 8, LOOKED_ON = 2 };          /* frames, as what is evened out looks some to each side; and beats after the move, in which a moving hold may lie that the text does not name */
static const double STILL = 0.02;            /* legs a second; what is slower does not move to the eye */
static const double SETTLES = 0.25;          /* beats after a key pose in which she may still settle into it, and before the next move in which that may begin already */

/* ---- Who dances ---- */

void cast_open(struct cast *cast, const struct dance_text *text, const wchar_t *data)
{
    *cast = (struct cast){ .text = text, .begins = dance_text_frame(text->begins), .beat = 60.0 * FRAMES_A_SECOND / text->tempo };
    for (int i = 0; i < text->dancer_count; i++) {
        const struct dancer_text *who = &text->dancers[i];
        struct dancer *hers = cast->dancers[i];
        dancer_open(data, who->file, who->dance, NULL, &hers[OUTFIT_DEFAULT]);
        if (who->outfit) dancer_open(data, who->outfit, who->outfit_dance, &hers[OUTFIT_DEFAULT], &hers[OUTFIT_MOONLIT]);
    }
}
void cast_close(struct cast *cast)
{
    for (int i = 0; i < MOST_DANCERS; i++) for (int outfit = OUTFITS - 1; outfit >= 0; outfit--) dancer_close(&cast->dancers[i][outfit]);    /* the default last, as the other leads into it */
}

/* ---- The matrix ---- */

static void take_hanging(const struct dancer *d, const struct rows *r, struct frames in, double beat, struct column *c)
{
    c->hang_count = d->thing_count;
    c->hangs = room_for(c->hang_count, sizeof *c->hangs);
    for (int i = 0; i < c->hang_count; i++) c->hangs[i] = hangs_so(&d->things[i], &r->things[i], r, in, c->body.tsume.last, c->body.quiet.last, beat);
}

/* A moving hold in which nothing at all moves. Hair and clothes that still swing keep it alive. */
static bool is_statue(const struct rows *r, struct frames hold)
{
    if (hold.last <= hold.first) return false;
    for (int part = 0; part < BODY_PARTS; part++) for (int side = 0; side < SIDES; side++) for (int f = hold.first; f <= hold.last; f++)
        if (r->speeds[part][side][f - r->frames.first] > STILL) return false;
    return hangs_still(r, hold);
}

static void take_column(const struct cast *cast, const struct dancer *d, const struct move_text *move, bool body, struct column *c)
{
    struct rows r;
    int beat = (int)ceil(cast->beat), ends = max(move->frames.last, move->held);
    *c = (struct column){ .body = { .lead_at = NO_FRAME, .key_pose = NO_FRAME, .tsume = { NO_FRAME, NO_FRAME }, .quiet = { NO_FRAME, NO_FRAME } } };
    if (!d->is_there) { refuse(c->why, "she cannot be measured: %s", *d->why ? d->why : "the dance's text names no such outfit of hers."); return; }
    if (move->frames.first < cast->begins || ends >= cast->begins + (int)d->dance.clip.frames) { refuse(c->why, "her dance does not have all of these frames."); return; }
    if (!rows_take(d, cast->begins, (struct frames){ move->frames.first - AROUND, ends + LOOKED_ON * beat + AROUND }, &r)) { refuse(c->why, "her dance has none of these frames."); return; }
    c->is_there = true;
    if (body) {
        phases_take(&r, move->frames, cast->beat, &c->body);
        c->is_statue = move->held != NO_FRAME && is_statue(&r, (struct frames){ move->frames.last + (int)(SETTLES * cast->beat), move->held - (int)(SETTLES * cast->beat) });
    }
    take_hanging(d, &r, (struct frames){ move->frames.first, ends }, cast->beat, c);
    rows_free(&r);
}

static void take_all(const struct cast *cast, bool body, struct flow_matrix *m)
{
    for (int i = 0; i < MOST_DANCERS; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        if (i < cast->text->dancer_count) take_column(cast, &cast->dancers[i][outfit], &m->move, body, &m->columns[i][outfit]);
        else m->columns[i][outfit] = (struct column){ 0 };
    }
}
void matrix_take(const struct cast *cast, const struct move_text *move, struct flow_matrix *m)
{
    m->move = *move;
    take_all(cast, true, m);
}
void matrix_take_hanging(const struct cast *cast, struct frames frames, struct flow_matrix *m)
{
    m->move = (struct move_text){ .frames = frames, .held = NO_FRAME, .like = NO_MOVE };
    take_all(cast, false, m);
}
void matrix_free(struct flow_matrix *m)
{
    for (int i = 0; i < MOST_DANCERS; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) free(m->columns[i][outfit].hangs);
}
