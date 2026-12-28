/* borders.c: where one stretch of a dance meets the next, whatever hangs, and every small bone, goes on as it did: in place, and as fast.
 * In:     a dance that is open; the frame in which the later of two stretches begins; which frames may change
 * Out:    the same dance, of which one side gives way
 * Test:   tests/4_join/test_join.c
 *
 * The bones of the body are not touched: they give way in the steps that made them, where feet are looked after too. */
#include "borders.h"
#include "bone_name.h"
#include "exact.h"
#include <windows.h>
#include <string.h>

enum { SPEED_GIVES = 18 };                                   /* frames in which another speed goes; over all of GIVES it would carry a bone far off its way */
static const double SAME_TURN = 0.05, SAME_PLACE = 0.00005;  /* degrees, and m (of a size, of 1): less than this nobody sees, and it stays as it is */
static const char OF_THE_BODY[] = "Bip";

enum side border_side(const bool *is_free, int count, int border)
{
    bool later = border + GIVES <= count, earlier = border - GIVES >= 0;
    for (int f = 0; f < GIVES; f++) {
        later = later && is_free[border + f];
        earlier = earlier && is_free[border - 1 - f];
    }
    return later ? LATER_GIVES : earlier ? EARLIER_GIVES : NO_SIDE_GIVES;
}

/* How much is left of what it was off, and of how much faster it was, in each frame from the border on. */
static double left_of(int f) { double x = (f + 1.0) / GIVES; return (1 - x) * (1 - x) * (1 + 2 * x); }
static double goes_on(int f) { double y = min((f + 1.0) / SPEED_GIVES, 1); return f * ((1 - y) * (1 - y)); }

static struct vec vec_at(const float *k) { return (struct vec){ k[0], k[1], k[2] }; }
static struct quat quat_at(const float *k) { return unit_quat((struct quat){ k[0], k[1], k[2], k[3] }); }

/* What it is off at the border, if it had gone on as fast as before; and how much faster it was. k: the last two before, going towards the border, and the first two behind. */
struct off { struct vec by, faster; };
static struct off off_turn(const float *const k[4])
{
    struct quat a = quat_at(k[0]), b = quat_at(k[1]), c = quat_at(k[2]), d = quat_at(k[3]), fast = both(b, back(a));
    return (struct off){ line_of(both(both(fast, b), back(c))), minus(line_of(fast), line_of(both(d, back(c)))) };
}
static struct off off_place(const float *const k[4])
{
    struct vec a = vec_at(k[0]), b = vec_at(k[1]), c = vec_at(k[2]), d = vec_at(k[3]);
    return (struct off){ minus(minus(times(b, 2), a), c), minus(minus(b, a), minus(d, c)) };
}

static void give_way(float *key, uint32_t moves, struct off off, int f)
{
    struct vec by = times(off.by, left_of(f)), faster = times(off.faster, goes_on(f));
    if (moves != TRACK_TURN) {
        struct vec p = plus(plus(vec_at(key), by), faster);
        key[0] = (float)p.x, key[1] = (float)p.y, key[2] = (float)p.z;
        return;
    }
    struct quat was = { key[0], key[1], key[2], key[3] }, q = near_to(both(turn_of(plus(by, faster)), unit_quat(was)), was);
    key[0] = (float)q.x, key[1] = (float)q.y, key[2] = (float)q.z, key[3] = (float)q.w;
}

void border_join(struct tracks *t, const struct character *her, int border, enum side side, struct border_told *told)
{
    const struct clip *clip = &t->dance->clip;
    int way = side == LATER_GIVES ? 1 : -1, first = side == LATER_GIVES ? border : border - 1;    /* the frame that gives way first, and where the next one is */
    if (side == NO_SIDE_GIVES || border < 2 || border + 2 > (int)clip->frames) return;
    for (uint32_t i = clip->borrowed; i < clip->track_count; i++) {
        struct file_track head = clip->tracks[i].head;
        if (head.moves > TRACK_SCALE || head.keys != clip->frames || !strncmp(her->bones[head.target].name, OF_THE_BODY, sizeof OF_THE_BODY - 1)) continue;
        uint32_t each = track_numbers(head.moves);
        const float *k = clip->tracks[i].keys, *near_by[4];
        for (int n = 0; n < 4; n++) near_by[n] = k + (size_t)(first + (n - 2) * way) * each;
        struct off off = head.moves == TRACK_TURN ? off_turn(near_by) : off_place(near_by);
        double is_off = long_is(off.by) * (head.moves == TRACK_TURN ? DEGREES : 1);
        if (is_off < (head.moves == TRACK_TURN ? SAME_TURN : SAME_PLACE)) continue;
        float *keys = tracks_keys(t, (int)head.target, head.moves);
        for (int f = 0; f < GIVES; f++) give_way(keys + (size_t)(first + f * way) * each, head.moves, off, f);
        told->bones++;
        if (head.moves == TRACK_TURN) told->degrees = max(told->degrees, is_off); else if (head.moves == TRACK_POSITION) told->metres = max(told->metres, is_off);
    }
}
