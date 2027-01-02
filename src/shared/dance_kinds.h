/* dance_kinds.h: the calls of a dance that is written as code, one for each kind of wish, each with the options that this kind has and no other.
 * In:     who, which part, when, and what the kind is told, in the words of dance_words.h, dance_ways.h and dance_hands.h
 * Out:    each call as struct dance_call, given out as it is reached
 * Test:   tests/shared/test_dance_code.c
 *
 * Only dance_words.h includes it. What each kind does, and how far it goes, is told by src/2_change/README.md. */
#pragma once

static takes_call *takes;
static void *takes_to;

/* ---- What a call becomes ---- */

#define THE_CALL const char *file, int line, const char *called, const char *who, const char *names, const struct call_when *when    /* what every one begins with */
#define AS_CALLED file, line, called, who, names, when

static __inline void ask_all(THE_CALL, const char *kind, const struct for_all *o, struct call_pose goes_by, struct hand_shape shape, const struct call_word *const told[MOST_TOLD])
{
    struct dance_call c = { .file = file, .called = called, .line = line, .who = who, .parts = names, .when = when, .kind = kind, .by = o->by, .comes = o->comes, .goes = o->goes, .about = goes_by, .shape = shape.shape, .shaped = shape.shaped };
    for (int i = 0; i < MOST_TOLD; i++) c.told[i] = told[i];
    takes(takes_to, &c);
}
static const struct call_pose NO_POSE = { BY_NO_POSE };
static const struct hand_shape NO_SHAPE = { 0 };
static __inline void ask(THE_CALL, const char *kind, const struct for_all *o, const struct call_word *const told[MOST_TOLD]) { ask_all(AS_CALLED, kind, o, NO_POSE, NO_SHAPE, told); }
#define TOLD(...) (const struct call_word *[MOST_TOLD]){ __VA_ARGS__ }    /* what the kind is told, one after another; an option that was not said is empty */

/* What stands at the beginning and at the end of each call below. said_: its own words, as they stand in the file. */
#define BEGINS(said_, who_, names_, when_) __FILE__, __LINE__, said_ ")", WHO(who_), names_, WHEN(when_)
#define SAID(kind_, who_, part_, when_) kind_ "(" who_ ", " part_ ", " when_
#define OPTIONS(which_, ...) &(struct which_)AS_OPTIONS(__VA_ARGS__)
struct only_these { FOR_ALL_KINDS; };                            /* for a kind that has no option of its own */
#define FOR_ALL(...) &(struct only_these)AS_OPTIONS(__VA_ARGS__).all

/* ---- Where she is and how she is turned ---- */

#define place(who_, part_, when_, to_, ...) \
    ask(BEGINS(SAID("place", #who_, #part_, #when_) ", " #to_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, struct body: 0, struct hips: 0, AN_ARM, A_LEG, SOME), when_), "place", FOR_ALL(__VA_ARGS__), TOLD((to_).placed))

struct turn_options { FOR_ALL_KINDS; struct call_pose path_round; };
#define path_round(where_) (path_round, path_round, POSE, where_)    /* her path turns round where she is then: path_round(frame(640)), path_round(KEY_POSE) */
static __inline void ask_turn(THE_CALL, const struct call_word *how, int fits, const struct turn_options *o) { (void)fits; ask_all(AS_CALLED, "turn", &o->all, o->path_round, NO_SHAPE, TOLD(how)); }
#define HAS_A_HAND(part_) _Generic((part_), struct one_hand: 1, struct both_hands: 1, struct some_parts: 1, default: 0)    /* which of several parts there are is seen when a program reads it */
#define turn(who_, part_, when_, about_, ...) \
    ask_turn(BEGINS(SAID("turn", #who_, #part_, #when_) ", " #about_ __VA_OPT__(", ") #__VA_ARGS__, who_, ANY_PART(part_), when_), (about_).turned, FITS(HAS_A_HAND(part_) || !IS_OF_A_HAND(about_)), OPTIONS(turn_options, __VA_ARGS__))

#define counter(who_, part_, when_, sway_, ...) \
    ask(BEGINS(SAID("counter", #who_, #part_, #when_) ", " #sway_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, struct body: 0, struct chest: 0, SOME), when_), "counter", FOR_ALL(__VA_ARGS__), TOLD((sway_).swayed))

/* Each bounce of her hips runs on into her shoulders and arms. shoulder_: by how many degrees the shoulders go up and down for it; elbow_: by how many the elbows give */
#define wave(who_, part_, when_, shoulder_, elbow_, ...) \
    ask(BEGINS(SAID("wave", #who_, #part_, #when_) ", " #shoulder_ ", " #elbow_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, AN_ARM), when_), "wave", FOR_ALL(__VA_ARGS__), TOLD(number_told(shoulder_), number_told(elbow_)))

/* A run of hopping steps. bounce_: by how many m her hips go down and up in each; thigh_, knee_: by how many degrees the thigh of the free leg is lifted and its knee folded */
#define hops(who_, part_, when_, bounce_, thigh_, knee_, ...) \
    ask(BEGINS(SAID("hops", #who_, #part_, #when_) ", " #bounce_ ", " #thigh_ ", " #knee_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, struct body: 0, SOME), when_), "hops", FOR_ALL(__VA_ARGS__), TOLD(number_told(bounce_), number_told(thigh_), number_told(knee_)))

struct clip { const struct call_word *clip; };
struct clip_at { const struct call_word *clip_at; };
#define clip(name_) ((struct clip){ WORDS_OF({ "" name_ }) })    /* one of hers, by how its name ends */
#define clip_at(name_, frame_) ((struct clip_at){ WORDS_OF({ "" name_ }, NUMBER_OF((int){ frame_ })) })    /* and which frame of it */
struct standing { const struct call_word *standing; };
#define standing_in(when_) ((struct standing){ WORDS_OF({ "at" }, TIME_OF(ANY_TIME(when_))) })    /* frames of the dance in which she stands calmly */
struct stand_options { FOR_ALL_KINDS; const struct call_word *sideways; };
#define sideways() (sideways, sideways, WORDS_OF, { "sideways" })    /* only what tilts to her side is taken out */
static __inline void ask_stand(THE_CALL, struct clip as, struct standing in, const struct stand_options *o) { ask(AS_CALLED, "stand", &o->all, TOLD(as.clip, in.standing, o->sideways)); }
#define stand(who_, part_, when_, clip_, standing_, ...) \
    ask_stand(BEGINS(SAID("stand", #who_, #part_, #when_) ", " #clip_ ", " #standing_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, struct body: 0, struct hips: 0, struct chest: 0, struct head: 0, SOME), when_), (clip_), (standing_), OPTIONS(stand_options, __VA_ARGS__))

/* ---- How large ---- */

struct which_stays { struct call_pose stays; };
#define stays(where_) (stays, stays, POSE, where_)    /* the pose from which it is so many times as far; for steps, where she is then on the stage */
static __inline void ask_size(THE_CALL, double times, const struct which_stays *pose, const struct for_all *o) { ask_all(AS_CALLED, "size", o, pose->stays, NO_SHAPE, TOLD(number_told(times))); }
#define size(who_, part_, when_, times_, stays_, ...) \
    ask_size(BEGINS(SAID("size", #who_, #part_, #when_) ", " #times_ ", " #stays_ __VA_OPT__(", ") #__VA_ARGS__, who_, ANY_PART(part_), when_), (times_), &(struct which_stays){ AN_OPTION(stays_) }, FOR_ALL(__VA_ARGS__))

struct steps_options { FOR_ALL_KINDS; struct call_pose stays; };
static __inline void ask_steps(THE_CALL, double times, const struct steps_options *o) { ask_all(AS_CALLED, "steps", &o->all, o->stays, NO_SHAPE, TOLD(number_told(times))); }
#define steps(who_, part_, when_, times_, ...) \
    ask_steps(BEGINS(SAID("steps", #who_, #part_, #when_) ", " #times_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, struct body: 0, SOME), when_), (times_), OPTIONS(steps_options, __VA_ARGS__))

#define arc(who_, part_, when_, times_, ...) \
    ask(BEGINS(SAID("arc", #who_, #part_, #when_) ", " #times_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, struct body: 0, struct hips: 0, AN_ARM, A_LEG, SOME), when_), "arc", FOR_ALL(__VA_ARGS__), TOLD(number_told(times_)))

struct curve_options { FOR_ALL_KINDS; const struct call_word *toward; };
#define toward(...) (toward, toward, WORDS_OF, EACH(ONE_TOWARD, __VA_ARGS__))    /* to which side the ways are bowed: toward(OWN_FRONT, UP) */
#define ONE_TOWARD(way_) { WAY_OF_STAGE(way_) }
static __inline void ask_curve(THE_CALL, double share, const struct curve_options *o) { ask(AS_CALLED, "curve", &o->all, TOLD(number_told(share), o->toward)); }
#define curve(who_, part_, when_, share_, ...) \
    ask_curve(BEGINS(SAID("curve", #who_, #part_, #when_) ", " #share_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, AN_ARM, SOME), when_), (share_), OPTIONS(curve_options, __VA_ARGS__))

/* over_: by how much more than the shortest turn round shoulder or hip each way bows at the least, as a share of its straight line */
#define round_elbows(who_, part_, when_, over_, ...) \
    ask(BEGINS(SAID("round_elbows", #who_, #part_, #when_) ", " #over_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, AN_ARM), when_), "round-elbows", FOR_ALL(__VA_ARGS__), TOLD(number_told(over_)))
#define round_knees(who_, part_, when_, over_, ...) \
    ask(BEGINS(SAID("round_knees", #who_, #part_, #when_) ", " #over_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, A_LEG), when_), "round-knees", FOR_ALL(__VA_ARGS__), TOLD(number_told(over_)))

/* Each way of an arm at other times of its own: both ends of it stay in their frames. pace_: how fast it is at its fastest at the least, as so many times its mean speed; beats_ and share_: so long she creeps before a way instead of freezing, over so much of its length */
#define tsume(who_, part_, when_, pace_, ...) \
    ask(BEGINS(SAID("tsume", #who_, #part_, #when_) ", " #pace_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, AN_ARM), when_), "tsume", FOR_ALL(__VA_ARGS__), TOLD(number_told(pace_)))
#define tame(who_, part_, when_, beats_, share_, ...) \
    ask(BEGINS(SAID("tame", #who_, #part_, #when_) ", " #beats_ ", " #share_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, AN_ARM), when_), "tame", FOR_ALL(__VA_ARGS__), TOLD(number_told(beats_), number_told(share_)))

/* ---- When, and what is done elsewhere ---- */

struct later_options { FOR_ALL_KINDS; const struct call_word *at; };
#define at(when_) (at, at, WORDS_OF, { "at" }, TIME_OF(MOMENTS(when_)))    /* which frame, or which frames; a written move has its key pose for that */
static __inline void ask_later(THE_CALL, const char *kind, int count, const struct later_options *o) { ask(AS_CALLED, kind, &o->all, TOLD(frames_told(count), o->at)); }
#define LATER(kind_, who_, part_, when_, count_, said_, ...) ask_later(BEGINS(said_, who_, ANY_PART(part_), when_), kind_, (count_), OPTIONS(later_options, __VA_ARGS__))
#define later(who_, part_, when_, count_, ...) LATER("later", who_, part_, when_, count_, SAID("later", #who_, #part_, #when_) ", " #count_ __VA_OPT__(", ") #__VA_ARGS__, __VA_ARGS__)
#define earlier(who_, part_, when_, count_, ...) LATER("earlier", who_, part_, when_, count_, SAID("earlier", #who_, #part_, #when_) ", " #count_ __VA_OPT__(", ") #__VA_ARGS__, __VA_ARGS__)

#define moving_hold(who_, part_, move_, count_, ...) \
    ask(__FILE__, __LINE__, SAID("moving_hold", #who_, #part_, #move_) ", " #count_ __VA_OPT__(", ") #__VA_ARGS__ ")", WHO(who_), ANY_PART(part_), ONE_OF(move_, when, struct written_move: 0), "moving-hold", FOR_ALL(__VA_ARGS__), TOLD(frames_told(count_)))

struct seen { const struct call_word *seen; };
struct comes_in { const struct call_word *comes_in; };
#define seen_in(when_) ((struct seen){ WORDS_OF(TIME_OF(MOMENTS(when_))) })    /* what is seen in these frames now */
#define comes_in(when_) ((struct comes_in){ WORDS_OF({ "to" }, TIME_OF(MOMENTS(when_))) })    /* and in which it is to be seen */
#define time(who_, part_, when_, seen_, comes_in_, ...) \
    ask(BEGINS(SAID("time", #who_, #part_, #when_) ", " #seen_ ", " #comes_in_ __VA_OPT__(", ") #__VA_ARGS__, who_, ANY_PART(part_), when_), "time", FOR_ALL(__VA_ARGS__), TOLD((seen_).seen, (comes_in_).comes_in))

struct mirror_options { FOR_ALL_KINDS; struct call_pose path_round; };    /* without a pose she is led from where she was to where she has to be */
static __inline void ask_mirror(THE_CALL, const struct mirror_options *o) { ask_all(AS_CALLED, "mirror", &o->all, o->path_round, NO_SHAPE, TOLD(0)); }
#define mirror(who_, part_, when_, ...) \
    ask_mirror(BEGINS(SAID("mirror", #who_, #part_, #when_) __VA_OPT__(", ") #__VA_ARGS__, who_, ANY_PART(part_), when_), OPTIONS(mirror_options, __VA_ARGS__))

struct take_options { FOR_ALL_KINDS; const struct call_word *done_in, *done_by; };
#define done_in(when_) (done_in, done_in, WORDS_OF, TIME_OF(WHEN(when_)))    /* in which frames, or which written move; the same ones if it is not said */
#define done_by(dancer_) (done_by, done_by, WORDS_OF, { "from" }, { NAME_OF_DANCER(dancer_) })
static __inline void ask_take(THE_CALL, const struct take_options *o) { ask(AS_CALLED, "take", &o->all, TOLD(o->done_in, o->done_by)); }
#define take(who_, part_, when_, done_, ...) \
    ask_take(BEGINS(SAID("take", #who_, #part_, #when_) ", " #done_ __VA_OPT__(", ") #__VA_ARGS__, who_, ANY_PART(part_), when_), OPTIONS(take_options, done_, __VA_ARGS__))

/* ---- Hands ---- */

struct hand_options { FOR_ALL_KINDS; const struct call_word *as_its; };
#define as_its(hand_) (as_its, as_its, WORDS_OF, { ONE_OF(hand_, side, struct one_hand: 0) })    /* whichever hand it is, as this one of the clip, or its mirror picture */
static __inline void ask_hand(THE_CALL, struct clip_at as, const struct hand_options *o) { ask(AS_CALLED, "hand", &o->all, TOLD(as.clip_at, o->as_its)); }
#define ANY_HAND struct body: 0, AN_ARM, A_HAND, SOME
#define hand(who_, part_, when_, clip_at_, ...) \
    ask_hand(BEGINS(SAID("hand", #who_, #part_, #when_) ", " #clip_at_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, ANY_HAND), when_), (clip_at_), OPTIONS(hand_options, __VA_ARGS__))

static __inline void ask_fingers(THE_CALL, struct hand_shape how, const struct for_all *o) { ask_all(AS_CALLED, "fingers", o, NO_POSE, how, TOLD(how.told)); }
#define fingers(who_, part_, when_, shape_, ...) \
    ask_fingers(BEGINS(SAID("fingers", #who_, #part_, #when_) ", " #shape_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, ANY_HAND), when_), SHAPED(shape_), FOR_ALL(__VA_ARGS__))

#define read_fingers(who_, part_, when_, ...) \
    ask(BEGINS(SAID("read_fingers", #who_, #part_, #when_) __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, ANY_HAND), when_), "read-fingers", FOR_ALL(__VA_ARGS__), TOLD(0))

#define bend(who_, part_, when_, wrist_, ...) \
    ask(BEGINS(SAID("bend", #who_, #part_, #when_) ", " #wrist_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, A_HAND), when_), "bend", FOR_ALL(__VA_ARGS__), TOLD((wrist_).at_the_wrist))

static __inline const struct call_word *palm_told(const char *looks_to, const char *points_to) { return WORDS_OF({ looks_to }, { "fingers" }, { points_to }); }
#define palm(who_, part_, when_, looks_, point_, ...) \
    ask(BEGINS(SAID("palm", #who_, #part_, #when_) ", " #looks_ ", " #point_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, A_HAND), when_), "palm", FOR_ALL(__VA_ARGS__), TOLD(palm_told((looks_).palm_looks, (point_).fingers_do)))

#define drag(who_, part_, when_, degrees_, ...) \
    ask(BEGINS(SAID("drag", #who_, #part_, #when_) ", " #degrees_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, A_HAND), when_), "drag", FOR_ALL(__VA_ARGS__), TOLD(number_told(degrees_)))
/* No wrist flops over and no finger snaps: what turns by more than so many degrees a frame takes more frames for the same way. Below all else that is said of the hands */
#define soft_hands(who_, part_, when_, degrees_, ...) \
    ask(BEGINS(SAID("soft_hands", #who_, #part_, #when_) ", " #degrees_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, A_HAND), when_), "soft-hands", FOR_ALL(__VA_ARGS__), TOLD(number_told(degrees_)))
/* No elbow jerks: the same of the elbows, in the frames where one does. Below all else that is said of the arms */
#define soft_elbows(who_, part_, when_, degrees_, ...) \
    ask(BEGINS(SAID("soft_elbows", #who_, #part_, #when_) ", " #degrees_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, AN_ARM), when_), "soft-elbows", FOR_ALL(__VA_ARGS__), TOLD(number_told(degrees_)))

struct meet_options { FOR_ALL_KINDS; const struct call_word *apart; };
#define apart(...) (apart, apart, WAYS_AND_METRES, __VA_ARGS__)    /* so far the place on the right hand lies from the one on the left: apart(OWN_RIGHT, 0.01) */
static __inline void ask_meet(THE_CALL, struct on_left left, struct on_right right, const struct meet_options *o) { ask(AS_CALLED, "meet", &o->all, TOLD(left.on_left, right.on_right, o->apart)); }
#define meet(who_, part_, when_, left_at_, right_at_, ...) \
    ask_meet(BEGINS(SAID("meet", #who_, #part_, #when_) ", " #left_at_ ", " #right_at_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, struct both_arms: 0, SOME), when_), (left_at_), (right_at_), OPTIONS(meet_options, __VA_ARGS__))

/* ---- One arm as a whole, the chest as it faced, and where she looks ---- */

#define held(who_, part_, when_, ...) \
    ask(BEGINS(SAID("held", #who_, #part_, #when_) __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, struct chest: 0, AN_ARM, SOME), when_), "held", FOR_ALL(__VA_ARGS__), TOLD(0))

#define poke(who_, part_, when_, spot_, index_, thumb_, elbow_, ...) \
    ask(BEGINS(SAID("poke", #who_, #part_, #when_) ", " #spot_ ", " #index_ ", " #thumb_ ", " #elbow_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, struct one_arm: 0, SOME), when_), "poke", FOR_ALL(__VA_ARGS__), \
        TOLD((spot_).a_spot, (index_).index_way, (thumb_).thumb_way, (elbow_).elbow_way))

struct a_table { const struct call_word *a_table; };
#define table(name_) ((struct a_table){ WORDS_OF({ "" name_ }) })    /* in the data folder, with a row for each frame or for some */
#define through(who_, part_, when_, table_, ...) \
    ask(BEGINS(SAID("through", #who_, #part_, #when_) ", " #table_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, struct one_arm: 0, SOME), when_), "through", FOR_ALL(__VA_ARGS__), TOLD((table_).a_table))

struct look_options { FOR_ALL_KINDS; const struct call_word *face_beside; };
#define face_beside(...) (face_beside, face_beside, WORDS_OF, EACH_TWO(ONE_BESIDE, __VA_ARGS__))    /* degrees; her eyes stay on it: face_beside(LEFT, 20, UP, 5) */
static __inline const char *what_is_looked_at(struct looked_at it) { return it.looked_at; }
static __inline const char *who_is_looked_at(struct dancer her) { return her.names; }
static __inline void ask_look(THE_CALL, const char *looked_at, const struct look_options *o) { ask(AS_CALLED, "look", &o->all, TOLD(WORDS_OF({ looked_at }), o->face_beside)); }
#define look(who_, part_, when_, at_, ...) \
    ask_look(BEGINS(SAID("look", #who_, #part_, #when_) ", " #at_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, struct head: 0, SOME), when_), _Generic((at_), struct looked_at: what_is_looked_at, struct dancer: who_is_looked_at)(at_), OPTIONS(look_options, __VA_ARGS__))

/* ---- Life, bounce and calm ---- */

struct life_options { FOR_ALL_KINDS; const struct call_word *elbows; };
#define elbows(degrees_) (elbows, elbows, WORDS_OF, { "elbows" }, NUMBER_OF(degrees_))    /* they go out and back by so many with each breath */
static __inline const struct call_word *clip_told(struct clip c) { return c.clip; }
static __inline const struct call_word *clip_at_told(struct clip_at c) { return c.clip_at; }
static __inline void ask_life(THE_CALL, const struct call_word *as, const struct life_options *o) { ask(AS_CALLED, "life", &o->all, TOLD(as, o->elbows)); }
#define life(who_, part_, when_, clip_, ...) \
    ask_life(BEGINS(SAID("life", #who_, #part_, #when_) ", " #clip_ __VA_OPT__(", ") #__VA_ARGS__, who_, ANY_PART(part_), when_), _Generic((clip_), struct clip: clip_told, struct clip_at: clip_at_told)(clip_), OPTIONS(life_options, __VA_ARGS__))

struct bounce_options { FOR_ALL_KINDS; const struct call_word *hop; };
#define hop(share_) (hop, hop, WORDS_OF, { "hop" }, NUMBER_OF(share_))    /* her feet leave the floor by this share of how far she bounces */
static __inline void ask_bounce(THE_CALL, double times, const struct bounce_options *o) { ask(AS_CALLED, "bounce", &o->all, TOLD(number_told(times), o->hop)); }
#define bounce(who_, part_, when_, times_, ...) \
    ask_bounce(BEGINS(SAID("bounce", #who_, #part_, #when_) ", " #times_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, struct body: 0, struct hips: 0, SOME), when_), (times_), OPTIONS(bounce_options, __VA_ARGS__))

struct steady_options { FOR_ALL_KINDS; const struct call_word *level; };
#define level() (level, level, WORDS_OF, { "level" })    /* her hips along the floor only; they rise and sink as they did */
struct within { const struct call_word *within; };
#define within(metres_, degrees_) ((struct within){ WORDS_OF(NUMBER_OF(metres_), NUMBER_OF(degrees_)) })    /* so far her hips at most go elsewhere, and so far a bone is turned elsewhere */
static __inline void ask_steady(THE_CALL, struct within how, const struct steady_options *o) { ask(AS_CALLED, "steady", &o->all, TOLD(how.within, o->level)); }
#define steady(who_, part_, when_, within_, ...) \
    ask_steady(BEGINS(SAID("steady", #who_, #part_, #when_) ", " #within_ __VA_OPT__(", ") #__VA_ARGS__, who_, ANY_PART(part_), when_), (within_), OPTIONS(steady_options, __VA_ARGS__))

#define soft_knees(who_, part_, when_, degrees_, ...) \
    ask(BEGINS(SAID("soft_knees", #who_, #part_, #when_) ", " #degrees_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, A_LEG), when_), "soft-knees", FOR_ALL(__VA_ARGS__), TOLD(number_told(degrees_)))
#define sure_feet(who_, part_, when_, metres_, ...) \
    ask(BEGINS(SAID("sure_feet", #who_, #part_, #when_) ", " #metres_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, A_LEG), when_), "sure-feet", FOR_ALL(__VA_ARGS__), TOLD(number_told(metres_)))

/* ---- Feet ---- */

#define step(who_, part_, when_, in_air_, halfway_, ...)         /* in_air_: the frames in which the foot lifts and lands */ \
    ask(BEGINS(SAID("step", #who_, #part_, #when_) ", " #in_air_ ", " #halfway_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, struct one_leg: 0, SOME), when_), "step", FOR_ALL(__VA_ARGS__), \
        TOLD(WORDS_OF(TIME_OF(ONE_OF(in_air_, when, struct stretch: 0))), (halfway_).off_the_way))

#define planted(who_, part_, when_, stands_, ...)                /* stands_: the frame in which the ball is where it stays */ \
    ask(BEGINS(SAID("planted", #who_, #part_, #when_) ", " #stands_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, struct one_leg: 0, SOME), when_), "planted", FOR_ALL(__VA_ARGS__), TOLD(WORDS_OF(TIME_OF((stands_).moment))))

#define roll(who_, part_, when_, over_, ...) \
    ask(BEGINS(SAID("roll", #who_, #part_, #when_) ", " #over_ __VA_OPT__(", ") #__VA_ARGS__, who_, (part_).foot, when_), "roll", FOR_ALL(__VA_ARGS__), TOLD((over_).rolled))

#define footwork(who_, part_, when_, table_, ...) \
    ask(BEGINS(SAID("footwork", #who_, #part_, #when_) ", " #table_ __VA_OPT__(", ") #__VA_ARGS__, who_, ONE_OF(part_, part, struct body: 0, SOME), when_), "footwork", FOR_ALL(__VA_ARGS__), TOLD((table_).a_table))
