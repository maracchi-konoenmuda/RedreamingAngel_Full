/* hall_rig.c: reads where the game has the lamps, speakers and audience of its stage. It looks only for what is asked of the file, and does not read the rest of it.
 * In:     rig.json
 * Out:    all in the dance's axes, from the dance floor up, or in plain words what is wrong in the file
 * Test:   tests/5_play/test_hall_files.c
 *
 * In the file x goes to the audience's right, y up, and z to the back: x and z change their signs. */
#include "hall_rig.h"
#include "hall_text.h"
#include <stdlib.h>
#include <string.h>

static const float FURTHEST = 1e5f;        /* m; as in hall_part.c */
enum { SPOT = 0 };                         /* the game's number for a lamp with a cone; the others shine to all sides */

static const char *after(const char *from, const char *until, const char *word)    /* NULL if the word does not come before until */
{
    const char *found = from ? strstr(from, word) : NULL;
    return found && found < until ? found + strlen(word) : NULL;
}

/* The next numbers, whatever brackets lie between. NULL if there are not so many. */
static const char *numbers(const char *p, const char *until, float *to, int count)
{
    for (int i = 0; p && i < count; i++) {
        p += strcspn(p, "-0123456789");
        char *end;
        to[i] = strtof(p, &end);
        p = end == p || end > until || !(fabsf(to[i]) <= FURTHEST) ? NULL : end;
    }
    return p;
}

/* Where the list ends that begins before p. */
static const char *list_ends(const char *p)
{
    for (int deep = 1; *p; p++) if ((deep += (*p == '[') - (*p == ']')) == 0) break;
    return p;
}

static const char *read_lamp(const char *p, const char *until, struct rig_lamp *l)
{
    float kind, color[3], m[12];
    const char *name = after(p, until, ":"), *type = after(p, until, "\"type\"");
    if (!name || !type) return NULL;
    const char *background = strstr(name, "BG");
    l->behind = background && background < type;
    if (!numbers(type, until, &kind, 1) || !numbers(after(p, until, "\"color\""), until, color, 3)
        || !numbers(after(p, until, "\"intensity\""), until, &l->intensity, 1) || !numbers(after(p, until, "\"spot\""), until, &l->opens, 1)) return NULL;
    p = numbers(after(p, until, "\"m\""), until, m, _countof(m));
    if (!p) return NULL;
    l->to_all_sides = kind != SPOT;
    l->color = (float3){ color[0], color[1], color[2] };
    l->at = (float3){ -m[3], m[7] - GAME_FLOOR, -m[11] };
    l->way = unit_vector((float3){ -m[2], m[6], -m[10] });
    return p;
}

static bool read_lamps(const char *text, const char *all, struct hall_rig *rig)
{
    const char *p = after(after(after(text, all, "\"purple\""), all, "\"lights\""), all, "["), *end = p ? list_ends(p) : NULL;    /* the game has a blue set of lamps too; the accepted design is that of the purple one */
    if (!p) return false;
    while ((p = after(p, end, "\"name\"")) != NULL) {
        if (rig->lamp_count == MOST_RIG_LAMPS || (p = read_lamp(p, end, &rig->lamps[rig->lamp_count])) == NULL) return false;
        rig->lamp_count++;
    }
    return true;
}

static bool is_there(const struct hall_rig *rig, const struct matrix *m)    /* the game names most of them twice */
{
    for (int i = 0; i < rig->speaker_count; i++) {
        const struct matrix *o = &rig->speakers[i];
        if (nearbyintf(o->row[0][3]) == nearbyintf(m->row[0][3]) && nearbyintf(o->row[1][3]) == nearbyintf(m->row[1][3]) && nearbyintf(o->row[2][3]) == nearbyintf(m->row[2][3])) return true;
    }
    return false;
}

static bool read_speakers(const char *text, const char *all, struct hall_rig *rig)
{
    static const float IN_THE_MIDDLE = 1.5f;    /* m; the tower dead centre in front would hide the stage from the audience */
    const char *p = after(after(text, all, "\"speakers\""), all, "["), *end = p ? list_ends(p) : NULL;
    if (!p) return false;
    while (p + strcspn(p, "0123456789") < end) {
        float m[16];
        if ((p = numbers(p, end, m, _countof(m))) == NULL) return false;
        struct matrix at = { { { m[0], -m[1], m[2], -m[3] }, { -m[4], m[5], -m[6], m[7] - GAME_FLOOR }, { m[8], -m[9], m[10], -m[11] } } };
        if ((fabsf(at.row[0][3]) < IN_THE_MIDDLE && at.row[2][3] > 0) || is_there(rig, &at)) continue;
        if (rig->speaker_count == MOST_SPEAKERS) return false;
        rig->speakers[rig->speaker_count++] = at;
    }
    return true;
}

/* The game draws a flat card for each of them, whose middle stands there. Which way it faces and how large it is does not matter to us. */
static bool read_audience(const char *text, const char *all, struct hall_rig *rig)
{
    static const float CARD_MIDDLE = 1.2f;    /* m over the feet */
    const char *p = after(after(text, all, "\"audience\""), all, "["), *end = p ? list_ends(p) : NULL;
    if (!p) return false;
    while (p + strcspn(p, "0123456789") < end) {
        float m[16];
        if ((p = numbers(p, end, m, _countof(m))) == NULL) return false;
        const float3 feet = { -m[3], m[7] - GAME_FLOOR - CARD_MIDDLE, -m[11] };
        hall_add(&rig->audience, &feet, 1, sizeof feet);
    }
    return true;
}

bool hall_rig_read(const wchar_t *folder, const char *name, struct hall_rig *rig, char why[REASON_ROOM])
{
    memset(rig, 0, sizeof *rig);
    char *text = hall_text(folder, name, why);
    if (!text) return false;
    const char *all = text + strlen(text);
    bool lamps = read_lamps(text, all, rig), speakers = read_speakers(text, all, rig), audience = read_audience(text, all, rig);
    free(text);
    if (!lamps) return refuse(why, "%s: its lamps cannot be understood.", name);
    if (!speakers) return refuse(why, "%s: its speakers cannot be understood.", name);
    return audience || refuse(why, "%s: its audience cannot be understood.", name);
}

void hall_rig_free(struct hall_rig *rig) { hall_list_free(&rig->audience); }
