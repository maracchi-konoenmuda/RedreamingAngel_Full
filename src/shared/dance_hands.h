/* dance_hands.h: what only hands are told in a dance that is written as code: how far each finger is bent, shapes that have a name, and where two hands meet.
 * In:     degrees for each finger; the places of a hand
 * Out:    what fingers(...) and meet(...) are told, each sort a type of its own
 * Test:   tests/shared/test_dance_code.c
 *
 * Only dance_words.h includes it. */
#pragma once

/* ---- Fingers, in degrees ---- */

enum { MOST_BENDS = 5, MOST_FINGERS = 8 };                       /* numbers: a thumb takes the most; fingers: all four, each alone, thumb and spread are 7 */
struct finger { const char *which; int count; double is[MOST_BENDS]; };
#define ONLY(one_) one_
#define A_FINGER(which_, root_, further_, ...) { which_, 2 __VA_OPT__(+ 1), { (root_), (further_) __VA_OPT__(, ONLY(__VA_ARGS__)) } }
/* How far bent at the root and further out; behind them the tip, if that is not to go along. */
#define index_finger(...) A_FINGER("index", __VA_ARGS__)
#define middle_finger(...) A_FINGER("middle", __VA_ARGS__)
#define ring_finger(...) A_FINGER("ring", __VA_ARGS__)
#define little_finger(...) A_FINGER("little", __VA_ARGS__)
#define four_fingers(...) A_FINGER("fingers", __VA_ARGS__)
#define spread(apart_) { "spread", 1, { (apart_) } }
/* How far aside from the hand, how far across the palm, how far its two joints are bent; behind them how far it is rolled, if that is not to go by where it lies. */
#define thumb(aside_, across_, first_, second_, ...) { "thumb", 4 __VA_OPT__(+ 1), { (aside_), (across_), (first_), (second_) __VA_OPT__(, ONLY(__VA_ARGS__)) } }

/* A shape that hands often have, once and for all: SHAPE(FIST, "fist", four_fingers(80, 95), thumb(15, 40, 40, 65)); */
struct shape { const char *name; const struct finger *fingers; };
#define SHAPE(constant_, name_, ...) static const struct finger constant_##_FINGERS[MOST_FINGERS] = { __VA_ARGS__ }; static const struct shape constant_ = { name_, constant_##_FINGERS }

struct hand_shape { const char *shape; struct call_words told, shaped; };
static __inline struct call_words fingers_told(int count, const struct finger *those)
{
    struct call_word all[MOST_FINGERS * (1 + MOST_BENDS)];
    int n = 0;
    for (int i = 0; i < count && those[i].which; i++) {
        all[n++] = (struct call_word){ those[i].which };
        for (int k = 0; k < those[i].count; k++) all[n++] = (struct call_word)NUMBER_OF(those[i].is[k]);
    }
    return keep_words(n, all);
}
static __inline struct hand_shape shape_told(struct shape s) { return (struct hand_shape){ s.name, keep_words(1, (struct call_word[]){ { s.name } }), fingers_told(MOST_FINGERS, s.fingers) }; }
struct bent { struct call_words bent; };
static __inline struct hand_shape bent_told(struct bent b) { return (struct hand_shape){ 0, b.bent }; }
#define bent(...) ((struct bent){ fingers_told(COUNT_OF(struct finger, __VA_ARGS__), (struct finger[MOST_FINGERS]){ __VA_ARGS__ }) })    /* bent(index_finger(0, 4), thumb(52, 8, 8, 6)) */
#define SHAPED(how_) _Generic((how_), struct shape: shape_told, struct bent: bent_told)(how_)

/* ---- Where two hands meet ---- */

struct hand_place { const char *word; };
static const struct hand_place THUMB_TIP = { "thumb" }, INDEX_TIP = { "index" }, MIDDLE_TIP = { "middle" }, RING_TIP = { "ring" }, LITTLE_TIP = { "little" },
                               IN_PALM = { "palm" }, ON_BACK = { "back" }, KNUCKLES = { "knuckles" }, WRIST = { "wrist" };
struct on_left { struct call_words on_left; };
struct on_right { struct call_words on_right; };
#define left_at(place_) ((struct on_left){ WORDS_OF({ ONE_OF(place_, word, struct hand_place: 0) }) })
#define right_at(place_) ((struct on_right){ WORDS_OF({ ONE_OF(place_, word, struct hand_place: 0) }) })
