/* found.c: keeps what one check finds in a section, and what it could not look at, and says both.
 * In:     a limit, a section, and what was measured, by dancer, outfit and frame
 * Out:    lines of text: ok only if all of it was looked at and nothing is beyond the limit
 * Test:   tests/6_check/test_check.c */
#include "found.h"
#include "even.h"
#include "memory.h"
#include "said_words.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char *found_in_outfit(int outfit) { return outfit < OUTFITS ? OUTFIT_NAMES[outfit] : outfit == OUTFIT_FURTHER ? "further outfit" : "both outfits"; }
static const double SAME = 0.05;     /* of what is said, which has one digit behind the point: less than that is not seen */

void found_begin(struct found *f, const struct limit *limit, struct frames section) { *f = (struct found){ .limit = limit, .section = section }; }

void found_end(struct found *f)
{
    free(f->faults);
    free(f->unseen);
    *f = (struct found){ 0 };
}

static bool touches(const struct found *f, int first, int last) { return first <= f->section.last && last >= f->section.first; }

void found_looked(struct found *f, int first, int last)
{
    if (touches(f, first, last)) f->looked += min(last, f->section.last) - max(first, f->section.first) + 1;
}

double found_beyond(const struct limit *limit, double much) { return limit->at_least ? limit->most - much : much - limit->most; }
static double beyond(const struct found *f, double much) { return found_beyond(f->limit, much); }

/* a: NULL, or what it was found along. */
static void put(struct found *f, double much, const struct along *a, int first, int last, int outfit, const char *who, const char *what, bool too_short)
{
    struct fault it = { .much = much, .frames = { first, last }, .outfit = outfit, .too_short = too_short, .by = { much, f->limit->most }, .new_by = LEFT };
    strcpy_s(it.who, WHO_ROOM, who);
    strcpy_s(it.what, WHO_ROOM, what);
    if (!too_short && touches(f, first, last) && (!f->most.who[0] || beyond(f, much) > beyond(f, f->most.much))) f->most = it;
    if (!(beyond(f, much) > 0)) return;
    if (a && a->side) {
        it.by[LEFT] = f->limit->most;
        for (int i = first - a->from; i <= last - a->from; i++) if (a->side[i] >= 0 && beyond(f, a->much[i]) > beyond(f, it.by[a->side[i]])) it.by[a->side[i]] = a->much[i];
        it.new_by = it.by[RIGHT] == much ? RIGHT : LEFT;
    }
    f->faults = more_room(f->faults, f->fault_count, sizeof it);
    f->faults[f->fault_count++] = it;
}
void found_add(struct found *f, double much, int first, int last, int outfit, const char *who, const char *what) { put(f, much, NULL, first, last, outfit, who, what, false); }

static int worst_of(const struct found *f, const float *much, struct run r)
{
    int worst = r.first;
    for (int i = r.first; i < r.after; i++) if (beyond(f, much[i]) > beyond(f, much[worst])) worst = i;
    return worst;
}

void found_where(struct found *f, const struct along *a, int least, int outfit, const char *who)
{
    bool *is_beyond = room_for(a->count, sizeof *is_beyond), *is_within = room_for(a->count, sizeof *is_within);
    for (int i = 0; i < a->count; i++) {
        bool there = !a->there || a->there[i];
        is_beyond[i] = there && beyond(f, a->much[i]) > 0;
        is_within[i] = there && !is_beyond[i] && a->from + i >= f->section.first && a->from + i <= f->section.last;
    }
    for (int within = 0; within < 2; within++)
        for (struct run r = { 0 }; next_run(within ? is_within : is_beyond, a->count, &r);) {
            char what[WHO_ROOM] = "";
            int worst = worst_of(f, a->much, r), first = a->from + (within ? worst : r.first), last = a->from + (within ? worst : r.after - 1);
            bool too_short = !within && r.after - r.first < least;
            if (a->says) a->says(a->of, worst, what);
            if (!too_short || (touches(f, first, last) && !a->short_is_nothing)) put(f, a->much[worst], a, first, last, outfit, who, what, too_short);
        }
    free(is_beyond);
    free(is_within);
}

void found_along(struct found *f, const float *much, int count, int least, int outfit, const char *who)
{
    if (!count || !touches(f, 0, count - 1)) return;
    found_looked(f, 0, count - 1);
    found_where(f, &(struct along){ .much = much, .count = count }, least, outfit, who);
}

void found_not(struct found *f, int first, int last, int outfit, const char *who, const char *why) { found_not_some(f, first, last, 0, outfit, who, why); }
void found_not_some(struct found *f, int first, int last, int only, int outfit, const char *who, const char *why)
{
    if (!touches(f, first, last)) return;
    struct unseen it = { .frames = { max(first, f->section.first), min(last, f->section.last) }, .outfit = outfit, .only = only };
    strcpy_s(it.who, WHO_ROOM, who);
    strncpy_s(it.why, WHY_ROOM, why, _TRUNCATE);
    f->unseen = more_room(f->unseen, f->unseen_count, sizeof it);
    f->unseen[f->unseen_count++] = it;
}

/* ---- What it says ---- */

static int by_who(const void *a, const void *b)
{
    const struct fault *x = a, *y = b;
    int c = strcmp(x->who, y->who);
    return c ? c : x->outfit != y->outfit ? x->outfit - y->outfit : x->frames.first != y->frames.first ? x->frames.first - y->frames.first : strcmp(x->what, y->what);
}
static int by_moment(const void *a, const void *b)
{
    const struct fault *x = a, *y = b;
    return x->frames.first != y->frames.first ? x->frames.first - y->frames.first : by_who(a, b);
}

static bool is_new_in(const struct fault *those, int count, const char *what)
{
    for (int i = 0; i < count; i++) if (!strcmp(those[i].what, what)) return false;
    return true;
}

bool found_names_bones(const struct limit *limit) { return limit->joins != NEVER; }

static int by_bone(const void *a, const void *b)
{
    const struct fault *x = a, *y = b;
    int c = strcmp(x->what, y->what);
    return c ? c : by_who(a, b);
}

/* Those of one dancer in one outfit that are as near to each other as the limit says are one, called after the worst. each: only those of the same bone. */
static void join_near(struct found *f, bool each)
{
    if (f->limit->joins == NEVER || !f->fault_count) return;
    qsort(f->faults, f->fault_count, sizeof *f->faults, each ? by_bone : by_who);
    struct fault *joined = room_for(f->fault_count, sizeof *joined);
    int left = 0, began = 0;
    joined[0] = f->faults[0];
    for (int i = 1; i < f->fault_count; i++) {
        struct fault *one = &joined[left], next = f->faults[i];
        if (strcmp(one->who, next.who) || one->outfit != next.outfit || (each && strcmp(f->faults[began].what, next.what)) || next.frames.first > one->frames.last + 1 + f->limit->joins) { joined[++left] = next; began = i; continue; }
        one->others += is_new_in(&f->faults[began], i - began, next.what);
        one->frames.last = max(one->frames.last, next.frames.last);
        if (beyond(f, next.much) <= beyond(f, one->much)) continue;
        one->much = one->by[LEFT] = next.much;
        one->is_worse = next.is_worse;
        one->before = next.before;
        strcpy_s(one->what, WHO_ROOM, next.what);
    }
    free(f->faults);
    f->faults = joined;
    f->fault_count = left + 1;
}

/* Only now, as a fault that lies across the border of two sections has to be whole in both. */
static void leave_section(struct found *f)
{
    int left = 0;
    for (int i = 0; i < f->fault_count; i++) if (touches(f, f->faults[i].frames.first, f->faults[i].frames.last)) f->faults[left++] = f->faults[i];
    f->fault_count = left;
}

/* The further one is always told by itself: few checks look at it. */
static bool are_both(int a, int b) { return a + b == OUTFIT_DEFAULT + OUTFIT_MOONLIT && a != b; }
static bool same_fault(const struct found *f, const struct fault *a, const struct fault *b)
{
    return are_both(a->outfit, b->outfit) && !strcmp(a->who, b->who) && !strcmp(a->what, b->what) && a->frames.first == b->frames.first && a->frames.last == b->frames.last
        && fabs(a->much - b->much) * f->limit->units < SAME;
}

/* What is alike in both outfits is told once. */
static void join_outfits(struct found *f)
{
    int left = 0;
    for (int i = 0; i < f->fault_count; i++) {
        int k = 0;
        while (k < left && !same_fault(f, &f->faults[k], &f->faults[i])) k++;
        if (k < left) f->faults[k].outfit = IN_BOTH;
        else f->faults[left++] = f->faults[i];
    }
    f->fault_count = left;
    left = 0;
    for (int i = 0; i < f->unseen_count; i++) {
        const struct unseen *it = &f->unseen[i];
        int k = 0;
        while (k < left && !(are_both(f->unseen[k].outfit, it->outfit) && !strcmp(f->unseen[k].who, it->who) && f->unseen[k].only == it->only && !strcmp(f->unseen[k].why, it->why)
                             && f->unseen[k].frames.first == it->frames.first && f->unseen[k].frames.last == it->frames.last)) k++;
        if (k < left) f->unseen[k].outfit = IN_BOTH;
        else f->unseen[left++] = *it;
    }
    f->unseen_count = left;
}

static void say_time(int frame)    /* rounded first, so that it never says 60 seconds */
{
    long long hundredths = llround(frame * 100.0 / FRAMES_A_SECOND);
    printf("%lld:%02lld.%02lld", hundredths / 6000, hundredths / 100 % 60, hundredths % 100);
}

void say_moment(struct frames frames, const struct dance_text *text, bool with_frames)
{
    int first = frames.first + dance_text_frame(text->begins), last = frames.last + dance_text_frame(text->begins);
    say_time(first);
    if (last > first) { printf(" to "); say_time(last); }
    if (with_frames) printf(last > first ? ", frames %d to %d" : ", frame %d", first, last);
}

static void say_fault(const struct found *f, const struct fault *it, const struct dance_text *text)
{
    double much = it->much * f->limit->units, most = f->limit->most * f->limit->units;
    bool looks_like_it = much != most && fabs(much - most) < SAME;    /* one digit more, so that a fault never reads as if it were just the limit */
    printf("%.*f %s  %s%s%s", looks_like_it ? 2 : 1, much, f->limit->unit, it->who, it->what[0] ? ", " : "", it->what);
    if (it->others) printf(" and %d more", it->others);
    printf(", %s  ", found_in_outfit(it->outfit));
    say_moment(it->frames, text, true);
    if (it->by[it->new_by] != it->much) printf("; what is new is the %s one, %.1f", it->new_by == LEFT ? "left" : "right", it->by[it->new_by] * f->limit->units);
    if (it->is_worse) printf("; in the other dance %.1f", it->before * f->limit->units);
    printf("\n");
}

/* On one line all that could not be looked at for the same reason. */
void found_say_unseen(const struct found *f, const struct dance_text *text)
{
    for (int i = 0; i < f->unseen_count; i++) {
        bool told = false;
        for (int k = 0; k < i; k++) told |= !strcmp(f->unseen[k].why, f->unseen[i].why);
        if (told) continue;
        size_t length = strlen(f->unseen[i].why);    /* some end with a full stop */
        printf("    not looked at, %.*s:", (int)(length && f->unseen[i].why[length - 1] == '.' ? length - 1 : length), f->unseen[i].why);
        for (int k = i; k < f->unseen_count; k++) {
            if (strcmp(f->unseen[k].why, f->unseen[i].why)) continue;
            printf("%s %s, ", k == i ? "" : ";", f->unseen[k].who);
            if (f->unseen[k].only) printf("in %d frames, ", f->unseen[k].only);
            printf("%s, ", found_in_outfit(f->unseen[k].outfit));
            say_moment(f->unseen[k].frames, text, false);
        }
        printf("\n");
    }
}

void found_join_each(struct found *f) { join_near(f, true); }
void found_join(struct found *f)
{
    join_near(f, false);
    leave_section(f);
    join_outfits(f);
    if (f->fault_count) qsort(f->faults, f->fault_count, sizeof *f->faults, by_moment);
}
int found_count(const struct found *f)
{
    int count = 0;
    for (int i = 0; i < f->fault_count; i++) count += !f->faults[i].too_short;
    return count;
}

void found_say_faults(const struct found *f, const struct dance_text *text)
{
    for (int too_short = 0; too_short < 2; too_short++) for (int i = 0; i < f->fault_count; i++) {
        if (f->faults[i].too_short != (bool)too_short) continue;
        printf(too_short ? "    too short to count: " : "    ");
        say_fault(f, &f->faults[i], text);
    }
}

enum verdict found_say(struct found *f, const struct dance_text *text)
{
    found_join(f);
    const int count = found_count(f);
    enum verdict verdict = count ? FAULTS : f->unseen_count || !f->looked ? NOT_ALL_MEASURED : ALL_WELL;
    char state[32];
    if (count) sprintf_s(state, sizeof state, "%d " SAYS_FAULT "%s", count, count > 1 ? "S" : "");
    else strcpy_s(state, sizeof state, verdict == ALL_WELL ? "ok" : f->looked ? "NOT ALL SEEN" : "NOT MEASURED");
    printf("%-14s%s: at %s %g %s\n", state, f->limit->what, f->limit->at_least ? "least" : "most", f->limit->most * f->limit->units, f->limit->unit);
    if (!count && f->most.who[0] && f->most.much > 0) { printf("    the %s is ", f->limit->at_least ? "least" : "most"); say_fault(f, &f->most, text); }
    found_say_faults(f, text);
    found_say_unseen(f, text);
    return verdict;
}
