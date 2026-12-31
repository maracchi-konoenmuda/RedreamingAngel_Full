/* at_work.c: a stretch of the dance that somebody works on: all of it stays in memory, and after a line "change" was put otherwise only the frames that it touches are worked out again.
 * In:     the dance before its changes, and a dance's text with lines "change" that somebody goes on writing in
 * Out:    how all dancers go with these lines and with their weight; which frames go otherwise than before; or in plain words what cannot be
 * Test:   tests/2_wish/test_wish.c */
#include "at_work.h"
#include "before.h"
#include "body_limits.h"
#include "free_frames.h"
#include "memory.h"
#include "put_on.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { REACHES = 2 * WEIGHED_AROUND };                       /* frames; so far from what goes otherwise the weight may too: a fault within 40 frames of it, and 40 around that */

static double now_s(void) { LARGE_INTEGER at, each; QueryPerformanceCounter(&at); QueryPerformanceFrequency(&each); return (double)at.QuadPart / each.QuadPart; }

/* ---- The text ---- */

/* What carrying over goes by has to be as it was then, or all of it would have to be carried over again. */
static bool carried_by_the_same(const struct dance_text *a, const struct dance_text *b)
{
    return a->dancer_count == b->dancer_count && a->begins == b->begins && a->tempo == b->tempo && a->first_bar == b->first_bar && a->foot_count == b->foot_count && a->reach_count == b->reach_count &&
           a->lost_count == b->lost_count && a->elsewhere_count == b->elsewhere_count && a->hold_count == b->hold_count && !memcmp(a->feet, b->feet, sizeof a->feet) && !memcmp(a->reaches, b->reaches, sizeof a->reaches) &&
           !memcmp(a->lost, b->lost, sizeof a->lost) && !memcmp(a->elsewheres, b->elsewheres, sizeof a->elsewheres) && !memcmp(a->holds, b->holds, sizeof a->holds);
}

/* Which frames are accepted is settled when the dance is opened: what was weighed then goes by it. */
static bool frees_the_same(const struct at_work *w, const struct dance_text *text)
{
    const int length = (int)w->all.dancers[0].dances[0].clip.frames;
    bool *is_free = free_frames(text, length);
    const bool same = !memcmp(is_free, w->is_free, length * sizeof *is_free);
    free(is_free);
    return same;
}

/* The file with some more lines before its first dancer, under a name of its own for as long as it is read. */
static bool with_more(const wchar_t *path, const char *more, wchar_t to[MAX_PATH], char *why)
{
    wchar_t folder[MAX_PATH];
    char line[4096];
    FILE *in = _wfopen(path, L"rb"), *out = NULL;
    if (!in) return refuse(why, "%ls: it cannot be opened.", path);
    if (GetTempPathW(MAX_PATH, folder) && GetTempFileNameW(folder, L"wsh", 0, to)) out = _wfopen(to, L"wb");
    for (bool put = false; out && fgets(line, sizeof line, in);) {
        if (!put && !strncmp(line, "dancer", 6)) { fputs(more, out); put = true; }
        fputs(line, out);
    }
    fclose(in);
    if (!out) return refuse(why, "there is no room for a text with the lines that are tried.");
    return !fclose(out) || refuse(why, "the text with the lines that are tried could not be written.");
}

static bool read_text(struct at_work *w, const char *more, char *why)
{
    wchar_t tried[MAX_PATH];
    char because[REASON_ROOM];
    if (more[0] && !with_more(w->text, more, tried, why)) return false;
    const struct dance_text *text = dance_text_open(more[0] ? tried : w->text, because);
    if (more[0]) DeleteFileW(tried);
    if (!text) return refuse(why, "%ls: %s", w->text, because);
    const char *not = !carried_by_the_same(w->carried, text) ? "other lines than \"change\" and \"shape\" are not as they were when this dance was carried over: carry it over again first."
        : w->is_free && !frees_the_same(w, text) ? "other frames are accepted than when it was opened: close it and open it again." : NULL;
    if (not) { free((void *)text); return refuse(why, "%s", not); }
    if (w->all.text != w->carried) free((void *)w->all.text);
    w->all.text = w->lines.text = text;
    return true;
}

/* ---- How they go ---- */

/* As it would come out of a file: the steps after one another hand on floats, and whether a foot stands may hang on the last digit. */
static struct vec vec_in_file(struct vec v) { return (struct vec){ (float)v.x, (float)v.y, (float)v.z }; }
static struct quat quat_in_file(struct quat q) { return unit_quat((struct quat){ (float)q.x, (float)q.y, (float)q.z, (float)q.w }); }

/* Whether she goes otherwise in a frame of those that are worked on than she was last weighed as. Always against that, so that many small differences never add up unseen. */
static const double SEEN_M = 2e-5, SEEN_TURN = 4e-5;         /* m; of a turn's four numbers: a fiftieth of a millimetre at a hand */
static bool goes_otherwise(const struct at_work *w, int her, int f)
{
    const struct danced *goes = &w->lines.works[her][0].goes, *was = &w->before[her];
    const int at = w->lines.hull.first - w->all.begins - w->first + f;
    const struct on_parent *is = danced_at(goes, f), *before = danced_at(was, at);
    for (int b = 0; b < goes->s->count; b++) {
        if (goes->placed[b] && long_is(minus(is[b].place, before[b].place)) > SEEN_M) return true;
        if (!goes->turned[b]) continue;
        const struct quat q = is[b].turn, p = near_to(before[b].turn, q);
        if (fabs(q.x - p.x) + fabs(q.y - p.y) + fabs(q.z - p.z) + fabs(q.w - p.w) > SEEN_TURN) return true;
    }
    return false;
}

/* The dance with its changes, from the dances on the disk and from what the lines made of the frames that are worked on. */
static void take_before(struct at_work *w, int her, const bool *of)
{
    const struct lines *l = &w->lines;
    const struct danced *goes = &l->works[her][0].goes;
    const int from = l->hull.first - w->all.begins - w->first;
    for (int f = 0; f < goes->frames; f++) for (int b = 0; (!of || of[f]) && b < goes->s->count; b++) {
        const struct on_parent *is = &danced_at(goes, f)[b];
        struct on_parent *to = &danced_at(&w->before[her], from + f)[b];
        if (goes->placed[b]) to->place = vec_in_file(is->place);
        if (goes->turned[b]) to->turn = quat_in_file(is->turn);
    }
}

/* Whom each dancer pushes against or holds, in frames of a stretch from first on. True if somebody is new. */
static bool touches(struct at_work *w, const struct known *k, const struct w_pulls *pulls, int first)
{
    const int n = k->w.frames;
    bool more = false;
    for (int i = 0; i < k->w.dancers * n; i++) {
        uint8_t *whom = &w->touched[(size_t)(i / n) * w->frames + first + i % n], was = *whom;
        for (int p = 0; p < pulls[i].push_count; p++) if (pulls[i].pushes[p].other_her >= 0) *whom |= 1 << pulls[i].pushes[p].other_her;
        for (int t = 0; t < k->given[i].tie_count; t++) *whom |= 1 << k->given[i].ties[t].other_her;
        more |= *whom != was;
    }
    return more;
}

/* Who may change in a stretch: a dancer who goes otherwise, and one who touches her. All others stay to the last bit: worked out again, they would only end a little elsewhere on the same way. */
static void who_may(const struct at_work *w, int first, int count, const bool *may, bool *hers)
{
    const int dancers = w->all.text->dancer_count;
    for (int i = 0; i < dancers * count; i++) hers[i] = !w->opened.is[0] && may[i % count];
    for (int round = 0; w->opened.is[0] && round < dancers; round++) for (int her = 0; her < dancers; her++) for (int f = 0; f < count; f++) {
        const size_t at = (size_t)her * w->frames + first + f;
        bool moves = w->theirs[at];
        for (int other = 0; other < dancers; other++) moves |= other != her && (w->touched[at] >> other & 1) && hers[other * count + f];
        for (int i = max(f - REACHES, 0); moves && i <= min(f + REACHES, count - 1); i++) hers[her * count + i] = may[i];
    }
}

/* Gives them their weight in frames from first on, so many of those that are weighed. may: of each of them, whether anybody may change there. */
static void weigh_once(struct at_work *w, int first, int count, const bool *may, bool *more)
{
    const int dancers = w->all.text->dancer_count;
    struct dancing dancing[MOST_DANCERS];
    struct danced moves[MOST_DANCERS], goes;
    struct weighed_times times;
    struct known k;
    struct weights out;
    bool *all_may = room_for((size_t)dancers * count, sizeof *all_may), *hers = room_for((size_t)dancers * count, sizeof *hers), *counts = room_for((size_t)dancers * count, sizeof *counts), *accepted = room_for(w->all.dancers[0].dances[0].clip.frames, sizeof *accepted);
    for (int f = 0; f < (int)w->all.dancers[0].dances[0].clip.frames; f++) accepted[f] = !w->is_free[f];
    who_may(w, first, count, may, hers);
    weighed_times_begin(&times, dancers * count);
    times.by_cores = count < w->frames;
    for (int her = 0; her < dancers; her++) {
        const struct worked *of = w->lines.works[her];
        danced_copy(&moves[her], &w->before[her], first, count);
        dancing[her] = (struct dancing){ &of[0].body, w->all.dancers[her].outfits > 1 ? &of[1].body : NULL, &moves[her], { w->all.text->dancers[her].mark_x, 0, w->all.text->dancers[her].mark_z }, accepted, w->is ? &w->figures[her] : NULL };
        for (int f = 0; f < count; f++) {                    /* a fault beside these frames counts too: what puts it right reaches into them */
            const int at = w->first + first + f;
            counts[her * count + f] = w->is_free[at] && at >= w->all.of.first && at <= w->all.of.last;
            all_may[her * count + f] = hers[her * count + f] && counts[her * count + f];
        }
        for (int t = 0; t < WEIGHED_TIMES; t++) for (int f = 0; f < count; f++) {    /* from where it was opened and not from the last time: else what comes out would hang on what was tried before */
            const struct weighed_times *from = all_may[her * count + f] && w->opened.is[t] ? &w->opened : &w->times;
            const size_t to = (size_t)her * count + f, at = (size_t)her * w->frames + first + f;
            memcpy(times.is[t] + to * NUMBERS, from->is[t] + at * NUMBERS, NUMBERS * sizeof *times.is[t]);
            memcpy(times.spots[t] + to * SIDES, from->spots[t] + at * SIDES, SIDES * sizeof *times.spots[t]);
        }
    }
    known_take(dancing, dancers, count, w->all.text, w->first + first + w->all.begins, &k);
    if (!w->is) { w->is = room_for((size_t)dancers * w->frames * NUMBERS, sizeof *w->is); memcpy(w->figures, k.figures, dancers * sizeof *w->figures); }
    struct w_pulls *pulls = rounds_look(&k, &SEEN, NULL);
    touches(w, &k, pulls, first);
    if (w->opened.is[0]) who_may(w, first, count, may, hers);
    for (int i = 0; i < dancers * count; i++) all_may[i] = hers[i] && counts[i];
    weights_work(&k, counts, all_may, pulls, &times, &out);
    *more = touches(w, &k, out.pulls, first);
    for (int her = 0; her < dancers; her++) for (int f = 0; f < count; f++) {
        const size_t from = (size_t)her * count + f, to = (size_t)her * w->frames + first + f;
        if (!all_may[from]) continue;
        memcpy(w->is + to * NUMBERS, out.is + from * NUMBERS, NUMBERS * sizeof *w->is);
        for (int t = 0; t < WEIGHED_TIMES; t++) { memcpy(w->times.is[t] + to * NUMBERS, times.is[t] + from * NUMBERS, NUMBERS * sizeof *w->is); memcpy(w->times.spots[t] + to * SIDES, times.spots[t] + from * SIDES, SIDES * sizeof(struct vec)); }
    }
    for (int her = 0; her < dancers; her++) {
        danced_copy(&goes, &moves[her], 0, count);
        put_on_moves(&w->lines.works[her][0].body, &w->figures[her], w->lines.works[her][0].small_ones, w->is + ((size_t)her * w->frames + first) * NUMBERS, &moves[her], &goes);
        memcpy(danced_at(&w->goes[her], first), goes.hung, (size_t)count * goes.s->count * sizeof *goes.hung);
        danced_free(&goes);
        danced_free(&moves[her]);
    }
    known_leave(&k);
    weighed_times_leave(&times);
    free(out.is);
    free(out.pulls);
    free(all_may);
    free(hers);
    free(counts);
    free(accepted);
}

static void weigh(struct at_work *w, int first, int count, const bool *may)
{
    bool more = true;
    for (int i = 0; more && i < 2; i++) { weigh_once(w, first, count, may, &more); more &= w->opened.is[0] != NULL; }    /* whoever is only touched now that another has her weight gives way too */
}

/* Each stretch of frames that may go otherwise is weighed for itself, with those beside it held as they are. */
static void weigh_again(struct at_work *w)
{
    bool *may = room_for(w->frames, sizeof *may);
    for (int f = 0, until = -1; f < w->frames; f++) {        /* forwards and backwards: how near the next frame is that goes otherwise */
        if (w->others[f]) until = f + REACHES;
        may[f] = f <= until;
    }
    for (int f = w->frames - 1, until = w->frames; f >= 0; f--) {
        if (w->others[f]) until = f - REACHES;
        may[f] |= f >= until && until < w->frames;
    }
    for (int f = 0; f < w->frames; f++) {
        if (!may[f]) continue;
        int last = f, beside = 0;
        for (int i = f; i < w->frames && beside <= WEIGHED_BESIDE; i++) if (may[i]) last = i, beside = 0; else beside++;    /* what is nearer than that is one stretch */
        const int first = max(f - WEIGHED_BESIDE, 0), after = min(last + WEIGHED_BESIDE + 1, w->frames);
        weigh(w, first, after - first, may + first);
        f = last;
    }
    free(may);
}

/* ---- From outside ---- */

bool at_work_open(struct at_work *w, const struct anew_words *words, const wchar_t *text, char *why)
{
    static struct tracks tracks[MOST_DANCERS][OUTFITS];
    struct pieces pieces = { 0 };
    char because[REASON_ROOM];
    memset(w, 0, sizeof *w);
    if (!anew_open(&w->all, words, L", wished", why)) return false;
    const struct frames of = { w->all.of.first + w->all.begins, w->all.of.last + w->all.begins };
    const int length = (int)w->all.dancers[0].dances[0].clip.frames, dancers = w->all.text->dancer_count;
    if (text && !result_path(text, w->text, why)) return false;
    if (!text) wcscpy_s(w->text, MOST_PATH, w->all.dance);
    w->carried = w->all.text;
    if (!read_text(w, "", why)) return false;
    w->is_free = free_frames(w->all.text, length);           /* by the text that is written in: what it says is accepted stays as it is */
    for (int i = 0; i < dancers; i++) for (int o = 0; o < w->all.dancers[i].outfits; o++) tracks_begin(&tracks[i][o], &w->all.dancers[i].dances[o], o + 1 < w->all.dancers[i].outfits ? &w->all.dancers[i].dances[o + 1] : NULL);
    if (!before_find(w->carried, w->all.data, of, BEFORE_CHANGES, &pieces, why) || !before_put_back(&w->all, tracks, &pieces, w->is_free, why)) return false;
    free(pieces.of);
    lines_begin(&w->lines, w->all.text, w->all.data, w->all.dancers, w->all.begins, of, true);
    const double began = now_s();
    const bool right = lines_find(&w->lines, w->is_free, because) && lines_work(&w->lines, because);
    if (!w->lines.works[0][0].goes.hung) return refuse(why, "%s", because);
    w->took_lines = now_s() - began;
    w->first = max(w->all.of.first - WEIGHED_BESIDE, 0);
    w->frames = min(w->all.of.last + WEIGHED_BESIDE, length - 1) - w->first + 1;
    w->others = room_for(w->frames, sizeof *w->others);
    w->theirs = room_for((size_t)dancers * w->frames, sizeof *w->theirs);
    w->touched = room_for((size_t)dancers * w->frames, sizeof *w->touched);
    weighed_times_begin(&w->times, dancers * w->frames);
    for (int i = 0; i < dancers; i++) { body_take(&w->lines.works[i][0].body, w->first, w->frames, &w->before[i]); take_before(w, i, NULL); danced_copy(&w->goes[i], &w->before[i], 0, w->frames); }
    bool *may = room_for(w->frames, sizeof *may);
    for (int f = 0; f < w->frames; f++) may[f] = f + w->first >= w->all.of.first && f + w->first <= w->all.of.last;
    weigh(w, 0, w->frames, may);
    weighed_times_begin(&w->opened, dancers * w->frames);
    for (int t = 0; t < WEIGHED_TIMES; t++) {
        memcpy(w->opened.is[t], w->times.is[t], (size_t)dancers * w->frames * NUMBERS * sizeof *w->times.is[t]);
        memcpy(w->opened.spots[t], w->times.spots[t], (size_t)dancers * w->frames * SIDES * sizeof *w->times.spots[t]);
    }
    w->took_weight = now_s() - began - w->took_lines;
    free(may);
    return right || refuse(why, "%s", because);
}

bool at_work_again(struct at_work *w, const char *more, char *why)
{
    const double began = now_s();
    const int from = w->lines.hull.first - w->all.begins - w->first, n = w->lines.hull.last - w->lines.hull.first + 1;
    bool any = false;
    memset(w->others, 0, w->frames * sizeof *w->others);
    memset(w->theirs, 0, (size_t)w->all.text->dancer_count * w->frames * sizeof *w->theirs);
    if (!read_text(w, more, why) || !lines_find(&w->lines, w->is_free, why)) return false;
    const bool right = lines_work(&w->lines, why);
    w->took_lines = now_s() - began;
    for (int i = 0; i < w->all.text->dancer_count; i++) {
        bool *others = w->lines.others[i];
        for (int f = 0; f < n; f++) if (others[f] && (others[f] = goes_otherwise(w, i, f))) any = w->others[from + f] = w->theirs[(size_t)i * w->frames + from + f] = true;
        take_before(w, i, others);
    }
    if (any) weigh_again(w);
    w->took_weight = now_s() - began - w->took_lines;
    return right;
}

/* Puts how she goes into the keys of a dance; what is as in the file stays as it is there. */
static void store(const struct body *b, const struct danced *goes, int first, struct tracks *tracks)
{
    struct danced was;
    body_take(b, first, goes->frames, &was);
    for (int i = 0; i < goes->s->count; i++) for (int f = 0; f < goes->frames; f++) {
        const struct on_parent *is = &danced_at(goes, f)[i], *before = &danced_at(&was, f)[i];
        if (goes->placed[i] && !same_vec(before->place, is->place)) {
            float *k = tracks_keys(tracks, i, TRACK_POSITION);
            const struct vec p = is->place;
            if (k) k += (size_t)(first + f) * 3, k[0] = (float)p.x, k[1] = (float)p.y, k[2] = (float)p.z;
        }
        if (goes->turned[i] && !same_quat(before->turn, is->turn)) {
            float *k = tracks_keys(tracks, i, TRACK_TURN);
            const struct quat q = is->turn;
            if (k) k += (size_t)(first + f) * 4, k[0] = (float)q.x, k[1] = (float)q.y, k[2] = (float)q.z, k[3] = (float)q.w;
        }
    }
    danced_free(&was);
}

bool at_work_keep(const struct at_work *w, const wchar_t *into, char *why)
{
    static struct anew a;
    struct tracks tracks[MOST_DANCERS][OUTFITS];
    a = w->all;                                              /* the dances themselves stay as they were before any change */
    a.says_nothing = true;
    a.text = w->carried;
    if (!result_path(into, a.into, why) || !result_named(a.data, a.into, a.named, why)) return false;
    if (result_is_there(a.into)) return refuse(why, "%ls is there already, and nothing is written over.", a.into);
    for (int i = 0; i < a.text->dancer_count; i++) for (int o = 0; o < a.dancers[i].outfits; o++) {
        struct clip *clip = &a.dancers[i].dances[o].clip;
        struct track *own = room_for(clip->track_count, sizeof *own);
        clip->tracks = memcpy(own, clip->tracks, clip->track_count * sizeof *own);
        tracks_begin(&tracks[i][o], &a.dancers[i].dances[o], o + 1 < a.dancers[i].outfits ? &a.dancers[i].dances[o + 1] : NULL);
    }
    for (int i = 0; i < a.text->dancer_count; i++) for (int o = 0; o < a.dancers[i].outfits; o++) {
        const struct worked *of = &w->lines.works[i][o];
        struct danced goes, with;
        const int from = w->lines.hull.first - w->all.begins;
        if (!o) { store(&of->body, &w->goes[i], w->first, &tracks[i][o]); continue; }
        danced_copy(&goes, &of->goes, 0, of->goes.frames);
        danced_copy(&with, &goes, 0, goes.frames);
        put_on_moves(&of->body, &w->figures[i], of->small_ones, w->is + ((size_t)i * w->frames + from - w->first) * NUMBERS, &goes, &with);
        store(&of->body, &with, from, &tracks[i][o]);
        danced_free(&goes);
        danced_free(&with);
    }
    const bool right = anew_keep(&a, why);
    for (int i = 0; i < a.text->dancer_count; i++) for (int o = 0; o < a.dancers[i].outfits; o++) { tracks_end(&tracks[i][o]); free(a.dancers[i].dances[o].clip.tracks); }
    return right;
}
