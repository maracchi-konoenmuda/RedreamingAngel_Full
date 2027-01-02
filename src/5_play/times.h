/* times.h: how long pictures take, in a hidden run.
 * In:     the computer's clock, and what is told here of each picture
 * Out:    lines in shown.txt; README.md in this folder says how to read them
 * Test:   tests/5_play/test_times.c */
#pragma once

enum { TIMES_MOST_PARTS = 8 };     /* of a picture, that are told apart; what is more is left out */

double times_now(void);              /* s, by the computer's clock */

void times_begin(void);              /* counts from here on */
void times_waited(double since);     /* since that moment the program did nothing but wait */
void times_card(double seconds);     /* so long the graphics card worked on a picture */
void times_part(const char *what, double seconds);    /* and so long on a part of it. what: always the same words, that stay */
void times_picture(void);            /* a picture is done */
void times_write_down(void);         /* the pictures since the counting began; then it begins anew */
