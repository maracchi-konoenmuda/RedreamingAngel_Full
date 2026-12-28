/* plan.c: which steps make some sections of a dance anew, in which order, and which frames each of them is given.
 * In:     a dance's text, and which sections are asked for
 * Out:    the steps one after another; what stays as it is, in plain words
 * Test:   tests/8_make/test_make.c */
#include "plan.h"
#include "even.h"
#include "free_frames.h"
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

/* A wish for these frames; or one that was carried out in frames that are not carried over anew, and may be gone from the text since. */
static bool has_changes(const struct dance_text *t, struct frames of, struct frames carried)
{
    bool has = false;
    for (int i = 0; i < t->change_count; i++) has = has || meet(t->changes[i].frames, of);
    for (int i = 0; i < t->changed_count; i++) {
        struct frames f = t->changed[i].frames;
        has = has || (meet(f, of) && !(f.first >= carried.first && f.last <= carried.last));
    }
    return has;
}

bool plan_section(struct plan *p, const struct dance_text *t, int section, int count, bool read_again)
{
    char name[16], *says = p->says[section];
    int begins = dance_text_frame(t->begins), some_have_clips = 0;
    struct frames whole;
    sprintf_s(name, sizeof name, "%d", section + 1);
    if (!result_frames(t, name, NULL, &whole, says)) return false;
    says[0] = 0;
    whole.last = min(whole.last, begins + count - 1);
    if (whole.first > whole.last) { say(says, "the dance is over before it"); return false; }

    bool *is_free = free_frames(t, count);
    struct frames of = free_stretch(is_free, (struct frames){ whole.first - begins, whole.last - begins });
    free(is_free);
    if (is_none(of)) { say(says, "all of it is accepted, and stays"); return false; }
    of = (struct frames){ of.first + begins, of.last + begins };
    if (of.first > whole.first) say(says, "  %d to %d are accepted, and stay\n", whole.first, of.first - 1);
    if (of.last < whole.last) say(says, "  %d to %d are accepted, and stay\n", of.last + 1, whole.last);

    struct frames named = read_longest(t, of), carried = named;
    if (carried.last - carried.first + 1 < LEAST_FRAMES) carried = read_again && of.last - of.first + 1 >= LEAST_FRAMES ? of : (struct frames){ 0, -1 };
    if (is_none(carried) && is_none(named)) say(says, "  the bodies stay as they are: the dance's text names no reading of these frames\n");
    else if (is_none(carried)) say(says, "  the bodies stay as they are: only %d to %d were read, and to carry something over takes %d frames\n", named.first, named.last, LEAST_FRAMES);
    else {
        if (carried.first > of.first) say(says, "  the bodies stay as they are from %d to %d: no reading is of these, or too short a one\n", of.first, carried.first - 1);
        if (carried.last < of.last) say(says, "  the bodies stay as they are from %d to %d: no reading is of these, or too short a one\n", carried.last + 1, of.last);
    }
    for (int i = 0; i < t->dancer_count; i++) some_have_clips += t->dancers[i].clips[OUTFIT_DEFAULT][0] != 0;

    const struct frames all = same(of, whole) ? OF_THE_SECTION : of;
    bool carries = !is_none(carried), changes = has_changes(t, of, carried), goes_along = carries && some_have_clips;
    if (carries && read_again) add(p, (struct step){ .tool = READ, .section = section, .frames = OF_THE_SECTION });
    if (carries) add(p, (struct step){ .tool = CARRY, .section = section, .frames = !read_again || same(carried, whole) ? OF_THE_SECTION : carried, .earlier = !read_again, .kept = changes });
    else if (changes && p->count) p->steps[p->count - 1].kept = true;
    if (changes) add(p, (struct step){ .tool = CHANGE, .section = section, .frames = all });
    if (goes_along) add(p, (struct step){ .tool = CLEAR, .section = section, .where_carried = true, .chest = true });
    if (!goes_along || !same(carried, of)) add(p, (struct step){ .tool = CLEAR, .section = section, .frames = all });
    add(p, (struct step){ .tool = SWING, .section = section, .frames = all });
    add(p, (struct step){ .tool = CLEAR, .section = section, .frames = all });
    add(p, (struct step){ .tool = JOIN, .section = section, .frames = all, .inside = true });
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
            add(p, (struct step){ .tool = CLEAR, .section = section, .frames = { r.first + begins, r.after - 1 + begins }, .across = true });
    }
    free(is_free);
}
