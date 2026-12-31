/* dance_words.h: the words in which a dance is written as code: turn(...), place(...), and what they are told. A wrong name, a wrong kind of thing, or an option that a kind does not have is refused by the compiler.
 * In:     dances/<name>.c, which includes this by way of the header with the names of its dancers
 * Out:    a library that gives out these wishes from top to bottom (dance_call.h), for src/shared/dance_code.c
 * Test:   tests/shared/test_dance_code.c
 *
 *     THE_DANCE
 *     {
 *         turn(SOMEBODY, RIGHT_ARM, frames(2953, 3003), about(LEFT, 14), ease(15, 29));
 *         place(ALL, parts(CHEST, HIPS), between(beat(33, 1), beat(34, 2.5)), to(FRONT, 0.25, DOWN, 0.04), by(0.5));
 *     }
 *
 * What each says is told by src/2_change/README.md, "The lines"; src/9_into_code/README.md has a table of both ways to write it.
 * Nothing of C's own library is in here: so such a file is compiled and linked in a tenth of a second. */
#pragma once
#include "dance_call.h"

int _fltused;                                                    /* the compiler asks for it wherever there are numbers with a point; C's own library, which is left out, would have it */

/* ---- The kinds of things. Each is a type of its own, so that none can stand where another belongs ---- */

struct who { const char *names; };
struct part { const char *names; };
struct moment { struct call_moment at; };
struct when { const char *move; struct moment first, last; };
struct way { const char *word; };                                /* of the stage, or as she faces */
struct path_way { const char *word; };                           /* by the way that she goes over the floor: only for how far */
struct hand_way { const char *word; };                           /* of a hand on its forearm: only for turns */
struct pose { enum call_goes_by by; };
struct turned { int count; const struct call_word *words; };
struct placed { int count; const struct call_word *words; };

static const struct who ALL = { "all" };
static const struct part BODY = { "body" }, HIPS = { "hips" }, CHEST = { "chest" }, HEAD = { "head" }, LEFT_ARM = { "left-arm" }, RIGHT_ARM = { "right-arm" }, ARMS = { "arms" },
                         LEFT_HAND = { "left-hand" }, RIGHT_HAND = { "right-hand" }, HANDS = { "hands" }, LEFT_LEG = { "left-leg" }, RIGHT_LEG = { "right-leg" }, LEGS = { "legs" };    /* a foot alone is only for roll, which has no call yet */
static const struct way LEFT = { "left" }, RIGHT = { "right" }, FRONT = { "front" }, BACK = { "back" }, UP = { "up" }, DOWN = { "down" },
                        OWN_LEFT = { "own-left" }, OWN_RIGHT = { "own-right" }, OWN_FRONT = { "own-front" }, OWN_BACK = { "own-back" }, OWN_UP = { "own-up" }, OWN_DOWN = { "own-down" };
static const struct path_way ALONG = { "along" }, BESIDE = { "beside" };
static const struct hand_way PALM = { "palm" }, THUMB = { "thumb" }, LITTLE = { "little" }, IN = { "in" }, OUT = { "out" };    /* BACK is a hand's too */
static const struct pose KEY_POSE = { BY_THE_KEY_POSE }, POSE_BEFORE = { BY_THE_POSE_BEFORE };
static const struct call_word AUDIENCE[] = { { "audience", 0 } };
static const struct turned TO_AUDIENCE = { 1, AUDIENCE };

/* ---- Room for what is put together ----
 * It lies here and not on the stack: unoptimised, the compiler gives each call in a file a place of its own there, and a whole dance in one file would come to a megabyte. */

enum { LETTERS = 1 << 17, WORDS = 1 << 15 };                     /* 30 letters and 8 words for each of the 4096 changes that a dance may have */
static char letters[LETTERS];
static struct call_word words[WORDS];
static int letters_used, words_used, room_ended;

static __inline const struct call_word *keep_words(int count, const struct call_word *those)
{
    if (words_used + count > WORDS) { room_ended = 1; return words; }
    struct call_word *to = words + words_used;
    for (int i = 0; i < count; i++) to[i] = those[i];
    words_used += count;
    return to;
}

/* ---- Who, which part, and when ---- */

/* The names of several, with commas between. */
static __inline const char *join_names(int count, const char *const *those)
{
    const char *all = letters + letters_used;
    for (int i = 0; i < count; i++) for (const char *from = those[i]; ; from++) {
        if (letters_used == LETTERS) { room_ended = 1; return ""; }
        letters[letters_used++] = *from ? *from : i + 1 < count ? ',' : 0;
        if (!*from) break;
    }
    return all;
}
static __inline struct who dancers_of(int count, const struct who *those) { return (struct who){ join_names(count, &those->names) }; }
static __inline struct part parts_of(int count, const struct part *those) { return (struct part){ join_names(count, &those->names) }; }
#define dancers(...) dancers_of(sizeof((struct who[]){ __VA_ARGS__ }) / sizeof(struct who), (struct who[]){ __VA_ARGS__ })
#define parts(...) parts_of(sizeof((struct part[]){ __VA_ARGS__ }) / sizeof(struct part), (struct part[]){ __VA_ARGS__ })

static __inline struct moment frame(int nth) { return (struct moment){ { nth, 0, 0 } }; }
static __inline struct moment beat(int bar, double nth) { return (struct moment){ { 0, bar, nth } }; }
static __inline struct when between(struct moment first, struct moment last) { return (struct when){ 0, first, last }; }
static __inline struct when frames(int first, int last) { return between(frame(first), frame(last)); }
static __inline struct when move(const char *name) { return (struct when){ name, { { 0, 0, 0 } }, { { 0, 0, 0 } } }; }

/* ---- How far and which way ---- */

static __inline const char *word_of_way(struct way w) { return w.word; }
static __inline const char *word_of_path(struct path_way w) { return w.word; }
static __inline const char *word_of_hand(struct hand_way w) { return w.word; }

/* So many degrees about an axis; below 0 the other way round. */
static __inline struct turned turned_about(const char *way, double degrees) { return (struct turned){ 2, keep_words(2, (struct call_word[]){ { 0, degrees }, { way, 0 } }) }; }
#define about(way_, degrees_) turned_about(_Generic((way_), struct way: word_of_way, struct hand_way: word_of_hand)(way_), (degrees_))
static __inline struct turned tilts(const char *table) { return (struct turned){ 2, keep_words(2, (struct call_word[]){ { "tilts", 0 }, { table, 0 } }) }; }    /* by the degrees that a table in the data folder says for each frame */

/* So many metres one way, or several: to(FRONT, 0.25, DOWN, 0.04). */
#define ONE_WAY(way_, metres_) { _Generic((way_), struct way: word_of_way, struct path_way: word_of_path)(way_), 0 }, { 0, (metres_) }
#define TO_2(a, b) (2, (struct call_word[]){ ONE_WAY(a, b) })
#define TO_4(a, b, c, d) (4, (struct call_word[]){ ONE_WAY(a, b), ONE_WAY(c, d) })
#define TO_6(a, b, c, d, e, f) (6, (struct call_word[]){ ONE_WAY(a, b), ONE_WAY(c, d), ONE_WAY(e, f) })
#define TO_8(a, b, c, d, e, f, g, h) (8, (struct call_word[]){ ONE_WAY(a, b), ONE_WAY(c, d), ONE_WAY(e, f), ONE_WAY(g, h) })
#define TO_10(a, b, c, d, e, f, g, h, i, j) (10, (struct call_word[]){ ONE_WAY(a, b), ONE_WAY(c, d), ONE_WAY(e, f), ONE_WAY(g, h), ONE_WAY(i, j) })
#define TO_ODD(...) (each_way_needs_its_metres)
#define TO_WHICH(a, b, c, d, e, f, g, h, i, j, which, ...) which
static __inline struct placed placed(int count, const struct call_word *those) { return (struct placed){ count, keep_words(count, those) }; }
#define to(...) placed TO_WHICH(__VA_ARGS__, TO_10, TO_ODD, TO_8, TO_ODD, TO_6, TO_ODD, TO_4, TO_ODD, TO_2, TO_ODD, TO_ODD)(__VA_ARGS__)

/* ---- What may stand behind it, in any order ---- */

struct nothing { const struct nothing *none; };                  /* takes what stands there without being an option, so that the compiler refuses it */
#define FOR_ALL_KINDS int begins; struct nothing none; struct call_number by; struct call_frames comes, goes
struct turn_options { FOR_ALL_KINDS; struct call_pose about; };
struct place_options { FOR_ALL_KINDS; };

#define by(share) .by = { 1, (share) }                           /* so much of it: 0 none, 1 all, up to 3 */
#define comes(count) .comes = { 1, (count) }                     /* in how many frames */
#define goes(count) .goes = { 1, (count) }
#define ease(in, out) comes(in), goes(out)
static __inline struct call_pose pose_of_moment(struct moment m) { return (struct call_pose){ BY_A_MOMENT, m.at }; }
static __inline struct call_pose pose_itself(struct pose p) { return (struct call_pose){ p.by, { 0, 0, 0 } }; }
#define path_round(where) .about = _Generic((where), struct moment: pose_of_moment, struct pose: pose_itself)(where)    /* her path turns round where she is then: path_round(frame(640)), path_round(KEY_POSE) */

/* ---- The calls ---- */

static takes_call *takes;
static void *takes_to;

static __inline void ask_turn(const char *file, int line, const char *called, struct who who, struct part part, struct when when, struct turned how, struct turn_options o)
{
    const struct dance_call c = { .file = file, .called = called, .line = line, .who = who.names, .parts = part.names, .move = when.move, .first = when.first.at, .last = when.last.at,
                                  .kind = "turn", .word_count = how.count, .words = how.words, .by = o.by, .comes = o.comes, .goes = o.goes, .about = o.about };
    takes(takes_to, &c);
}
static __inline void ask_place(const char *file, int line, const char *called, struct who who, struct part part, struct when when, struct placed how, struct place_options o)
{
    const struct dance_call c = { .file = file, .called = called, .line = line, .who = who.names, .parts = part.names, .move = when.move, .first = when.first.at, .last = when.last.at,
                                  .kind = "place", .word_count = how.count, .words = how.words, .by = o.by, .comes = o.comes, .goes = o.goes };
    takes(takes_to, &c);
}
static __inline void still_text(const char *file, int line, const char *as_text)
{
    const struct dance_call c = { .file = file, .called = as_text, .line = line, .as_text = as_text };
    takes(takes_to, &c);
}
#define SAID(kind_, who_, part_, when_, how_, ...) kind_ "(" #who_ ", " #part_ ", " #when_ ", " #how_ __VA_OPT__(", ") #__VA_ARGS__ ")"
#define turn(who_, part_, when_, how_, ...) ask_turn(__FILE__, __LINE__, SAID("turn", who_, part_, when_, how_, __VA_ARGS__), (who_), (part_), (when_), (how_), (struct turn_options){ .begins = 0, __VA_ARGS__ })
#define place(who_, part_, when_, how_, ...) ask_place(__FILE__, __LINE__, SAID("place", who_, part_, when_, how_, __VA_ARGS__), (who_), (part_), (when_), (how_), (struct place_options){ .begins = 0, __VA_ARGS__ })

/* NOT TRANSLATED YET: a line of a kind that has no call of its own, as the text has it behind the word "change". What is wrong in it is only found when a program reads it. */
#define not_yet_code(as_text) still_text(__FILE__, __LINE__, "" as_text)

/* What stands behind it in braces is the dance, or a stretch of it. */
#define THE_DANCE static void the_dance(void); \
    __declspec(dllexport) int the_dance_says(takes_call *take, void *whom) { takes = take; takes_to = whom; the_dance(); return room_ended ? NO_ROOM_FOR_CALLS : FORM_OF_CALLS; } \
    static void the_dance(void)
