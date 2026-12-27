/* stored.c: the figure on whose skeleton the movement is stored. She is not in the dance, but her own clips say how a body goes: how she stands, and what
 *         the small bones round her joints do as these bend.
 * In:     her file, which is one of the earlier project
 * Out:    her skeleton; the clip in which she stands, and those in which she dances
 * Test:   tests/2_carry/test_carry.c */
#include "stored.h"
#include "character_inside.h"
#include "earlier_form.h"
#include <stdlib.h>
#include <string.h>

enum { CLIP_DANCE = 2 };    /* what file_earlier_clip.use says of a clip in which she dances; CLIP_STAND of the one in which she stands */

void clip_moves(const struct clip *clip, const struct skeleton *s, struct moves *m)
{
    moves_begin(m, s, (int)clip->frames);
    for (uint32_t i = 0; i < clip->track_count; i++) {
        const struct track *t = &clip->tracks[i];
        int bone = (int)t->head.target;
        if (t->head.moves != TRACK_POSITION && t->head.moves != TRACK_TURN) continue;
        struct vec *place = t->head.moves == TRACK_POSITION ? moves_place(m, s, bone) : NULL;
        struct quat *turn = place ? NULL : moves_turn(m, s, bone);
        for (int f = 0; f < m->frames; f++) {
            const float *k = t->keys + (t->head.keys == 1 ? 0 : (size_t)f * track_numbers(t->head.moves));
            if (place) place[f] = (struct vec){ k[0], k[1], k[2] };
            else turn[f] = unit_quat((struct quat){ k[0], k[1], k[2], k[3] });
        }
    }
}

static bool take_clip(struct stored *s, const struct character *c, struct moves *stands, struct reader *r)
{
    char what[CALLED_ROOM];
    const struct file_earlier_clip *head = take(r, 1, sizeof *head, "a clip");
    if (!head) return false;
    if (!ends(head->name, sizeof head->name)) return refuse(r->why, "a clip has no proper name.");
    clip_call(what, head->name);
    bool wanted = head->frames && ((head->use == CLIP_STAND && !stands->frames) || (head->use == CLIP_DANCE && s->clip_count < MOST_CLIPS_TO_LEARN));
    if (!wanted) {
        struct track passed;
        for (uint32_t i = 0; i < head->tracks; i++) if (!track_take(&passed, what, r)) return false;
        return true;
    }
    struct clip clip = { .frames = head->frames, .rate = head->rate, .length = head->length };
    bool right = clip_read_tracks(&clip, head->tracks, c->bone_count, c->shape_count, what, r);
    if (right) clip_moves(&clip, &s->skeleton, head->use == CLIP_STAND ? stands : &s->clips[s->clip_count++]);
    clip_free(&clip);
    return right;
}

static bool read_it(struct stored *s, struct character *c, struct reader *r)
{
    struct moves *stands = &s->clips[0];
    if (!(c->name = take(r, 2, NAME_ROOM, "its name")) || !take(r, 1, sizeof(uint32_t), "its first numbers") || !character_read_body(c, r)
        || !skeleton_open(c, NULL, &s->skeleton, r->why)) return false;
    s->clip_count = 1;
    for (uint32_t i = 0; i < c->clip_count; i++) if (!take_clip(s, c, stands, r)) return false;
    if (!stands->frames) return refuse(r->why, "it holds no clip in which she stands.");
    return s->clip_count > 1 || refuse(r->why, "it holds no clip in which she dances, by which the small bones round her joints could go.");
}

bool stored_open(const wchar_t *path, struct stored *s, char why[REASON_ROOM])
{
    struct reader r = { .why = why };
    struct character c = { .file = file_open(path, &EARLIER_FILE, &r) };
    *s = (struct stored){ 0 };
    bool right = c.file && read_it(s, &c, &r);
    character_close(&c);
    if (!right) stored_close(s);
    return right;
}

void stored_close(struct stored *s)
{
    for (int i = 0; i < s->clip_count; i++) moves_free(&s->clips[i]);
    skeleton_free(&s->skeleton);
    *s = (struct stored){ 0 };
}
