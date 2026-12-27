/* dance_text.h: a dance's own text file: its song, tempo, sections, dancers and readings. None of that stands in the code.
 * In:     a file such as the one in dances/, which also explains its words
 * Out:    what it says, and which bar, beat and section a moment is in
 * Test:   tests/5_play/test_timeline.c
 *         What only the check needs is tested by tests/6_check/test_check.c, and what only carrying over needs by tests/2_carry/test_carry.c.
 *         What only swinging needs is tested by tests/3_swing/test_hang.c. */
#pragma once
#include "reason.h"
#include <stdbool.h>
#include <wchar.h>

enum { MOST_DANCERS = 8, MOST_SECTIONS = 64, MOST_READINGS = 64, MOST_HOLDS = 16,
       MOST_LOOKED_UP = 256 };    /* far more than any dance has yet */
enum { MOST_FILES = 2 + 4 * MOST_DANCERS };                        /* the song, the video, and four of each dancer */
enum { FRAMES_A_SECOND = 60 };                                         /* as the timeline counts them, from the song's beginning */
enum { TEXT_ROOM = 64, FILE_ROOM = 128 };                          /* letters of a name and of a file's, with the closing 0 */

enum outfit { OUTFIT_DEFAULT, OUTFIT_MOONLIT, OUTFITS };
enum accepted { OPEN, OKAYISH, ACCEPTED, WAY_OUT_OPEN, ACCEPTED_STATES };

struct section { char name[TEXT_ROOM]; int first, last; enum accepted accepted; };    /* its first and last bar */

struct dancer_text {
    char name[TEXT_ROOM];
    float mark_x, mark_z;                /* m; to the audience's left, and towards the audience */
    const wchar_t *file, *dance;         /* she in her default outfit, and her dance in it */
    const wchar_t *outfit, *outfit_dance;    /* the same in Moonlit; NULL if she has no other outfit */
    int outline;                         /* which of the outlines in a reading is hers, from 1 on; 0 if it is not said */
    float shoulders;                     /* degrees; so much higher they go than usual in the game's clips for arms that are lifted so high, as they come out lower on her than on the stored skeleton */
    wchar_t clips[OUTFITS][FILE_ROOM];   /* only for clearing: her files of the earlier project, which hold all her own clips; empty if it is not said */
};

struct frames { int first, last; };      /* in this file always those of the timeline */

/* A stretch of the dance that was made from a reading of the rehearsal video. */
struct reading_text {
    struct frames frames;
    double begins;                       /* s of the song; when its first picture is */
    wchar_t folder[FILE_ROOM], outlines[FILE_ROOM];    /* as seen from the data folder, and in it */
};

/* What somebody looked up in the video for one dancer, or wants otherwise than it was read. dancer: which of dance_text.dancers; side: 0 left, 1 right. */
struct lost_text { struct frames frames; int dancer; };    /* she cannot be seen at all */
enum foot_is { FOOT_STANDS, FOOT_IN_AIR, FOOT_LIFTED, FOOT_WORDS };
struct foot_text { struct frames frames; int dancer, side; enum foot_is is; double high; };    /* high: m, for a foot that is lifted: so high its ball goes */
enum reaches { REACHES_CHEEK, REACHES_HIP, REACHES_HAND, REACHES_WORDS };
struct reach_text { struct frames frames; int dancer, side; enum reaches what; int other_side, other; char whose[TEXT_ROOM]; };    /* the last three only for a hand */

/* Only for swinging, src/3_swing: what of a dancer hangs how softly. The dance's text file explains each line. A name may have * for any letters, and ? for one. */
enum lies { LIES_STRAND, LIES_LONG, LIES_RING, LIES_WORDS };
struct hangs_text { int dancer; char settings[TEXT_ROOM]; enum lies lies; double back, calmed, air, down, off; };    /* back, air: 1/s; calmed: of 1; down: m/s2; off: m */
struct hangs_too_text { int dancer; char bones[TEXT_ROOM], like[TEXT_ROOM], bodies[TEXT_ROOM]; };                     /* like, bodies: names of settings; bodies: empty for none */

struct dance_text {
    char name[TEXT_ROOM];
    double tempo, first_bar, begins;     /* beats a minute; when bar 1 and the dance begin, in seconds of the song */
    int beats;                           /* in a bar */
    int section_count, dancer_count, file_count, reading_count, hold_count;
    struct section sections[MOST_SECTIONS];
    struct dancer_text dancers[MOST_DANCERS];
    const wchar_t *song, *video;
    wchar_t files[MOST_FILES][FILE_ROOM];    /* all that the review room shows, as seen from the data folder */

    /* For the check and for carrying over: */
    wchar_t studio[FILE_ROOM];           /* the camera of the rehearsal video; empty if it is not said */
    struct reading_text readings[MOST_READINGS];

    /* Only for the check: */
    struct frames holds[MOST_HOLDS];     /* they hold hands there */

    /* Only for carrying over: */
    wchar_t stored_on[FILE_ROOM];        /* the figure on whose skeleton the movement is stored */
    wchar_t movement[FILE_ROOM];         /* the folder of the movement as it is, <dancer>.motion of each */
    wchar_t stretches[FILE_ROOM];        /* the stretches in which it goes onto each one's own bones; empty: it is one */
    double studio_larger, studio_x, studio_z;    /* how the studio's floor lies on our stage: so many times as large, and its middle there, m. 0 if it is not said */
    int lost_count, foot_count, reach_count;
    struct lost_text lost[MOST_LOOKED_UP];
    struct foot_text feet[MOST_LOOKED_UP];
    struct reach_text reaches[MOST_LOOKED_UP];

    /* Only for swinging: */
    int hangs_count, hangs_too_count;
    struct hangs_text hangs[MOST_LOOKED_UP];
    struct hangs_too_text hangs_too[MOST_LOOKED_UP];
};

/* NULL if something is wrong in it; why then says what, and in which line. A program reads one such file. */
const struct dance_text *dance_text_open(const wchar_t *path, char why[REASON_ROOM]);

int dance_text_section(const struct dance_text *text, const char *asked);    /* by its number, from 1 on, or its name; -1 if there is none */

/* Times are kept in seconds: rounding every beat to a frame would drift. */
double dance_text_bar(const struct dance_text *text, int bar);    /* when it begins, in seconds of the song */
int dance_text_first_frame(const struct dance_text *text, int bar);    /* the first that belongs to it from its beginning on; in the one before, the last bar is still shown */

struct count { int section, bar, beat; };    /* section: -1 outside of all of them, and bar is 0 before the first and after the last */
struct count dance_text_count(const struct dance_text *text, double at);

int dance_text_frame(double at);    /* which is shown at a moment, counted from 0 at the song's beginning */
int dance_text_frame_of(double at, double rate);       /* the same, of a video with so many frames a second */
int dance_text_last_frame(double end, double rate);    /* of those that are shown before a moment */
