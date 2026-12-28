/* before.h: the dance as it was before any change: the changes that are in it already are taken out, so that every change is worked out from there, and never from a changed dance.
 * In:     a dance that is open, and the lines "changed" of its text, which name the folder of the dance before
 * Out:    the same dance without these changes in the frames that are asked for; and the lines for the text of what comes out
 * Test:   tests/2_change/test_change.c */
#pragma once
#include "anew.h"
#include "tracks.h"

/* Refused if these frames hold only some of an earlier change, or if the dance before it is no longer there, or no longer the same. */
bool before_put_back(struct anew *a, struct tracks tracks[MOST_DANCERS][OUTFITS], char why[REASON_ROOM]);
/* The lines that say where the dance before these changes lies, one for each stretch that comes from elsewhere. lines: added to it. */
bool before_lines(const struct anew *a, char *lines, size_t room, char why[REASON_ROOM]);
