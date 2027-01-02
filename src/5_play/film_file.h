/* film_file.h: writes pictures and the song that belongs to them into an .mp4, by Windows' own encoders. Knows nothing of the dance.
 * In:     the size of the pictures, the song and from which moment on it goes with them, and then picture after picture
 * Out:    the file: H.264 and AAC, 60 pictures a second; or in plain words why there is none
 * Test:   tests/5_play/test_film.c */
#pragma once
#include "reason.h"
#include "speaker.h"

enum { FILM_RATE = 60 };    /* pictures a second */

struct film_file_about {
    int width, height;           /* pixels, both even: H.264 has one color for every 2 by 2 */
    const struct sound *song;    /* NULL for a film without a sound; it has to stay until the end */
    double from;                 /* s in the song: when the first picture is */
};

/* One file at a time. If any of them gives back false, there is no file, and nothing more is to be called. An empty file that is there already is taken. */
bool film_file_begin(const wchar_t *path, const struct film_file_about *about, char why[REASON_ROOM]);
bool film_file_picture(const unsigned char *pixels, UINT row_bytes, char why[REASON_ROOM]);    /* red, green, blue and one more byte; the top row first. With it goes a sixtieth of a second of the song */
bool film_file_end(char why[REASON_ROOM]);
void film_file_drop(void);    /* in place of an end: the file goes. After one, or without a film, there is nothing to do */
