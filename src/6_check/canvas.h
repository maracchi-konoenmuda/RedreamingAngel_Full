/* canvas.h: a picture that is drawn on with lines, rings and words, and saved as a .png.
 * In:     its size, or the bytes of a picture of the video
 * Out:    a .png
 * Test:   tests/6_check/test_place.c */
#pragma once
#include "reason.h"
#include <stdint.h>
#include <wchar.h>

struct color { uint8_t red, green, blue; };
struct canvas { int wide, high; uint8_t *pixels; void *screen, *bitmap; };    /* pixels: red, green, blue and one more byte; the top row first */

void canvas_open(int wide, int high, struct color paper, struct canvas *canvas);
void canvas_close(struct canvas *canvas);
bool canvas_save(const struct canvas *canvas, const wchar_t *path, char why[REASON_ROOM]);
void canvas_darken(struct canvas *canvas, int first_row, int rows, double light);    /* to so much of its light */

/* Places in pixels, from the upper left corner. */
void canvas_line(struct canvas *canvas, const double from[2], const double to[2], double wide, struct color color);    /* with round ends; both at one place: a disc */
void canvas_ring(struct canvas *canvas, const double middle[2], double radius, double wide, struct color color);
void canvas_arrow(struct canvas *canvas, const double from[2], const double to[2], double wide, struct color color);
enum stands { FROM_THERE, ROUND_THERE };
void canvas_words(struct canvas *canvas, double x, double y, int high, enum stands stands, struct color color, const char *words);    /* y: their middle; UTF-8 */
