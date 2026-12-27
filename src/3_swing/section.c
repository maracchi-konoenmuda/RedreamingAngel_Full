/* section.c: has what hangs on one dancer in one outfit go along with a section of her dance, and lays that on the dance.
 * In:     her file and her dance, which are open; the section; the lines of the dance's text
 * Out:    the dance, whose hair and clothes swing by it in the section and are as they were elsewhere; and how far they went
 * Test:   tests/3_swing/test_hang.c */
#include "section.h"
#include "follow.h"
#include "memory.h"
#include "stage.h"
#include "tight.h"
#include <stdlib.h>

enum { RUN_UP = 150 };       /* frames; after them the longest cape goes as if it had begun long before: 0.4 degrees off at most, and mostly 0.01 */
enum { JOINS = 45 };         /* frames in which what the dance has otherwise before the section goes over into it, as in the joins of the earlier project */

static double goes_by(struct quat a, struct quat b) { return long_is(line_of(both(a, back(b)))); }    /* rad, from one to the other */

/* If the dance was worked out otherwise before the section, that does not end at once: what is there, against what would be, dies away. */
static void join_before(const struct hanging *h, const struct stage *s, struct quat *turns, int first, int last, double *joins)    /* first, last: of the section, in frames of the stage */
{
    for (int i = 0; i < h->count; i++) {
        const struct piece *p = &h->pieces[i];
        const struct quat *round = stage_round(s, first - 1);
        struct quat there = unit_quat(both(back(round[p->parent]), round[p->bone])), otherwise = both(there, back(turns[(size_t)(first - 1) * h->count + i]));
        *joins = fmax(*joins, goes_by(otherwise, NO_TURN));
        for (int f = first; f <= last && f < first + JOINS; f++) {
            struct quat *q = &turns[(size_t)f * h->count + i];
            *q = unit_quat(both(turn_by_share(NO_TURN, otherwise, fades(f - first + 1, 0, JOINS)), *q));
        }
    }
}

/* What her thighs carry also begins elsewhere in each frame, and is as large as in her clips. */
struct shift { struct vec place, size; };
static bool lay_led(const struct hanging *h, const struct stage *s, const struct led *led, struct tracks *dance, const struct quat *turns, struct frames of, int first, bool joins, char *why)    /* first: of the section, in frames of the stage */
{
    for (int i = 0; i < h->count && led->of; i++) {
        const struct piece *p = &h->pieces[i];
        int lifted_as = p->with < 0 ? i : p->with;
        if (!p->led) continue;
        float *places = tracks_keys(dance, p->bone, TRACK_POSITION), *sizes = tracks_keys(dance, p->bone, TRACK_SCALE);
        if (!places || !sizes) return refuse(why, "her dance does not say where \"%s\" is or how large, so a tight skirt cannot be laid on it.", h->her->bones[p->bone].name);
        struct shift otherwise = { 0 };
        for (int f = joins ? first - 1 : first; f <= first + of.last - of.first; f++) {
            const struct led_piece *is = &led_at(led, f)[i];
            struct vec place = tight_place(&h->pieces[lifted_as], is->place, goes_by(turns[(size_t)f * h->count + lifted_as], led_at(led, f)[lifted_as].turn));
            if (f < first) {                         /* what is there against what would be, as for the turns */
                const struct vec *at = stage_at(s, f);
                otherwise = (struct shift){ minus(turn_vec(back(stage_round(s, f)[p->parent]), minus(at[p->bone], at[p->parent])), place), minus(s->size[(size_t)f * s->bones + p->bone], is->size) };
                continue;
            }
            double left = fades(f - first + 1, 0, JOINS);
            size_t key = (size_t)(of.first + f - first) * 3;
            struct vec size = plus_times(is->size, otherwise.size, left);
            place = plus_times(place, otherwise.place, left);
            places[key] = (float)place.x, places[key + 1] = (float)place.y, places[key + 2] = (float)place.z;
            sizes[key] = (float)size.x, sizes[key + 1] = (float)size.y, sizes[key + 2] = (float)size.z;
        }
    }
    return true;
}

static void lay_on_dance(const struct hanging *h, struct tracks *dance, const struct quat *turns, int count, int first)    /* turns: from the section's first frame on */
{
    for (int i = 0; i < h->count; i++) {
        float *keys = tracks_keys(dance, h->pieces[i].bone, TRACK_TURN);
        for (int f = 0; f < count; f++) {
            float *key = keys + (size_t)(first + f) * 4;
            struct quat q = turns[(size_t)f * h->count + i];
            if (first + f) q = near_to(q, (struct quat){ key[-4], key[-3], key[-2], key[-1] });
            key[0] = (float)q.x, key[1] = (float)q.y, key[2] = (float)q.z, key[3] = (float)q.w;
        }
    }
}

bool section_swing(const struct character *her, struct tracks *dance, const struct dance_text *text, int dancer, struct frames of, struct frames within, bool *used, struct swung *swung, char why[REASON_ROOM])
{
    struct hanging h;
    struct stage s;
    struct led led;
    bool right = true;
    *swung = (struct swung){ 0 };
    if (!hanging_begin(&h, her, dance, text, dancer, used, why)) { hanging_end(&h); return false; }
    swung->pieces = h.count;
    if (h.count) {
        int begins = of.first - 1 - RUN_UP;
        bool still = begins < within.first;
        if (still) begins = within.first - RUN_UP;    /* so long she stands in the first frame, until all hangs */
        int count = of.last + EVENED_OVER + LED_EVENED_OVER - begins + 1, first = of.first - begins, last = of.last - begins;
        struct quat *turns = room_for((size_t)count * h.count, sizeof *turns), *evened = room_for((size_t)count * h.count, sizeof *evened);
        stage_begin(&s, her, &dance->dance->clip, begins, count, within.first, within.last);
        right = led_find(&led, &h, &s, why);
        if (right) follow(&h, &s, &led, still, dance->dance->clip.rate, turns);
        follow_even(&h, turns, count, evened);
        if (right) right = lay_led(&h, &s, &led, dance, evened, of, first, of.first > within.first, why);    /* before anything of the turns goes over */
        if (of.first > within.first) join_before(&h, &s, evened, first, last, &swung->joins);
        for (int f = first; f <= last; f++) for (int i = 0; i < h.count; i++) swung->furthest = fmax(swung->furthest, goes_by(evened[(size_t)f * h.count + i], h.pieces[i].rest));
        if (right) lay_on_dance(&h, dance, evened + (size_t)first * h.count, last - first + 1, of.first);
        stage_end(&s);
        free(led.of);
        free(turns);
        free(evened);
    }
    hanging_end(&h);
    return right;
}
