/* stage.c: where all bones of a dancer are on the stage, in some frames of her dance, in doubles.
 * In:     her file, and her dance or a clip
 * Out:    the place of each bone, how it is turned, and how large it is
 * Test:   tests/3_swing/test_hang.c */
#include "stage.h"
#include "memory.h"
#include <stdlib.h>

static struct vec exactly(struct vector v) { return (struct vec){ v.x, v.y, v.z }; }
static struct quat turn_exactly(struct turn t) { return unit_quat((struct quat){ t.x, t.y, t.z, t.w }); }

static void follow(const struct character *her, int bone, struct vec place, struct quat turn, struct vec *at, struct quat *round)
{
    int parent = her->bones[bone].parent;
    at[bone] = parent < 0 ? place : plus(at[parent], turn_vec(round[parent], place));
    round[bone] = parent < 0 ? turn : unit_quat(both(round[parent], turn));
}

void stage_begin(struct stage *s, const struct character *her, const struct clip *clip, int first, int count, int lowest, int highest)
{
    int f, bones = (int)her->bone_count;
    size_t all = (size_t)count * bones;
    *s = (struct stage){ first, count, bones, room_for(all, sizeof *s->at), room_for(all, sizeof *s->size), room_for(all, sizeof *s->round) };
#pragma omp parallel
    {
        struct pose pose;
        if (!pose_create(her, &pose)) stop_for_memory();
#pragma omp for schedule(static)
        for (f = 0; f < count; f++) {
            pose_take(her, clip, max(min(first + f, highest), lowest) / (double)clip->rate, &pose);
            for (int i = 0; i < bones; i++) {
                follow(her, i, exactly(pose.placed[i].position), turn_exactly(pose.placed[i].turn), stage_at(s, f), stage_round(s, f));
                s->size[(size_t)f * bones + i] = exactly(pose.placed[i].scale);
            }
        }
        pose_free(&pose);
    }
}

void stage_end(struct stage *s)
{
    free(s->at);
    free(s->size);
    free(s->round);
    *s = (struct stage){ 0 };
}

void standing_begin(struct standing *s, const struct character *her)
{
    struct pose pose;
    int bones = (int)her->bone_count;
    *s = (struct standing){ room_for(bones, sizeof *s->place), room_for(bones, sizeof *s->at), room_for(bones, sizeof *s->turn), room_for(bones, sizeof *s->round) };
    if (!pose_create(her, &pose)) stop_for_memory();
    for (uint32_t f = 0; f < her->stands->frames; f++) {
        pose_take(her, her->stands, f / (double)her->stands->rate, &pose);
        for (int i = 0; i < bones; i++) {
            struct quat *sum = &s->turn[i], q = near_to(turn_exactly(pose.placed[i].turn), *sum);
            *sum = (struct quat){ sum->x + q.x, sum->y + q.y, sum->z + q.z, sum->w + q.w };
            s->place[i] = exactly(pose.placed[i].position);
        }
    }
    pose_free(&pose);
    for (int i = 0; i < bones; i++) { s->turn[i] = unit_quat(s->turn[i]); follow(her, i, s->place[i], s->turn[i], s->at, s->round); }
}

void standing_end(struct standing *s)
{
    free(s->place);
    free(s->at);
    free(s->turn);
    free(s->round);
    *s = (struct standing){ 0 };
}
