/* news.c: says at each wish what the check would find of how the three move and hold themselves, and that it did not find when the dance was opened.
 * In:     the readings of the video; where the joints of all three are on the stage, and which way their faces look
 * Out:    in plain words what is new against then, and what is gone
 * Test:   tests/2_wish/test_news.c
 *
 * It asks the very checks of check.exe, so whoever tries a line sees at once what these would say many minutes later. They need no more than joints and faces; what needs skin and clothes is left
 * to check.exe. As in beside.c nothing else of the check is seen outside of this file. */
#include "news.h"
#include "../6_check/checks.h"
#include "../6_check/compared.h"
#include "../6_check/limits.h"
#include "../6_check/stands.h"
#include "memory.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const struct check ASKED[] = {
    { &TREMBLES, look_for_trembling_joints }, { &TWITCHES, look_for_twitches }, { &HIPS_BRAKE, look_for_braking_hips }, { &STANDS_BENT, look_for_standing_knees }, { &HIPS_ELSEWHERE, look_for_height_of_hips },
    { &BODY_OFF_FEET, look_for_body_over_feet }, { &LEGS_APART, look_for_legs_apart }, { &BOUNCE_KEPT, look_for_little_bounce }, { &HOP_MISSING, look_for_missing_hops },
    { &FACE_TURNED, look_for_faces_turned }, { &EYES_ASIDE, look_for_eyes_aside },
};
enum { ASKED_COUNT = _countof(ASKED) };

/* Only a stretch of the dance is known. For the check the dance begins with that, or it would take feet to stand as high as they are in frames that are only made up. */
struct news { struct scene scene; struct dance_text text; double later; bool has_before; struct found before[ASKED_COUNT]; };    /* later: s, by which it so begins */

static void take_text(struct news *s, const struct dance_text *text)
{
    s->text = *text;
    s->text.begins += s->later;
    s->scene.text = &s->text;
}

struct news *news_open(const struct dance_text *text, const wchar_t *data, int first, struct frames of, const struct vec (*built)[ALL_JOINTS])
{
    struct news *s = room_for(1, sizeof *s);
    struct scene *scene = &s->scene;
    s->later = (double)first / FRAMES_A_SECOND;
    take_text(s, text);
    scene->data = data;
    scene->section = scene_frames(scene, of);
    for (int i = 0; i < text->section_count; i++) {          /* if any of it is the game's own clip, nothing of it is held against the video */
        const struct section *it = &text->sections[i];
        const bool touches = dance_text_first_frame(text, it->first) <= of.last && dance_text_first_frame(text, it->last + 1) > of.first;
        scene->is_clip |= touches && it->accepted == WAY_OUT_OPEN;
    }
    scene_read(scene);
    for (int i = 0; i < text->dancer_count; i++) {
        scene->bodies[i][OUTFIT_DEFAULT].is_there = true;    /* nothing but the joints is asked of her */
        for (int j = 0; j < JOINTS; j++) scene->measured[i][OUTFIT_DEFAULT].built[j] = (struct vector){ (float)built[i][j].x, (float)built[i][j].y, (float)built[i][j].z };
    }
    return s;
}

static struct vector shortly(struct vec v) { return (struct vector){ (float)v.x, (float)v.y, (float)v.z }; }

void news_take(struct news *s, int dancer, const struct on_view *as)
{
    struct measured *m = &s->scene.measured[dancer][OUTFIT_DEFAULT];
    if (!m->frames) {
        m->frames = as->count;
        for (int j = 0; j < JOINTS; j++) m->joints[j] = room_for(as->count, sizeof *m->joints[j]);
        m->face_left = room_for(as->count, sizeof *m->face_left);
        m->eyes_aside = room_for(as->count, sizeof *m->eyes_aside);
    }
    for (int f = 0; f < as->count; f++) {
        for (int j = 0; j < JOINTS; j++) m->joints[j][f] = shortly(as->joints[(size_t)j * as->count + f]);
        m->face_left[f] = shortly(as->left[f]);
        m->eyes_aside[f] = (float)as->aside[f];
    }
    for (int side = 0; side < SIDES; side++) stands_take(m, side);
}

static void say(char *says, size_t room, const char *form, ...)
{
    const size_t length = strlen(says);
    va_list with;
    va_start(with, form);
    _vsnprintf_s(says + length, room - length, _TRUNCATE, form, with);
    va_end(with);
}
static void say_each(const struct found *f, const char *word, int begins, char *says, size_t room)
{
    for (int i = 0; i < f->fault_count; i++) {
        const struct fault *it = &f->faults[i];
        say(says, room, "  %s: %s, %s%s%d to %d, %.1f %s where %.1f is the most", word, it->who, it->what, it->what[0] ? "; frames " : "frames ", it->frames.first + begins, it->frames.last + begins, it->much * f->limit->units,
            f->limit->unit, f->limit->most * f->limit->units);
        if (it->is_worse) say(says, room, ", and %.1f before", it->before * f->limit->units);
        say(says, room, "\n");
    }
}

/* Where nobody can say how it is; what an earlier check has said of the same frames is not said again. In another outfit she is never looked at here. */
static void say_unseen(const struct found *checks, int nth, int begins, char *says, size_t room)
{
    for (int i = 0; i < checks[nth].unseen_count; i++) {
        const struct unseen *it = &checks[nth].unseen[i];
        bool is_said = it->outfit != OUTFIT_DEFAULT;
        for (int k = 0; k <= nth && !is_said; k++) for (int m = 0; m < (k < nth ? checks[k].unseen_count : i); m++) {
            const struct unseen *other = &checks[k].unseen[m];
            is_said |= other->frames.first == it->frames.first && other->frames.last == it->frames.last && !strcmp(other->who, it->who) && !strcmp(other->why, it->why);
        }
        if (is_said) continue;
        say(says, room, "  not looked at, %s: %s, ", it->why, it->who);
        if (it->only) say(says, room, "%d of the ", it->only);
        say(says, room, "frames %d to %d\n", it->frames.first + begins, it->frames.last + begins);
    }
}

void news_tell(struct news *s, const struct dance_text *text, char *says, size_t room)
{
    take_text(s, text);
    const int begins = dance_text_frame(s->text.begins);
    const bool is_first = !s->has_before;
    int count[SORTS] = { 0 };
    says[0] = 0;
    for (int i = 0; i < ASKED_COUNT; i++) {
        struct found now, sorted[SORTS];
        found_begin(&now, ASKED[i].limit, s->scene.section);
        ASKED[i].look(&s->scene, &now);
        if (is_first) { s->before[i] = now; say_unseen(s->before, i, begins, says, room); }
        compared_sort(is_first ? &s->before[i] : &now, &s->before[i], sorted);
        say_each(&sorted[SORT_NEW], "NEW", begins, says, room);
        say_each(&sorted[SORT_GONE], "gone", begins, says, room);
        for (int k = 0; k < SORTS; k++) { count[k] += found_count(&sorted[k]); found_end(&sorted[k]); }
        if (!is_first) found_end(&now);
    }
    if (is_first) say(says, room, "how they move and hold themselves: %d faults as it was opened\n", count[SORT_KNOWN]);
    else say(says, room, "how they move and hold themselves: %d new, %d gone, %d as when it was opened\n", count[SORT_NEW], count[SORT_GONE], count[SORT_KNOWN]);
    s->has_before = true;
}
