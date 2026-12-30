/* compared.c: holds what a check found in a dance against what it found in another one, and says only what is new.
 * In:     what the same check found in the same section of both dances
 * Out:    lines of text: how many faults are known from the other dance and how many are gone, and in full what is new
 * Test:   tests/6_check/test_check_against.c
 *
 * All is held against each other in one outfit, and of what is told as one fault bone by bone: a new one is not to hide behind one that is known. Only then is it joined, as it is
 * without another dance. */
#include "compared.h"
#include "even.h"
#include "memory.h"
#include "said_words.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

/* Of the limit: no more than so much worse than in the other dance is no news. What is made anew comes out a little otherwise, also beside what was changed: 0.1 of 3 mm
 * in a chest. And no limit is known to be right to within less. */
static const double WORSE_BY = 0.1;
enum { GONE_NAMED = 3 };                     /* of those that are gone; with more the line gets too long */

static double margin_of(const struct limit *limit) { return limit->worse > 0 ? limit->worse : WORSE_BY * limit->most; }

/* Also if one begins right where the other ends. */
static bool touch(struct frames a, struct frames b) { return a.first <= b.last + 1 && b.first <= a.last + 1; }

static bool same_spot(const struct limit *limit, const struct fault *a, const struct fault *b)
{
    return a->outfit == b->outfit && !strcmp(a->who, b->who) && (!found_names_bones(limit) || !strcmp(a->what, b->what)) && touch(a->frames, b->frames);
}

/* The worst of those that are at the same spot as it, by that side of hers; NULL if there is none. What is too short to count is none for one that counts. */
static const struct fault *worst_like(const struct found *these, const struct fault *it, int side)
{
    const struct fault *worst = NULL;
    for (int i = 0; i < these->fault_count; i++) {
        const struct fault *one = &these->faults[i];
        if ((one->too_short && !it->too_short) || !same_spot(these->limit, one, it)) continue;
        if (found_beyond(these->limit, one->by[side]) > (worst ? found_beyond(these->limit, worst->by[side]) : 0)) worst = one;
    }
    return worst;
}

/* If it is new: by which side of hers, and what there was before. */
static bool is_new(const struct found *other, struct fault *it)
{
    for (int side = 0; side < SIDES; side++) {
        double much = found_beyond(other->limit, it->by[side]);
        if (!(much > 0)) continue;
        const struct fault *known = worst_like(other, it, side);
        if (known && much <= found_beyond(other->limit, known->by[side]) + margin_of(other->limit)) continue;
        it->new_by = side;
        it->is_worse = known != NULL;
        if (known) it->before = known->by[side];
        return true;
    }
    return false;
}

static bool is_still_there(const struct found *now, const struct fault *it)
{
    for (int side = 0; side < SIDES; side++) if (worst_like(now, it, side)) return true;
    return false;
}

static void keep(struct found *these, const struct fault *it)
{
    these->faults = more_room(these->faults, these->fault_count, sizeof *it);
    these->faults[these->fault_count++] = *it;
}

/* ---- What could not be looked at ---- */

/* Whether whoever could not be looked at is that one, or she of whom that is a part. */
static bool takes_in(const char *who, const char *part)
{
    size_t length = strlen(who);
    return !strncmp(who, part, length) && (!part[length] || part[length] == '\'' || part[length] == ',');
}

/* Those of its frames in which the other dance could be looked at. */
static void keep_unseen(struct found *fresh, const struct found *other, const struct unseen *it)
{
    int count = it->frames.last - it->frames.first + 1;
    bool *news = room_for(count, sizeof *news), any = false;
    for (int f = 0; f < count; f++) news[f] = true;
    for (int i = 0; i < other->unseen_count; i++) {
        const struct unseen *one = &other->unseen[i];
        if (one->outfit != it->outfit || !takes_in(one->who, it->who)) continue;
        bool covers = one->frames.first <= it->frames.first && one->frames.last >= it->frames.last;
        if (one->only && !(covers && it->only && one->only >= it->only)) continue;    /* nobody knows which frames these are */
        for (int f = max(one->frames.first, it->frames.first); f <= min(one->frames.last, it->frames.last); f++) news[f - it->frames.first] = false;
    }
    for (int f = 0; f < count; f++) any |= news[f];
    if (any && it->only) found_not_some(fresh, it->frames.first, it->frames.last, it->only, it->outfit, it->who, it->why);
    else for (struct run r = { 0 }; next_run(news, count, &r);) found_not(fresh, it->frames.first + r.first, it->frames.first + r.after - 1, it->outfit, it->who, it->why);
    free(news);
}

/* Whether a name is in both: "Eldreda's left arm" and "the arms of Eldreda and Lindverne". Of all that is told of whom, only names have capitals. */
static bool share_a_name(const char *a, const char *b)
{
    for (const char *at = a; *at; at++) {
        if (!isupper((unsigned char)*at) || (at > a && isalpha((unsigned char)at[-1]))) continue;
        size_t length = 1;
        while (isalpha((unsigned char)at[length])) length++;
        for (const char *in = b; *in; in++) if (!strncmp(in, at, length) && !isalpha((unsigned char)in[length])) return true;
    }
    return false;
}
static bool is_lost(const struct found *fresh, const struct fault *it)
{
    for (int i = 0; i < fresh->unseen_count; i++) if (fresh->unseen[i].outfit == it->outfit && share_a_name(it->who, fresh->unseen[i].who) && touch(fresh->unseen[i].frames, it->frames)) return true;
    return false;
}

/* ---- What it says ---- */

static void say_gone(const struct found *gone, const struct dance_text *text)
{
    int left = found_count(gone), named = 0;
    printf(", %d gone", left);
    for (int i = 0; i < gone->fault_count && named < GONE_NAMED; i++) {
        const struct fault *it = &gone->faults[i];
        if (it->too_short) continue;
        const char *bone = found_names_bones(gone->limit) ? it->what : "";
        printf("%s%s%s%s, %s, ", named++ ? "; " : " (", it->who, bone[0] ? ", " : "", bone, found_in_outfit(it->outfit));
        say_moment(it->frames, text, false);
    }
    if (left > named) printf("; and %d more", left - named);
    if (named) printf(")");
}

void compared_sort(struct found *now, struct found *other, struct found kinds[SORTS])
{
    for (int i = 0; i < SORTS; i++) found_begin(&kinds[i], now->limit, now->section);
    found_join_each(now);
    found_join_each(other);
    for (int i = 0; i < now->unseen_count; i++) keep_unseen(&kinds[SORT_NEW], other, &now->unseen[i]);
    for (int i = 0; i < now->fault_count; i++) keep(&kinds[is_new(other, &now->faults[i]) ? SORT_NEW : SORT_KNOWN], &now->faults[i]);
    for (int i = 0; i < other->fault_count; i++) {
        const struct fault *it = &other->faults[i];
        if (!it->too_short && !is_still_there(now, it)) keep(&kinds[is_lost(&kinds[SORT_NEW], it) ? SORT_LOST : SORT_GONE], it);
    }
    for (int i = 0; i < SORTS; i++) found_join(&kinds[i]);
}

enum verdict compared_say(struct found *now, struct found *other, const struct dance_text *text, struct tally *tally)
{
    struct found kinds[SORTS];
    compared_sort(now, other, kinds);
    const struct limit *limit = now->limit;
    const int count = found_count(&kinds[SORT_NEW]), known = found_count(&kinds[SORT_KNOWN]), lost = found_count(&kinds[SORT_LOST]);
    const bool all_seen = !kinds[SORT_NEW].unseen_count && (now->looked || !other->looked);
    char state[32];
    if (count) sprintf_s(state, sizeof state, "%d NEW " SAYS_FAULT "%s", count, count > 1 ? "S" : "");
    else strcpy_s(state, sizeof state, all_seen ? "nothing new" : now->looked ? "NOT ALL SEEN" : "NOT MEASURED");
    printf("%-14s%s: at %s %g %s: %d known", state, limit->what, limit->at_least ? "least" : "most", limit->most * limit->units, limit->unit, known);
    say_gone(&kinds[SORT_GONE], text);
    if (lost) printf(", %d not to be looked at any more", lost);
    printf("\n");
    found_say_faults(&kinds[SORT_NEW], text);
    found_say_unseen(&kinds[SORT_NEW], text);
    tally->known += known;
    tally->gone += found_count(&kinds[SORT_GONE]);
    tally->lost += lost;
    for (int i = 0; i < SORTS; i++) found_end(&kinds[i]);
    return count ? FAULTS : all_seen ? ALL_WELL : NOT_ALL_MEASURED;
}
