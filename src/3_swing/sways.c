/* sways.c: finds how hair and clothes sway while a dancer stands, from a clip of hers that goes round: what each bone does there beside its own middle.
 * In:     what hangs on her; her clips; the lines "sways" of the dance's text
 * Out:    how each piece is drawn to be turned in each frame
 * Test:   tests/3_swing/test_sways.c */
#include "sways.h"
#include "bone_name.h"
#include "memory.h"
#include <stdlib.h>

enum { LEAST_ROUND = 2 };                            /* frames; what goes round in fewer does not move */

static const struct clip *clip_called(const struct character *her, const char *name, char *why)    /* NULL if she has none that goes round */
{
    for (uint32_t i = 0; i < her->clip_count; i++) {
        const struct clip *clip = &her->clips[i];
        if (!clip->frames || !name_ends(clip->head->name, name)) continue;
        if (clip->goes_round && clip->frames > LEAST_ROUND) return clip;
        refuse(why, "the clip %s does not go round, so hair and clothes that sway as in it would jump at its end.", name);
        return NULL;
    }
    refuse(why, "she has no clip whose name ends in \"%s\", as which hair and clothes are to sway.", name);
    return NULL;
}

/* How much of the clip counts in a frame of the dance; first: the line's first frame, as the dance counts. */
static double strength(const struct sways_text *line, int first, int frame)
{
    const int last = first + line->frames.last - line->frames.first;
    if (frame < first || frame > last) return 0;
    double comes = line->comes ? 1 - fades(frame, first, first + line->comes) : 1, goes = line->goes ? fades(frame, last - line->goes, last) : 1;
    return line->by * comes * goes;
}

static void middle_turns(const struct hanging *h, const struct clip *clip, int round, struct pose *pose, struct quat *middle)    /* the mean of each piece over one round */
{
    for (int f = 0; f < round; f++) {
        pose_take(h->her, clip, f / (double)clip->rate, pose);
        for (int i = 0; i < h->count; i++) {
            struct quat *sum = &middle[i], q = near_to(turn_exactly(pose->placed[h->pieces[i].bone].turn), *sum);
            *sum = (struct quat){ sum->x + q.x, sum->y + q.y, sum->z + q.z, sum->w + q.w };
        }
    }
    for (int i = 0; i < h->count; i++) middle[i] = unit_quat(middle[i]);
}

/* What the clip does, laid on what the lines above it do. */
static void add_line(struct sways *w, const struct hanging *h, const struct stage *s, struct frames within, const struct sways_text *line, int first, const struct clip *clip, struct pose *pose)
{
    const int round = (int)clip->frames - 1;         /* the last key of a clip that goes round is its first */
    struct quat *middle = room_for(h->count, sizeof *middle);
    middle_turns(h, clip, round, pose, middle);
    for (int f = 0; f < s->count; f++) {
        const int frame = s->first + f;
        const double by = strength(line, first, min(max(frame, within.first), within.last));
        if (by == 0) continue;
        double moment = fmod(line->begins + frame * (double)clip->rate / FRAMES_A_SECOND, round);
        if (moment < 0) moment += round;
        pose_take(h->her, clip, moment / clip->rate, pose);
        for (int i = 0; i < h->count; i++) {
            struct quat *is = &w->of[(size_t)f * h->count + i], beside = both(back(middle[i]), turn_exactly(pose->placed[h->pieces[i].bone].turn));
            *is = unit_quat(both(*is, turn_by_share(NO_TURN, beside, by)));
        }
    }
    free(middle);
}

bool sways_find(struct sways *w, const struct hanging *h, const struct stage *s, struct frames within, const struct dance_text *text, int dancer, char why[REASON_ROOM])
{
    const int begins = dance_text_frame(text->begins);
    struct pose pose = { 0 };
    bool right = true;
    *w = (struct sways){ .pieces = h->count };
    for (int k = 0; k < text->sways_count && right; k++) {
        const struct sways_text *line = &text->sways[k];
        if (line->dancer != dancer) continue;
        const struct clip *clip = clip_called(h->her, line->clip, why);
        if (!(right = clip != NULL)) break;
        if (!w->of) {
            if (!pose_create(h->her, &pose)) stop_for_memory();
            w->of = room_for((size_t)s->count * h->count, sizeof *w->of);
            for (int f = 0; f < s->count; f++) for (int i = 0; i < h->count; i++) w->of[(size_t)f * h->count + i] = h->pieces[i].stands;
        }
        add_line(w, h, s, within, line, line->frames.first - begins, clip, &pose);
    }
    pose_free(&pose);
    return right;
}

void sways_take(const struct sways *w, struct hanging *h, int f, double share)
{
    if (!w->of) return;
    const struct quat *now = w->of + (size_t)f * w->pieces, *next = share > 0 ? now + w->pieces : now;
    for (int i = 0; i < h->count; i++) if (!h->pieces[i].led) h->pieces[i].rest = mix_quats(now[i], next[i], share);
}
