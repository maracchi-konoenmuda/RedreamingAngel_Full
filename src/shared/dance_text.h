/* dance_text.h: a dance's own text file: its song, tempo, sections, dancers and readings. None of that stands in the code.
 * In:     a file such as the one in dances/, which also explains its words
 * Out:    what it says, and which bar, beat and section a moment is in
 * Test:   tests/5_play/test_timeline.c
 *         What only the check needs is tested by tests/6_check/test_check.c. */
#pragma once
#include "reason.h"
#include <stdbool.h>
#include <wchar.h>

enum { MOST_DANCERS = 8, MOST_SECTIONS = 64, MOST_READINGS = 64, MOST_HOLDS = 16 };    /* far more than any dance has yet */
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
};

struct frames { int first, last; };      /* in this file always those of the timeline */

/* A stretch of the dance that was made from a reading of the rehearsal video. */
struct reading_text {
    struct frames frames;
    double begins;                       /* s of the song; when its first picture is */
    wchar_t folder[FILE_ROOM], outlines[FILE_ROOM];    /* as seen from the data folder, and in it */
};

struct dance_text {
    char name[TEXT_ROOM];
    double tempo, first_bar, begins;     /* beats a minute; when bar 1 and the dance begin, in seconds of the song */
    int beats;                           /* in a bar */
    int section_count, dancer_count, file_count, reading_count, hold_count;
    struct section sections[MOST_SECTIONS];
    struct dancer_text dancers[MOST_DANCERS];
    const wchar_t *song, *video;
    wchar_t files[MOST_FILES][FILE_ROOM];    /* all that the review room shows, as seen from the data folder */

    /* Only for the check: */
    wchar_t studio[FILE_ROOM];           /* the camera of the rehearsal video; empty if it is not said */
    struct reading_text readings[MOST_READINGS];
    struct frames holds[MOST_HOLDS];     /* they hold hands there */
};

/* NULL if something is wrong in it; why then says what, and in which line. A program reads one such file. */
const struct dance_text *dance_text_open(const wchar_t *path, char why[REASON_ROOM]);

/* Times are kept in seconds: rounding every beat to a frame would drift. */
double dance_text_bar(const struct dance_text *text, int bar);    /* when it begins, in seconds of the song */
int dance_text_first_frame(const struct dance_text *text, int bar);    /* the first that belongs to it from its beginning on; in the one before, the last bar is still shown */

struct count { int section, bar, beat; };    /* section: -1 outside of all of them, and bar is 0 before the first and after the last */
struct count dance_text_count(const struct dance_text *text, double at);

int dance_text_frame(double at);    /* which is shown at a moment, counted from 0 at the song's beginning */
int dance_text_frame_of(double at, double rate);       /* the same, of a video with so many frames a second */
int dance_text_last_frame(double end, double rate);    /* of those that are shown before a moment */
