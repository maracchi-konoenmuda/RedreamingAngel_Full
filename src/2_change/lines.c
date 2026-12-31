/* lines.c: carries out the lines "change" of a dance's text on all dancers, and keeps what each of them made, for a program that stays open.
 * In:     the dancers and their dance before any change; the lines of the text as it now is
 * Out:    how each of them goes in each outfit, and what is to be said of each line; or which line cannot be, and why
 * Test:   tests/2_change/test_change.c
 *
 * What a line makes hangs on how she goes in its own frames, and in those that it looks at besides, which kinds.c notes. So as long as none of these goes otherwise than when
 * the line was carried out, it would make the same, and what it made is put in again. For that it is enough to keep of each line how the bones were that it changed. */
#include "lines.h"
#include "agreed.h"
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
    char because[REASON_ROOM], kinds[256];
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
struct laid_on { struct moves *all; const struct moves *in_default; int first; struct kept *kept; bool *looked; struct known_ways *known; struct block *block; int part; bool *is_behind; };    /* block: where her bones are in all */

/* ---- The block: where the needed bones of everybody are, in all frames ---- */

static void put_into_block(const struct skeleton *s, const struct moves *m, int f, struct on_parent *to)
{
    for (int k = 0; k < s->needed_count; k++) to[k] = (struct on_parent){ place_of(s, m, s->needed[k], f), turn_in(s, m, s->needed[k], f), { 1, 1, 1 } };
}
static int add_to_block(struct block *b, const struct skeleton *s, int frames)
{
    int *nth = room_for(s->count, sizeof *nth), *on = room_for(s->needed_count, sizeof *on);
    for (int k = 0; k < s->needed_count; k++) { nth[s->needed[k]] = k; on[k] = s->parent[s->needed[k]] < 0 ? -1 : nth[s->parent[s->needed[k]]]; }    /* all on which they hang are needed too */
    const int part = block_add(b, s->needed_count, on, frames);
    free(nth);
    free(on);
    return part;
}
/* What a line has changed is some hundred frames: too few for a launch, so it is worked out here, once a line asks for these frames. */
static void catch_up(const struct laid_on *on, const struct skeleton *s, int first, int count)
{
    for (int f = first; f < first + count; f++) {
        if (!on->is_behind[f]) continue;
        put_into_block(s, on->all, f, on->block->hung + block_at(on->block, on->part, f));
        block_again(on->block, on->part, f, f);
        on->is_behind[f] = false;
    }
}
static void falls_behind(const struct lines *l, struct worked *w, const struct frames *f) { if (w->is_behind) memset(w->is_behind + f->first - l->hull.first, true, f->last - f->first + 1); }

/* Carries a line out for her as if it came and went as when says. adds: NULL, or how much of a jump that is. goes: begun by this, and to be freed. */
static bool carry_out(const struct lines *l, int dancer, int outfit, const struct laid_on *on, const struct asked *a, const struct when *when, char *told, double *adds, struct moves *goes, char *why)
{
    const struct worked *w = &l->works[dancer][outfit];
    struct moves was, to;
    struct change c = { .text = l->text, .data = l->data, .line = &a->line, .kind = a->kind, .when = *when, .count = a->when.all.last - a->when.all.first + 1, .her = &w->body, .small_ones = w->small_ones, .was = &was, .to = &to,
                        .waits = room_for(w->body.s.count, sizeof *c.waits), .sources = l->sources, .dancer = dancer, .outfit = outfit, .all = on->all, .all_first = on->first, .all_in_default = on->in_default,
                        .hands = l->hands.file ? &l->hands : NULL, .hands_why = l->hands_why, .looked = on->looked, .kept = on->kept, .known = on->known, .told = told, .told_room = LINE_TOLD };
    moves_copy(on->all, a->when.all.first - on->first, c.count, &was);
    moves_copy(&was, 0, c.count, &to);
    moves_copy(&was, 0, c.count, goes);
    if (a->kind->takes_block) {
        const int from = a->when.all.first - on->first;
        catch_up(on, &w->body.s, from, c.count);
        c.is = on->block->is + block_at(on->block, on->part, from);
        c.round = on->block->round + block_at(on->block, on->part, from);
    }
    bool right = a->kind->make(&c, a->line.words, why) && change_lay(&c, goes, why);
    if (right && adds) sudden_of(&c, goes, adds);
    for (int side = 0; side < SIDES; side++) free(c.ankles[side]);
    free(c.waits);
    moves_free(&was);
    moves_free(&to);
    return right;
}

/* How much of a jump it would be if it came in so many frames and went in so many others. */
static void try_lengths(const struct lines *l, int dancer, int outfit, const struct laid_on *on, const struct asked *a, const int lengths[SUDDEN_ENDS], double adds[SUDDEN_ENDS])
{
    struct when when = a->when;
    struct moves goes;
    char *told = room_for(LINE_TOLD, 1), because[REASON_ROOM];
    when.whole = (struct frames){ when.all.first + lengths[WHERE_IT_COMES], when.all.last - lengths[WHERE_IT_GOES] };
    if (!carry_out(l, dancer, outfit, on, a, &when, told, adds, &goes, because)) adds[WHERE_IT_COMES] = adds[WHERE_IT_GOES] = INFINITY;    /* her body cannot do it so */
    moves_free(&goes);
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

/* Puts into all what goes otherwise in some of its frames, from first on. was: NULL, or gets how these bones were; one that stays is not in it. */
static void put_in(struct moves *all, int first, const struct moves *goes, struct moves *was)
{
    const size_t places = goes->frames * sizeof **goes->places, turns = goes->frames * sizeof **goes->turns;
    if (was) *was = (struct moves){ goes->frames, goes->bones, room_for(goes->bones, sizeof *was->places), room_for(goes->bones, sizeof *was->turns) };
    for (int i = 0; i < goes->bones; i++) {
        if (goes->places[i] && memcmp(all->places[i] + first, goes->places[i], places)) {
            if (was) memcpy(was->places[i] = room_for(goes->frames, sizeof **was->places), all->places[i] + first, places);
            memcpy(all->places[i] + first, goes->places[i], places);
        }
        if (goes->turns[i] && memcmp(all->turns[i] + first, goes->turns[i], turns)) {
            if (was) memcpy(was->turns[i] = room_for(goes->frames, sizeof **was->turns), all->turns[i] + first, turns);
            memcpy(all->turns[i] + first, goes->turns[i], turns);
        }
    }
}

static bool make_one(struct lines *l, int dancer, int outfit, const struct asked *a, struct kept *kept, struct made_line *made)
{
    static const char *const FAST[SUDDEN_ENDS] = { "comes", "goes" };
    struct worked *w = &l->works[dancer][outfit];
    const struct laid_on on = { &w->goes, &l->works[dancer][0].goes, l->hull.first, kept, made->looked, l->keeps ? &made->known : NULL, &l->block, w->part, w->is_behind };
    char because[REASON_ROOM];
    double adds[SUDDEN_ENDS] = { 0 };
    struct moves goes;
    struct change tells = { .told = made->told[outfit], .told_room = LINE_TOLD };
    bool right = carry_out(l, dancer, outfit, &on, a, &a->when, made->told[outfit], is_checked(a->kind) ? adds : NULL, &goes, because);
    w->is_too_fast = right && (adds[WHERE_IT_COMES] > 1 || adds[WHERE_IT_GOES] > 1);
    if (!right) refuse(w->why, "%s, %s, %s: %s", dance_changes_named(&a->line), l->text->dancers[dancer].name, OUTFIT_NAMES[outfit], because);
    if (w->is_too_fast) { right = false; find_least(l, dancer, outfit, &on, a, w->least); }
    for (int end = 0; right && end < SUDDEN_ENDS; end++) if (adds[end] > FAST_FROM) change_tell(&tells, "it %s fast: %.0f %% of what would be a jump; ", FAST[end], adds[end] * 100);
    if (right) put_in(&w->goes, a->when.all.first - l->hull.first, &goes, l->keeps ? &made->others[outfit] : NULL), falls_behind(l, w, &a->when.all);
    moves_free(&goes);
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
    for (int o = 0; l->keeps && o < OUTFITS; o++) if (m->others[o].places) moves_free(&m->others[o]);
    free(m->looked);
    free(m->told);
    known_ways_free(&m->known);
}

/* What it made is taken out of how she goes, and kept; or, if it is out, put in again. */
static void change_over(struct lines *l, int dancer, struct made_line *m)
{
    const int first = m->asked.when.all.first - l->hull.first;
    for (int o = 0; o < outfits_of(l, dancer); o++) {
        struct moves *all = &l->works[dancer][o].goes, *others = &m->others[o];
        for (int i = 0; i < others->bones; i++) for (int f = 0; f < others->frames; f++) {
            if (others->places[i]) { const struct vec p = all->places[i][first + f]; all->places[i][first + f] = others->places[i][f]; others->places[i][f] = p; }
            if (others->turns[i]) { const struct quat q = all->turns[i][first + f]; all->turns[i][first + f] = others->turns[i][f]; others->turns[i][f] = q; }
        }
        falls_behind(l, &l->works[dancer][o], &m->asked.when.all);
    }
}

/* A line such as steady hangs all of its frames together, so that a change at one end is felt at the other in the twelfth digit. What is less than anybody could ever see is none. */
static const double NOTHING = 1e-7;                  /* m, and of a turn's four numbers: a ten-thousandth of a millimetre */
static bool other_vec(struct vec a, struct vec b) { return fabs(a.x - b.x) + fabs(a.y - b.y) + fabs(a.z - b.z) > NOTHING; }
static bool other_quat(struct quat a, struct quat b) { return fabs(a.x - b.x) + fabs(a.y - b.y) + fabs(a.z - b.z) + fabs(a.w - b.w) > NOTHING; }

/* Marks the frames in which what she does now is not what is kept in this line. */
static void mark_others(const struct lines *l, int dancer, const struct made_line *m, bool *others)
{
    const int first = m->asked.when.all.first - l->hull.first;
    for (int o = 0; o < outfits_of(l, dancer); o++) {
        const struct moves *all = &l->works[dancer][o].goes, *is = &m->others[o];
        for (int i = 0; i < is->bones; i++) for (int f = 0; f < is->frames; f++)
            others[first + f] |= (is->places[i] && other_vec(all->places[i][first + f], is->places[i][f])) || (is->turns[i] && other_quat(all->turns[i][first + f], is->turns[i][f]));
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
    struct moves *m = l->keeps ? &w->goes : &w->was;
    w->small_ones = small_learn(&w->body);
    body_take(&w->body, l->hull.first - l->begins, l->hull.last - l->hull.first + 1, m);
    if (!l->keeps) moves_copy(m, 0, m->frames, &w->goes);
}

/* Whoever is worked on for the first time, and all their bones by one launch before the first line. In a program that stays open the block stays too, and only catches up. */
static void begin_all(struct lines *l)
{
    const int dancers = l->text->dancer_count, frames = l->hull.last - l->hull.first + 1;
    bool begins[MOST_DANCERS] = { false }, any_begins = false;
    int one;
    for (int i = 0; i < dancers; i++) {
        bool any = l->keeps || l->made_count[i] > 0;
        for (int k = 0; k < l->asked_count; k++) any |= is_for(&l->asked[k], i);
        any_begins |= begins[i] = any && !l->works[i][0].goes.places;
    }
    if (!any_begins) return;
#pragma omp parallel for schedule(dynamic, 1)
    for (one = 0; one < dancers * OUTFITS; one++) if (begins[one / OUTFITS] && one % OUTFITS < outfits_of(l, one / OUTFITS)) begin_work(l, one / OUTFITS, one % OUTFITS);
    for (one = 0; one < dancers * OUTFITS; one++) {
        struct worked *w = &l->works[one / OUTFITS][one % OUTFITS];
        if (!w->goes.places) continue;
        w->part = add_to_block(&l->block, &w->body.s, frames);
        w->is_behind = room_for(frames, sizeof *w->is_behind);
    }
    block_room(&l->block, true);
    for (int i = 0; i < dancers; i++) for (int o = 0; o < OUTFITS; o++) {
        const struct worked *w = &l->works[i][o];
        int f;
#pragma omp parallel for schedule(static)
        for (f = 0; f < (w->is_behind ? frames : 0); f++) put_into_block(&w->body.s, &w->goes, f, l->block.hung + block_at(&l->block, w->part, f));
    }
    block_work(&l->block);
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
    const int outfits = outfits_of(l, dancer);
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
            if (l->keeps) for (int o = 0; o < outfits; o++) if (made.others[o].places) put_in(&l->works[dancer][o].goes, a->when.all.first - l->hull.first, &made.others[o], NULL), falls_behind(l, &l->works[dancer][o], &a->when.all);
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
    const int foot = w->goes.turns ? w->body.s.is[on_side(FOOT, side)] : -1;
    return foot >= 0 && w->goes.turns[foot] ? degrees_apart(w->goes.turns[foot][frame - l->hull.first], w->body.s.turn[foot]) : 0;
}

bool lines_store(const struct lines *l, int dancer, int outfit, struct tracks *tracks, char *why)
{
    const struct worked *w = &l->works[dancer][outfit];
    const int first = l->hull.first - l->begins;
    for (int i = 0; w->was.places && i < w->goes.bones; i++) for (int places = 0; places < 2; places++) {
        float *keys = NULL;
        for (int f = 0; (places ? w->goes.places[i] != NULL : w->goes.turns[i] != NULL) && f < w->goes.frames; f++) {
            if (places ? same_vec(w->was.places[i][f], w->goes.places[i][f]) : same_quat(w->was.turns[i][f], w->goes.turns[i][f])) continue;
            if (!keys && !(keys = tracks_keys(tracks, i, places ? TRACK_POSITION : TRACK_TURN))) {
                if (outfit > 0) break;               /* it comes from the dance of the default outfit, in which it is changed */
                return refuse(why, "the dance has nothing to move %s by.", w->body.s.names[i]);
            }
            float *k = keys + (size_t)(first + f) * (places ? 3 : 4);
            struct vec p = places ? w->goes.places[i][f] : (struct vec){ 0 };
            struct quat t = places ? NO_TURN : near_to(w->goes.turns[i][f], (struct quat){ k[0], k[1], k[2], k[3] });
            if (places) k[0] = (float)p.x, k[1] = (float)p.y, k[2] = (float)p.z;
            else k[0] = (float)t.x, k[1] = (float)t.y, k[2] = (float)t.z, k[3] = (float)t.w;
        }
    }
    return true;
}

bool lines_try(const struct lines *l, int dancer, const struct asked *those, int count, struct frames window, struct moves *goes, char *why)
{
    bool right = true;
    char *told = room_for(LINE_TOLD, 1);
    const int frames = window.last - window.first + 1;
    struct block block = { 0 };                      /* several cores try at once, a few frames each: no launch */
    bool *is_behind = room_for(frames, sizeof *is_behind);
    add_to_block(&block, &l->works[dancer][0].body.s, frames);
    block_room(&block, false);
    memset(is_behind, true, frames);
    moves_copy(&l->works[dancer][0].goes, window.first - l->hull.first, frames, goes);
    for (int k = 0; right && k < count; k++) {
        struct kept kept = { NULL, NULL };
        const struct laid_on on = { goes, goes, window.first, &kept, NULL, NULL, &block, 0, is_behind };
        double adds[SUDDEN_ENDS] = { 0 };
        struct moves one;
        const struct asked *a = &those[k];
        if (a->when.all.first < window.first || a->when.all.last > window.last) { right = refuse(why, "frames %d to %d lie outside of %d to %d.", a->when.all.first, a->when.all.last, window.first, window.last); break; }
        right = carry_out(l, dancer, 0, &on, a, &a->when, told, is_checked(a->kind) ? adds : NULL, &one, why);
        if (right && (adds[WHERE_IT_COMES] > 1 || adds[WHERE_IT_GOES] > 1)) right = refuse(why, "it comes or goes too fast: a joint would jump.");
        if (right) put_in(goes, a->when.all.first - window.first, &one, NULL), memset(is_behind + a->when.all.first - window.first, true, a->when.all.last - a->when.all.first + 1);
        moves_free(&one);
        if (kept.made) kept.let_go(kept.made);
    }
    free(told);
    free(is_behind);
    block_end(&block);
    return right;
}
