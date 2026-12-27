/* scene.c: opens and measures all that the checks look at.
 * In:     the dance's text and the private files it names
 * Out:    what was measured of each dancer in each outfit, or why she cannot be looked at
 * Test:   tests/6_check/test_check.c */
#include "scene.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { READ_AROUND = 2 * FRAMES_A_SECOND };    /* frames; a step that begins in one section ends no further into the next */
static const double SAME_FRAME = 1e-6;    /* of a frame; a bar that begins this little after one begins with it, as in the viewer */

void scene_open(struct scene *s, const struct dance_text *text, const wchar_t *data)
{
    s->text = text;
    s->data = data;
    for (int i = 0; i < text->dancer_count; i++) {
        const struct dancer_text *who = &text->dancers[i];
        struct body *bodies = s->bodies[i];
        body_open(data, who->file, who->dance, NULL, &bodies[OUTFIT_DEFAULT]);
        if (who->outfit) body_open(data, who->outfit, who->outfit_dance, &bodies[OUTFIT_DEFAULT], &bodies[OUTFIT_MOONLIT]);
        for (int outfit = 0; outfit < OUTFITS; outfit++)
            if (bodies[outfit].is_there) measure(&bodies[outfit], (struct spot){ who->mark_x, who->mark_z, 0 }, &s->measured[i][outfit]);
    }
}

void scene_close(struct scene *s)
{
    for (int i = 0; i < MOST_DANCERS; i++)
        for (int outfit = OUTFITS - 1; outfit >= 0; outfit--) {    /* the default last, as the other leads into it */
            measured_free(&s->measured[i][outfit]);
            body_close(&s->bodies[i][outfit]);
        }
    for (int i = 0; i < MOST_READINGS; i++) if (s->is_read[i]) readings_close(s->readings[i], s->text->dancer_count);
}

static int longest_dance(const struct scene *s)
{
    int frames = 0;
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) frames = max(frames, s->measured[i][outfit].frames);
    return frames;
}

/* The dance's first frame is shown in this one of the timeline, which counts from the song's beginning; so they differ by it. */
static int first_whole_frame(const struct scene *s, int bar)
{
    return (int)ceil(dance_text_bar(s->text, bar) * FRAMES_A_SECOND - SAME_FRAME) - dance_text_frame(s->text->begins);
}

struct frames scene_frames(const struct scene *s, struct frames timeline)
{
    int begins = dance_text_frame(s->text->begins);
    return (struct frames){ timeline.first - begins, timeline.last - begins };
}

void scene_choose(struct scene *s, int section)
{
    const struct section *it = &s->text->sections[section];
    int ends = longest_dance(s) - 1;
    s->section = (struct frames){ section ? first_whole_frame(s, it->first) : 0, first_whole_frame(s, it->last + 1) - 1 };
    if (section == s->text->section_count - 1 && ends >= s->section.first) s->section.last = ends;
    for (int i = 0; i < s->text->reading_count; i++) {
        struct frames frames = scene_frames(s, s->text->readings[i].frames);
        if (s->is_read[i] || frames.last < s->section.first - READ_AROUND || frames.first > s->section.last + READ_AROUND) continue;
        readings_open(s->text, &s->text->readings[i], s->data, s->readings[i]);
        s->is_read[i] = true;
    }
}

const struct measured *scene_look(const struct scene *s, int dancer, int outfit, struct found *found)
{
    const struct body *b = &s->bodies[dancer][outfit];
    const char *name = s->text->dancers[dancer].name;
    if (outfit == OUTFIT_MOONLIT && !s->text->dancers[dancer].outfit) return NULL;
    if (!b->is_there) {
        char why[REASON_ROOM + 32];
        sprintf_s(why, sizeof why, "as she cannot be shown: %s", b->why);
        found_not(found, s->section.first, s->section.last, outfit, name, why);
        return NULL;
    }
    const struct measured *m = &s->measured[dancer][outfit];
    if (m->frames <= s->section.last) found_not(found, m->frames, s->section.last, outfit, name, "as her dance is over before");
    return m;
}

void scene_whose(const struct scene *s, int dancer, int side, const char *part, char who[WHO_ROOM])
{
    const char *name = s->text->dancers[dancer].name;
    if (side == SOMEBODY) strcpy_s(who, WHO_ROOM, name);
    else sprintf_s(who, WHO_ROOM, "%s's %s %s", name, side == LEFT ? "left" : "right", part);
}
