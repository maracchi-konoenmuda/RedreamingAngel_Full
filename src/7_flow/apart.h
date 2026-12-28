/* apart.h: says in which frames two moves are apart by more than a few, and nothing else of them.
 * In:     each move, the one it is like, and the same one in another dance
 * Out:    a line for each pair, wrapped at the width of the screen
 * Test:   tests/7_flow/test_flow.c */
#pragma once
#include "overview.h"

enum { SCREEN_WIDE = 160 };          /* letters; of a console over the whole screen */
enum { FRAMES_WIDE = 13 };           /* letters; what the frames of a move take at the beginning of a line */
enum { FEW_FRAMES = 3 };             /* a twentieth of a second; so far three of different size are apart all the time in one and the same clip */

bool are_near(int a, int b);         /* no more than a few frames apart; NO_FRAME is near nothing but itself */

struct wrapped { int at, indent, words; };    /* a line of words, that goes on in the next one below its first word */
void wrap_begin(struct wrapped *line, struct frames frames, const char *head);
void wrap_word(struct wrapped *line, const char *word);

void say_beside_others(const struct cast *cast, const struct overview_row *rows, int count, const struct cast *other, const struct flow_matrix *hanging, const struct flow_matrix *hanging_there);    /* the last two: of the whole section, or NULL */
