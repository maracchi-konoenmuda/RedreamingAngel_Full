/* dance_text.h: a dance's own text file: its song, tempo, sections and dancers. None of that stands in the code.
 * In:     a file such as dances/redreaming-angel.txt, which also explains its words
 * Out:    what it says, and which bar, beat and section a moment is in
 * Test:   tests/5_play/test_timeline.c */
#pragma once
#include <stdbool.h>
#include <wchar.h>

enum { MOST_DANCERS = 8, MOST_SECTIONS = 64 };    /* far more than any dance has yet */
enum { MOST_FILES = 2 + 2 * MOST_DANCERS };                        /* the song, the video, and two of each dancer */
enum { FRAMES_A_SECOND = 60 };                                         /* as the timeline counts them, from the song's beginning */
enum { TEXT_ROOM = 64, FILE_ROOM = 128 };                          /* letters of a name and of a file's, with the closing 0 */

enum accepted { OPEN, OKAYISH, ACCEPTED, WAY_OUT_OPEN, ACCEPTED_STATES };

struct section { char name[TEXT_ROOM]; int first, last; enum accepted accepted; };    /* its first and last bar */

struct dancer_text {
    char name[TEXT_ROOM];
    float mark_x, mark_z;                /* m; to the audience's left, and towards the audience */
    const wchar_t *file, *outfit;        /* she in her default outfit, and in Moonlit; NULL if she has no other outfit */
};

struct dance_text {
    char name[TEXT_ROOM], clip[TEXT_ROOM];    /* clip: what the name of the dance's clip ends in */
    double tempo, first_bar, begins;     /* beats a minute; when bar 1 and the clip begin, in seconds of the song */
    int beats;                           /* in a bar */
    int section_count, dancer_count, file_count;
    struct section sections[MOST_SECTIONS];
    struct dancer_text dancers[MOST_DANCERS];
    const wchar_t *song, *video;
    wchar_t files[MOST_FILES][FILE_ROOM];    /* all that are named, as seen from the data folder */
};

/* Stops the program if something is wrong in it, and says what and in which line. */
const struct dance_text *dance_text_open(const wchar_t *path);

/* Times are kept in seconds: rounding every beat to a frame would drift. */
double dance_text_bar(const struct dance_text *text, int bar);    /* when it begins, in seconds of the song */

struct count { int section, bar, beat; };    /* section: -1 outside of all of them, and bar is 0 before the first and after the last */
struct count dance_text_count(const struct dance_text *text, double at);

int dance_text_frame(double at);    /* which is shown at a moment, counted from 0 at the song's beginning */
int dance_text_frame_of(double at, double rate);       /* the same, of a video with so many frames a second */
int dance_text_last_frame(double end, double rate);    /* of those that are shown before a moment */
