/* script.h: the script of a hidden run: key presses and mouse moves at their moments.
 * In:     a text file; README.md in this folder lists its words
 * Out:    the same window messages that a hand would cause
 * Test:   tests/5_play/test_start.c */
#pragma once
#include <stdbool.h>
#include <windows.h>

enum { SCRIPT_NAME = 64 };     /* letters, with the closing 0 */
enum { KEY_WAS_DOWN = 1 << 30 };    /* in what Windows says of a key: it is held, and Windows repeats it */

enum script_step {
    SCRIPT_GO_ON,      /* nothing more at this moment */
    SCRIPT_WRITE,      /* write down what is shown */
    SCRIPT_PICTURE,    /* save a picture of it */
    SCRIPT_FEET,       /* write down where the dancers' feet are */
    SCRIPT_SWING,      /* write down where what swings on them is */
    SCRIPT_CHESTS,     /* write down by how much the dancers' chests give way */
    SCRIPT_KEYS,       /* write down the list of keys */
    SCRIPT_NUMBERS,    /* write down where the stage's numbers are */
    SCRIPT_SECTIONS,   /* write down how the timeline shows them */
    SCRIPT_RECORD,     /* write down what the made-up sound card plays */
    SCRIPT_TIMES,      /* write down how long the pictures took */
    SCRIPT_SHEET,      /* show a row of the reference sheet, or the stage again */
    SCRIPT_FILM,       /* save a section as a video */
    SCRIPT_END,
};

void script_open(const wchar_t *path);

double script_rate(void);          /* pictures a second, however long each takes */
bool script_in_real_time(void);    /* a real sound card plays, so that a picture takes as long as it counts */

/* Plays the lines due at this moment, up to the next one that asks for text or a picture. name: of the picture, or of what is recorded; or what follows the words "sheet" and "film" */
enum script_step script_play(double moment, HWND window, char name[SCRIPT_NAME]);
