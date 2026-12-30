/* scene.c: opens and measures all that the checks look at.
 * In:     the dance's text and the private files it names
 * Out:    what was measured of each dancer in each outfit, or why she cannot be looked at
 * Test:   tests/6_check/test_check.c */
#include "scene.h"
#include "alike.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { READ_AROUND = 2 * FRAMES_A_SECOND };    /* frames; a step that begins in one section ends no further into the next */

static bool same_file(const wchar_t *a, const wchar_t *b) { return a && b && !wcscmp(a, b); }
/* Whether she is the same in both dances but for how she moves; then what was measured of one goes for the other too. */
static bool is_like(const struct scene *beside, int dancer, int outfit, const struct dancer_text *who)
{
    if (!beside || dancer >= beside->text->dancer_count || !beside->bodies[dancer][outfit].is_there) return false;
    const struct dancer_text *she = &beside->text->dancers[dancer];
    return same_file(she->file, who->file) && !strcmp(she->takes_off, who->takes_off) && she->mark_x == who->mark_x && she->mark_z == who->mark_z && (outfit == OUTFIT_DEFAULT || same_file(outfit == OUTFIT_MOONLIT ? she->outfit : she->further_outfit, outfit == OUTFIT_MOONLIT ? who->outfit : who->further_outfit));
}

void scene_open(struct scene *s, const struct dance_text *text, const wchar_t *data, const struct scene *beside)
{
    s->text = text;
    s->data = data;
    for (int i = 0; i < text->dancer_count; i++) {
        const struct dancer_text *who = &text->dancers[i];
        struct body *bodies = s->bodies[i];
        body_open(data, who->file, who->dance, who->takes_off, NULL, &bodies[OUTFIT_DEFAULT]);
        if (who->outfit) body_open(data, who->outfit, who->outfit_dance, NULL, &bodies[OUTFIT_DEFAULT], &bodies[OUTFIT_MOONLIT]);
        const bool gives = who->chest_gives > 0;
        if (gives && who->further_outfit) body_open(data, who->further_outfit, NULL, NULL, &bodies[OUTFIT_DEFAULT], &bodies[OUTFIT_FURTHER]);
        for (int outfit = 0; gives && outfit < OUTFITS_WORN; outfit++) {
            if (!bodies[outfit].is_there) continue;
            /* How a chest gives way is evened over the whole dance, so it is the same only if all of that is. */
            if (is_like(beside, i, outfit, who) && beside->in_chests[i][outfit].frames && alike_all(&bodies[outfit].dance.clip, &beside->bodies[i][outfit].dance.clip)) in_chest_take_over(&beside->in_chests[i][outfit], &s->in_chests[i][outfit]);
            else in_chest_measure(&bodies[outfit], &s->in_chests[i][outfit]);
        }
        for (int outfit = 0; outfit < OUTFITS; outfit++)
            if (bodies[outfit].is_there) measure(&bodies[outfit], (struct spot){ who->mark_x, who->mark_z, 0 }, is_like(beside, i, outfit, who) ? &(struct like){ &beside->bodies[i][outfit], &beside->measured[i][outfit] } : NULL, &s->measured[i][outfit]);
    }
}

void scene_close(struct scene *s)
{
    for (int i = 0; i < MOST_DANCERS; i++)
        for (int outfit = OUTFITS_WORN - 1; outfit >= 0; outfit--) {    /* the default last, as the others lead into it */
            in_chest_free(&s->in_chests[i][outfit]);
            if (outfit < OUTFITS) measured_free(&s->measured[i][outfit]);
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

void scene_choose(struct scene *s, int section)
{
    const struct section *it = &s->text->sections[section];
    int ends = longest_dance(s) - 1;
    s->is_clip = it->accepted == WAY_OUT_OPEN;
    s->section = scene_frames(s, (struct frames){ dance_text_first_frame(s->text, it->first), dance_text_first_frame(s->text, it->last + 1) - 1 });
    if (!section) s->section.first = 0;
    if (section == s->text->section_count - 1 && ends >= s->section.first) s->section.last = ends;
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
