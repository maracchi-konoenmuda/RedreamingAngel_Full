/* lines.c: carries out the lines "change" of a dance's text on all dancers, and keeps what each of them made, for a program that stays open.
 * In:     the dancers and their dance before any change; the lines of the text as it now is
 * Out:    how each of them goes in each outfit, and what is to be said of each line; or which line cannot be, and why
 * Test:   tests/2_change/test_change.c
 *
 * What a line makes hangs on how she goes in its own frames, and in those that it looks at besides, which kinds.c notes. So as long as none of these goes otherwise than when
 * the line was carried out, it would make the same, and what it made is put in again. For that it is enough to keep of each line how the bones were that it changed. */
#include "lines.h"
#include "agreed.h"
#include "card.h"
#include "exact.h"
#include "lay.h"
#include "memory.h"
#include "reader.h"
#include <windows.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const double FAST_FROM = 0.5;                 /* of a jump; from here on it is said that a change is fast */
static const char *const ACCEPTED_AS[ACCEPTED_STATES] = { "open", "okayish", "accepted", "accepted but for its way out" };

/* ---- Which lines ---- */

/* What else of the text a line may go by: the names of moves are settled in its frames, but not what a shape of a hand is, nor when a bar begins, nor which reading of hands there is. */
static uint32_t goes_by(const struct dance_text *t)
{
    const double times[] = { t->tempo, t->first_bar, t->begins, t->beats };
    return file_checksum((const uint8_t *)t->shapes, sizeof t->shapes) ^ file_checksum((const uint8_t *)times, sizeof times) * 3 ^ file_checksum((const uint8_t *)t->hands_read, sizeof t->hands_read) * 5;
}

void lines_begin(struct lines *l, const struct dance_text *text, const wchar_t *data, const struct dancer *dancers, int begins, struct frames of, bool keeps)
{
    *l = (struct lines){ .text = text, .data = data, .dancers = dancers, .begins = begins, .keeps = keeps, .of = of, .hull = of, .asked = room_for(MOST_CHANGES, sizeof *l->asked), .goes_by = goes_by(text) };
}

/* At its first and its last frame a change does nothing yet; but one that begins with the dance is there from its first frame on. */
static bool may_change(const struct lines *l, const struct asked *c, const bool *is_free, char *why)
{
    const struct dance_text *t = l->text;
    for (int f = c->when.all.first + (c->when.whole.first > c->when.all.first); is_free && f < c->when.all.last; f++) {
        if (is_free[f - l->begins]) continue;
        int section = 0;
        while (section + 1 < t->section_count && dance_text_first_frame(t, t->sections[section + 1].first) <= f) section++;
        return refuse(why, "%s changes frames %d to %d, and frame %d is accepted: %s is %s. It stays as it is, unless --also-accepted is said.", dance_changes_named(&c->line), c->when.all.first, c->when.all.last, f, t->sections[section].name, ACCEPTED_AS[t->sections[section].accepted]);
    }
    return true;
}

bool lines_ask(const struct dance_text *t, const struct change_text *line, struct asked *c, char *why)
{
    char because[REASON_ROOM], kinds[REASON_ROOM];
    *c = (struct asked){ .line = *line, .kind = kind_called(line->kind) };
    kinds_name(kinds, sizeof kinds);
    if (!c->kind) return refuse(why, "%s: there is no change that is called \"%s\"; there are %s.", dance_changes_named(line), line->kind, kinds);
    if (line->about != NOT_SAID && !c->kind->goes_by_a_pose) return refuse(why, "%s: %s does not go by a pose, so that about says nothing here; take it out.", dance_changes_named(line), c->kind->word);
    for (int side = 0; c->kind->moves_ends && side < SIDES; side++) if ((line->parts >> (CHANGES_LEFT_HAND + side) & 1) && !(line->parts >> (CHANGES_LEFT_ARM + side) & 1))
        return refuse(why, "%s: a hand is where its arm has it: for %s say %s-arm.", dance_changes_named(line), c->kind->word, side ? "right" : "left");
    for (int side = 0; !c->kind->turns_feet && side < SIDES; side++) if ((line->parts >> (CHANGES_LEFT_FOOT + side) & 1) && !(line->parts >> (CHANGES_LEFT_LEG + side) & 1))
        return refuse(why, "%s: %s takes a foot with its leg: say %s-leg. What a foot does alone is roll.", dance_changes_named(line), c->kind->word, side ? "right" : "left");
    return when_of(t, line, c->kind, &c->when, because) || refuse(why, "%s: %s", dance_changes_named(line), because);
}

bool lines_find(struct lines *l, const bool *is_free, char *why)
{
    const struct frames of = l->of;
    l->asked_count = 0;
    for (int i = 0; i < l->text->change_count; i++) {
        struct asked *c = &l->asked[l->asked_count];
        if (!lines_ask(l->text, &l->text->changes[i], c, why)) return false;
        if (c->when.all.last <= of.first || c->when.all.first >= of.last) continue;
        if (c->when.all.first < of.first || c->when.all.last > of.last)
            return refuse(why, "%s changes frames %d to %d, and only %d to %d are asked for: say --frames %d-%d.", dance_changes_named(&c->line), c->when.all.first, c->when.all.last, of.first, of.last, min(c->when.all.first, of.first), max(c->when.all.last, of.last));
        if (!may_change(l, c, is_free, why)) return false;
        if (!l->keeps) l->hull = l->asked_count ? (struct frames){ min(l->hull.first, c->when.all.first), max(l->hull.last, c->when.all.last) } : c->when.all;
        l->asked_count++;
    }
    return true;
}

/* ---- One dancer in one outfit ---- */

/* Where a line is laid on: all frames that are worked on, of her in this outfit and in the default one, and which of the timeline is their first. */
struct laid_on { struct danced *all; const struct danced *in_default; int first; struct kept *kept; bool *looked; struct known_ways *known; };

/* Carries a line out for her as if it came and went as when says. adds: NULL, or how much of a jump that is. was: these frames of all; goes: begun by this with it, and to be ended. */
static bool carry_out(const struct lines *l, int dancer, int outfit, const struct laid_on *on, const struct asked *a, const struct when *when, char *told, double *adds, struct danced *was, struct otherwise *goes, char *why)
{
    const struct worked *w = &l->works[dancer][outfit];
    struct otherwise to;
    struct change c = { .text = l->text, .data = l->data, .line = &a->line, .kind = a->kind, .when = *when, .count = a->when.all.last - a->when.all.first + 1, .her = &w->body, .small_ones = w->small_ones, .soles = w->soles, .was = was, .to = &to,
                        .waits = room_for(w->body.s.count, sizeof *c.waits), .sources = l->sources, .dancer = dancer, .outfit = outfit, .all = on->all, .all_first = on->first, .all_in_default = on->in_default,
                        .hands = l->hands.file ? &l->hands : NULL, .hands_why = l->hands_why, .looked = on->looked, .kept = on->kept, .known = on->known, .told = told, .told_room = LINE_TOLD };
    *was = danced_part(on->all, a->when.all.first - on->first, c.count);
    other_begin(&to, was);
    other_begin(goes, was);
    bool right = a->kind->make(&c, a->line.words, why) && change_lay(&c, goes, why);
    if (right && adds) sudden_of(&c, goes, adds);
    for (int side = 0; side < SIDES; side++) free(c.ankles[side]);
    free(c.waits);
    other_end(&to);
    return right;
}

/* How much of a jump it would be if it came in so many frames and went in so many others. */
static void try_lengths(const struct lines *l, int dancer, int outfit, const struct laid_on *on, const struct asked *a, const int lengths[SUDDEN_ENDS], double adds[SUDDEN_ENDS])
{
    struct when when = a->when;
    struct danced was;
    struct otherwise goes;
    char *told = room_for(LINE_TOLD, 1), because[REASON_ROOM];
    when.whole = (struct frames){ when.all.first + lengths[WHERE_IT_COMES], when.all.last - lengths[WHERE_IT_GOES] };
    if (!carry_out(l, dancer, outfit, on, a, &when, told, adds, &was, &goes, because)) adds[WHERE_IT_COMES] = adds[WHERE_IT_GOES] = INFINITY;    /* her body cannot do it so */
    other_end(&goes);
    free(told);
}
/* The least frames for either end that are no jump. Where there are none in these frames, both together are more than there are. */
static void find_least(const struct lines *l, int dancer, int outfit, const struct laid_on *on, const struct asked *a, int least[SUDDEN_ENDS])
{
    const int all_of = a->when.all.last - a->when.all.first;
    const int from[SUDDEN_ENDS] = { when_from_the_start(&a->when) ? 0 : 1, 1 };    /* what is wholly there from its first frame on does not come at all */
    double adds[SUDDEN_ENDS] = { INFINITY, INFINITY };
    for (int end = 0; end < SUDDEN_ENDS; end++) for (least[end] = from[end]; least[end] < all_of; least[end]++) {
        int lengths[SUDDEN_ENDS] = { from[WHERE_IT_COMES], from[WHERE_IT_GOES] };
        lengths[end] = least[end];
        try_lengths(l, dancer, outfit, on, a, lengths, adds);
        if (adds[end] <= 1) break;
    }
    while (least[WHERE_IT_COMES] + least[WHERE_IT_GOES] <= all_of) {    /* the one has a little to do with the other, as the hips come down for both */
        try_lengths(l, dancer, outfit, on, a, least, adds);
        if (adds[WHERE_IT_COMES] <= 1 && adds[WHERE_IT_GOES] <= 1) return;
        for (int end = 0; end < SUDDEN_ENDS; end++) least[end] += adds[end] > 1;
    }
}

static bool is_checked(const struct kind *kind) { return kind->comes == SOFTLY || kind->comes == FRAME_BY_FRAME; }

/* Puts into all what goes otherwise in some of its frames, from first on, and with it where her bones are in the room. was: NULL, or gets how these bones were; one that stays is not in it. */
static void put_in(struct danced *all, int first, const struct otherwise *goes, struct changed_bones *was)
{
    const int frames = goes->was->frames, needed = all->s->needed_count;
    if (was) *was = (struct changed_bones){ 0, room_for(goes->count, sizeof *was->of) };
    for (int k = 0; k < goes->count; k++) {
        const int bone = goes->bones[k];
        const struct on_parent *to = goes->rows[bone];
        struct changed_bone c = { .bone = bone };
        for (int f = 0; f < frames; f++) {
            const struct on_parent *is = &danced_at(all, first + f)[bone];
            c.place |= memcmp(&is->place, &to[f].place, sizeof is->place) != 0;
            c.turn |= memcmp(&is->turn, &to[f].turn, sizeof is->turn) != 0;
        }
        if (!c.place && !c.turn) continue;
        if (was) { c.rows = room_for(frames, sizeof *c.rows); was->of[was->count++] = c; }
        for (int f = 0; f < frames; f++) {
            struct on_parent *is = &danced_at(all, first + f)[bone];
            if (c.rows) c.rows[f] = *is;
            *is = to[f];
        }
    }
    if (goes->goes.is == goes->was->is) return;      /* none of these was changed */
    memcpy(all->is + (size_t)first * needed, goes->goes.is, (size_t)frames * needed * sizeof *all->is);
    memcpy(all->round + (size_t)first * needed, goes->goes.round, (size_t)frames * needed * sizeof *all->round);
}
/* Of each bone that is changed for the first time, how she went before any line. */
static void keep_was(struct worked *w, const struct otherwise *goes)
{
    for (int k = 0; k < goes->count; k++) {
        const int bone = goes->bones[k];
        if (w->was[bone]) continue;
        w->was[bone] = room_for(w->goes.frames, sizeof **w->was);
        for (int f = 0; f < w->goes.frames; f++) w->was[bone][f] = danced_at(&w->goes, f)[bone];
    }
}

static bool make_one(struct lines *l, int dancer, int outfit, const struct asked *a, struct kept *kept, struct made_line *made)
{
    static const char *const FAST[SUDDEN_ENDS] = { "comes", "goes" };
    struct worked *w = &l->works[dancer][outfit];
    const struct laid_on on = { &w->goes, &l->works[dancer][0].goes, l->hull.first, kept, made->looked, l->keeps ? &made->known : NULL };
    char because[REASON_ROOM];
    double adds[SUDDEN_ENDS] = { 0 };
    struct danced was;
    struct otherwise goes;
    struct change tells = { .told = made->told[outfit], .told_room = LINE_TOLD };
    bool right = carry_out(l, dancer, outfit, &on, a, &a->when, made->told[outfit], is_checked(a->kind) ? adds : NULL, &was, &goes, because);
    w->is_too_fast = right && (adds[WHERE_IT_COMES] > 1 || adds[WHERE_IT_GOES] > 1);
    if (!right) refuse(w->why, "%s, %s, %s: %s", dance_changes_named(&a->line), l->text->dancers[dancer].name, OUTFIT_NAMES[outfit], because);
    if (w->is_too_fast) { right = false; find_least(l, dancer, outfit, &on, a, w->least); }
    for (int end = 0; right && end < SUDDEN_ENDS; end++) if (adds[end] > FAST_FROM) change_tell(&tells, "it %s fast: %.0f %% of what would be a jump; ", FAST[end], adds[end] * 100);
    if (right && w->was) keep_was(w, &goes);
    if (right) put_in(&w->goes, a->when.all.first - l->hull.first, &goes, l->keeps ? &made->others[outfit] : NULL);
    other_end(&goes);
    return right;
}

/* ---- What is kept of a line ---- */

static int outfits_of(const struct lines *l, int dancer) { return l->dancers[dancer].outfits; }
static bool is_for(const struct asked *a, int dancer) { return (a->line.who >> dancer & 1) && a->line.by != 0; }
static bool same_when(const struct when *a, const struct when *b) { return a->all.first == b->all.first && a->all.last == b->all.last && a->whole.first == b->whole.first && a->whole.last == b->whole.last && a->key == b->key && a->before == b->before; }
static bool same_line(const struct asked *a, const struct asked *b)
{
    return a->kind == b->kind && a->line.parts == b->line.parts && a->line.by == b->line.by && a->line.about == b->line.about && !strcmp(a->line.words, b->line.words) && same_when(&a->when, &b->when);
}

static void forget(const struct lines *l, struct made_line *m)
{
    for (int o = 0; l->keeps && o < OUTFITS; o++) {
        for (int k = 0; k < m->others[o].count; k++) free(m->others[o].of[k].rows);
        free(m->others[o].of);
    }
    free(m->looked);
    free(m->told);
    known_ways_free(&m->known);
}

/* What it made is taken out of how she goes, and kept; or, if it is out, put in again. */
static void change_over(struct lines *l, int dancer, struct made_line *m)
{
    const int first = m->asked.when.all.first - l->hull.first, frames = m->asked.when.all.last - m->asked.when.all.first + 1;
    for (int o = 0; o < outfits_of(l, dancer); o++) {
        struct danced *all = &l->works[dancer][o].goes;
        const struct changed_bones *others = &m->others[o];
        for (int k = 0; k < others->count; k++) for (int f = 0; f < frames; f++) {
            const struct changed_bone *c = &others->of[k];
            struct on_parent *is = &danced_at(all, first + f)[c->bone], *kept = &c->rows[f];
            if (c->place) { const struct vec p = is->place; is->place = kept->place; kept->place = p; }
            if (c->turn) { const struct quat q = is->turn; is->turn = kept->turn; kept->turn = q; }
        }
        danced_follow(all, first, frames);
    }
}

/* A line such as steady hangs all of its frames together, so that a change at one end is felt at the other in the twelfth digit. What is less than anybody could ever see is none. */
static const double NOTHING = 1e-7;                  /* m, and of a turn's four numbers: a ten-thousandth of a millimetre */
static bool other_vec(struct vec a, struct vec b) { return fabs(a.x - b.x) + fabs(a.y - b.y) + fabs(a.z - b.z) > NOTHING; }
static bool other_quat(struct quat a, struct quat b) { return fabs(a.x - b.x) + fabs(a.y - b.y) + fabs(a.z - b.z) + fabs(a.w - b.w) > NOTHING; }

/* Marks the frames in which what she does now is not what is kept in this line. */
static void mark_others(const struct lines *l, int dancer, const struct made_line *m, bool *others)
{
    const int first = m->asked.when.all.first - l->hull.first, frames = m->asked.when.all.last - m->asked.when.all.first + 1;
    for (int o = 0; o < outfits_of(l, dancer); o++) for (int k = 0; k < m->others[o].count; k++) for (int f = 0; f < frames; f++) {
        const struct changed_bone *c = &m->others[o].of[k];
        const struct on_parent *goes = &danced_at(&l->works[dancer][o].goes, first + f)[c->bone], *is = &c->rows[f];
        others[first + f] |= (c->place && other_vec(goes->place, is->place)) || (c->turn && other_quat(goes->turn, is->turn));
    }
}

static bool went_by(const struct lines *l, const struct made_line *m, const bool *others)
{
    const int n = l->hull.last - l->hull.first + 1;
    for (int f = 0; f < n; f++) if (others[f] && (m->looked[f] || (f >= m->asked.when.all.first - l->hull.first && f <= m->asked.when.all.last - l->hull.first))) return true;
    return false;
}

/* ---- One dancer, line by line ---- */

static void begin_work(struct lines *l, int dancer, int outfit)
{
    struct worked *w = &l->works[dancer][outfit];
    w->small_ones = small_learn(&w->body);
    w->soles = room_for(SIDES, sizeof *w->soles);
    body_take(&w->body, l->hull.first - l->begins, l->hull.last - l->hull.first + 1, &w->goes);
    if (!l->keeps) w->was = room_for(w->body.s.count, sizeof *w->was);
}

/* Whoever is worked on for the first time, and where all their bones are by one launch before the first line. From then on each line that is carried out puts the frames that it changed there itself. */
static void begin_all(struct lines *l)
{
    const int dancers = l->text->dancer_count, frames = l->hull.last - l->hull.first + 1;
    bool begins[MOST_DANCERS] = { false }, any_begins = false;
    int one;
    for (int i = 0; i < dancers; i++) {
        bool any = l->keeps || l->made_count[i] > 0;
        for (int k = 0; k < l->asked_count; k++) any |= is_for(&l->asked[k], i);
        any_begins |= begins[i] = any && !l->works[i][0].goes.hung;
    }
    if (!any_begins) return;
#pragma omp parallel for schedule(dynamic, 1)
    for (one = -1; one < dancers * OUTFITS; one++) {
        if (one < 0) card();                         /* to open it takes a tenth of a second, as long as all the others here: so it is done beside them */
        else if (begins[one / OUTFITS] && one % OUTFITS < outfits_of(l, one / OUTFITS)) begin_work(l, one / OUTFITS, one % OUTFITS);
    }
    for (one = 0; one < dancers * OUTFITS; one++) {
        struct worked *w = &l->works[one / OUTFITS][one % OUTFITS];
        if (w->goes.hung) w->part = block_add(&l->block, w->body.s.needed_count, w->body.s.on, true, frames);
    }
    block_room(&l->block, true);
    for (int i = 0; i < dancers; i++) for (int o = 0; o < OUTFITS; o++) {
        const struct worked *w = &l->works[i][o];
        const struct skeleton *s = &w->body.s;
        int f;
#pragma omp parallel for schedule(static)
        for (f = 0; f < (w->goes.hung ? frames : 0); f++) {    /* only what the body hangs on goes to the card, a tenth of all her bones */
            struct on_parent *to = l->block.hung + block_at(&l->block, w->part, f);
            for (int k = 0; k < s->needed_count; k++) to[k] = danced_at(&w->goes, f)[s->needed[k]];
        }
    }
    block_work(&l->block);
    for (one = 0; one < dancers * OUTFITS; one++) {
        struct worked *w = &l->works[one / OUTFITS][one % OUTFITS];
        if (!w->goes.hung) continue;
        w->goes.is = l->block.is + block_at(&l->block, w->part, 0);
        w->goes.round = l->block.round + block_at(&l->block, w->part, 0);
    }
}

/* For each line the default outfit comes last: while another is worked on it is still as the line found it. known: what it found the last time, which goes over to what is made now; or nothing. */
static bool make_line(struct lines *l, int dancer, const struct asked *a, struct known_ways known, struct made_line *made)
{
    struct worked *w = l->works[dancer];
    struct kept kept = { NULL, NULL };
    bool right = true;
    *made = (struct made_line){ .asked = *a, .looked = room_for(l->hull.last - l->hull.first + 1, sizeof *made->looked), .told = room_for(OUTFITS, sizeof *made->told), .known = known };
    for (int o = 0; o < OUTFITS; o++) w[o].right = true, w[o].is_too_fast = false;
    for (int o = outfits_of(l, dancer) - 1; o >= 0; o--) { w[o].right = make_one(l, dancer, o, a, &kept, made); right &= w[o].right; }
    if (kept.made) kept.let_go(kept.made);
    return right;
}

static void work_on(struct lines *l, int dancer)
{
    struct made_line *was = l->made[dancer], *now = room_for(max(l->asked_count, 1), sizeof *now);
    int had = l->made_count[dancer], count = 0, k = 0, same = 0, next;
    bool *others = l->others[dancer];
    l->failed_at[dancer] = -1;
    for (; k < l->asked_count && same < had; k++) {      /* what stands before the first line that is another one stays as it is */
        if (!is_for(&l->asked[k], dancer)) continue;
        if (!same_line(&l->asked[k], &was[same].asked)) break;
        now[count] = was[same++];
        now[count++].asked = l->asked[k];
    }
    for (int i = had - 1; i >= same; i--) change_over(l, dancer, &was[i]);
    for (next = same; k < l->asked_count; k++) {
        const struct asked *a = &l->asked[k];
        struct made_line made;
        int at = next;
        if (!is_for(a, dancer)) continue;
        while (at < had && !same_line(a, &was[at].asked)) at++;
        const bool is_known = at < had;
        for (; is_known && next < at; next++) { mark_others(l, dancer, &was[next], others); forget(l, &was[next]); }    /* these are gone */
        next += is_known;
        if (is_known && !went_by(l, &was[at], others)) {
            change_over(l, dancer, &was[at]);
            now[count] = was[at];
            now[count++].asked = *a;
            continue;
        }
        const bool right = make_line(l, dancer, a, is_known ? was[at].known : (struct known_ways){ 0 }, &made);
        if (is_known) was[at].known = (struct known_ways){ 0 };
        if (!right) {
            if (l->failed_at[dancer] < 0) l->failed_at[dancer] = k;
            if (l->keeps) change_over(l, dancer, &made);
        }
        if (is_known) { mark_others(l, dancer, &was[at], others); forget(l, &was[at]); }
        if (right) { if (l->keeps && !is_known) mark_others(l, dancer, &made, others); now[count++] = made; }    /* a new one: all that it does */
        else forget(l, &made);
        if (!right && !l->keeps) break;
    }
    for (; next < had; next++) { mark_others(l, dancer, &was[next], others); forget(l, &was[next]); }
    free(was);
    l->made[dancer] = now;
    l->made_count[dancer] = count;
}

/* ---- All of them ---- */

/* What a line that is too fast needs, so that nobody of those whom it is for jumps, in no outfit. */
static bool too_fast(const struct asked *a, const int least[SUDDEN_ENDS], char *why)
{
    static const char JUMPS[] = "this comes or goes too fast: a joint would jump, by more than %d cm or %d degrees from one frame to the next";
    char jumps[REASON_ROOM];
    sprintf_s(jumps, sizeof jumps, JUMPS, PLACE_MAY_JUMP / 10, TURN_MAY_JUMP);
    if (least[WHERE_IT_COMES] + least[WHERE_IT_GOES] > a->when.all.last - a->when.all.first)
        return refuse(why, "%s: %s. %d to %d are too few frames for so much; take more, or change less.", dance_changes_named(&a->line), jumps, a->when.all.first, a->when.all.last);
    if (!least[WHERE_IT_COMES]) return refuse(why, "%s: %s. The least that is none: goes %d", dance_changes_named(&a->line), jumps, least[WHERE_IT_GOES]);
    return refuse(why, "%s: %s. The least that is none: comes %d goes %d", dance_changes_named(&a->line), jumps, least[WHERE_IT_COMES], least[WHERE_IT_GOES]);
}
static bool nothing_failed(const struct lines *l, char *why)
{
    int at = l->asked_count, least[SUDDEN_ENDS] = { 0 };
    for (int i = 0; i < l->text->dancer_count; i++) if (l->failed_at[i] >= 0) at = min(at, l->failed_at[i]);
    if (at == l->asked_count) return true;
    for (int one = 0; one < l->text->dancer_count * OUTFITS; one++) {
        const struct worked *w = &l->works[one / OUTFITS][one % OUTFITS];
        if (l->failed_at[one / OUTFITS] != at || w->right) continue;
        if (!w->is_too_fast) return refuse(why, "%s", w->why);
        for (int end = 0; end < SUDDEN_ENDS; end++) least[end] = max(least[end], w->least[end]);
    }
    return too_fast(&l->asked[at], least, why);
}

static bool open_bodies(struct lines *l, char *why)
{
    char because[REASON_ROOM];
    for (int i = 0; i < l->text->dancer_count; i++) {
        l->sources[i].begins = l->begins;
        for (int o = 0; o < outfits_of(l, i); o++) {
            struct body *b = &l->works[i][o].body;
            if (!body_open(b, &l->dancers[i].characters[o], &l->dancers[i].dances[o].clip, i || o ? &l->works[0][0].body.s : NULL, because)) return refuse(why, "%s, %s: %s", l->text->dancers[i].name, OUTFIT_NAMES[o], because);
            l->sources[i].bodies[o] = b;
        }
    }
    return true;
}

/* The reading of the dancers' hands, which only few kinds need: so without it a line fails that asks for it, and no other. */
static void open_hands(struct lines *l)
{
    wchar_t path[MOST_PATH];
    char because[REASON_ROOM];
    if (l->hands.file && !wcscmp(l->hands_name, l->text->hands_read)) return;
    hands_close(&l->hands);
    wcscpy_s(l->hands_name, FILE_ROOM, l->text->hands_read);
    if (!l->hands_name[0]) refuse(l->hands_why, "the dance's text has no line \"hands-read\" that names a reading of the dancers' hands.");
    else if (_snwprintf_s(path, MOST_PATH, _TRUNCATE, L"%s\\%s", l->data, l->hands_name) < 0) refuse(l->hands_why, "the path of %ls is too long.", l->hands_name);
    else if (!hands_open(path, &l->hands, because)) refuse(l->hands_why, "%ls: %s", path, because);
}

bool lines_work(struct lines *l, char *why)
{
    const int dancers = l->text->dancer_count, n = l->hull.last - l->hull.first + 1;
    const uint32_t by = goes_by(l->text);
    int one;
    if (!l->sources[0].bodies[0] && !open_bodies(l, why)) return false;
    open_hands(l);
    for (int i = 0; i < dancers; i++) {
        if (!l->others[i]) l->others[i] = room_for(n, sizeof *l->others[i]);
        memset(l->others[i], 0, n * sizeof *l->others[i]);
        if (by != l->goes_by) for (int k = 0; k < l->made_count[i]; k++) l->made[i][k].asked.kind = NULL;    /* like no line that is asked for: all are made anew */
    }
    l->goes_by = by;
    begin_all(l);
    /* The dances themselves stay as they are until all is worked out: so whoever takes a move from another takes it as it was before any change. */
    omp_set_nested(1);                                  /* or what one dancer has to share out would go to nobody */
#pragma omp parallel for schedule(dynamic, 1)
    for (one = 0; one < dancers; one++) work_on(l, one);
    return nothing_failed(l, why);
}

const char *lines_told(const struct lines *l, int asked, int dancer, int outfit)
{
    int nth = 0;
    if (!is_for(&l->asked[asked], dancer)) return NULL;
    for (int k = 0; k < asked; k++) nth += is_for(&l->asked[k], dancer);
    return nth < l->made_count[dancer] ? l->made[dancer][nth].told[outfit] : NULL;
}

double lines_bend(const struct lines *l, int dancer, int outfit, int side, int frame)
{
    const struct worked *w = &l->works[dancer][outfit];
    const int foot = w->goes.hung ? w->body.s.is[on_side(FOOT, side)] : -1;
    return foot >= 0 && w->goes.turned[foot] ? degrees_apart(danced_at(&w->goes, frame - l->hull.first)[foot].turn, w->body.s.turn[foot]) : 0;
}

bool lines_store(const struct lines *l, int dancer, int outfit, struct tracks *tracks, char *why)
{
    const struct worked *w = &l->works[dancer][outfit];
    const int first = l->hull.first - l->begins;
    for (int i = 0; w->was && i < w->body.s.count; i++) for (int places = 0; w->was[i] && places < 2; places++) {
        float *keys = NULL;
        for (int f = 0; (places ? w->goes.placed[i] : w->goes.turned[i]) && f < w->goes.frames; f++) {
            const struct on_parent *is = &danced_at(&w->goes, f)[i], *was = &w->was[i][f];
            if (places ? same_vec(was->place, is->place) : same_quat(was->turn, is->turn)) continue;
            if (!keys && !(keys = tracks_keys(tracks, i, places ? TRACK_POSITION : TRACK_TURN))) {
                if (outfit > 0) break;               /* it comes from the dance of the default outfit, in which it is changed */
                return refuse(why, "the dance has nothing to move %s by.", w->body.s.names[i]);
            }
            float *k = keys + (size_t)(first + f) * (places ? 3 : 4);
            struct vec p = places ? is->place : (struct vec){ 0 };
            struct quat t = places ? NO_TURN : near_to(is->turn, (struct quat){ k[0], k[1], k[2], k[3] });
            if (places) k[0] = (float)p.x, k[1] = (float)p.y, k[2] = (float)p.z;
            else k[0] = (float)t.x, k[1] = (float)t.y, k[2] = (float)t.z, k[3] = (float)t.w;
        }
    }
    return true;
}

bool lines_try(const struct lines *l, int dancer, const struct asked *those, int count, struct frames window, struct danced *goes, char *why)
{
    bool right = true;
    char *told = room_for(LINE_TOLD, 1);
    const int frames = window.last - window.first + 1;
    danced_copy(goes, &l->works[dancer][0].goes, window.first - l->hull.first, frames);    /* several cores try at once, a few frames each: no launch */
    danced_follow(goes, 0, frames);
    for (int k = 0; right && k < count; k++) {
        struct kept kept = { NULL, NULL };
        const struct laid_on on = { goes, goes, window.first, &kept, NULL, NULL };
        double adds[SUDDEN_ENDS] = { 0 };
        struct danced was;
        struct otherwise one;
        const struct asked *a = &those[k];
        if (a->when.all.first < window.first || a->when.all.last > window.last) { right = refuse(why, "frames %d to %d lie outside of %d to %d.", a->when.all.first, a->when.all.last, window.first, window.last); break; }
        right = carry_out(l, dancer, 0, &on, a, &a->when, told, is_checked(a->kind) ? adds : NULL, &was, &one, why);
        if (right && (adds[WHERE_IT_COMES] > 1 || adds[WHERE_IT_GOES] > 1)) right = refuse(why, "it comes or goes too fast: a joint would jump.");
        if (right) put_in(goes, a->when.all.first - window.first, &one, NULL);
        other_end(&one);
        if (kept.made) kept.let_go(kept.made);
    }
    free(told);
    return right;
}
