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

/* Of the frames that were read, the longest stretch whose movement is not better than its reading. Says what stays for that. */
static struct frames without_better(const struct dance_text *t, struct frames read, char *says)
{
    int count = read.last - read.first + 1;
    bool *goes = room_for(count, sizeof *goes), *stays = room_for(count, sizeof *stays);
    for (int i = 0; i < t->better_count; i++) for (int f = max(t->better[i].first, read.first); f <= min(t->better[i].last, read.last); f++) stays[f - read.first] = true;
    for (int f = 0; f < count; f++) goes[f] = !stays[f];
    struct frames rest = free_stretch(goes, (struct frames){ 0, count - 1 });
    if (rest.last - rest.first + 1 < LEAST_FRAMES) rest = (struct frames){ 0, -1 };
    for (struct run r = { 0 }; next_run(stays, count, &r);)
        say(says, "  the bodies stay as they are from %d to %d: the dance's text calls their movement better than their reading; --by-reading carries it over all the same\n", r.first + read.first, r.after - 1 + read.first);
    for (struct run r = { 0 }; next_run(goes, count, &r);) {
        if (!is_none(rest) && r.first == rest.first) continue;
        say(says, "  the bodies stay as they are from %d to %d: ", r.first + read.first, r.after - 1 + read.first);
        if (r.after - r.first < LEAST_FRAMES) say(says, "to carry something over takes %d frames\n", LEAST_FRAMES);
        else say(says, "only the longest stretch of a section is carried over\n");
    }
    free(goes);
    free(stays);
    return is_none(rest) ? rest : (struct frames){ rest.first + read.first, rest.last + read.first };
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

/* Which of the frames of are carried over, by the readings that the text names or by a new one. Says what stays, and why. */
static struct frames what_is_carried(const struct dance_text *t, struct frames of, bool read_again, char *says)
{
    struct frames named = read_longest(t, of), carried = named;
    if (carried.last - carried.first + 1 < LEAST_FRAMES) carried = read_again && of.last - of.first + 1 >= LEAST_FRAMES ? of : (struct frames){ 0, -1 };
    if (is_none(carried) && is_none(named)) say(says, "  the bodies stay as they are: the dance's text names no reading of these frames\n");
    else if (is_none(carried)) say(says, "  the bodies stay as they are: only %d to %d were read, and to carry something over takes %d frames\n", named.first, named.last, LEAST_FRAMES);
    else {
        if (carried.first > of.first) say(says, "  the bodies stay as they are from %d to %d: no reading is of these, or too short a one\n", of.first, carried.first - 1);
        if (carried.last < of.last) say(says, "  the bodies stay as they are from %d to %d: no reading is of these, or too short a one\n", carried.last + 1, of.last);
    }
    return carried;
}

/* A section is read as a whole, and carry takes one reading at a time. So each is read and carried over by itself, and all that comes after is done to all of them. */
static struct frames add_readings(struct plan *p, const struct dance_text *t, struct tied sections, struct frames of, int ends, bool kept)
{
    struct frames all = { 0, -1 };
    for (int i = sections.first; i <= sections.last; i++) {
        const struct frames whole = frames_of(t, (struct tied){ i, i }), part = { max(whole.first, of.first), min(whole.last, of.last) };
        const struct frames carried = is_none(part) ? part : what_is_carried(t, part, true, p->says[sections.first]);
        if (is_none(carried)) continue;
        add(p, (struct step){ .tool = READ, .section = i, .last_section = i, .frames = OF_THE_SECTION });
        add(p, (struct step){ .tool = CARRY, .section = i, .last_section = i, .frames = same(carried, (struct frames){ whole.first, min(whole.last, ends) }) ? OF_THE_SECTION : carried, .goes_on = !is_none(all) });
        all = is_none(all) ? carried : (struct frames){ all.first, carried.last };
    }
    if (!is_none(all)) p->steps[p->count - 1].kept = kept;
    return all;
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
    const struct frames read = read_again ? add_readings(p, t, sections, of, whole.last, changes) : what_is_carried(t, of, false, says);
    const struct frames carried = !is_none(read) && by == BY_WHAT_IS_BETTER ? without_better(t, read, says) : read;
    for (int i = 0; i < t->dancer_count; i++) some_have_clips += t->dancers[i].clips[OUTFIT_DEFAULT][0] != 0;

    const struct frames all = section == last && same(of, whole) ? OF_THE_SECTION : of;    /* a step is given the name of one section, and frames if there are more */
    const bool carries = !is_none(carried), goes_along = carries && some_have_clips;
    if (carries && !read_again) add(p, (struct step){ .tool = CARRY, .section = section, .last_section = last, .frames = section == last && same(carried, read) ? OF_THE_SECTION : carried, .earlier = true, .kept = changes });
    else if (carries) {}
    else if (changes && p->count) p->steps[p->count - 1].kept = true;
    else if (changes) p->begins_kept = true;
    if (changes) add(p, (struct step){ .tool = CHANGE, .section = section, .last_section = last, .frames = all });
    /* Where the bodies stay nobody weighs them either. A change may reach further than what was carried over. */
    if (carries || changes) add(p, (struct step){ .tool = WEIGH, .section = section, .last_section = last, .frames = all, .where_carried = !changes });
    if (goes_along) add(p, (struct step){ .tool = CLEAR, .section = section, .last_section = last, .where_carried = true, .chest = true });
    if (!goes_along || !same(carried, of)) add(p, (struct step){ .tool = CLEAR, .section = section, .last_section = last, .frames = all });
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
