/* dance_master.h: the words in which the_dance.c says all that a dance is besides its wishes: song, tempo, sections, moves, dancers and their files, readings, what hangs and sways. A wrong name or a wrong kind of thing is refused by the compiler.
 * In:     dances/<name>/the_dance.c, which includes this behind the names of its dance, names.h
 * Out:    a function of the dance's library that gives all of it out from top to bottom (dance_told.h), for dance_master.c
 * Test:   tests/shared/test_whole_dance.c
 *
 *     THE_WHOLE_DANCE
 *     {
 *         tempo(156);
 *         section(VERSE_1, bars(9, 16), ACCEPTED);
 *         wishes(verse_1);
 *         dancer(SOMEBODY);
 *         foot(SOMEBODY, LEFT_FOOT, frames(1172, 1284), DRAGS);
 *     }
 *
 * src/9_into_code/README.md has a table of all words beside those of a text. Each means what dance_text.h says of it.
 * All words here are macros: whatever dance_words.h means by one of them, in the_dance.c it is this. Wishes stand in files of their own. */
#pragma once
#include "dance_names.h"

/* A shape of a hand may be called OPEN too, among the names of the dance: so what the programs call so has another name here. */
#undef OPEN
#undef OKAYISH
#undef ACCEPTED
#undef WAY_OUT_OPEN
#define OPEN IS_OPEN
#define OKAYISH IS_OKAYISH
#define ACCEPTED IS_ACCEPTED
#define WAY_OUT_OPEN IS_WAY_OUT_OPEN
#include "dance_told.h"

/* ---- The kinds of things. Each is a type of its own, so that none can stand where another belongs ---- */

struct told_frames { int first, last; };
struct told_bars { int first, last; };
struct told_state { enum accepted is; };
struct told_lead { enum body_part is; };
struct told_foot { int side; const char *names; };                   /* names: as a wish has that part */
struct told_hand { int side; const char *names; };
struct told_foot_is { enum foot_is is; double high; };
struct told_goal { enum reaches is; int side; const char *whose; };
struct told_lies { enum lies is; };
struct told_way { double x, z; };
struct told_off { double x, z; };
struct told_settings { const char *name; };
struct told_bones { const char *name; };
struct told_clip { const char *name; };
struct told_spot { double x, y, z; };
struct told_from { struct told_spot at; };
struct told_to { struct told_spot at; };
struct told_thick { double from, to; };
struct told_second { double is; };
struct told_folder { const char *name; };
struct told_outlines { const char *name; };
struct told_clip_frame { int is; };
struct told_none { const struct told_none *none; };                  /* takes what stands there without being an option, so that the compiler refuses it */
struct told_number { int is_said; double is; };

#undef frames
#undef bars
#define frames(first_, last_) ((struct told_frames){ (first_), (last_) })
#define bars(first_, last_) ((struct told_bars){ (first_), (last_) })

#undef OPEN
#undef OKAYISH
#undef ACCEPTED
#undef WAY_OUT_OPEN
#define OPEN ((struct told_state){ IS_OPEN })                        /* not accepted yet */
#define OKAYISH ((struct told_state){ IS_OKAYISH })                  /* good enough for now */
#define ACCEPTED ((struct told_state){ IS_ACCEPTED })                /* all of it */
#define WAY_OUT_OPEN ((struct told_state){ IS_WAY_OUT_OPEN })        /* the game's clip is accepted, its way out into the next section is not */

#undef LEFT_FOOT
#undef RIGHT_FOOT
#undef LEFT_HAND
#undef RIGHT_HAND
#define LEFT_FOOT ((struct told_foot){ 0, "left-foot" })
#define RIGHT_FOOT ((struct told_foot){ 1, "right-foot" })
#define LEFT_HAND ((struct told_hand){ 0, "left-hand" })
#define RIGHT_HAND ((struct told_hand){ 1, "right-hand" })

/* ---- How a thing is given out ---- */

static struct dance_asks *told_asks;
static __inline void told_tell(const char *file, int line, const char *called, struct told is)
{
    is.file = file;
    is.line = line;
    is.called = called;
    told_asks->told(told_asks->to, &is);
}
#define TELL(called_, ...) told_tell(__FILE__, __LINE__, called_, (struct told){ __VA_ARGS__ })
static __inline const char *told_her(one_dancer her) { return her.names; }

/* ---- What a dance says once ---- */

#undef name
#undef song
#undef video
#undef tempo
#undef beats
#undef first_bar
#undef begins
#undef studio
#undef studio_floor
#undef stored_on
#undef movement
#undef stretches
#undef clean_colors
#undef big_screen
#undef hands_read
#undef maps
#define name(said_) TELL("name(" #said_ ")", .word = TOLD_NAME, .said = (said_))
#define song(file_) TELL("song(" #file_ ")", .word = TOLD_SONG, .said = (file_))                         /* all files and folders are named as seen from the data folder */
#define video(file_) TELL("video(" #file_ ")", .word = TOLD_VIDEO, .said = (file_))
#define tempo(beats_a_minute_) TELL("tempo(" #beats_a_minute_ ")", .word = TOLD_TEMPO, .number = { (beats_a_minute_) })
#define beats(in_a_bar_) TELL("beats(" #in_a_bar_ ")", .word = TOLD_BEATS, .number = { (in_a_bar_) })
#define first_bar(second_) TELL("first_bar(" #second_ ")", .word = TOLD_FIRST_BAR, .number = { (second_) })
#define begins(second_) TELL("begins(" #second_ ")", .word = TOLD_BEGINS, .number = { (second_) })
#define studio(file_) TELL("studio(" #file_ ")", .word = TOLD_STUDIO, .said = (file_))
#define studio_floor(larger_, x_, z_) TELL("studio_floor(" #larger_ ", " #x_ ", " #z_ ")", .word = TOLD_STUDIO_FLOOR, .number = { (larger_), (x_), (z_) })
#define stored_on(file_) TELL("stored_on(" #file_ ")", .word = TOLD_STORED_ON, .said = (file_))
#define movement(folder_) TELL("movement(" #folder_ ")", .word = TOLD_MOVEMENT, .said = (folder_))
#define stretches(file_) TELL("stretches(" #file_ ")", .word = TOLD_STRETCHES, .said = (file_))
#define clean_colors(folder_) TELL("clean_colors(" #folder_ ")", .word = TOLD_CLEAN_COLORS, .said = (folder_))
#define big_screen(file_) TELL("big_screen(" #file_ ")", .word = TOLD_BIG_SCREEN, .said = (file_))       /* the picture on the big screen of the ray-traced stage */
#define hands_read(file_) TELL("hands_read(" #file_ ")", .word = TOLD_HANDS_READ, .said = (file_))
#define maps(file_) TELL("maps(" #file_ ")", .word = TOLD_MAPS, .said = (file_))                         /* the list that says where the depth and facing maps of the video lie */

/* ---- Its sections, and stretches that are not a section ---- */

#undef section
#undef open_again
#undef better_than_read
#undef hold_hands
#undef crowd_jumps
#undef reading
#undef from_second
#undef folder
#undef outlines
static __inline void told_section(const char *file, int line, const char *called, struct a_section it, struct told_bars bars_, struct told_state state) { told_tell(file, line, called, (struct told){ .word = TOLD_SECTION, .said = it.name, .first = bars_.first, .last = bars_.last, .which = state.is }); }
#define section(section_, bars_, accepted_) told_section(__FILE__, __LINE__, "section(" #section_ ", " #bars_ ", " #accepted_ ")", (section_), (bars_), (accepted_))
static __inline void told_these(const char *file, int line, const char *called, enum told_word word, struct told_frames of) { told_tell(file, line, called, (struct told){ .word = word, .first = of.first, .last = of.last }); }
#define open_again(frames_) told_these(__FILE__, __LINE__, "open_again(" #frames_ ")", TOLD_OPEN_AGAIN, (frames_))
#define better_than_read(frames_) told_these(__FILE__, __LINE__, "better_than_read(" #frames_ ")", TOLD_BETTER, (frames_))
#define hold_hands(frames_) told_these(__FILE__, __LINE__, "hold_hands(" #frames_ ")", TOLD_HOLD_HANDS, (frames_))
static __inline void told_jumps(const char *file, int line, const char *called, struct told_bars of) { told_tell(file, line, called, (struct told){ .word = TOLD_CROWD_JUMPS, .first = of.first, .last = of.last }); }
#define crowd_jumps(bars_) told_jumps(__FILE__, __LINE__, "crowd_jumps(" #bars_ ")", (bars_))          /* in these the crowd on that stage jumps; in all others it is calm */
#define from_second(second_) ((struct told_second){ (second_) })
#define folder(name_) ((struct told_folder){ (name_) })
#define outlines(name_) ((struct told_outlines){ (name_) })
static __inline void told_reading(const char *file, int line, const char *called, struct told_frames of, struct told_second begins_, struct told_folder in, struct told_outlines by_)
{
    told_tell(file, line, called, (struct told){ .word = TOLD_READING, .first = of.first, .last = of.last, .number = { begins_.is }, .said = in.name, .more = by_.name });
}
#define reading(frames_, from_second_, folder_, outlines_) told_reading(__FILE__, __LINE__, "reading(" #frames_ ", " #from_second_ ", " #folder_ ", " #outlines_ ")", (frames_), (from_second_), (folder_), (outlines_))

/* ---- Where it is not to go by the video, as the owner asked for something else ----
 * Who and which part are said as in a wish, and one hand or foot by the word that the calls below take, too. */

#undef owner_asked
#undef parts
#define NAME_OF_TOLD_PART(part_) ONE_OF(part_, names, struct told_hand: 0, struct told_foot: 0, struct foot: 0, ANY_PART)
#define parts(...) ((struct some_parts){ JOINED(',', EACH(NAME_OF_TOLD_PART, __VA_ARGS__)) })
static __inline void told_asked(const char *file, int line, const char *called, const char *who, const char *names, struct told_frames of, const char *what) { told_tell(file, line, called, (struct told){ .word = TOLD_OWNER_ASKED, .who = who, .said = names, .more = what, .first = of.first, .last = of.last }); }
#define owner_asked(who_, part_, frames_, what_) told_asked(__FILE__, __LINE__, "owner_asked(" #who_ ", " #part_ ", " #frames_ ", " #what_ ")", WHO(who_), NAME_OF_TOLD_PART(part_), (frames_), (what_))

/* ---- Its moves ---- */

#undef written_move
#undef tells
#undef goes_like
#undef held_until
#define NOT_YET_SAID ((struct written_move){ &(struct call_when){ "open" } })             /* what she does there nobody has filled in yet */
#define LED_BY_HIPS ((struct told_lead){ PART_HIPS })
#define LED_BY_CHEST ((struct told_lead){ PART_CHEST })
#define LED_BY_HEAD ((struct told_lead){ PART_HEAD })
#define LED_BY_ARMS ((struct told_lead){ PART_ARMS })
#define LED_BY_HANDS ((struct told_lead){ PART_HANDS })
#define LED_BY_FEET ((struct told_lead){ PART_FEET })
struct told_move_options { int nothing; struct told_none none; const char *tells; struct written_move like; struct told_number held; };
#define tells(said_) .tells = (said_)                                /* what the key pose at its end tells */
static __inline struct written_move told_like(struct written_move it) { return it; }    /* a bare string would else be taken for what is in it */
#define goes_like(move_) .like = told_like(move_)                        /* it is meant to go as another one: the two are held against each other */
#define held_until(frame_) .held = { 1, (frame_) }                   /* until which frame she keeps that pose alive */
static __inline void told_move(const char *file, int line, const char *called, struct written_move it, struct told_frames of, struct told_lead lead, struct told_move_options o)
{
    told_tell(file, line, called, (struct told){ .word = TOLD_MOVE, .said = it.when->move, .first = of.first, .last = of.last, .which = lead.is, .more = o.tells, .third = o.like.when ? o.like.when->move : 0, .number = { o.held.is }, .given = (unsigned)o.held.is_said });
}
#define written_move(move_, frames_, lead_, ...) told_move(__FILE__, __LINE__, "written_move(" #move_ ", " #frames_ ", " #lead_ ")", (move_), (frames_), (lead_), (struct told_move_options){ .nothing = 0, __VA_ARGS__ })

/* ---- Its dancers, in the order in which all programs count them, and their files ---- */

#undef dancer
#undef mark
#undef outline
#undef file
#undef dance
#undef outfit
#undef outfit_dance
#undef further_outfit
#undef clips
#undef outfit_clips
#undef takes_off
#undef shoulders
#undef chest_gives
#define dancer(who_) TELL("dancer(" #who_ ")", .word = TOLD_DANCER, .who = told_her(who_))
#define mark(who_, x_, z_) TELL("mark(" #who_ ", " #x_ ", " #z_ ")", .word = TOLD_MARK, .who = told_her(who_), .number = { (x_), (z_) })
#define outline(who_, nth_) TELL("outline(" #who_ ", " #nth_ ")", .word = TOLD_OUTLINE, .who = told_her(who_), .number = { (nth_) })
#define HER_WORDS(word_, called_, who_, said_) TELL(called_ "(" #who_ ", " #said_ ")", .word = word_, .who = told_her(who_), .said = (said_))
#define file(who_, file_) HER_WORDS(TOLD_FILE, "file", who_, file_)
#define dance(who_, file_) HER_WORDS(TOLD_DANCE, "dance", who_, file_)
#define outfit(who_, file_) HER_WORDS(TOLD_OUTFIT, "outfit", who_, file_)
#define outfit_dance(who_, file_) HER_WORDS(TOLD_OUTFIT_DANCE, "outfit_dance", who_, file_)
#define further_outfit(who_, file_) HER_WORDS(TOLD_FURTHER_OUTFIT, "further_outfit", who_, file_)
#define clips(who_, file_) HER_WORDS(TOLD_CLIPS, "clips", who_, file_)
#define outfit_clips(who_, file_) HER_WORDS(TOLD_OUTFIT_CLIPS, "outfit_clips", who_, file_)
#define takes_off(who_, parts_) HER_WORDS(TOLD_TAKES_OFF, "takes_off", who_, parts_)
#define shoulders(who_, degrees_) TELL("shoulders(" #who_ ", " #degrees_ ")", .word = TOLD_SHOULDERS, .who = told_her(who_), .number = { (degrees_) })
#define chest_gives(who_, metres_) TELL("chest_gives(" #who_ ", " #metres_ ")", .word = TOLD_CHEST_GIVES, .who = told_her(who_), .number = { (metres_) })

/* ---- What was looked up for them ---- */

#undef lost
#undef elsewhere
#undef moved
#undef foot
#undef reach
static __inline void told_lost(const char *file_, int line, const char *called, one_dancer her, struct told_frames of) { told_tell(file_, line, called, (struct told){ .word = TOLD_LOST, .who = her.names, .first = of.first, .last = of.last }); }
#define lost(who_, frames_) told_lost(__FILE__, __LINE__, "lost(" #who_ ", " #frames_ ")", (who_), (frames_))

/* moved(RIGHT, 0.28, BACK, 0.24): one way across the stage, one along it, or both. */
#undef LEFT
#undef RIGHT
#undef FRONT
#undef BACK
#define LEFT ((struct told_way){ 1, 0 })
#define RIGHT ((struct told_way){ -1, 0 })
#define FRONT ((struct told_way){ 0, 1 })
#define BACK ((struct told_way){ 0, -1 })
static __inline struct told_off told_moved(int both, struct told_way a, double metres, struct told_way b, double other)
{
    const struct told_off nowhere = { 0, 0 };                        /* which is refused */
    if (!(metres > 0) || (both && (!(other > 0) || (a.x != 0) == (b.x != 0)))) return nowhere;
    return (struct told_off){ 0 + a.x * metres + b.x * other, 0 + a.z * metres + b.z * other };
}
#define MOVED_ONE(a, b) (0, a, b, ((struct told_way){ 0, 0 }), 0)
#define MOVED_BOTH(a, b, c, d) (1, a, b, c, d)
#define MOVED_ODD(...) (each_way_needs_its_metres)
#define MOVED_WHICH(a, b, c, d, which, ...) which
#define moved(...) told_moved MOVED_WHICH(__VA_ARGS__, MOVED_BOTH, MOVED_ODD, MOVED_ONE, MOVED_ODD)(__VA_ARGS__)
static __inline void told_elsewhere(const char *file_, int line, const char *called, one_dancer her, struct told_frames of, struct told_off off_) { told_tell(file_, line, called, (struct told){ .word = TOLD_ELSEWHERE, .who = her.names, .first = of.first, .last = of.last, .number = { off_.x, off_.z } }); }
#define elsewhere(who_, frames_, moved_) told_elsewhere(__FILE__, __LINE__, "elsewhere(" #who_ ", " #frames_ ", " #moved_ ")", (who_), (frames_), moved_)

#undef lifted
#undef STANDS
#undef IN_AIR
#undef DRAGS
#define STANDS ((struct told_foot_is){ FOOT_STANDS, 0 })
#define IN_AIR ((struct told_foot_is){ FOOT_IN_AIR, 0 })
#define DRAGS ((struct told_foot_is){ FOOT_DRAGS, 0 })
#define lifted(metres_) ((struct told_foot_is){ FOOT_LIFTED, (metres_) })
static __inline void told_foot_goes(const char *file_, int line, const char *called, one_dancer her, struct told_foot which, struct told_frames of, struct told_foot_is is) { told_tell(file_, line, called, (struct told){ .word = TOLD_FOOT, .who = her.names, .side = which.side, .first = of.first, .last = of.last, .which = is.is, .number = { is.high } }); }
#define foot(who_, foot_, frames_, is_) told_foot_goes(__FILE__, __LINE__, "foot(" #who_ ", " #foot_ ", " #frames_ ", " #is_ ")", (who_), (foot_), (frames_), (is_))

#undef hand_of
#undef HER_CHEEK
#undef HER_HIP
#define HER_CHEEK ((struct told_goal){ REACHES_CHEEK, 0, 0 })        /* her own, on the side of that hand */
#define HER_HIP ((struct told_goal){ REACHES_HIP, 0, 0 })
static __inline struct told_goal told_hand_of(one_dancer other, struct told_hand which) { return (struct told_goal){ REACHES_HAND, which.side, other.names }; }
#define hand_of(who_, hand_) told_hand_of((who_), (hand_))
static __inline void told_reach(const char *file_, int line, const char *called, one_dancer her, struct told_hand hand_, struct told_frames of, struct told_goal goal) { told_tell(file_, line, called, (struct told){ .word = TOLD_REACH, .who = her.names, .side = hand_.side, .first = of.first, .last = of.last, .which = goal.is, .other_side = goal.side, .said = goal.whose }); }
#define reach(who_, hand_, frames_, goal_) told_reach(__FILE__, __LINE__, "reach(" #who_ ", " #hand_ ", " #frames_ ", " #goal_ ")", (who_), (hand_), (frames_), (goal_))

/* ---- What hangs on them. A name may have * for any letters, and ? for one ---- */

#undef settings
#undef bones
#undef clip
#define settings(name_) ((struct told_settings){ (name_) })
#define bones(name_) ((struct told_bones){ (name_) })                /* for lies_on some, with blanks between them */
#define clip(name_) ((struct told_clip){ (name_) })                  /* how its name ends */

#undef STRAND
#undef LONG
#undef RING
#undef TIGHT
#undef ON_HER
#define STRAND ((struct told_lies){ LIES_STRAND })
#define LONG ((struct told_lies){ LIES_LONG })
#define RING ((struct told_lies){ LIES_RING })
#define TIGHT ((struct told_lies){ LIES_TIGHT })
#define ON_HER ((struct told_lies){ LIES_ON_HER })
#undef hangs
#undef back
#undef calmed
#undef air
#undef down
#undef off
struct told_hangs_options { int nothing; struct told_none none; struct told_number back, calmed, air, down, off; };
#define back(a_second_) .back = { 1, (a_second_) }                   /* how fast it is drawn back, 1/s */
#define calmed(share_) .calmed = { 1, (share_) }                     /* how much of its swinging on is calmed, 0 to 1 */
#define air(a_second_) .air = { 1, (a_second_) }                     /* how much the air holds it, 1/s */
#define down(metres_) .down = { 1, (metres_) }                       /* how it is drawn down as she leans, m/s2 */
#define off(metres_) .off = { 1, (metres_) }                         /* how much further than the settings say it keeps off a body */
static __inline void told_hangs(const char *file_, int line, const char *called, one_dancer her, struct told_settings of, struct told_lies lies_, struct told_hangs_options o)
{
    told_tell(file_, line, called, (struct told){ .word = TOLD_HANGS, .who = her.names, .said = of.name, .which = lies_.is, .number = { o.back.is, o.calmed.is, o.air.is, o.down.is, o.off.is },
                                                  .given = (unsigned)(o.back.is_said | o.calmed.is_said << 1 | o.air.is_said << 2 | o.down.is_said << 3 | o.off.is_said << 4) });
}
#define hangs(who_, settings_, lies_, ...) told_hangs(__FILE__, __LINE__, "hangs(" #who_ ", " #settings_ ", " #lies_ ")", (who_), (settings_), (lies_), (struct told_hangs_options){ .nothing = 0, __VA_ARGS__ })

#undef hangs_too
#undef kept_out_of
struct told_hangs_too_options { int nothing; struct told_none none; struct told_settings bodies; };
static __inline struct told_settings told_bodies(struct told_settings of) { return of; }
#define kept_out_of(settings_) .bodies = told_bodies(settings_)            /* of the bodies that these name */
static __inline void told_hangs_too(const char *file_, int line, const char *called, one_dancer her, struct told_bones which, struct told_settings like, struct told_hangs_too_options o) { told_tell(file_, line, called, (struct told){ .word = TOLD_HANGS_TOO, .who = her.names, .said = which.name, .more = like.name, .third = o.bodies.name }); }
#define hangs_too(who_, bones_, like_, ...) told_hangs_too(__FILE__, __LINE__, "hangs_too(" #who_ ", " #bones_ ", " #like_ ")", (who_), (bones_), (like_), (struct told_hangs_too_options){ .nothing = 0, __VA_ARGS__ })

#undef turns_with
#undef lies_on
#undef lies_on_back_of
#undef turns_at_most
#undef goes_together
static __inline void told_of_bones(const char *file_, int line, const char *called, enum told_word word, one_dancer her, struct told_bones which, struct told_bones other, double number) { told_tell(file_, line, called, (struct told){ .word = word, .who = her.names, .said = which.name, .more = other.name, .number = { number } }); }
#define turns_with(who_, bone_, on_which_) told_of_bones(__FILE__, __LINE__, "turns_with(" #who_ ", " #bone_ ", " #on_which_ ")", TOLD_TURNS_WITH, (who_), (bone_), (on_which_), 0)
#define lies_on(who_, bones_) told_of_bones(__FILE__, __LINE__, "lies_on(" #who_ ", " #bones_ ")", TOLD_LIES_ON, (who_), (bones_), (struct told_bones){ 0 }, 0)
#define lies_on_back_of(who_, bones_) told_of_bones(__FILE__, __LINE__, "lies_on_back_of(" #who_ ", " #bones_ ")", TOLD_LIES_ON_BACK_OF, (who_), (bones_), (struct told_bones){ 0 }, 0)
#define turns_at_most(who_, bones_, degrees_) told_of_bones(__FILE__, __LINE__, "turns_at_most(" #who_ ", " #bones_ ", " #degrees_ ")", TOLD_TURNS_AT_MOST, (who_), (bones_), (struct told_bones){ 0 }, (degrees_))
static __inline void told_goes_together(const char *file_, int line, const char *called, one_dancer her, struct told_settings of, double a_second) { told_tell(file_, line, called, (struct told){ .word = TOLD_GOES_TOGETHER, .who = her.names, .said = of.name, .number = { a_second } }); }
#define goes_together(who_, settings_, a_second_) told_goes_together(__FILE__, __LINE__, "goes_together(" #who_ ", " #settings_ ", " #a_second_ ")", (who_), (settings_), (a_second_))

#undef sways
#undef in_frame
#undef by
#undef comes
#undef goes
#undef ease
struct told_sways_options { int nothing; struct told_none none; struct told_number by, comes, goes; };
#define in_frame(nth_) ((struct told_clip_frame){ (nth_) })          /* of the clip: she is in it as the dance begins */
#define by(share_) .by = { 1, (share_) }                             /* of what it does there */
#define comes(frames_) .comes = { 1, (frames_) }                     /* in how many frames of these it comes, 0 for at once */
#define goes(frames_) .goes = { 1, (frames_) }
#define ease(in_, out_) comes(in_), goes(out_)
static __inline void told_sways(const char *file_, int line, const char *called, one_dancer her, struct told_clip as, struct told_clip_frame from_, struct told_frames of, struct told_sways_options o)
{
    told_tell(file_, line, called, (struct told){ .word = TOLD_SWAYS, .who = her.names, .said = as.name, .first = of.first, .last = of.last, .number = { from_.is, o.by.is, o.comes.is, o.goes.is },
                                                  .given = (unsigned)(o.by.is_said | o.comes.is_said << 1 | o.goes.is_said << 2) });
}
#define sways(who_, clip_, in_frame_, frames_, ...) told_sways(__FILE__, __LINE__, "sways(" #who_ ", " #clip_ ", " #in_frame_ ", " #frames_ ")", (who_), (clip_), (in_frame_), (frames_), (struct told_sways_options){ .nothing = 0, __VA_ARGS__ })

#undef kept_off
#undef from
#undef to
#undef thick
#define from(x_, y_, z_) ((struct told_from){ { (x_), (y_), (z_) } })    /* m, as that bone sees it */
#define to(x_, y_, z_) ((struct told_to){ { (x_), (y_), (z_) } })
#define thick(from_, to_) ((struct told_thick){ (from_), (to_) })        /* m, at each end */
static __inline void told_kept_off(const char *file_, int line, const char *called, one_dancer her, struct told_settings what, struct told_bones bone, struct told_from a, struct told_to b, struct told_thick t)
{
    told_tell(file_, line, called, (struct told){ .word = TOLD_KEPT_OFF, .who = her.names, .said = what.name, .more = bone.name, .number = { a.at.x, a.at.y, a.at.z, b.at.x, b.at.y, b.at.z, t.from, t.to } });
}
#define kept_off(who_, settings_, bone_, from_, to_, thick_) told_kept_off(__FILE__, __LINE__, "kept_off(" #who_ ", " #settings_ ", " #bone_ ", " #from_ ", " #to_ ", " #thick_ ")", (who_), (settings_), (bone_), (from_), (to_), (thick_))

/* ---- Its wishes, in their order ---- */

#undef wishes
#define wishes(stretch_) wishes_of_##stretch_(told_asks)             /* the file in this folder that begins with WISHES(stretch); names.h names it too */
/* NOT TRANSLATED YET: a file beside this one with lines "change", "shape" and "code" as a text has them, carried out in this place. */
#define still_as_text(file_) TELL("still_as_text(" #file_ ")", .word = TOLD_STILL_AS_TEXT, .said = (file_))

/* What stands behind it in braces is the dance. */
#define THE_WHOLE_DANCE static void told_all(void); \
    __declspec(dllexport) int the_whole_dance_says(struct dance_asks *asks) { told_asks = asks; asks->form_of_calls = FORM_OF_CALLS; if (asks->told) told_all(); return FORM_OF_TOLD; } \
    static void told_all(void)
