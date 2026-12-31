/* table.h: reads a table that a line "change" names, for a movement that goes by numbers frame after frame: too many of them for the line itself.
 * In:     the table's name as it lies in data/, a text with a row for each frame: the frame of the timeline, and then so many numbers
 * Out:    its rows, one after another, each as long as 1 frame and its numbers
 * Test:   tests/2_change/test_change_tables.c */
#pragma once
#include "kinds.h"

/* To be freed; NULL if it is not there, is no such table or has fewer than two rows, and why. Frames only go up. */
double *table_open(const struct change *c, const char *words, int numbers, int *rows, char why[REASON_ROOM]);
