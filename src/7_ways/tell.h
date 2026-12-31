/* tell.h: tells the ways of the joints: as a table, as a list, and as a file for other programs.
 * In:     the ways, and the names of the dancers
 * Out:    lines on the console, and lines for a file
 * Test:   tests/7_ways/test_ways.c */
#pragma once
#include "bytes.h"
#include "joint_ways.h"

void tell_table(const struct dance_text *text, const struct joint_ways *ways);    /* a row for each dancer and joint, and one for each kind of joint of all of them */
void tell_all(const struct dance_text *text, const struct joint_ways *ways);      /* every way */
void put_all(struct bytes *to, const struct dance_text *text, const struct joint_ways *ways);
