/* differs.c: says where text and dance do not say the same of a move, and which patterns there are to look at.
 * In:     a matrix, and what stands before each line
 * Out:    lines on the console, never that one of them is wrong
 * Test:   tests/7_flow/test_flow.c */
#include "differs.h"
#include "alike.h"
#include <stdio.h>
#include <stdlib.h>

int what_is_apart(const struct cast *cast, const struct move_text *move, const struct column *c)
{
    const struct phases *p = &c->body;
    if (!c->is_there || p->lead_at == NO_FRAME) return 0;
    return (p->parts[move->lead].leads ? 0 : LEAD_APART) | (agrees_on_key_pose(p, move->frames.last, cast->beat) ? 0 : KEY_POSE_APART)
        | (move->held == NO_FRAME || agrees_on_hold(p, move->held, cast->beat) ? 0 : HOLD_APART);
}

static void say_lead_apart(const struct move_text *move, const struct phases *p, const char *name)
{
    const char *written = PART_WORDS[move->lead];
    const struct cell *cell = &p->parts[move->lead];
    if (cell->begins == NO_FRAME) printf("lead: by the text %s, which hardly move on %s; there it is %s.\n", written, name, PART_WORDS[p->lead]);
    else printf("lead: by the text %s; on %s it is %s, %d frames before.\n", written, name, PART_WORDS[p->lead], cell->begins - p->lead_at);
}
static void say_key_pose_apart(const struct move_text *move, const struct phases *p, const char *name)
{
    if (p->key_pose == NO_FRAME) printf("key pose: by the text it is at %d; %s does not slow down there.\n", move->frames.last, name);
    else printf("key pose: by the text it is at %d; %s settles from %d to %d.\n", move->frames.last, name, min(p->tsume.last, p->key_pose), p->key_pose);
}
static void say_hold_apart(const struct move_text *move, const struct phases *p, const char *name)
{
    if (p->quiet.first == NO_FRAME) printf("moving hold: by the text it goes until %d; %s has none.\n", move->held, name);
    else printf("moving hold: by the text it goes until %d; on %s until %d.\n", move->held, name, p->quiet.last);
}

int say_apart(const struct cast *cast, const struct flow_matrix *m, const char *before)
{
    static const struct { enum apart what; void (*say)(const struct move_text *move, const struct phases *p, const char *name); } KINDS[] = { { LEAD_APART, say_lead_apart }, { KEY_POSE_APART, say_key_pose_apart }, { HOLD_APART, say_hold_apart } };
    int lines = 0;
    for (int i = 0; i < cast->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) if (is_told(cast, m, i, outfit)) {
        char name[HER_NAME_ROOM];
        int apart = what_is_apart(cast, &m->move, &m->columns[i][outfit]);
        name_her(cast, i, outfit, name);
        for (int k = 0; k < _countof(KINDS); k++) if (apart & KINDS[k].what) {
            lines++;
            if (!before) continue;
            printf("%s", before);
            KINDS[k].say(&m->move, &m->columns[i][outfit].body, name);
        }
    }
    return lines;
}

/* What looks like a fault of GLOSSARY.md is only named, with its numbers. */
int say_patterns(const struct cast *cast, const struct flow_matrix *m, const char *before)
{
    int lines = 0;
    for (int i = 0; i < cast->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) if (is_told(cast, m, i, outfit)) {
        const struct column *c = &m->columns[i][outfit];
        const struct phases *p = &c->body;
        char name[HER_NAME_ROOM];
        name_her(cast, i, outfit, name);
        lines += p->is_cardboard + p->is_dominoes + c->is_statue;
        if (!before) continue;
        if (p->is_cardboard) printf("%sCardboard on %s? Every part begins within %d frames, and they stop together too.\n", before, name, p->last_at - p->lead_at);
        if (p->is_dominoes) {
            printf("%sDominoes on %s? Every part begins the same wait after the one before:", before, name);
            for (int part = 0; part < BODY_PARTS; part++) if (p->parts[part].begins != NO_FRAME) printf(" %s %+d", PART_WORDS[part], p->parts[part].begins - p->lead_at);
            printf(".\n");
        }
        if (c->is_statue) printf("%sStatue on %s? In the moving hold until %d nothing moves, no hair and no clothes either.\n", before, name, m->move.held);
    }
    return lines;
}
