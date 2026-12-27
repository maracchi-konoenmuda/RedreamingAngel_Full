/* led.c: finds how her thighs carry a short tight skirt, from all the moments of her clips at which they are much the same.
 * In:     what hangs on her, with its settings; her clips; where her bones are in each frame of the dance
 * Out:    of each strip, and what lies on it, where it begins, how it is turned and how large it is in each frame, before anything swings
 * Test:   tests/3_swing/test_tight.c */
#include "led.h"
#include "bone_name.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const double ALIKE = 0.1;                     /* rad; from the moment that is most like it on, others count less and less, and those further off by a few of these not at all */
static const double NOTHING = 1e-6;                  /* of 1; what counts less is left out */
static const double EVENED = 2;                      /* frames; how wide it is evened out */
enum { EACH_FRAME = 2 };                             /* of her clips each so-manieth counts */
static const struct vec ALONG_THIGH = { -1, 0, 0 };

struct legs { struct vec way[SIDES]; };              /* where each thigh points, as her hips see it */
struct moments { int count, pieces; struct legs *legs; struct led_piece *of; };    /* of each moment all pieces */

static bool has_track(const struct clip *clip, int bone, uint32_t least_keys)
{
    for (uint32_t i = 0; i < clip->track_count; i++) if (clip->tracks[i].head.moves == TRACK_TURN && (int)clip->tracks[i].head.target == bone && clip->tracks[i].head.keys >= least_keys) return true;
    return false;
}
static bool shows(const struct clip *clip, const struct hanging *h, const int *thighs)    /* it turns all that her thighs carry, and them */
{
    if (clip->frames < 2 || !has_track(clip, thighs[LEFT], 1) || !has_track(clip, thighs[RIGHT], 1)) return false;
    for (int i = 0; i < h->count; i++) if (h->pieces[i].led && !has_track(clip, h->pieces[i].bone, 2)) return false;
    return true;
}

static struct vec exactly(struct vector v) { return (struct vec){ v.x, v.y, v.z }; }
static struct quat turn_exactly(struct turn t) { return unit_quat((struct quat){ t.x, t.y, t.z, t.w }); }

static void take_moments(struct moments *m, const struct hanging *h, const int *thighs)
{
    struct pose pose;
    int room = 0;
    for (uint32_t c = 0; c < h->her->clip_count; c++) if (shows(&h->her->clips[c], h, thighs)) room += (int)(h->her->clips[c].frames + EACH_FRAME - 1) / EACH_FRAME;
    *m = (struct moments){ .pieces = h->count, .legs = room_for(max(room, 1), sizeof *m->legs), .of = room_for((size_t)max(room, 1) * h->count, sizeof *m->of) };
    if (!pose_create(h->her, &pose)) stop_for_memory();
    for (uint32_t c = 0; c < h->her->clip_count; c++) {
        const struct clip *clip = &h->her->clips[c];
        if (!shows(clip, h, thighs)) continue;
        for (uint32_t f = 0; f < clip->frames; f += EACH_FRAME, m->count++) {
            pose_take(h->her, clip, f / (double)clip->rate, &pose);
            for (int side = 0; side < SIDES; side++) m->legs[m->count].way[side] = turn_vec(turn_exactly(pose.placed[thighs[side]].turn), ALONG_THIGH);
            for (int i = 0; i < h->count; i++) {
                const struct placement *is = &pose.placed[h->pieces[i].bone];
                m->of[(size_t)m->count * h->count + i] = (struct led_piece){ exactly(is->position), exactly(is->scale), turn_exactly(is->turn) };
            }
        }
    }
    pose_free(&pose);
}

/* Several of them, each by how much it counts. */
struct mean { double all; struct led_piece *of; int pieces; };
static void add_to(struct mean *m, const struct led_piece *of, double counts)
{
    m->all += counts;
    for (int i = 0; i < m->pieces; i++) {
        struct led_piece *sum = &m->of[i];
        struct quat q = near_to(of[i].turn, sum->turn);
        sum->place = plus_times(sum->place, of[i].place, counts);
        sum->size = plus_times(sum->size, of[i].size, counts);
        sum->turn = (struct quat){ sum->turn.x + q.x * counts, sum->turn.y + q.y * counts, sum->turn.z + q.z * counts, sum->turn.w + q.w * counts };
    }
}
static void end_mean(struct mean *m)
{
    for (int i = 0; i < m->pieces; i++) m->of[i] = (struct led_piece){ times(m->of[i].place, 1 / m->all), times(m->of[i].size, 1 / m->all), unit_quat(m->of[i].turn) };
}

static void find_frame(const struct moments *m, const struct legs *legs, double *far, struct led_piece *to)
{
    double nearest = INFINITY;
    struct mean mean = { 0, to, m->pieces };
    for (int k = 0; k < m->count; k++) {
        far[k] = 0;
        for (int side = 0; side < SIDES; side++) { struct vec off = minus(m->legs[k].way[side], legs->way[side]); far[k] += inner(off, off); }
        nearest = fmin(nearest, far[k]);
    }
    for (int k = 0; k < m->count; k++) {
        double counts = exp(-(far[k] - nearest) / (2 * ALIKE * ALIKE));
        if (counts > NOTHING) add_to(&mean, m->of + (size_t)k * m->pieces, counts);
    }
    end_mean(&mean);
}

bool led_find(struct led *led, struct hanging *h, const struct stage *s, char why[REASON_ROOM])
{
    int thighs[SIDES] = { -1, -1 }, f, tight = 0;
    struct moments m;
    *led = (struct led){ .pieces = h->count };
    for (int i = 0; i < h->count; i++) tight += h->pieces[i].led = h->pieces[i].how->lies == LIES_TIGHT;
    if (!tight) return true;
    for (int i = 0; i < s->bones; i++) {
        const char *name = name_on_body(h->her->bones[i].name);
        if (name && !strcmp(name, "L Thigh")) thighs[LEFT] = i;
        if (name && !strcmp(name, "R Thigh")) thighs[RIGHT] = i;
    }
    if (thighs[LEFT] < 0 || thighs[RIGHT] < 0) return refuse(why, "she has no thighs that could carry a tight skirt.");
    take_moments(&m, h, thighs);
    if (m.count) {
        struct led_piece *found = room_for((size_t)s->count * h->count, sizeof *found);
        led->of = room_for((size_t)s->count * h->count, sizeof *led->of);
#pragma omp parallel
        {
            double *far = room_for(m.count, sizeof *far);
#pragma omp for schedule(static)
            for (f = 0; f < s->count; f++) {
                struct legs legs;
                for (int side = 0; side < SIDES; side++) legs.way[side] = turn_vec(both(back(stage_round(s, f)[h->her->bones[thighs[side]].parent]), stage_round(s, f)[thighs[side]]), ALONG_THIGH);
                find_frame(&m, &legs, far, found + (size_t)f * h->count);
            }
            free(far);
        }
        for (f = 0; f < s->count; f++) {
            struct mean mean = { 0, led->of + (size_t)f * h->count, h->count };
            for (int k = -LED_EVENED_OVER; k <= LED_EVENED_OVER; k++) add_to(&mean, found + (size_t)min(max(f + k, 0), s->count - 1) * h->count, exp(-k * k / (2 * EVENED * EVENED)));
            end_mean(&mean);
        }
        free(found);
    }
    free(m.legs);
    free(m.of);
    return led->of || refuse(why, "no clip of hers moves all of the tight skirt with her thighs, so nothing is known of how they carry it.");
}

void led_take(const struct led *led, struct hanging *h, int f, double share)
{
    if (!led->of) return;
    const struct led_piece *now = led_at(led, f), *next = share > 0 ? led_at(led, f + 1) : now;
    for (int i = 0; i < h->count; i++) {
        struct piece *p = &h->pieces[i];
        if (!p->led) continue;
        struct quat to = near_to(next[i].turn, now[i].turn), from = now[i].turn;
        double left = 1 - share;
        p->place = mix_vecs(now[i].place, next[i].place, share);
        p->rest = unit_quat((struct quat){ from.x * left + to.x * share, from.y * left + to.y * share, from.z * left + to.z * share, from.w * left + to.w * share });
        p->tip = times(p->whole, now[i].size.x + (next[i].size.x - now[i].size.x) * share);    /* they lie along x */
        p->length = long_is(p->tip);
    }
}
