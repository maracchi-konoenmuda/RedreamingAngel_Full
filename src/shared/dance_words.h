/* dance_words.h: the words in which a dance is written as code: who, which part, when, and what may stand behind every wish. A wrong name or a wrong kind of thing is refused by the compiler, and so are numbers that can be seen to be wrong there.
 * In:     dances/<name>.c, which includes this by way of the header with the names of its dancers
 * Out:    a library that gives out these wishes from top to bottom (dance_call.h), for src/shared/dance_code.c
 * Test:   tests/shared/test_dance_code.c
 *
 *     THE_DANCE
 *     {
 *         turn(SOMEBODY, RIGHT_ARM, frames(2953, 3003), about(LEFT, 14), ease(15, 29));
 *         place(ALL, parts(CHEST, HIPS), between(beat(33, 1), beat(34, 2.5)), to(FRONT, 0.25, DOWN, 0.04), by(0.5));
 *         done(turn(SOMEBODY, HEAD, frames(2896, 2913), about(LEFT, -4)));
 *     }
 *
 * dance_ways.h has the ways, dance_hands.h what only hands are told, and dance_kinds.h the calls, one for each kind of wish.
 * What each says is told by src/2_change/README.md, "The lines"; src/9_into_code/README.md has a table of both ways to write it.
 * Nothing of C's own library is in here: so such a file is compiled and linked in a tenth of a second. */
#pragma once
#include "dance_call.h"

int _fltused;                                                    /* the compiler asks for it wherever there are numbers with a point; C's own library, which is left out, would have it */

/* ---- How a call checks what it is given ----
 * Each kind of thing is a type of its own, so that none can stand where another belongs. Where some of them may stand _Generic names these: it adds 0 to what is taken, and has no answer for any other. */

#pragma warning(disable : 4189)                                  /* what is put together where _Generic only looks at its type counts as a variable that nobody uses */
#pragma warning(disable : 4116)                                  /* SAID_ONCE has a struct within an expression */
#define ONE_OF(thing_, member_, ...) ((thing_).member_ + _Generic((thing_), __VA_ARGS__))

/* The same for each of what stands in the brackets, or for each two of it, with commas between. One that lacks its second is refused. */
#define EACH(put_, ...) EACH_1(put_, __VA_ARGS__)
#define EACH_1(p, a, ...) p(a) __VA_OPT__(, EACH_2(p, __VA_ARGS__))
#define EACH_2(p, a, ...) p(a) __VA_OPT__(, EACH_3(p, __VA_ARGS__))
#define EACH_3(p, a, ...) p(a) __VA_OPT__(, EACH_4(p, __VA_ARGS__))
#define EACH_4(p, a, ...) p(a) __VA_OPT__(, EACH_5(p, __VA_ARGS__))
#define EACH_5(p, a, ...) p(a) __VA_OPT__(, EACH_6(p, __VA_ARGS__))
#define EACH_6(p, a, ...) p(a) __VA_OPT__(, EACH_7(p, __VA_ARGS__))
#define EACH_7(p, a, ...) p(a) __VA_OPT__(, EACH_8(p, __VA_ARGS__))
#define EACH_8(p, a, ...) p(a) __VA_OPT__(, EACH_9(p, __VA_ARGS__))
#define EACH_9(p, a, ...) p(a) __VA_OPT__(, EACH_10(p, __VA_ARGS__))
#define EACH_10(p, a, ...) p(a) __VA_OPT__(, EACH_11(p, __VA_ARGS__))
#define EACH_11(p, a, ...) p(a) __VA_OPT__(, EACH_12(p, __VA_ARGS__))
#define EACH_12(p, a) p(a)
#define EACH_TWO(put_, ...) TWO_1(put_, __VA_ARGS__)
#define TWO_1(p, a, b, ...) p(a, b) __VA_OPT__(, TWO_2(p, __VA_ARGS__))
#define TWO_2(p, a, b, ...) p(a, b) __VA_OPT__(, TWO_3(p, __VA_ARGS__))
#define TWO_3(p, a, b, ...) p(a, b) __VA_OPT__(, TWO_4(p, __VA_ARGS__))
#define TWO_4(p, a, b, ...) p(a, b) __VA_OPT__(, TWO_5(p, __VA_ARGS__))
#define TWO_5(p, a, b, ...) p(a, b) __VA_OPT__(, TWO_6(p, __VA_ARGS__))
#define TWO_6(p, a, b) p(a, b)

/* A number that cannot be right is refused if the compiler knows it, as "cast truncates constant value"; one that the code works out is left to the program that reads it. The number is only looked at, and nothing comes of it in the library. */
#define FITS(is_right_) ((int)sizeof((signed char)((is_right_) ? 1 : 1000)))

/* An option comes in brackets: its name, where it goes in the struct of options, what makes something of the rest, and the rest. So whatever else stands among the options, such as a bare number, is refused. An option that stands there twice is so, too:
 * SAID_ONCE is a struct with a member for each, and no two may be called the same. The rest is only worked on once it is put there, as the compiler takes long over whatever is handed from macro to macro in many words. */
#define AN_OPTION(option_) PUT_OPTION option_
#define PUT_OPTION(name_, where_, made_, ...) .where_ = made_(__VA_ARGS__)
#define AN_OPTION_ONCE(option_) NAME_OPTION option_
#define NAME_OPTION(name_, where_, ...) stands_here_twice_##name_
#define SAID_ONCE(...) (int)sizeof(struct { char begins __VA_OPT__(, EACH(AN_OPTION_ONCE, __VA_ARGS__)); })
#define AS_OPTIONS(...) { .begins = SAID_ONCE(__VA_ARGS__) __VA_OPT__(, EACH(AN_OPTION, __VA_ARGS__)) }

/* ---- Room for what is put together ----
 * It lies here and not on the stack: unoptimised, the compiler gives each call in a file a place of its own there, and a whole dance in one file would come to a megabyte. */

enum { LETTERS = 1 << 17, WORDS = 1 << 16, WHENS = 1 << 14 };    /* 30 letters, 16 words and 4 moments or stretches for each of the 4096 changes that a dance may have */
static char letters[LETTERS];
static struct call_word words[WORDS];
static struct call_when whens[WHENS];
static int letters_used, words_used, whens_used, room_ended;

/* Whatever is handed on is a pointer into this room: that keeps what the compiler has to make of a call small, and so a changed file is compiled soon. A list ends with one that says so. */
static __inline const struct call_word *keep_words(const struct call_word *those)
{
    const struct call_word *kept = words + words_used;
    do {
        if (words_used == WORDS) { room_ended = 1; words_used = 0; return 0; }
        words[words_used++] = *those;
    } while (!those++->ends);
    return kept;
}
#define NO_MORE { .ends = 1 }
#define WORDS_OF(...) keep_words((struct call_word[]){ __VA_ARGS__, NO_MORE })
#define NUMBER_OF(number_) { 0, (number_) }
static __inline const struct call_word *number_told(double number) { return WORDS_OF(NUMBER_OF(number)); }
static __inline const struct call_word *frames_told(int count) { return number_told(count); }

static __inline const struct call_when *keep_when(struct call_moment first, struct call_moment last, int is_one)
{
    if (whens_used == WHENS) { room_ended = 1; whens_used = 0; }
    whens[whens_used] = (struct call_when){ 0, first, last, is_one };
    return &whens[whens_used++];
}

/* Several words as one, with a comma or a plus between them. */
static __inline const char *join(const char *const *those, char between)
{
    const char *all = letters + letters_used;
    for (; *those; those++) for (const char *from = *those; ; from++) {
        if (letters_used == LETTERS) { room_ended = 1; letters_used = 0; return ""; }
        letters[letters_used++] = *from ? *from : those[1] ? between : 0;
        if (!*from) break;
    }
    return all;
}
#define JOINED(between_, ...) join((const char *[]){ __VA_ARGS__, 0 }, between_)

/* ---- Who ---- */

struct dancer { const char *names; };
struct who { const char *names; };                               /* several, or all */
static const struct who ALL = { "all" };
#define NAME_OF_DANCER(dancer_) ONE_OF(dancer_, names, struct dancer: 0)
#define dancers(...) ((struct who){ JOINED(',', EACH(NAME_OF_DANCER, __VA_ARGS__)) })
#define WHO(who_) (who_).names                                   /* nothing else has names: to look at its type would take the compiler longer, for each wish */

/* ---- Which part. Each kind says in dance_kinds.h which it takes; what several together may be told is said when a program reads it ---- */

struct body { const char *part; };
struct hips { const char *part; };
struct chest { const char *part; };
struct head { const char *part; };
struct one_arm { const char *part; };
struct both_arms { const char *part; };
struct one_hand { const char *part, *side; };
struct both_hands { const char *part; };
struct one_leg { const char *part; };
struct both_legs { const char *part; };
struct foot { const char *foot; };                              /* no part like the others: without its leg a foot only rolls */
struct some_parts { const char *part; };
static const struct body BODY = { "body" };
static const struct hips HIPS = { "hips" };
static const struct chest CHEST = { "chest" };
static const struct head HEAD = { "head" };
static const struct one_arm LEFT_ARM = { "left-arm" }, RIGHT_ARM = { "right-arm" };
static const struct both_arms ARMS = { "arms" };
static const struct one_hand LEFT_HAND = { "left-hand", "left" }, RIGHT_HAND = { "right-hand", "right" };
static const struct both_hands HANDS = { "hands" };
static const struct one_leg LEFT_LEG = { "left-leg" }, RIGHT_LEG = { "right-leg" };
static const struct both_legs LEGS = { "legs" };
static const struct foot LEFT_FOOT = { "left-foot" }, RIGHT_FOOT = { "right-foot" }, FEET = { "feet" };
#define AN_ARM struct one_arm: 0, struct both_arms: 0
#define A_HAND struct one_hand: 0, struct both_hands: 0
#define A_LEG struct one_leg: 0, struct both_legs: 0
#define SOME struct some_parts: 0
#define ANY_PART(part_) (part_).part                             /* so here, too */
#define parts(...) ((struct some_parts){ JOINED(',', EACH(ANY_PART, __VA_ARGS__)) })

/* ---- When ---- */

struct moment { const struct call_when *moment; };                /* called otherwise than in the two below: so nothing has to look at the type of what a wish has for its frames, which it takes the compiler long to do for each */
struct stretch { const struct call_when *when; };
struct written_move { const struct call_when *when; };
static __inline struct moment frame_is(int nth, int fits) { (void)fits; const struct call_moment is = { nth }; return (struct moment){ keep_when(is, is, 1) }; }
static __inline struct moment beat_is(int bar, double nth, int fits) { (void)fits; const struct call_moment is = { 0, bar, nth }; return (struct moment){ keep_when(is, is, 1) }; }
static __inline struct stretch between(struct moment first, struct moment last) { return (struct stretch){ keep_when(first.moment->first, last.moment->first, 0) }; }
static __inline struct stretch frames_are(int first, int last, int fits) { (void)fits; return (struct stretch){ keep_when((struct call_moment){ first }, (struct call_moment){ last }, 0) }; }
#define frame(nth_) frame_is((nth_), FITS((nth_) >= 0))
#define beat(bar_, nth_) beat_is((bar_), (nth_), FITS((bar_) >= 1 && (nth_) >= 1))    /* how many beats a bar has the programs know */
#define frames(first_, last_) frames_are((first_), (last_), FITS((first_) >= 0 && (last_) >= (first_)))
/* A move that is written in the dance's text: MOVE(STEP_TO_THE_SIDE, "Step to the side"); */
#define MOVE(constant_, name_) static const struct call_when constant_##_WHEN = { name_ }; static const struct written_move constant_ = { &constant_##_WHEN }
static __inline const struct call_when *when_moment(struct moment m) { return m.moment; }
static __inline const struct call_when *when_stretch(struct stretch s) { return s.when; }
static __inline const struct call_when *when_move(struct written_move m) { return m.when; }
#define WHEN(when_) (when_).when                                 /* a stretch or a written move */
#define MOMENTS(when_) _Generic((when_), struct moment: when_moment, struct stretch: when_stretch)(when_)
#define ANY_TIME(when_) _Generic((when_), struct moment: when_moment, struct stretch: when_stretch, struct written_move: when_move)(when_)
#define TIME_OF(when_) { 0, 0, when_ }

struct pose { enum call_goes_by by; };                           /* of a written move */
static const struct pose KEY_POSE = { BY_THE_KEY_POSE }, POSE_BEFORE = { BY_THE_POSE_BEFORE };
static __inline struct call_pose pose_moment(struct moment m) { return (struct call_pose){ BY_A_MOMENT, m.moment->first }; }
static __inline struct call_pose pose_itself(struct pose p) { return (struct call_pose){ p.by, { 0, 0, 0 } }; }
#define POSE(where_) _Generic((where_), struct moment: pose_moment, struct pose: pose_itself)(where_)

/* ---- What may stand behind every wish, in any order ---- */

struct for_all { struct call_number by; struct call_frames comes, goes; };
#define FOR_ALL_KINDS int begins; struct for_all all
#define FROM_TO(least_, number_, most_) { FITS(((number_) >= (least_) && (number_) <= (most_)) || (number_) >= LOOKED_FOR), (number_) }
#define A_SHARE(share_) FROM_TO(0, share_, MOST_BY)
#define SOME_FRAMES(count_) FROM_TO(1, count_, LONGEST_WAY)
#define by(share_) (by, all.by, A_SHARE, share_)                 /* so much of it: 0 none, 1 all, up to 3 */
#define comes(count_) (comes, all.comes, SOME_FRAMES, count_)         /* in how many frames */
#define goes(count_) (goes, all.goes, SOME_FRAMES, count_)
#define ease(in_, out_) comes(in_), goes(out_)

#include "dance_ways.h"
#include "dance_hands.h"
#include "dance_kinds.h"

/* A wish that is in the dance already: it was carried out once, what came of it was accepted, and it is kept to be read. Nobody carries it out again: done(turn(...)); gives out nothing, and the compiler does not look at what stands in it. */
#define done(...)

/* What stands behind it in braces is the dance, or a stretch of it. */
#define THE_DANCE static void the_dance(void); \
    __declspec(dllexport) int the_dance_says(takes_call *take_, void *whom_) { takes = take_; takes_to = whom_; the_dance(); return room_ended ? NO_ROOM_FOR_CALLS : FORM_OF_CALLS; } \
    static void the_dance(void)
