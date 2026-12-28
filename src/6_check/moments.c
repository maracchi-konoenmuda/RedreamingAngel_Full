/* moments.c: holds single moments of a section against the video, in a table and in two pictures of each.
 * In:     the scene with its section, and frames of the timeline; or none, and then it chooses four
 * Out:    the table in words; the pictures, by shown.c
 * Test:   tests/6_check/test_place.c */
#include "moments.h"
#include "limits.h"
#include "shown.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { CHOSEN = 4 };    /* so many it chooses by itself: enough that no quarter of a section goes unseen, and few enough to be looked at */
enum { APART = FRAMES_A_SECOND / 2 };    /* frames that these are apart at least: two just before and just after the border of two quarters would show the same */

bool moments_read(const wchar_t *at, struct moments *m)
{
    m->count = 0;
    for (;; at++) {
        wchar_t *end;
        double number = wcstod(at, &end), seconds = 0;
        if (end == at || number < 0 || m->count == MOST_MOMENTS) return false;
        bool as_time = *end == L':';
        if (as_time) { at = end + 1; seconds = wcstod(at, &end); }
        if (end == at || seconds < 0) return false;
        m->frames[m->count++] = (int)lrint(as_time ? (number * 60 + seconds) * FRAMES_A_SECOND : number);
        at = end;
        if (!*at) return true;
        if (*at != L',') return false;
    }
}

/* In the default outfit; in the other one if she cannot be shown in that. */
static const struct measured *measured_of(const struct scene *s, int dancer)
{
    for (int outfit = 0; outfit < OUTFITS; outfit++) if (s->bodies[dancer][outfit].is_there) return &s->measured[dancer][outfit];
    return NULL;
}

static int reading_at(const struct scene *s, int timeline)
{
    for (int i = 0; i < s->text->reading_count; i++) if (s->is_read[i] && timeline >= s->text->readings[i].frames.first && timeline <= s->text->readings[i].frames.last) return i;
    return -1;
}

/* Gives back how many of them can be held against their dancers. A hidden dancer is there too, as far as it was read. */
static int take_moment(const struct scene *s, int which, int timeline, struct moment *m)
{
    int count = 0;
    *m = (struct moment){ .frame = timeline };
    for (int i = 0; i < s->text->dancer_count; i++) {
        const struct measured *measured = measured_of(s, i);
        m->there[i] = measured && !held_not(s, which, i) && held_take(s, which, i, measured, timeline - dance_text_frame(s->text->begins), &m->held[i]);
        count += m->there[i];
    }
    return count;
}

/* How far the joints that the picture shows are off, on the whole, pixels. */
static double off_there(const struct scene *s, const struct moment *m)
{
    double sum = 0;
    for (int i = 0; i < s->text->dancer_count; i++) for (int k = 0; k < HELD_JOINT_COUNT && m->there[i]; k++) for (int side = 0; side < (HELD_JOINTS[k].joint < THIGH ? 1 : SIDES); side++) {
        int joint = joint_of(HELD_JOINTS[k].joint, side);
        double off[2];
        shown_off(&m->held[i], joint, off);
        if (m->held[i].laid->shown[joint][m->held[i].picture] && !isnan(off[0])) sum += hypot(off[0], off[1]);
    }
    return sum;
}

/* From each quarter of the section the moment in which the most is off. */
static struct moments choose(const struct scene *s)
{
    struct moments chosen = { 0 };
    int first = s->section.first + dance_text_frame(s->text->begins), count = s->section.last - s->section.first + 1;
    for (int k = 0; k < CHOSEN; k++) {
        double most = -1;
        int from = first + k * count / CHOSEN;
        if (chosen.count) from = max(from, chosen.frames[chosen.count - 1] + APART);
        for (int f = from; f < first + (k + 1) * count / CHOSEN; f++) {
            struct moment m;
            int which = reading_at(s, f);
            if (which < 0 || !take_moment(s, which, f, &m)) continue;
            double off = off_there(s, &m);
            if (off <= most) continue;
            if (most < 0) chosen.count++;
            most = off;
            chosen.frames[chosen.count - 1] = f;
        }
    }
    return chosen;
}

/* ---- The table ---- */

static struct vec spot_of(const struct moment *m, int dancer, bool hers) { return held_feet(hers ? m->held[dancer].hers : m->held[dancer].theirs); }

/* Their names in the order in which they stand. */
static void say_order(const struct dance_text *t, const struct moment *m, bool hers, bool to_the_back)
{
    int left[MOST_DANCERS], count = 0;
    for (int i = 0; i < t->dancer_count; i++) if (m->there[i]) left[count++] = i;
    for (int n = count; n > 0; n--) {
        int next = 0;
        for (int i = 1; i < n; i++) {
            struct vec a = spot_of(m, left[i], hers), b = spot_of(m, left[next], hers);
            if (to_the_back ? a.z < b.z : a.x < b.x) next = i;
        }
        printf("%s%s", n < count ? " < " : "", t->dancers[left[next]].name);
        left[next] = left[n - 1];
    }
}

static void say_dancer(const struct scene *s, int which, const struct moment *m, int dancer)
{
    const struct held *h = &m->held[dancer];
    struct vec theirs = spot_of(m, dancer, false), hers = spot_of(m, dancer, true);
    struct unsure sure = held_unsure(h);
    printf("  %-10s stands at %5.2f, %4.2f, the dancer at %5.2f, %4.2f: %3.0f cm to the right, %3.0f to the back, which is sure to %.0f; faces %4.0f, the dancer %4.0f%s\n", s->text->dancers[dancer].name,
           hers.x, hers.z, theirs.x, theirs.z, (hers.x - theirs.x) * 100, (hers.z - theirs.z) * 100, (sure.most - sure.least) / 2 * 100, held_faces(h->hers), held_faces(h->theirs),
           s->readings[which][dancer].hidden[h->picture] ? " (the dancer is hidden: a guess)" : "");
    for (int side = 0; side < SIDES; side++) {
        struct vec a = held_foot(h->hers, side), b = held_foot(h->theirs, side);
        printf("  %-10s %s foot at %5.2f, %4.2f, the dancer's at %5.2f, %4.2f", "", side ? "right" : "left ", a.x, a.z, b.x, b.z);
        if (s->readings[which][dancer].feet[side].stands[h->picture]) printf(", which stands %.0f cm further back by the shoe in the picture", h->laid->further[side][h->picture] * 100);
        printf("\n");
    }
    printf("  %-10s joints, pixels to the right and down, ~ is hidden:", "");
    for (int k = 0; k < HELD_JOINT_COUNT; k++) {
        printf("%s %s", k ? "," : "", HELD_JOINTS[k].name);
        for (int side = 0; side < (HELD_JOINTS[k].joint < THIGH ? 1 : SIDES); side++) {
            int joint = joint_of(HELD_JOINTS[k].joint, side);
            double off[2];
            shown_off(h, joint, off);
            printf(" %s%s%+.0f %+.0f", HELD_JOINTS[k].joint < THIGH ? "" : side ? "R " : "L ", h->laid->shown[joint][h->picture] ? "" : "~", off[0], off[1]);
        }
    }
    printf("\n");
}

static void say_moment_of(const struct scene *s, int which, const struct moment *m)
{
    const struct dance_text *t = s->text;
    int begins = dance_text_frame(t->begins);
    printf("At ");
    say_moment((struct frames){ m->frame - begins, m->frame - begins }, t, true);
    printf(", on the studio's floor: metres to the right of the camera and away from it\n");
    for (int i = 0; i < t->dancer_count; i++) if (m->there[i]) say_dancer(s, which, m, i);
        else printf("  %-10s cannot be held against the dancer%s%s\n", t->dancers[i].name, held_not(s, which, i) ? ", " : "", held_not(s, which, i) ? held_not(s, which, i) : "");
    for (int i = 0; i < t->dancer_count; i++) for (int k = i + 1; k < t->dancer_count; k++) if (m->there[i] && m->there[k])
        printf("  %s and %s are %.2f m apart, the dancers %.2f\n", t->dancers[i].name, t->dancers[k].name, long_is(minus(spot_of(m, i, true), spot_of(m, k, true))), long_is(minus(spot_of(m, i, false), spot_of(m, k, false))));
    for (int back = 0; back < 2; back++) {
        printf("  from %s: ours ", back ? "front to back" : "left to right");
        say_order(t, m, true, back);
        printf("; the dancers ");
        say_order(t, m, false, back);
        printf("\n");
    }
}

static bool draw_moment(const struct scene *s, const struct moment *m, const wchar_t *folder)
{
    static const wchar_t *const NAMES[] = { L"floor from above", L"over the video" };
    bool right = true;
    for (int which = 0; which < _countof(NAMES); which++) {
        wchar_t path[2 * MAX_PATH];
        char why[REASON_ROOM];
        swprintf_s(path, _countof(path), L"%s\\frame %d, %s.png", folder, m->frame, NAMES[which]);
        bool made = which ? shown_over(s, m, folder, path, why) : shown_floor(s->text, m, path, why);
        if (made) printf("  %ls\n", path); else printf("  NOT made: %ls: %s\n", path, why);
        right &= made;
    }
    return right;
}

bool moments_show(const struct scene *s, const struct moments *asked, const wchar_t *folder)
{
    if (s->is_clip) { printf("The game's own clip is danced here, not the video's dance: no moment of it is held against the video.\n"); return !asked->count; }
    int first = s->section.first + dance_text_frame(s->text->begins), last = s->section.last + dance_text_frame(s->text->begins);
    struct moments all = asked->count ? *asked : choose(s);
    bool right = true;
    if (!all.count) printf("No moment of this section can be held against the video.\n");
    if (folder && !CreateDirectoryW(folder, NULL) && GetLastError() != ERROR_ALREADY_EXISTS) { printf("The folder %ls cannot be made.\n", folder); return false; }
    for (int i = 0; i < all.count; i++) {
        struct moment m;
        int which = all.frames[i] < first || all.frames[i] > last ? -1 : reading_at(s, all.frames[i]);
        if (which < 0) { printf("Frame %d is not of this section, or the dance does not go by the video there.\n", all.frames[i]); right &= asked->count == 0; continue; }
        if (!take_moment(s, which, all.frames[i], &m)) { printf("At frame %d nobody can be held against the video, %s.\n", all.frames[i], held_not(s, which, 0) ? held_not(s, which, 0) : "as there is no picture of it"); right = false; continue; }
        say_moment_of(s, which, &m);
        if (folder) right &= draw_moment(s, &m, folder);
        printf("\n");
    }
    return right;
}
