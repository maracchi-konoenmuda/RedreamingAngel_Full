/* before.h: the dance as it was before some frames of it were changed or made anew, so that whatever is done to them begins there, and is never laid on itself.
 * In:     a dance's text, whose lines "changed" and "made" name the folders of the dance before; a dance that is open
 * Out:    from which dance each frame comes; the same dance with the frames of that before; and the lines for the text of what comes out
 * Test:   tests/2_change/test_change.c
 *         What goes by the lines "made" is tested by tests/8_make/test_make_again.c. */
#pragma once
#include "anew.h"
#include "tracks.h"

/* Some frames of the timeline, and where they come from. is_there: from the dance itself that the text names, as nothing was done to them yet. */
struct piece { struct frames frames; bool is_there; struct lies_at dance, movement; };
struct pieces { int count; struct piece *of; };        /* its last to be freed */

enum before_what { BEFORE_CHANGES, BEFORE_MAKING };    /* only the changes are taken out; or all that make.exe did, and changes that others laid on it */

/* Adds these frames, piece by piece. Refused if they hold only some of an earlier change, or if the dance's files do not lie together under the names that every step gives them. */
bool before_find(const struct dance_text *text, const wchar_t *data, struct frames of, enum before_what what, struct pieces *pieces, char why[REASON_ROOM]);

/* Puts the frames of all pieces back that do not come from the dance itself. free: which frames may be touched; NULL for all. Refused if a dance before is no longer there, or no longer the same. */
bool before_put_back(struct anew *a, struct tracks tracks[MOST_DANCERS][OUTFITS], const struct pieces *pieces, const bool *is_free, char why[REASON_ROOM]);

/* The lines that say where the frames came from. lines: added to it. */
bool before_lines(const struct pieces *pieces, enum before_what what, char *lines, size_t room, char why[REASON_ROOM]);
