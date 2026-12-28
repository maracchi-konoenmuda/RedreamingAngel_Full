/* change.c: carries out the changes that a dance's text asks for: a move earlier or later, elsewhere, turned, larger or smaller, mirrored, or taken from elsewhere.
 * In:     the name of a section; a dance's text with lines "change", and in data/ what it names: characters and dances
 * Out:    in a folder of its own: the dance of each in each outfit, the movement as it is stored, and a dance's text that names them and says which changes are in it
 * Test:   tests/2_change/test_change.c
 *         The lines themselves are tested by tests/2_change/test_change_lines.c. */
#include "anew.h"
#include "before.h"
#include "free_frames.h"
#include "lay.h"
#include "memory.h"
#include "written_lines.h"
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { TOLD = 1024 };                                /* letters that may be said of a change of one dancer */
enum { LINES = 1 << 17 };                            /* letters: 256 changes with 255 each, twice over */
static const wchar_t BEHIND[] = L", changed";        /* what its folder has behind the name of the section */
static const char *const OUTFIT[OUTFITS] = { "default outfit", "Moonlit" };
static const char *const ACCEPTED_AS[ACCEPTED_STATES] = { "open", "okayish", "accepted", "accepted but for its way out" };

struct asked { const struct change_text *line; const struct kind *kind; struct when when; };
struct worked { struct body body; struct small_bones *small_ones; struct tracks tracks; struct moves was, goes; bool used, right; char why[REASON_ROOM], (*told)[TOLD]; };    /* one dancer in one outfit */

static struct anew all;
static struct asked asked[MOST_CHANGES];
static struct worked works[MOST_DANCERS][OUTFITS];
static struct source sources[MOST_DANCERS];
static struct frames hull;                           /* frames of the timeline in which anything changes */
static int asked_count;
static struct pieces before;                         /* where the frames that are asked for come from */

/* ---- Which changes ---- */

/* At its first and its last frame a change does nothing yet. */
static bool may_change(const struct asked *c, const bool *is_free, char *why)
{
    const struct dance_text *t = all.text;
    for (int f = c->when.all.first + 1; is_free && f < c->when.all.last; f++) {
        if (is_free[f - all.begins]) continue;
        int section = 0;
        while (section + 1 < t->section_count && dance_text_first_frame(t, t->sections[section + 1].first) <= f) section++;
        return refuse(why, "line %d changes frames %d to %d, and frame %d is accepted: %s is %s. It stays as it is, unless --also-accepted is said.", c->line->line, c->when.all.first, c->when.all.last, f, t->sections[section].name, ACCEPTED_AS[t->sections[section].accepted]);
    }
    return true;
}

static bool find_changes(const bool *is_free, char *why)
{
    const struct frames of = { all.of.first + all.begins, all.of.last + all.begins };
    char because[REASON_ROOM], kinds[256];
    for (int i = 0; i < all.text->change_count; i++) {
        struct asked *c = &asked[asked_count];
        *c = (struct asked){ .line = &all.text->changes[i] };
        c->kind = kind_called(c->line->kind);
        kinds_name(kinds, sizeof kinds);
        if (!c->kind) return refuse(why, "line %d: there is no change that is called \"%s\"; there are %s.", c->line->line, c->line->kind, kinds);
        if (!when_of(all.text, c->line, c->kind, &c->when, because)) return refuse(why, "line %d: %s", c->line->line, because);
        if (c->when.all.last <= of.first || c->when.all.first >= of.last) continue;
        if (c->when.all.first < of.first || c->when.all.last > of.last)
            return refuse(why, "line %d changes frames %d to %d, and only %d to %d are asked for: say --frames %d-%d.", c->line->line, c->when.all.first, c->when.all.last, of.first, of.last, min(c->when.all.first, of.first), max(c->when.all.last, of.last));
        if (!may_change(c, is_free, why)) return false;
        hull = asked_count ? (struct frames){ min(hull.first, c->when.all.first), max(hull.last, c->when.all.last) } : c->when.all;
        asked_count++;
    }
    return true;
}

/* ---- One dancer in one outfit ---- */

static bool make_one(struct worked *w, int dancer, int outfit, const struct asked *a, char *told)
{
    char because[REASON_ROOM];
    int first = a->when.all.first - hull.first;
    struct moves was, to, goes;
    struct change c = { .text = all.text, .line = a->line, .kind = a->kind, .when = a->when, .count = a->when.all.last - a->when.all.first + 1, .her = &w->body, .small_ones = w->small_ones, .was = &was, .to = &to,
                        .sources = sources, .dancer = dancer, .outfit = outfit, .all = &w->goes, .all_first = hull.first, .told = told, .told_room = TOLD };
    moves_copy(&w->goes, first, c.count, &was);
    moves_copy(&was, 0, c.count, &to);
    moves_copy(&was, 0, c.count, &goes);
    bool right = a->kind->make(&c, a->line->words, because) && change_lay(&c, &goes, because);
    if (!right) refuse(w->why, "line %d, %s, %s: %s", a->line->line, all.text->dancers[dancer].name, OUTFIT[outfit], because);
    for (int i = 0; right && i < goes.bones; i++) {
        if (goes.places[i]) memcpy(w->goes.places[i] + first, goes.places[i], c.count * sizeof **goes.places);
        if (goes.turns[i]) memcpy(w->goes.turns[i] + first, goes.turns[i], c.count * sizeof **goes.turns);
    }
    for (int side = 0; side < SIDES; side++) free(c.ankles[side]);
    moves_free(&was);
    moves_free(&to);
    moves_free(&goes);
    return right;
}

static void work_on(int dancer, int outfit)
{
    struct worked *w = &works[dancer][outfit];
    w->right = true;
    for (int k = 0; k < asked_count; k++) w->used |= (asked[k].line->who >> dancer & 1) && asked[k].line->by != 0;
    if (!w->used) return;
    w->small_ones = small_learn(&w->body);
    body_take(&w->body, hull.first - all.begins, hull.last - hull.first + 1, &w->was);
    moves_copy(&w->was, 0, w->was.frames, &w->goes);
    for (int k = 0; k < asked_count && w->right; k++) if ((asked[k].line->who >> dancer & 1) && asked[k].line->by != 0) w->right = make_one(w, dancer, outfit, &asked[k], w->told[k]);
}

/* What is as before to the last bit is not written at all; so a bone that stood still goes on doing so. */
static bool store(struct worked *w, bool borrows, char *why)
{
    int first = hull.first - all.begins;
    for (int i = 0; w->used && i < w->goes.bones; i++) for (int places = 0; places < 2; places++) {
        float *keys = NULL;
        for (int f = 0; (places ? w->goes.places[i] != NULL : w->goes.turns[i] != NULL) && f < w->goes.frames; f++) {
            if (places ? same_vec(w->was.places[i][f], w->goes.places[i][f]) : same_quat(w->was.turns[i][f], w->goes.turns[i][f])) continue;
            if (!keys && !(keys = tracks_keys(&w->tracks, i, places ? TRACK_POSITION : TRACK_TURN))) {
                if (borrows) break;                  /* it comes from the dance of the default outfit, in which it is changed */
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

static bool work_all(char *why)
{
    char because[REASON_ROOM];
    int dancers = all.text->dancer_count, one;
    for (int i = 0; i < dancers; i++) {
        sources[i].begins = all.begins;
        for (int o = 0; o < all.dancers[i].outfits; o++) {
            struct body *b = &works[i][o].body;
            if (!body_open(b, &all.dancers[i].characters[o], &all.dancers[i].dances[o].clip, i || o ? &works[0][0].body.s : NULL, because)) return refuse(why, "%s, %s: %s", all.text->dancers[i].name, OUTFIT[o], because);
            works[i][o].told = room_for(max(asked_count, 1), TOLD);
            sources[i].bodies[o] = b;
        }
    }
    /* The dances themselves stay as they are until all is worked out: so whoever takes a move from another takes it as it was before any change. */
#pragma omp parallel for schedule(dynamic, 1)
    for (one = 0; one < dancers * OUTFITS; one++) if (one % OUTFITS < all.dancers[one / OUTFITS].outfits) work_on(one / OUTFITS, one % OUTFITS);
    for (int i = 0; i < dancers; i++) for (int o = 0; o < all.dancers[i].outfits; o++) if (!works[i][o].right) return refuse(why, "%s", works[i][o].why);
    for (int i = 0; i < dancers; i++) for (int o = 0; o < all.dancers[i].outfits; o++) if (!store(&works[i][o], o > 0, why)) return false;
    return true;
}

/* ---- What it says ---- */

static void tell_touched(int dancer, const struct frames *f)    /* what a line reach or hold-hands has in these frames, a change does not know of */
{
    static const char *const SIDE[SIDES] = { "left", "right" }, *const AT[REACHES_WORDS] = { "at her cheek", "at her hip", "in another's hand" };
    const struct dance_text *t = all.text;
    for (int i = 0; i < t->reach_count; i++) {
        const struct reach_text *r = &t->reaches[i];
        if (r->dancer == dancer && r->frames.first < f->last && r->frames.last > f->first) printf("    look at her %s hand: a line \"reach\" has it %s from %d to %d\n", SIDE[r->side], AT[r->what], r->frames.first, r->frames.last);
    }
    for (int i = 0; i < t->hold_count; i++) if (t->holds[i].first < f->last && t->holds[i].last > f->first) printf("    look at her hands: they hold hands from %d to %d\n", t->holds[i].first, t->holds[i].last);
}

static void tell(void)
{
    for (int k = 0; k < asked_count; k++) {
        const struct asked *a = &asked[k];
        printf("  %d. line %d: %s\n", k + 1, a->line->line, a->line->said);
        if (a->line->by == 0) { printf("    none of it, as its share is 0\n"); continue; }
        if (a->kind->comes == BY_ITSELF) printf("    frames %d to %d, which stay themselves\n", a->when.all.first, a->when.all.last);
        else printf("    from frame %d on it comes, from %d to %d it is wholly there, and until %d it goes\n", a->when.all.first, a->when.whole.first, a->when.whole.last, a->when.all.last);
        for (int i = 0; i < all.text->dancer_count; i++) {
            if (!(a->line->who >> i & 1)) continue;
            for (int o = 0; o < all.dancers[i].outfits; o++) {    /* Moonlit only if it has something else to say */
                char *told = works[i][o].told[k];
                size_t ends = strlen(told);
                if (o && !strcmp(told, works[i][0].told[k])) continue;
                if (ends > 2) printf("    %s%s: %.*s\n", all.text->dancers[i].name, o ? ", Moonlit" : "", (int)ends - 2, told);
            }
            tell_touched(i, &a->when.all);
        }
    }
}

/* So that who reads the text knows what is in it, whatever is asked for by then. In frames, as a written move may be changed too. */
static bool say_what_is_in(char *lines, char *why)
{
    bool any = false;
    for (int k = 0; k < asked_count; k++) any |= asked[k].line->by != 0;
    if (!any) return true;
    if (!before_lines(&before, BEFORE_CHANGES, lines, LINES, why)) return false;
    for (int k = 0; k < asked_count; k++) {
        const char *said = asked[k].line->said;
        if (asked[k].line->move == NO_MOVE) said += strcspn(said, " ") + 1;    /* the frames stand there already */
        if (asked[k].line->by != 0 && !written_changed_by(lines, LINES, asked[k].when.all, said)) return refuse(why, "there are too many changes for a dance's text.");
    }
    return true;
}

static bool run(const struct anew_words *words, bool also_accepted, char *why)
{
    static struct tracks tracks[MOST_DANCERS][OUTFITS];
    static char lines[LINES];
    if (!anew_open(&all, words, BEHIND, why)) return false;
    for (int i = 0; i < all.text->dancer_count; i++) for (int o = 0; o < all.dancers[i].outfits; o++) tracks_begin(&tracks[i][o], &all.dancers[i].dances[o], o + 1 < all.dancers[i].outfits ? &all.dancers[i].dances[o + 1] : NULL);
    bool had = false, *is_free = also_accepted ? NULL : free_frames(all.text, (int)all.dancers[0].dances[0].clip.frames);
    if (!find_changes(is_free, why)) return false;
    if (!before_find(all.text, all.data, (struct frames){ all.of.first + all.begins, all.of.last + all.begins }, BEFORE_CHANGES, &before, why)) return false;
    for (int k = 0; k < before.count; k++) had |= !before.of[k].is_there;
    if (!asked_count && !had) return refuse(why, "no line \"change\" of the dance's text lies in these frames, and none is in the dance.");
    if (!before_put_back(&all, tracks, &before, is_free, why)) return false;
    for (int i = 0; i < all.text->dancer_count; i++) for (int o = 0; o < all.dancers[i].outfits; o++) works[i][o].tracks = tracks[i][o];
    if (!work_all(why) || !say_what_is_in(lines, why)) return false;
    for (int i = 0; i < all.text->dancer_count; i++) for (int o = all.dancers[i].outfits - 1; o >= 0; o--) tracks_settle(&works[i][o].tracks);
    printf("%s: frames %d to %d%s\n", all.section, all.of.first + all.begins, all.of.last + all.begins, had ? "; the changes that were in it are taken out first, and with them all that was done to these frames afterwards" : "");
    if (!asked_count) printf("  no change is asked for: they are as before any\n");
    tell();
    all.changed = lines;
    return anew_keep(&all, why);
}

int wmain(int count, wchar_t **word)
{
    struct anew_words words = { 0 };
    char why[REASON_ROOM];
    bool right = true, also_accepted = false;
    setlocale(LC_CTYPE, ".UTF8");
    for (int i = 1; i < count && right; i++) {
        if (!wcscmp(word[i], L"--also-accepted")) also_accepted = true;
        else right = anew_take_word(&words, count, word, &i);
    }
    if (!right || !words.section) {
        printf("change [--also-accepted] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] <section>\nWhat is not said is put into data\\8_carried_over\\<section>, changed\n");
        return 1;
    }
    right = run(&words, also_accepted, why);
    printf("%s\n", right ? "The section is changed." : why);
    return !right;                                   /* what is open goes with the program */
}
