/* dance_text.h: all that a dance says of itself: its song, tempo, sections, dancers and readings. None of that stands in the code of the programs.
 * In:     the dance's code, such as the folder in dances/; or the record beside a made dance; or a text file that says the same, as the tests write theirs
 * Out:    what it says, and which bar, beat and section a moment is in
 * Test:   tests/5_play/test_timeline.c
 *         What only the check needs is tested by tests/6_check/test_check.c, what only carrying over needs by tests/2_carry/test_carry.c, what only swinging
 *         needs by tests/3_swing/test_hang.c and test_sways.c, the moves by tests/7_flow/test_flow.c, and the changes by tests/2_change/test_change_lines.c. */
#pragma once
#include "dance_choices.h"
#include "reason.h"
#include <stdbool.h>
#include <stdint.h>
#include <wchar.h>

enum { MOST_DANCERS = 8, MOST_SECTIONS = 64, MOST_READINGS = 64, MOST_HOLDS = 16,
       MOST_LOOKED_UP = 256 };    /* far more than any dance has yet */
enum { MOST_JUMPS = 64 };                                              /* as many as sections: a crowd hardly changes more often */
enum { MOST_FILES = 2 + 5 * MOST_DANCERS };                        /* the song, the video, and five of each dancer */
enum { FRAMES_A_SECOND = 60 };                                         /* as the timeline counts them, from the song's beginning */
enum { LONGEST_WAY = 600 };                                        /* frames in which something that is asked for may come or go */
enum { TEXT_ROOM = 64, FILE_ROOM = 128 };                          /* letters of a name and of a file's, with the closing 0 */

/* The first two have a dance of their own, and all that makes a dance or checks it goes by them alone. The further one dances that of the default outfit; only the review room knows it, and check.exe where her chest gives way. */
enum outfit { OUTFIT_DEFAULT, OUTFIT_MOONLIT, OUTFITS, OUTFIT_FURTHER = OUTFITS, OUTFITS_WORN };
extern const char *const OUTFIT_NAMES[OUTFITS];         /* as a person is told of them */

struct section { char name[TEXT_ROOM]; int first, last; enum accepted accepted; };    /* its first and last bar */

struct dancer_text {
    char name[TEXT_ROOM];
    float mark_x, mark_z;                /* m; to the audience's left, and towards the audience */
    const wchar_t *file, *dance;         /* she in her default outfit, and her dance in it */
    char takes_off[TEXT_ROOM];           /* which parts of her default outfit she dances without, as name_fits takes it; empty if she wears all of it */
    const wchar_t *outfit, *outfit_dance;    /* the same in Moonlit; NULL if she has no such outfit */
    const wchar_t *further_outfit;       /* one more, for the review room, and for check.exe where her chest gives way; NULL if she has none */
    int outline;                         /* which of the outlines in a reading is hers, from 1 on; 0 if it is not said */
    float shoulders;                     /* degrees; so much higher they go than usual in the game's clips for arms that are lifted so high, as they come out lower on her than on the stored skeleton */
    float chest_gives;                   /* m; so deep clear.exe leaves a forearm or a hand of hers in her chest; above 0 the review room has it give way there, as far as it needs to */
    wchar_t clips[OUTFITS][FILE_ROOM];   /* only for clearing: her files of the earlier project, which hold all her own clips; empty if it is not said */
};

struct bars { int first, last; };
struct frames { int first, last; };      /* in this file always those of the timeline */

/* A stretch of the dance that was made from a reading of the rehearsal video. */
struct reading_text {
    struct frames frames;
    double begins;                       /* s of the song; when its first picture is */
    wchar_t folder[FILE_ROOM], outlines[FILE_ROOM];    /* as seen from the data folder, and in it; .outlines if src/1_read made it, otherwise it is an earlier one */
};

/* What somebody looked up in the video for one dancer, or wants otherwise than it was read. dancer: which of dance_text.dancers; side: 0 left, 1 right. */
struct lost_text { struct frames frames; int dancer; };    /* she cannot be seen at all */
struct elsewhere_text { struct frames frames; int dancer; double x, z; };    /* m on the stage that she is off where the studio has her, to the audience's left and towards them */
struct foot_text { struct frames frames; int dancer, side; enum foot_is is; double high; };    /* high: m, for a foot that is lifted: so high its ball goes */
struct reach_text { struct frames frames; int dancer, side; enum reaches what; int other_side, other; char whose[TEXT_ROOM]; };    /* the last three only for a hand */

/* Only for swinging, src/3_swing: what of a dancer hangs how softly. The dance's text file explains each line. A name may have * for any letters, and ? for one. */
struct hangs_text { int dancer; char settings[TEXT_ROOM]; enum lies lies; double back, calmed, air, down, off; };    /* back, air: 1/s; calmed: of 1; down: m/s2; off: m */
struct hangs_too_text { int dancer; char bones[TEXT_ROOM], like[TEXT_ROOM], bodies[TEXT_ROOM]; };                     /* like, bodies: names of settings; bodies: empty for none */
struct turns_with_text { int dancer; char bone[TEXT_ROOM], with[TEXT_ROOM]; };    /* it lies on the other, and is pushed off her only as that is */
struct sways_text { int dancer; char clip[TEXT_ROOM]; int begins; struct frames frames; double by; int comes, goes; };    /* it hangs as in that clip, by its end; begins: the frame of it that she is in as the dance begins; by: of 1; comes, goes: in how many frames, within the others */
struct kept_off_text { int dancer; char settings[TEXT_ROOM], bone[TEXT_ROOM]; double from[3], to[3], from_thick, to_thick; };    /* a round body on that bone, which these settings do not name, and what hangs by them is kept out of too; m, as the bone sees it */
struct goes_together_text { int dancer; char settings[TEXT_ROOM]; double shares; };    /* what hangs side by side by these settings; shares: 1/s, how fast the one takes on the speed of the other */
struct turns_at_most_text { int dancer; char bones[TEXT_ROOM]; double most; };    /* rad, against how it is drawn to hang; of the lines that name a bone the first counts */
struct lies_on_text { int dancer; bool only_behind; char bones[4 * TEXT_ROOM]; };    /* what long hair lies on: all that these bones carry; or only what of that faces away from her */

/* A move of the dance, as it is meant; it holds for all of the dancers. What it is in the dance itself, src/7_flow measures. */
extern const char *const PART_WORDS[BODY_PARTS];
extern const char LEFT_OPEN[];       /* stands for words that nobody has filled in yet */
bool is_left_open(const char *said);
enum { NO_FRAME = -1, NO_MOVE = -1, MOST_MOVES = 1024, MOVE_ROOM = 256 };    /* moves: one for each beat, and some 500 beats are in a song; room: letters, with the closing 0 */
struct move_text {
    struct frames frames;            /* from the key pose before it to its own */
    enum body_part lead;
    int held;                        /* the last frame of the moving hold after it; NO_FRAME if there is none */
    char name[MOVE_ROOM], tells[MOVE_ROOM], like_what[MOVE_ROOM];    /* what she does; what its key pose tells; the last two may be empty */
    int like;                        /* which of the moves it is like; NO_MOVE if that is not said */
};

/* A change of the dance that is asked for, src/2_change. */
enum changed_part { CHANGES_HIPS, CHANGES_CHEST, CHANGES_HEAD, CHANGES_LEFT_ARM, CHANGES_RIGHT_ARM, CHANGES_LEFT_LEG, CHANGES_RIGHT_LEG,
                    CHANGES_LEFT_HAND, CHANGES_RIGHT_HAND, CHANGES_LEFT_FOOT, CHANGES_RIGHT_FOOT, CHANGED_PARTS };    /* an arm that is asked for is so with its hand, and a leg with its foot; either end may be asked for alone */
enum { CHANGES_BODY = (1 << CHANGED_PARTS) - 1 };                                    /* all of them */
enum { MOST_CHANGES = 4096, CHANGE_ROOM = 256 };                                     /* a section worked through asks for 100 to 300, and a chorus is danced three times; room: letters, with the closing 0 */
enum { NOT_SAID = -1, ABOUT_KEY = -2, ABOUT_BEFORE = -3 };
static const double MOST_BY = 3;                                                     /* times as much as is written; more is surely a slip of the pen */
struct change_text {
    int line;                        /* of the text, or of the file with code */
    char file[TEXT_ROOM];            /* that file; empty if it stands in the text */
    int call;                        /* only while the text is read: which of the calls in code it is, from 1 on; 0 for a line of the text */
    struct frames frames;            /* as they are said, or those of the move */
    int move;                        /* which of the moves it is laid on; NO_MOVE if it names frames */
    unsigned who, parts;             /* a bit for each dancer, and for each changed_part */
    char kind[16], words[128];       /* what is changed, and what more is said of that: only src/2_change knows what it means */
    double by;                       /* the share of it that is wanted */
    int comes, goes, about;          /* in how many frames; and the frame that it goes by, ABOUT_KEY or ABOUT_BEFORE. NOT_SAID if it is not said */
    char said[CHANGE_ROOM];          /* the line as it stands; for a call, as it would stand in the text */
};
/* Where our dance is not to go by the video, as the owner asked for something else: only the check asks for it, src/6_check, so that it tells such places apart. */
enum { MOST_ASKED_FOR = 256 };
struct asked_text {
    int line;                        /* and file: as of a change */
    char file[TEXT_ROOM];
    struct frames frames;            /* as they are said, or those of the move */
    unsigned who, parts;             /* as in a change */
    char what[128];                  /* in the words of the text */
    char said[CHANGE_ROOM];          /* the line as it stands; for a call, as it would stand in the text */
};
enum { MOST_SHAPES = 64 };
struct shape_text { char name[TEXT_ROOM], words[CHANGE_ROOM]; };                      /* of a hand, by a name of its own: what the words mean only src/2_change knows */
/* What the programs themselves say of frames that they have made, src/shared/written_lines.h. */
struct lies_at { uint32_t checksum; wchar_t folder[FILE_ROOM]; };      /* a folder with a dance or a movement as it was before, and a checksum of that */
struct changed_text { struct frames frames; struct lies_at dance; };              /* these frames hold changes */
struct made_anew_text { struct frames frames; struct lies_at dance, movement; };       /* these were made anew by make.exe */

struct dance_text {
    char name[TEXT_ROOM];
    double tempo, first_bar, begins;     /* beats a minute; when bar 1 and the dance begin, in seconds of the song */
    int beats;                           /* in a bar */
    int section_count, dancer_count, file_count, reading_count, hold_count;
    struct section sections[MOST_SECTIONS];
    struct dancer_text dancers[MOST_DANCERS];
    const wchar_t *song, *video;
    wchar_t files[MOST_FILES][FILE_ROOM];    /* all that the review room shows, as seen from the data folder */

    /* For all that makes a dance or checks it: */
    wchar_t studio[FILE_ROOM];           /* the camera of the rehearsal video; empty if it is not said */
    struct reading_text readings[MOST_READINGS];

    struct frames holds[MOST_HOLDS];     /* they hold hands there: arms may touch, and stay as they are */

    /* What the movement is and how it lies, and what of it was looked up: */
    wchar_t stored_on[FILE_ROOM];        /* the figure on whose skeleton the movement is stored */
    wchar_t movement[FILE_ROOM];         /* the folder of the movement as it is, <dancer>.motion of each */
    wchar_t stretches[FILE_ROOM];        /* the stretches in which it goes onto each one's own bones; empty: it is one */
    wchar_t hands_read[FILE_ROOM];       /* the hands of the dancers as src/1_hands read them from the video; empty if it is not said */
    wchar_t maps[FILE_ROOM];             /* the list that says where the depth and facing maps of the video lie, src/shared/maps_file.h; empty if it is not said */
    wchar_t clean_colors[FILE_ROOM];     /* the folder of the clothes' colors that src/9_clean cleaned; empty: all are the game's own */
    wchar_t big_screen[FILE_ROOM];       /* the picture on the ray-traced stage's big screen; empty: the stage's own pattern */
    int jump_count;
    struct bars jumps[MOST_JUMPS];       /* in these the crowd of the ray-traced stage jumps; in all others it is calm */
    double studio_larger, studio_x, studio_z;    /* how the studio's floor lies on our stage: so many times as large, and its middle there, m. 0 if it is not said */
    int lost_count, foot_count, reach_count, elsewhere_count;
    struct lost_text lost[MOST_LOOKED_UP];
    struct foot_text feet[MOST_LOOKED_UP];
    struct reach_text reaches[MOST_LOOKED_UP];
    struct elsewhere_text elsewheres[MOST_LOOKED_UP];

    /* What swings, and how: */
    int hangs_count, hangs_too_count, turns_with_count, lies_on_count, sways_count, kept_off_count, goes_together_count, turns_at_most_count;
    struct hangs_text hangs[MOST_LOOKED_UP];
    struct hangs_too_text hangs_too[MOST_LOOKED_UP];
    struct turns_with_text turns_with[MOST_LOOKED_UP];
    struct lies_on_text lies_on[MOST_LOOKED_UP];
    struct sways_text sways[MOST_LOOKED_UP];
    struct kept_off_text kept_off[MOST_LOOKED_UP];
    struct goes_together_text goes_together[MOST_LOOKED_UP];
    struct turns_at_most_text turns_at_most[MOST_LOOKED_UP];

    /* What its moves are meant to be: */
    int move_count;
    struct move_text moves[MOST_MOVES];

    /* Only for src/2_change: */
    int change_count;
    struct change_text changes[MOST_CHANGES];
    int shape_count;
    struct shape_text shapes[MOST_SHAPES];

    int asked_count;                         /* only for src/6_check */
    struct asked_text asked[MOST_ASKED_FOR];

    /* Which frames may be made anew, beside those of sections that are not accepted: */
    int open_again_count;
    struct frames open_again[MOST_READINGS]; /* the owner has accepted them once, and opened them again */

    /* Only for src/8_make: */
    int better_count;
    struct frames better[MOST_READINGS];     /* the movement there is better than what was read of it */

    /* What is in the dance already; whoever makes frames anew goes by it, and the programs alone write it: */
    int changed_count, made_count, chest_done_count;
    struct changed_text changed[MOST_CHANGES];
    struct made_anew_text made[MOST_CHANGES];
    struct frames chest_done[MOST_CHANGES];
};

/* path: the folder with a dance's code or the_dance.c in it, the record beside a made dance, or a text file (dance_open.c). NULL if something is wrong in it; why then says what, and in which line. What it gives back stays until the program ends. */
const struct dance_text *dance_text_open(const wchar_t *path, char why[REASON_ROOM]);
const struct dance_text *dance_text_open_with(const wchar_t *path, const char *more, char why[REASON_ROOM]);    /* and some more lines "change", "shape" and "code", behind all others */

/* A line that belongs to the moves: false if the word is none of theirs. fault: what is wrong in it, or NULL. */
bool dance_moves_take(struct dance_text *text, const char *word, const char *said, const char **fault);
bool dance_moves_find_like(struct dance_text *text, char why[REASON_ROOM]);    /* once all lines are read */
int dance_move_called(const struct dance_text *text, const char *name);       /* which move this is; NO_MOVE if none does */

/* The same for what hangs on a dancer. */
bool dance_hangs_take(struct dance_text *text, const char *word, const char *said, const char **fault);

/* The same for the changes. line: its number in the text. */
bool dance_changes_take(struct dance_text *text, const char *word, const char *said, int line, const char **fault);
bool dance_changes_settle(struct dance_text *text, char why[REASON_ROOM]);    /* once all lines are read */
const char *dance_changes_asked(struct dance_text *text, const char *said, int line, const char *file);       /* what stands behind the word "owner-asked"; file: as of a change. What is wrong in it, or NULL */
bool dance_changes_one(const struct dance_text *text, const char *said, struct change_text *line, char why[REASON_ROOM]);    /* what stands behind the word "change", of a line that is not in the text */
bool dance_changes_when(const struct dance_text *text, const char **said, struct frames *frames, int *move);    /* frames, bars and beats, or a move in quotes; said goes on behind it */
const char *dance_changes_named(const struct change_text *change);                                           /* for a message: "line 640", or "line 23 of chorus.c". It stays until some more were asked for */
const char *dance_changes_read(const struct dance_text *text, struct change_text *change);                   /* what its words in said mean goes into it. What is wrong in them, or NULL */
bool dance_changes_who(const struct dance_text *text, char *names, unsigned *who);                           /* all, or names with a comma between them, which it takes apart */
bool dance_changes_parts(char *names, unsigned *parts);
bool dance_changes_beat(const struct dance_text *text, int bar, int beat, int tenth, int *frame);            /* the frame nearest to it; false if there is no such beat */
int dance_changes_dancer(const struct dance_text *text, const char *name);                                    /* -1 if nobody is called so */

int dance_text_section(const struct dance_text *text, const char *asked);    /* by its number, from 1 on, or its name; -1 if there is none */

/* Times are kept in seconds: rounding every beat to a frame would drift. */
double dance_text_bar(const struct dance_text *text, int bar);    /* when it begins, in seconds of the song */
int dance_text_first_frame(const struct dance_text *text, int bar);    /* the first that belongs to it from its beginning on; in the one before, the last bar is still shown */

struct count { int section, bar, beat; };    /* section: -1 outside of all of them, and bar is 0 before the first and after the last */
struct count dance_text_count(const struct dance_text *text, double at);

int dance_text_frame(double at);    /* which is shown at a moment, counted from 0 at the song's beginning */
int dance_text_frame_of(double at, double rate);       /* the same, of a video with so many frames a second */
int dance_text_last_frame(double end, double rate);    /* of those that are shown before a moment */
