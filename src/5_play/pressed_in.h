/* pressed_in.h: draws a dancer's chest as her arms press into it, as press.exe has worked it out for the dance.
 * In:     a .pressed file (pressed_file.h), a moment, and where her bones are then
 * Out:    the points of her skin and clothes, moved so that they come to lie so
 * Test:   tests/5_play/test_pressed_in.c */
#pragma once
#include "pressed_file.h"

struct pressed_in;
struct pressed_in *pressed_in_begin(const wchar_t *path, const struct character *her, struct danced danced, char why[REASON_ROOM]);    /* NULL: why is empty if there is no such file, and otherwise says what is wrong with it */
void pressed_in_end(struct pressed_in *p);                   /* NULL: nothing to do */

bool pressed_in_take(struct pressed_in *p, double seconds, float share, const struct matrix *places);    /* a new picture. share: of 1, by how much she is in that dance. False if nothing presses then */
bool pressed_in_moves(const struct pressed_in *p, uint32_t part);    /* whether any point of that part may move */
void pressed_in_lay(const struct pressed_in *p, uint32_t part, const struct matrix *places, struct vertex *vertices);    /* vertices: all of that part, as in her file; position, normal and tangent of those that move are written anew, and nothing is read, so it may be the graphics card's memory */
