/* dance_ways.h: the words for ways in a dance that is written as code, and what is said with them: about(LEFT, 14), to(FRONT, 0.25, DOWN, 0.04), wrist(BACK, 65).
 * In:     ways, each a type by where it may stand, and how far
 * Out:    what a kind of wish is told of ways, each sort a type of its own
 * Test:   tests/shared/test_dance_code.c
 *
 * Only dance_words.h includes it. Left and right are the audience's, and those that begin with OWN_ go by how she faces. */
#pragma once

struct way { const char *word; };                                /* as the picture has it */
struct ahead_way { const char *word; };                          /* towards the audience */
struct back_way { const char *word; };                           /* away from it; a hand bends back too */
struct own_way { const char *word; };
struct path_way { const char *word; };                           /* by the way that she goes over the floor: only for how far */
struct hand_way { const char *word; };                           /* of a hand on its forearm: only for turns */
static const struct way LEFT = { "left" }, RIGHT = { "right" }, UP = { "up" }, DOWN = { "down" };
static const struct ahead_way FRONT = { "front" };
static const struct back_way BACK = { "back" };
static const struct own_way OWN_LEFT = { "own-left" }, OWN_RIGHT = { "own-right" }, OWN_FRONT = { "own-front" }, OWN_BACK = { "own-back" }, OWN_UP = { "own-up" }, OWN_DOWN = { "own-down" };
static const struct path_way ALONG = { "along" }, BESIDE = { "beside" };
static const struct hand_way PALM = { "palm" }, THUMB = { "thumb" }, LITTLE = { "little" }, IN = { "in" }, OUT = { "out" };
#define STAGE_WAYS struct way: 0, struct ahead_way: 0, struct back_way: 0, struct own_way: 0
#define WAY_OF_STAGE(way_) ONE_OF(way_, word, STAGE_WAYS)

/* So many degrees about an axis; below 0 the other way round. */
struct turned { const struct call_word *turned; };
struct hand_turned { const struct call_word *turned; };          /* the same by a word that only a hand has */
static __inline struct turned is_turned(const struct call_word *told) { return (struct turned){ told }; }
static __inline struct hand_turned hand_is_turned(const struct call_word *told) { return (struct hand_turned){ told }; }
#define about(way_, degrees_) _Generic((way_), struct hand_way: hand_is_turned, default: is_turned)(WORDS_OF(NUMBER_OF(degrees_), { ONE_OF(way_, word, STAGE_WAYS, struct hand_way: 0) }))
#define IS_OF_A_HAND(about_) _Generic((about_), struct turned: 0, struct hand_turned: 1)
static const struct call_word AUDIENCE_ITSELF[] = { { "audience" }, NO_MORE };
static const struct turned TO_AUDIENCE = { AUDIENCE_ITSELF };
#define tilts(table_) ((struct turned){ WORDS_OF({ "tilts" }, { "" table_ }) })    /* by the degrees that a table in the data folder says for each frame */

/* So many metres one way, or several: to(FRONT, 0.25, DOWN, 0.04). */
struct placed { const struct call_word *placed; };
#define ONE_PLACED(way_, metres_) { ONE_OF(way_, word, STAGE_WAYS, struct path_way: 0) }, NUMBER_OF(metres_)
#define WAYS_AND_METRES(...) WORDS_OF(EACH_TWO(ONE_PLACED, __VA_ARGS__))
#define to(...) ((struct placed){ WAYS_AND_METRES(__VA_ARGS__) })
struct off_the_way { const struct call_word *off_the_way; };
#define halfway(...) ((struct off_the_way){ WAYS_AND_METRES(__VA_ARGS__) })    /* so far off the straight way a step is halfway */

/* A hand on its forearm, in degrees: wrist(PALM, 20, THUMB, 10, IN, 30). */
struct at_the_wrist { const struct call_word *at_the_wrist; };
#define ONE_BENT(way_, degrees_) { ONE_OF(way_, word, struct back_way: 0, struct hand_way: 0) }, NUMBER_OF(degrees_)
#define wrist(...) ((struct at_the_wrist){ WORDS_OF(EACH_TWO(ONE_BENT, __VA_ARGS__)) })

/* What lies between some ways; one that is said twice counts twice: looks(OWN_FRONT, UP). */
struct palm_looks { const char *palm_looks; };
struct fingers_do { const char *fingers_do; };
#define looks(...) ((struct palm_looks){ JOINED('+', EACH(WAY_OF_STAGE, __VA_ARGS__)) })
#define point(...) ((struct fingers_do){ JOINED('+', EACH(WAY_OF_STAGE, __VA_ARGS__)) })

/* A foot over the ball that it stands on, in degrees: over(INNER, 35, TOES_OUT, 50, HEEL_UP, 10). */
struct foot_way { const char *word; };
static const struct foot_way INNER = { "inner" }, OUTER = { "outer" }, TOES_OUT = { "out" }, TOES_IN = { "in" }, HEEL_UP = { "heel" }, TOES_UP = { "toes" };
struct rolled { const struct call_word *rolled; };
#define ONE_ROLLED(way_, degrees_) { ONE_OF(way_, word, struct foot_way: 0) }, NUMBER_OF(degrees_)
#define over(...) ((struct rolled){ WORDS_OF(EACH_TWO(ONE_ROLLED, __VA_ARGS__)) })

/* How the chest answers the hips: sway(TILT, 0.3, CHEST_TURNS, 1.6, LEAN, -3). */
struct sway_way { const char *word; };
static const struct sway_way TILT = { "tilt" }, CHEST_TURNS = { "turn" }, LEAN = { "lean" }, HIPS_TILT = { "hips" };
struct swayed { const struct call_word *swayed; };
#define ONE_SWAYED(way_, much_) { ONE_OF(way_, word, struct sway_way: 0) }, NUMBER_OF(much_)
#define sway(...) ((struct swayed){ WORDS_OF(EACH_TWO(ONE_SWAYED, __VA_ARGS__)) })

/* Whom or what she looks at; another dancer does too. */
struct looked_at { const char *looked_at; };
static const struct looked_at AUDIENCE = { "audience" }, HER_LEFT_HAND = { "left-hand" }, HER_RIGHT_HAND = { "right-hand" }, THE_FLOOR = { "down" }, AS_BEFORE = { "read" };
#define ONE_BESIDE(way_, degrees_) { ONE_OF(way_, word, struct way: 0) }, NUMBER_OF(degrees_)

/* Three numbers, x y z: a spot in m, or a way. */
struct a_spot { const struct call_word *a_spot; };
struct index_way { const struct call_word *index_way; };
struct thumb_way { const struct call_word *thumb_way; };
struct elbow_way { const struct call_word *elbow_way; };
#define spot(x_, y_, z_) ((struct a_spot){ WORDS_OF(NUMBER_OF(x_), NUMBER_OF(y_), NUMBER_OF(z_)) })
#define index_points(x_, y_, z_) ((struct index_way){ WORDS_OF({ "index" }, NUMBER_OF(x_), NUMBER_OF(y_), NUMBER_OF(z_)) })
#define thumb_points(x_, y_, z_) ((struct thumb_way){ WORDS_OF({ "thumb" }, NUMBER_OF(x_), NUMBER_OF(y_), NUMBER_OF(z_)) })
#define elbow_hangs(x_, y_, z_) ((struct elbow_way){ WORDS_OF({ "elbow" }, NUMBER_OF(x_), NUMBER_OF(y_), NUMBER_OF(z_)) })
