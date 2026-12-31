/* faces_words.h: the words in which a dance's faces are written as code: face(...), blink(...), and what they are told. A wrong name or a wrong kind of thing is refused by the compiler.
 * In:     dances/<dance>/faces.c, which includes this and declares the names that it uses
 * Out:    a library that gives out these calls from top to bottom (text_call.h), for src/4_join/faces_text.c
 * Test:   tests/shared/test_text_code.c
 *
 *     static const struct who SOMEBODY = { "Somebody" };
 *     static const struct face HAPPY = { "Facial_Happy" }, BASHFUL = { "bashful" };
 *
 *     THE_FACES
 *     {
 *         made(BASHFUL, HAPPY, NEVER_ANGRY);
 *         part(0, 745);
 *         dancer(SOMEBODY);
 *             face(262, BASHFUL);
 *             shut(700, 743, early(10), ease(10, 9));
 *     }
 *
 * What each says, and which go where, is told by src/4_join/README.md, "The words of the faces". */
#pragma once
#include "text_words.h"

/* ---- The kinds of things ---- */

struct who { const char *name; };
struct face { const char *name; };                               /* a clip of hers, by how its name ends, or one that is put together by made() */
struct shape_of_face { const char *name; };                      /* one single shape, as the game calls it */
struct bone { const char *name; };
struct counted_in { const char *unit; };
struct moment { struct call_piece from, until; };                /* the same moment, as the first and as the last of two */
struct early { double is; };
struct ease { double comes, goes; };
struct line { double x, y, z; };
struct of_face { int count; struct call_piece pieces[3]; };      /* what a face that is put together has from elsewhere */

static const struct counted_in IN_FRAMES = { "frames" }, IN_SECONDS = { "seconds" }, IN_BEATS = { "beats" };
static const struct of_face NEVER_ANGRY = { 1, { { PIECE_NAME, "never-angry", 0 } } };

/* A moment: a number, as the part counts them; or a frame of the timeline, wherever it stands: face(timeline(3000), HAPPY). */
static __inline struct moment timeline(double frame) { return (struct moment){ { PIECE_TIMELINE, 0, frame }, { PIECE_UNTIL_TIMELINE, 0, frame } }; }
static __inline struct moment moment_as_counted(double n) { return (struct moment){ a_number(n), until(n) }; }
static __inline struct moment moment_itself(struct moment m) { return m; }
#define MOMENT(m) _Generic((m), struct moment: moment_itself, default: moment_as_counted)(m)

static __inline struct early early(double is) { return (struct early){ is }; }               /* so much earlier than its first moment, as the part counts */
static __inline struct ease ease(double comes, double goes) { return (struct ease){ comes, goes }; }
static __inline struct line about(double x, double y, double z) { return (struct line){ x, y, z }; }

/* ---- For the whole dance ---- */

static __inline void say_name(FROM, const char *word, const char *name) { SAY(called, word, a_name(name)); }
static __inline void say_number(FROM, const char *word, double n) { SAY(called, word, a_number(n)); }
static __inline void say_face_of(FROM, const char *word, struct face which) { SAY(called, word, a_name(which.name)); }
static __inline void say_name_since(FROM, const char *word, const char *name, int since) { SAY(called, word, a_name(name), a_number(since)); }
static __inline void say_faces(FROM, const char *word, int count, const struct face *those, int before, const double *numbers)
{
    struct call_piece pieces[64];                                /* the macros below let no more through */
    for (int i = 0; i < before; i++) pieces[i] = a_number(numbers[i]);
    for (int i = 0; i < count; i++) pieces[before + i] = a_name(those[i].name);
    say(file, line, called, word, before + count, pieces);
}
static __inline void say_shapes(FROM, const char *word, int count, const struct shape_of_face *those)
{
    struct call_piece pieces[64];
    for (int i = 0; i < count; i++) pieces[i] = a_name(those[i].name);
    say(file, line, called, word, count, pieces);
}
static __inline void say_clip(FROM, struct who who, struct face clip, const char *from) { SAY(called, "clip", a_name(who.name), a_name(clip.name), a_name(from)); }
static __inline void say_laid(FROM, const char *word, int first, int last, int number) { SAY(called, word, a_number(first), until(last), a_number(number)); }
static __inline void say_made(FROM, struct face as, struct face whole, int count, const struct of_face *of)
{
    struct call_piece pieces[2 + 40 * 3];
    int n = 0;
    pieces[n++] = a_name(as.name);
    pieces[n++] = a_name(whole.name);
    for (int i = 1; i < count; i++) for (int k = 0; k < of[i].count; k++) pieces[n++] = of[i].pieces[k];    /* the first only stands there so that there is one */
    say(file, line, called, "made", n, pieces);
}
static __inline struct of_face mouth(struct face of) { return (struct of_face){ 2, { a_name("mouth"), a_name(of.name) } }; }
static __inline struct of_face brows(struct face of) { return (struct of_face){ 2, { a_name("brows"), a_name(of.name) } }; }
static __inline struct of_face eyes(struct face of) { return (struct of_face){ 2, { a_name("eyes"), a_name(of.name) } }; }
static __inline struct of_face shape(struct shape_of_face which, double much) { return (struct of_face){ 3, { a_name("shape"), a_name(which.name), a_number(much) } }; }

/* More than so many are refused by the compiler, as an array of -1. */
#define NO_MORE_THAN(most, type, ...) (int)(sizeof(char[sizeof((type[]){ __VA_ARGS__ }) / sizeof(type) <= (most) ? 1 : -1]) * sizeof((type[]){ __VA_ARGS__ }) / sizeof(type))

#define before(folder) say_name(FROM_HERE, "before(" #folder ")", "before", folder)
#define words_from(folder, frame) say_name_since(FROM_HERE, "words_from(" #folder ", " #frame ")", "words-from", folder, frame)
#define vowels(...) say_shapes(FROM_HERE, "vowels(" #__VA_ARGS__ ")", "vowels", NO_MORE_THAN(64, struct shape_of_face, __VA_ARGS__), (struct shape_of_face[]){ __VA_ARGS__ })
#define corners_left(share) say_number(FROM_HERE, "corners_left(" #share ")", "corners-left", share)
#define blink_by(clip_) say_face_of(FROM_HERE, "blink_by(" #clip_ ")", "blink-by", clip_)
#define smile_by(shuts, shut_, opens) say_faces(FROM_HERE, "smile_by(" #shuts ", " #shut_ ", " #opens ")", "smile-by", 3, (struct face[]){ (shuts), (shut_), (opens) }, 0, 0)
#define clip(who_, clip_, from) say_clip(FROM_HERE, "clip(" #who_ ", " #clip_ ", " #from ")", who_, clip_, from)
#define made(as, whole, ...) say_made(FROM_HERE, "made(" #as ", " #whole __VA_OPT__(", ") #__VA_ARGS__ ")", as, whole, NO_MORE_THAN(41, struct of_face, { 0 }, __VA_ARGS__), (struct of_face[]){ { 0 }, __VA_ARGS__ })
#define again(first, last, from) say_laid(FROM_HERE, "again(" #first ", " #last ", " #from ")", "again", first, last, from)
#define over(first, last, takes_) say_laid(FROM_HERE, "over(" #first ", " #last ", " #takes_ ")", "over", first, last, takes_)

/* ---- For a part, or a dancer in it ---- */

static __inline void say_part(FROM, int first, int last) { SAY(called, "part", a_number(first), until(last)); }
static __inline void say_dancer(FROM, struct who who) { SAY(called, "dancer", a_name(who.name)); }
struct since { int is_said, frame; };                            /* what may be left out: a third number is one too many for these, and refused */
struct share { int is_said; double is; };
static __inline void say_counts(FROM, struct counted_in in, struct since s) { SAY(called, "counts", a_name(in.unit), a_number(s.is_said ? s.frame : 0)); }
static __inline void say_words(FROM, struct share s) { SAY(called, "words", a_number(s.is_said ? s.is : 1)); }
static __inline void say_face_since(FROM, const char *word, struct face which, int since) { SAY(called, word, a_name(which.name), a_number(since)); }
static __inline void say_whole(FROM, const char *word, int n) { SAY(called, word, a_number(n)); }
static __inline void say_game(FROM, struct moment from, double takes_) { SAY(called, "game", from.from, a_number(takes_)); }

#define part(first, last) say_part(FROM_HERE, "part(" #first ", " #last ")", first, last)
#define dancer(who_) say_dancer(FROM_HERE, "dancer(" #who_ ")", who_)
#define counts(in, ...) say_counts(FROM_HERE, "counts(" #in __VA_OPT__(", ") #__VA_ARGS__ ")", in, (struct since){ 0 __VA_OPT__(+ 1, __VA_ARGS__) })    /* since frame 0 if none is said */
#define lives(clip_, since) say_face_since(FROM_HERE, "lives(" #clip_ ", " #since ")", "lives", clip_, since)
#define under(clip_, since) say_face_since(FROM_HERE, "under(" #clip_ ", " #since ")", "under", clip_, since)
#define from_before(frames) say_whole(FROM_HERE, "from_before(" #frames ")", "from-before", frames)
#define into_after(frames) say_whole(FROM_HERE, "into_after(" #frames ")", "into-after", frames)
#define around(frames) say_whole(FROM_HERE, "around(" #frames ")", "around", frames)
#define lids(share) say_number(FROM_HERE, "lids(" #share ")", "lids", share)
#define words(...) say_words(FROM_HERE, "words(" #__VA_ARGS__ ")", (struct share){ 0 __VA_OPT__(+ 1, __VA_ARGS__) })    /* all of them if no share is said */
#define game(from, takes_) say_game(FROM_HERE, "game(" #from ", " #takes_ ")", MOMENT(from), takes_)

/* ---- For a dancer ---- */

static __inline void say_face(FROM, struct moment at, struct face which) { SAY(called, "face", at.from, a_name(which.name)); }
static __inline void say_moments(FROM, const char *word, int count, const struct moment *those)
{
    struct call_piece pieces[64];
    for (int i = 0; i < count; i++) pieces[i] = those[i].from;
    say(file, line, called, word, count, pieces);
}
static __inline void say_while(FROM, const char *word, struct moment from, struct moment to) { SAY(called, word, from.from, to.until); }
static __inline void say_shut(FROM, const char *word, struct moment from, struct moment to, struct early e, struct ease in) { SAY(called, word, from.from, to.until, a_number(e.is), a_number(in.comes), a_number(in.goes)); }
static __inline void say_sings(FROM, struct moment from, struct moment to, double much) { SAY(called, "sings", from.from, to.until, a_number(much)); }
static __inline void say_aside(FROM, struct moment from, struct moment to, struct ease in, double degrees, struct line a, struct bone one, struct bone other)
{
    SAY(called, "eyes-aside", from.from, to.until, a_number(in.comes), a_number(in.goes), a_number(degrees), a_number(a.x), a_number(a.y), a_number(a.z), a_name(one.name), a_name(other.name));
}

/* Each of several moments by itself, as some may be numbers and some of the timeline: up to 64 in one call. */
#define NOTHING_THERE ()
#define ONCE_MORE(...) ONCE_MORE_3(ONCE_MORE_3(ONCE_MORE_3(ONCE_MORE_3(__VA_ARGS__))))
#define ONCE_MORE_3(...) ONCE_MORE_2(ONCE_MORE_2(ONCE_MORE_2(ONCE_MORE_2(__VA_ARGS__))))
#define ONCE_MORE_2(...) ONCE_MORE_1(ONCE_MORE_1(ONCE_MORE_1(ONCE_MORE_1(__VA_ARGS__))))
#define ONCE_MORE_1(...) __VA_ARGS__
#define EACH_MOMENT(...) ONCE_MORE(NEXT_MOMENT(__VA_ARGS__))
#define NEXT_MOMENT(m, ...) MOMENT(m), __VA_OPT__(NEXT_MOMENT_AGAIN NOTHING_THERE (__VA_ARGS__))
#define NEXT_MOMENT_AGAIN() NEXT_MOMENT

#define face(at, which) say_face(FROM_HERE, "face(" #at ", " #which ")", MOMENT(at), which)
#define comes(frames) say_whole(FROM_HERE, "comes(" #frames ")", "comes", frames)
#define blink(...) say_moments(FROM_HERE, "blink(" #__VA_ARGS__ ")", "blink", NO_MORE_THAN(64, struct moment, EACH_MOMENT(__VA_ARGS__)), (struct moment[]){ EACH_MOMENT(__VA_ARGS__) })
#define smile(from, to) say_while(FROM_HERE, "smile(" #from ", " #to ")", "smile", MOMENT(from), MOMENT(to))
#define wink(from, to) say_while(FROM_HERE, "wink(" #from ", " #to ")", "wink", MOMENT(from), MOMENT(to))
#define shut(from, to, early_, ease_) say_shut(FROM_HERE, "shut(" #from ", " #to ", " #early_ ", " #ease_ ")", "shut", MOMENT(from), MOMENT(to), early_, ease_)
#define shut_left(from, to, early_, ease_) say_shut(FROM_HERE, "shut_left(" #from ", " #to ", " #early_ ", " #ease_ ")", "shut-left", MOMENT(from), MOMENT(to), early_, ease_)
#define shut_calm(from, to, early_, ease_) say_shut(FROM_HERE, "shut_calm(" #from ", " #to ", " #early_ ", " #ease_ ")", "shut-calm", MOMENT(from), MOMENT(to), early_, ease_)
#define sings(from, to, share) say_sings(FROM_HERE, "sings(" #from ", " #to ", " #share ")", MOMENT(from), MOMENT(to), share)
#define in_turn(bars, later, ...) say_faces(FROM_HERE, "in_turn(" #bars ", " #later ", " #__VA_ARGS__ ")", "in-turn", NO_MORE_THAN(62, struct face, __VA_ARGS__), (struct face[]){ __VA_ARGS__ }, 2, (double[]){ (bars), (later) })
#define eyes_as_before() say(FROM_HERE, "eyes_as_before()", "eyes-as-before", 0, 0)
#define eyes_aside(from, to, ease_, degrees, about_, one, other) say_aside(FROM_HERE, "eyes_aside(" #from ", " #to ", " #ease_ ", " #degrees ", " #about_ ", " #one ", " #other ")", MOMENT(from), MOMENT(to), ease_, degrees, about_, one, other)

#define THE_FACES THE_TEXT(the_faces_say)
