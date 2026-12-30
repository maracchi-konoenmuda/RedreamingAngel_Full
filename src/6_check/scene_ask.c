/* scene_ask.c: what the checks ask of a scene that is there: which readings its section needs, and what was measured of whom.
 * In:     the dance's text, the section, and what was measured
 * Out:    the readings, opened; what was measured of a dancer in an outfit, or why she cannot be looked at
 * Test:   tests/6_check/test_check.c
 *
 * It stands apart from scene.c so that src/2_wish/steady.c can ask the checks about joints that it has worked out itself, without files of dances and their skin. */
#include "scene.h"
#include <stdio.h>
#include <string.h>

enum { READ_AROUND = 2 * FRAMES_A_SECOND };    /* frames; a step that begins in one section ends no further into the next */

/* The dance's first frame is shown in this one of the timeline, which counts from the song's beginning; so they differ by it. */
struct frames scene_frames(const struct scene *s, struct frames timeline)
{
    int begins = dance_text_frame(s->text->begins);
    return (struct frames){ timeline.first - begins, timeline.last - begins };
}

bool scene_needs(const struct scene *s, int reading)
{
    struct frames frames = scene_frames(s, s->text->readings[reading].frames);
    return frames.last >= s->section.first - READ_AROUND && frames.first <= s->section.last + READ_AROUND;
}

void scene_read(struct scene *s)
{
    for (int i = 0; i < s->text->reading_count; i++) {
        if (s->is_read[i] || !scene_needs(s, i)) continue;
        if (!readings_open(s->text, &s->text->readings[i], s->data, s->readings[i]) && !s->is_told_still) {
            printf("nothing says how the video's camera moved: it is taken as still\n");
            s->is_told_still = true;
        }
        s->is_read[i] = true;
    }
}

void scene_not(const struct scene *s, struct found *found, int outfit, const char *who, const char *why) { found_not(found, s->section.first, s->section.last, outfit, who, why); }

bool scene_shows(const struct scene *s, int dancer, int outfit, struct found *found)
{
    const struct body *b = &s->bodies[dancer][outfit];
    const char *name = s->text->dancers[dancer].name;
    if (outfit == OUTFIT_MOONLIT && !s->text->dancers[dancer].outfit) { scene_not(s, found, outfit, name, "as the dance's text names no other outfit of hers"); return false; }
    if (outfit == OUTFIT_FURTHER && !s->text->dancers[dancer].further_outfit) return false;
    if (!b->is_there) {
        char why[REASON_ROOM + 32];
        sprintf_s(why, sizeof why, "as she cannot be shown: %s", b->why);
        scene_not(s, found, outfit, name, why);
    }
    return b->is_there;
}

const struct measured *scene_look(const struct scene *s, int dancer, int outfit, struct found *found)
{
    if (!scene_shows(s, dancer, outfit, found)) return NULL;
    const struct measured *m = &s->measured[dancer][outfit];
    if (m->frames <= s->section.last) found_not(found, m->frames, s->section.last, outfit, s->text->dancers[dancer].name, "as her dance is over before");
    return m;
}

void scene_whose(const struct scene *s, int dancer, int side, const char *part, char who[WHO_ROOM])
{
    const char *name = s->text->dancers[dancer].name;
    if (side == SOMEBODY) strcpy_s(who, WHO_ROOM, name);
    else sprintf_s(who, WHO_ROOM, "%s's %s %s", name, side == LEFT ? "left" : "right", part);
}
