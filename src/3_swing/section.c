/* section.c: has what hangs on one dancer in one outfit go along with a section of her dance, and lays that on the dance.
 * In:     her file and her dance, which are open; the section; the lines of the dance's text
 * Out:    the dance, whose hair and clothes swing by it in the section and are as they were elsewhere; and how far they went
 * Test:   tests/3_swing/test_hang.c */
#include "section.h"
#include "bone_name.h"
#include "follow.h"
#include "memory.h"
#include "moved_off.h"
#include "stage.h"
#include "tight.h"
#include <stdlib.h>

enum { RUN_UP = 150 };       /* frames; after them the longest cape goes as if it had begun long before: 0.4 degrees off at most, and mostly 0.01 */
enum { MOVED_OVER = 24 };     /* frames beyond the section, and before it, in which hair is moved off her too: what is moved in one counts for the next few */
enum { JOINS = 45 };         /* frames in which what the dance has otherwise before the section goes over into it, as in the joins of the earlier project */

static double goes_by(struct quat a, struct quat b) { return long_is(line_of(both(a, back(b)))); }    /* rad, from one to the other */

static bool is_laid(const struct swinging *s, int piece) { return !s->only || name_fits(s->hangs.her->bones[s->hangs.pieces[piece].bone].name, s->only); }
static int laid_count(const struct swinging *s)
{
    int count = 0;
    for (int i = 0; i < s->hangs.count; i++) count += is_laid(s, i);
    return count;
}

static struct quat in_dance(const struct stage *s, const struct piece *p, int f) { const struct quat *round = stage_round(s, f); return unit_quat(both(back(round[p->parent]), round[p->bone])); }    /* as what it hangs on sees it */

/* If the dance was worked out otherwise before the section, that does not end at once: what is there, against what would be, dies away. */
static void join_before(const struct swinging *s, double *joins)
{
    const struct hanging *h = &s->hangs;
    for (int i = 0; i < h->count; i++) {
        const struct piece *p = &h->pieces[i];
        if (!is_laid(s, i)) continue;
        struct quat otherwise = both(in_dance(&s->stage, p, s->first - 1), back(s->turns[(size_t)(s->first - 1) * h->count + i]));
        *joins = fmax(*joins, goes_by(otherwise, NO_TURN));
        for (int f = s->first; f <= s->last && f < s->first + JOINS; f++) {
            struct quat *q = &s->turns[(size_t)f * h->count + i];
            *q = unit_quat(both(turn_by_share(NO_TURN, otherwise, fades(f - s->first + 1, 0, JOINS)), *q));
        }
    }
}

/* The same in a mirror, where only some bones are worked out anew in the midst of a dance: behind the section all is as it was, and no later step joins a few bones alone. */
static void join_after(const struct swinging *s)
{
    const struct hanging *h = &s->hangs;
    for (int i = 0; i < h->count; i++) {
        for (int f = max(s->first, s->last + 1 - JOINS); f <= s->last && is_laid(s, i); f++) {
            struct quat *q = &s->turns[(size_t)f * h->count + i], there = in_dance(&s->stage, &h->pieces[i], f);
            *q = unit_quat(both(turn_by_share(NO_TURN, both(*q, back(there)), fades(f, s->last + 1 - JOINS, s->last + 1)), there));
        }
    }
}

/* What her thighs carry also begins elsewhere in each frame, and is as large as in her clips. */
struct shift { struct vec place, size; };
static bool lay_led(const struct swinging *w, bool joins, char *why)
{
    const struct hanging *h = &w->hangs;
    const struct stage *s = &w->stage;
    const struct led *led = &w->led;
    const struct quat *turns = w->turns;
    const struct frames of = w->of;
    const int first = w->first;
    for (int i = 0; i < h->count && led->of; i++) {
        const struct piece *p = &h->pieces[i];
        int lifted_as = p->with < 0 ? i : p->with;
        if (!p->led || !is_laid(w, i)) continue;
        float *places = tracks_keys(w->dance, p->bone, TRACK_POSITION), *sizes = tracks_keys(w->dance, p->bone, TRACK_SCALE);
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

static void lay_on_dance(const struct swinging *s)
{
    const struct hanging *h = &s->hangs;
    const struct quat *turns = s->turns + (size_t)s->first * h->count;
    const int count = s->last - s->first + 1, first = s->of.first;
    for (int i = 0; i < h->count; i++) {
        if (!is_laid(s, i)) continue;
        float *keys = tracks_keys(s->dance, h->pieces[i].bone, TRACK_TURN);
        for (int f = 0; f < count; f++) {
            float *key = keys + (size_t)(first + f) * 4;
            struct quat q = turns[(size_t)f * h->count + i];
            if (first + f) q = near_to(q, (struct quat){ key[-4], key[-3], key[-2], key[-1] });
            key[0] = (float)q.x, key[1] = (float)q.y, key[2] = (float)q.z, key[3] = (float)q.w;
        }
    }
}

bool section_begin(struct swinging *s, const struct character *her, struct tracks *dance, const struct dance_text *text, int dancer, struct frames of, struct frames within, enum what_hangs what, const char *only, bool *used, char why[REASON_ROOM])
{
    int begins = of.first - 1 - RUN_UP, ends = of.last + EVENED_OVER + (what == HAIR_ON_HER ? MOVED_OVER : LED_EVENED_OVER);
    *s = (struct swinging){ .text = text, .dance = dance, .dancer = dancer, .of = of, .within = within, .only = only, .still = begins < within.first };
    if (s->still) begins = within.first - RUN_UP;    /* so long she stands in the first frame, until all hangs */
    s->first = of.first - begins;
    s->last = of.last - begins;
    if (!hanging_begin(&s->hangs, her, dance, text, dancer, what == HAIR_ON_HER, used, why)) return false;
    if (laid_count(s)) stage_begin(&s->stage, her, &dance->dance->clip, begins, ends - begins + 1, within.first, within.last);
    return true;
}

bool section_work_out(struct swinging *s, struct swung *swung, char why[REASON_ROOM])
{
    struct hanging *h = &s->hangs;
    struct on_her on_her = { 0 };
    *swung = (struct swung){ .pieces = laid_count(s) };
    if (!swung->pieces) return true;
    bool hair = h->pieces[0].how->lies == LIES_ON_HER, right = hair ? on_her_begin(&on_her, h, &s->stage, s->text, s->dancer, why) : led_find(&s->led, h, &s->stage, why);
    right = right && sways_find(&s->sways, h, &s->stage, s->within, s->text, s->dancer, why);
    if (right) {
        struct quat *turns = room_for((size_t)s->stage.count * h->count, sizeof *turns);
        s->turns = room_for((size_t)s->stage.count * h->count, sizeof *s->turns);
        follow(h, &s->stage, &s->led, &s->sways, hair ? &on_her : NULL, s->still, s->dance->dance->clip.rate, turns);
        follow_even(h, turns, s->stage.count, s->turns);
        if (hair) swung->moved = moved_off(h, &on_her, &s->sways, max(s->first - MOVED_OVER, 0), s->stage.count - 1, s->turns);
        else kept_off_at_last(h, &s->stage, &s->sways, max(s->first - MOVED_OVER, 0), s->stage.count - 1, s->turns);
        free(turns);
    }
    on_her_end(&on_her);
    return right;
}

bool section_lay(struct swinging *s, struct swung *swung, char why[REASON_ROOM])
{
    const struct hanging *h = &s->hangs;
    bool goes_on = s->of.first > s->within.first;
    if (!swung->pieces) return true;
    if (!lay_led(s, goes_on, why)) return false;    /* before anything of the turns goes over */
    if (goes_on) join_before(s, &swung->joins);
    if (s->only && s->of.last < s->within.last) join_after(s);
    for (int f = s->first; f <= s->last; f++) for (int i = 0; i < h->count; i++) if (is_laid(s, i)) swung->furthest = fmax(swung->furthest, goes_by(s->turns[(size_t)f * h->count + i], h->pieces[i].stands));
    lay_on_dance(s);
    return true;
}

void section_end(struct swinging *s)
{
    if (laid_count(s)) stage_end(&s->stage);
    hanging_end(&s->hangs);
    free(s->led.of);
    free(s->sways.of);
    free(s->turns);
    *s = (struct swinging){ 0 };
}
