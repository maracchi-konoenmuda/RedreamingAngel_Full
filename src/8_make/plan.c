/* plan.c: which steps make some sections of a dance anew, in which order, and which frames each of them is given.
 * In:     a dance's text, and which sections are asked for
 * Out:    the steps one after another; what stays as it is, in plain words
 * Test:   tests/8_make/test_make.c */
#include "plan.h"
#include "even.h"
#include "free_frames.h"
#include "memory.h"
#include "read_frames.h"
#include <windows.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const struct frames OF_THE_SECTION = { 0, -1 };

static bool same(struct frames a, struct frames b) { return a.first == b.first && a.last == b.last; }
static bool is_none(struct frames f) { return f.last < f.first; }
static bool meet(struct frames a, struct frames b) { return a.first < b.last && a.last > b.first; }

static void say(char *says, const char *form, ...)
{
    size_t at = strlen(says);
    va_list words;
    va_start(words, form);
    _vsnprintf_s(says + at, MOST_SAID - at, _TRUNCATE, form, words);
    va_end(words);
}

static void add(struct plan *p, struct step step) { p->steps[p->count++] = step; }

/* A wish for these frames. One that was carried out and is gone from the text since is out of the dance before the first step begins. */
static bool has_changes(const struct dance_text *t, struct frames of)
{
    bool has = false;
    for (int i = 0; i < t->change_count; i++) has = has || meet(t->changes[i].frames, of);
    return has;
}

/* Frames that are carried over, piece after piece, from the first to the last. */
struct stretches { int count; struct frames of[MOST_STRETCHES]; };
static void put_in(struct stretches *s, struct frames f) { s->of[s->count++] = f; }

/* Of a stretch that was read, all pieces whose movement is not better than its reading and that are long enough. Says what stays. */
static void without_better(const struct dance_text *t, struct frames read, struct stretches *carried, char *says)
{
    int count = read.last - read.first + 1;
    bool *goes = room_for(count, sizeof *goes), *stays = room_for(count, sizeof *stays);
    for (int i = 0; i < t->better_count; i++) for (int f = max(t->better[i].first, read.first); f <= min(t->better[i].last, read.last); f++) stays[f - read.first] = true;
    for (int f = 0; f < count; f++) goes[f] = !stays[f];
    for (struct run r = { 0 }; next_run(stays, count, &r);)
        say(says, "  the bodies stay as they are from %d to %d: the dance's text calls their movement better than their reading; --by-reading carries it over all the same\n", r.first + read.first, r.after - 1 + read.first);
    for (struct run r = { 0 }; next_run(goes, count, &r);) {
        const struct frames piece = { r.first + read.first, r.after - 1 + read.first };
        if (r.after - r.first >= LEAST_FRAMES) put_in(carried, piece);
        else say(says, "  the bodies stay as they are from %d to %d: to carry something over takes %d frames\n", piece.first, piece.last, LEAST_FRAMES);
    }
    free(goes);
    free(stays);
}

static struct frames frames_of(const struct dance_text *t, struct tied s)
{
    char name[16], why[REASON_ROOM];
    struct frames first, last;
    sprintf_s(name, sizeof name, "%d", s.first + 1);
    result_frames(t, name, NULL, &first, why);
    sprintf_s(name, sizeof name, "%d", s.last + 1);
    result_frames(t, name, NULL, &last, why);
    return (struct frames){ first.first, last.last };
}

/* Which of these sections has exactly these frames; -1: none. */
static int section_with(const struct dance_text *t, struct tied sections, struct frames f)
{
    for (int i = sections.first; i <= sections.last; i++) if (same(frames_of(t, (struct tied){ i, i }), f)) return i;
    return -1;
}

/* A line can change nothing in an accepted section, but for frames that are open again. */
static bool may_reach_into(const struct dance_text *t, int section, struct frames line)
{
    const struct frames is = frames_of(t, (struct tied){ section, section });
    bool may = t->sections[section].accepted != ACCEPTED;
    for (int i = 0; i < t->open_again_count; i++) may = may || (meet(t->open_again[i], line) && meet(t->open_again[i], is));
    return may;
}

struct tied plan_tied(const struct dance_text *t, int section, int *line)
{
    struct tied s = { section, section };
    *line = 0;
    for (int i = 0; i < t->change_count; i++) {
        const struct frames is = frames_of(t, s), c = t->changes[i].frames;
        const int next = c.first < is.first && c.last > is.first ? s.first - 1 : c.last > is.last && c.first < is.last ? s.last + 1 : -1;
        if (next < 0 || next >= t->section_count || !may_reach_into(t, next, c)) continue;
        if (!*line) *line = t->changes[i].line;
        s = (struct tied){ min(s.first, next), max(s.last, next) };
        i = -1;                                             /* the next section may be tied to another one by a line that was looked at already */
    }
    return s;
}

/* Which of the frames of are carried over, by the readings that the text names or by a new one: every stretch of them that is long enough. Says what stays, and why. */
static void what_is_carried(const struct dance_text *t, struct frames of, bool read_again, struct stretches *carried, char *says)
{
    const struct frames named = read_longest(t, of);
    struct frames piece;
    int before = carried->count, stays = of.first;           /* the first frame that nothing is known of yet */
    for (int from = of.first; read_next(t, from, of, &piece); from = piece.last + 1) if (piece.last - piece.first + 1 >= LEAST_FRAMES) put_in(carried, piece);
    if (carried->count == before && read_again && of.last - of.first + 1 >= LEAST_FRAMES) put_in(carried, of);
    if (carried->count == before && is_none(named)) say(says, "  the bodies stay as they are: the dance's text names no reading of these frames\n");
    else if (carried->count == before) say(says, "  the bodies stay as they are: only %d to %d were read, and to carry something over takes %d frames\n", named.first, named.last, LEAST_FRAMES);
    else for (int i = before; i <= carried->count; i++) {
        const int until = i < carried->count ? carried->of[i].first : of.last + 1;
        if (until > stays) say(says, "  the bodies stay as they are from %d to %d: no reading is of these, or too short a one\n", stays, until - 1);
        if (i < carried->count) stays = carried->of[i].last + 1;
    }
}

/* A section is read as a whole, and carry takes one reading at a time. So each is read and carried over by itself, and all that comes after is done to all of them.
 * Out: the stretches; what meets at the border of two sections is one. */
static void add_readings(struct plan *p, const struct dance_text *t, struct tied sections, struct frames of, int ends, struct stretches *all)
{
    for (int i = sections.first; i <= sections.last; i++) {
        const struct frames whole = frames_of(t, (struct tied){ i, i }), part = { max(whole.first, of.first), min(whole.last, of.last) };
        struct stretches carried = { 0 };
        if (!is_none(part)) what_is_carried(t, part, true, &carried, p->says[sections.first]);
        if (carried.count) add(p, (struct step){ .tool = READ, .section = i, .last_section = i, .frames = OF_THE_SECTION });
        for (int k = 0; k < carried.count; k++) {
            const struct frames f = carried.of[k];
            const bool goes_on = all->count && all->of[all->count - 1].last + 1 == f.first;
            if (goes_on) all->of[all->count - 1].last = f.last; else put_in(all, f);
            add(p, (struct step){ .tool = CARRY, .section = i, .last_section = i, .frames = same(f, (struct frames){ whole.first, min(whole.last, ends) }) ? OF_THE_SECTION : f, .stretch = all->count - 1, .goes_on = goes_on });
        }
    }
}

bool plan_sections(struct plan *p, const struct dance_text *t, struct tied sections, int count, enum goes_by by, struct frames *made)
{
    const int section = sections.first, last = sections.last;
    char *says = p->says[section];
    const bool read_again = by == BY_A_NEW_READING;
    int begins = dance_text_frame(t->begins), some_have_clips = 0;
    struct frames whole = frames_of(t, sections);
    says[0] = 0;
    whole.last = min(whole.last, begins + count - 1);
    if (whole.first > whole.last) { say(says, "the dance is over before it"); return false; }

    bool *is_free = free_frames(t, count);
    struct frames of = free_stretch(is_free, (struct frames){ whole.first - begins, whole.last - begins });
    free(is_free);
    if (is_none(of)) { say(says, "all of it is accepted, and stays"); return false; }
    of = (struct frames){ of.first + begins, of.last + begins };
    *made = of;
    if (of.first > whole.first) say(says, "  %d to %d are accepted, and stay\n", whole.first, of.first - 1);
    if (of.last < whole.last) say(says, "  %d to %d are accepted, and stay\n", of.last + 1, whole.last);

    const bool changes = has_changes(t, of);
    struct stretches read = { 0 }, carried = { 0 };
    if (read_again) add_readings(p, t, sections, of, whole.last, &read); else what_is_carried(t, of, false, &read, says);
    if (by == BY_WHAT_IS_BETTER) for (int i = 0; i < read.count; i++) without_better(t, read.of[i], &carried, says);
    else carried = read;
    for (int i = 0; i < t->dancer_count; i++) some_have_clips += t->dancers[i].clips[OUTFIT_DEFAULT][0] != 0;

    const struct frames all = section == last && same(of, whole) ? OF_THE_SECTION : of;    /* a step is given the name of one section, and frames if there are more */
    const bool carries = carried.count, goes_along = carries && some_have_clips;
    const bool all_that_was_read = section == last && read.count == 1 && carries && same(carried.of[0], read.of[0]);    /* carry finds it by itself */
    for (int i = 0; i < carried.count && !read_again; i++) {
        const int alone = carried.count > 1 ? section_with(t, sections, carried.of[i]) : -1;    /* asked for by its name it may give way at its ends, as if it were made alone */
        add(p, (struct step){ .tool = CARRY, .section = alone < 0 ? section : alone, .last_section = alone < 0 ? last : alone, .frames = all_that_was_read || alone >= 0 ? OF_THE_SECTION : carried.of[i], .stretch = i, .earlier = true });
    }
    if (changes && p->count) p->steps[p->count - 1].kept = true;    /* the changes are worked out from what the step before them leaves */
    else if (changes) p->begins_kept = true;
    if (changes) add(p, (struct step){ .tool = CHANGE, .section = section, .last_section = last, .frames = all });
    /* Where the bodies stay nobody weighs them either. A change may reach further than what was carried over. */
    if (changes) add(p, (struct step){ .tool = WEIGH, .section = section, .last_section = last, .frames = all });
    else for (int i = 0; i < carried.count; i++) add(p, (struct step){ .tool = WEIGH, .section = section, .last_section = last, .where_carried = true, .stretch = i });
    for (int i = 0; i < carried.count && goes_along; i++) add(p, (struct step){ .tool = CLEAR, .section = section, .last_section = last, .where_carried = true, .stretch = i, .chest = true });
    if (!goes_along || carried.count > 1 || !same(carried.of[0], of)) add(p, (struct step){ .tool = CLEAR, .section = section, .last_section = last, .frames = all });
    add(p, (struct step){ .tool = SWING, .section = section, .last_section = last, .frames = all });
    add(p, (struct step){ .tool = CLEAR, .section = section, .last_section = last, .frames = all });
    add(p, (struct step){ .tool = JOIN, .section = section, .last_section = last, .frames = all, .inside = true });
    return true;
}

void plan_across_borders(struct plan *p, const struct dance_text *t, int count)
{
    int begins = dance_text_frame(t->begins);
    bool *is_free = free_frames(t, count);
    for (struct run r = { 0 }; next_run(is_free, count, &r);) {
        int section = 0;
        while (section + 1 < t->section_count && dance_text_first_frame(t, t->sections[section + 1].first) <= r.first + begins) section++;
        if (section + 1 < t->section_count && dance_text_first_frame(t, t->sections[section + 1].first) < r.after + begins)
            add(p, (struct step){ .tool = CLEAR, .section = section, .last_section = section, .frames = { r.first + begins, r.after - 1 + begins }, .across = true });
    }
    free(is_free);
}
