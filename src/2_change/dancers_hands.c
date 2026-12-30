/* dancers_hands.c: how a dancer of the rehearsal video bends and spreads her fingers, frame after frame, calmed; and in which frames that is to be trusted.
 * In:     a reading of hands, src/shared/hands_file.h
 * Out:    degrees for each finger, and how much of them counts
 * Test:   tests/2_change/test_change_read_fingers.c */
#include "dancers_hands.h"
#include "memory.h"
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { BESIDE = 3 };                                 /* frames to either side that have a say in the median: single frames flip by 50 degrees, and up to three of seven may be wrong so */
enum { BACKED = 3 };                                 /* so many of these seven have to be known, or the median says nothing */
static const double EVENED = 2.2;                    /* frames, of a bell over what the median left; forwards and backwards alike, so that nothing comes late, and a hand that closes in 10 frames takes 12 */
static const double PALMS_AGREE = 35;                /* degrees; where the palms of the three sizes lie further apart, the model does not see which way the hand is turned, and its fingers are worth nothing */
enum { BRIDGED = 8, LEAST_SURE = 8, FADES = 12 };    /* frames: a gap so short is gone over, a sure stretch as short is not trusted, and beside a longer gap it fades out in so many */
enum { SEEN_BESIDE = BRIDGED + LEAST_SURE + FADES + 3 * BESIDE };    /* frames on either side of those that are asked for, so that one line goes on where another ends */

/* Degrees that count as straight at root and tip: those of the model's own hand as it lies flat, worked out from its mesh, in which a straight finger is not quite in line. The second joint is slightly bent in that hand, so 0 counts. */
static const double FLAT[FINGERS][JOINTS] = { [INDEX] = { -7.4, 0, -6 }, { -4.9, 0, -11.4 }, { -5.7, 0, -12.2 }, { -4.1, 0, -6.3 } };
/* A fist stops at some 80 degrees a joint, where those of the game's clips have 90 to 95: so what goes beyond the first counts so many times. And the tip comes out too straight in a fist, though nobody can bend the joint before it alone. */
static const double SHUTS_FROM = 45, SHUTS_BY = 1.3, TIP_GOES = 0.65;
static const double LEANS = 45, BENT_FROM = 40, BENT_TO = 75;    /* degrees: no finger points further aside; and from there on a bent one does not show how far it is spread */

static struct vec at(hand_seen *h, int joint) { return (struct vec){ (*h)[joint][0], (*h)[joint][1], (*h)[joint][2] }; }
static int root_of(int finger) { return HAND_FINGERS + finger * HAND_FINGER_JOINTS; }

/* The hand as three ways, each 1 long: along it, to the side of the little finger, and out of the palm. */
struct axes { struct vec along, aside, palm; };
static struct axes axes_of(hand_seen *h, int side)
{
    struct axes a = { .along = unit_vec(minus(at(h, root_of(MIDDLE)), at(h, HAND_WRIST))) };
    a.aside = unit_vec(without(minus(at(h, root_of(LITTLE)), at(h, root_of(INDEX))), a.along));
    a.palm = side == LEFT ? across(a.aside, a.along) : across(a.along, a.aside);
    return a;
}

static double shut(double bent) { return bent > SHUTS_FROM ? SHUTS_FROM + SHUTS_BY * (bent - SHUTS_FROM) : bent; }
static double degrees_between(struct vec a, struct vec b) { return acos(limit(inner(a, b), -1, 1)) * DEGREES; }

/* From one bone of a finger to the next: bent to the palm above 0, about the hinge of this finger. */
static double hinged(struct vec before, struct vec after, struct vec out, struct vec palm, double bent)
{
    const struct vec down = plus(times(out, -sin(bent)), times(palm, cos(bent)));    /* where the next one goes as it bends */
    return atan2(inner(after, down), inner(after, before)) * DEGREES;
}

static void see(hand_seen *h, int side, double degrees[FINGERS][BENT_WAYS])
{
    const struct axes a = axes_of(h, side);
    for (int finger = INDEX; finger < FINGERS; finger++) {
        struct vec bones[JOINTS];
        for (int k = 0; k < JOINTS; k++) bones[k] = unit_vec(minus(at(h, root_of(finger) + k + 1), at(h, root_of(finger) + k)));
        const double along = inner(bones[ROOT], a.along), off = inner(bones[ROOT], a.aside), down = inner(bones[ROOT], a.palm);
        double *to = degrees[finger];
        const double leans = limit(atan2(off, fabs(along)), -LEANS / DEGREES, LEANS / DEGREES) * fades(down, sin(BENT_FROM / DEGREES), sin(BENT_TO / DEGREES));
        const struct vec out = plus(times(a.along, cos(leans)), times(a.aside, sin(leans)));
        const double bent = atan2(down, inner(bones[ROOT], out));
        to[ASIDE] = leans * DEGREES;
        to[ROOT] = shut(bent * DEGREES - FLAT[finger][ROOT]);
        const double further = hinged(bones[ROOT], bones[FURTHER], out, a.palm, bent);
        to[FURTHER] = shut(further);
        to[TIP] = fmax(hinged(bones[FURTHER], bones[TIP], out, a.palm, bent + further / DEGREES) - FLAT[finger][TIP], TIP_GOES * to[FURTHER]);
    }
}

static int smaller(const void *a, const void *b) { const double x = *(const double *)a, y = *(const double *)b; return (x > y) - (x < y); }
static double middle_of(double *some, int count) { qsort(some, count, sizeof *some, smaller); return count % 2 ? some[count / 2] : (some[count / 2 - 1] + some[count / 2]) / 2; }

/* What the sizes of one frame say, made one; and how far their palms lie apart, or -1 if only one was read. False if none was. */
static bool see_frame(const struct hands *h, int dancer, int side, int frame, double degrees[FINGERS][BENT_WAYS], double *apart)
{
    double each[HAND_SIZES][FINGERS][BENT_WAYS] = { 0 };
    struct vec palms[HAND_SIZES];
    int count = 0;
    *apart = -1;
    for (int size = 0; size < HAND_SIZES; size++) {
        hand_seen *seen = hands_at(h, dancer, side, frame, size);
        if (!seen) continue;
        see(seen, side, each[count]);
        palms[count] = axes_of(seen, side).palm;
        for (int k = 0; k < count; k++) *apart = fmax(*apart, degrees_between(palms[k], palms[count]));
        count++;
    }
    for (int i = 0; count && i < FINGERS * BENT_WAYS; i++) {
        double some[HAND_SIZES];
        for (int k = 0; k < count; k++) some[k] = (&each[k][0][0])[i];
        (&degrees[0][0])[i] = middle_of(some, count);
    }
    return count > 0;
}

/* Between two frames of which all sizes were read it goes evenly from the one to the other; before the first and behind the last it is as there. */
static void fill_apart(double *apart, int count)
{
    int last = -1;
    for (int f = 0; f < count; f++) {
        if (apart[f] < 0) continue;
        for (int k = last + 1; k < f; k++) apart[k] = last < 0 ? apart[f] : apart[last] + (apart[f] - apart[last]) * (k - last) / (f - last);
        last = f;
    }
    for (int k = last + 1; k < count; k++) apart[k] = last < 0 ? 0 : apart[last];
}

/* Stretches of no more than so many frames in which this is so turn into the other; at the ends too only if they are asked for. */
static void drop_short(bool *is, int count, bool so, int most, bool at_ends)
{
    for (int f = 0; f < count;) {
        int until = f;
        while (until < count && is[until] == so) until++;
        if (until > f && until - f <= most && (at_ends || (f > 0 && until < count))) for (int k = f; k < until; k++) is[k] = !so;
        f = max(until, f + 1);
    }
}

/* The median of what is known around each frame, what lies between known ones in a straight line, and a bell over all of it. */
static void calm(double (*degrees)[FINGERS][BENT_WAYS], const bool *known, int count)
{
    enum { REACH = 7 };                              /* frames to either side; beyond three times EVENED the bell is all but 0 */
    double *row = room_for(count, sizeof *row);
    for (int i = 0; i < FINGERS * BENT_WAYS; i++) {
        int last = -1;
        for (int f = 0; f < count; f++) {
            double some[2 * BESIDE + 1];
            int n = 0;
            for (int k = max(f - BESIDE, 0); k <= min(f + BESIDE, count - 1); k++) if (known[k]) some[n++] = (&degrees[k][0][0])[i];
            if (n < BACKED) continue;
            row[f] = middle_of(some, n);
            for (int k = last + 1; k < f; k++) row[k] = last < 0 ? row[f] : row[last] + (row[f] - row[last]) * (k - last) / (f - last);
            last = f;
        }
        for (int k = last + 1; k < count; k++) row[k] = last < 0 ? 0 : row[last];
        for (int f = 0; f < count; f++) {
            double sum = 0, counted = 0;
            for (int k = -REACH; k <= REACH; k++) { const double counts = exp(-0.5 * k * k / (EVENED * EVENED)); counted += counts; sum += counts * row[max(0, min(f + k, count - 1))]; }
            (&degrees[f][0][0])[i] = sum / counted;
        }
    }
    free(row);
}

void dancers_hand_take(const struct hands *h, int dancer, int side, int first, int count, struct dancers_hand *hand)
{
    const int all = count + 2 * SEEN_BESIDE;
    double (*degrees)[FINGERS][BENT_WAYS] = room_for(all, sizeof *degrees), *apart = room_for(all, sizeof *apart);
    bool *sure = room_for(all, sizeof *sure);
    for (int f = 0; f < all; f++) sure[f] = see_frame(h, dancer, side, first - SEEN_BESIDE + f, degrees[f], &apart[f]);
    fill_apart(apart, all);
    for (int f = 0; f < all; f++) sure[f] = sure[f] && apart[f] <= PALMS_AGREE;
    calm(degrees, sure, all);
    drop_short(sure, all, false, BRIDGED, false);
    drop_short(sure, all, true, LEAST_SURE, false);
    *hand = (struct dancers_hand){ room_for(count, sizeof *hand->degrees), room_for(count, sizeof *hand->share) };
    memcpy(hand->degrees, degrees + SEEN_BESIDE, count * sizeof *degrees);
    for (int f = 0; f < count; f++) {
        int away = 0;                                /* from the next frame that is not sure */
        while (away <= FADES && sure[f + SEEN_BESIDE - away] && sure[f + SEEN_BESIDE + away]) away++;
        hand->share[f] = eased((double)away / FADES);
    }
    free(degrees);
    free(apart);
    free(sure);
}

void dancers_hand_free(struct dancers_hand *hand)
{
    free(hand->degrees);
    free(hand->share);
    *hand = (struct dancers_hand){ 0 };
}
