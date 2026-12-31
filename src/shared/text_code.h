/* text_code.h: opens a text beside the dance's own that stands in code, and hands on each of its calls as the line that it stands for: faces, look, sheet, clothes.
 * In:     a dance, or a file such as dances/<dance>/faces.c; the library that build.cmd made of its folder
 * Out:    where such a file lies; line after line, to the reader of such a text; or in plain words why not, with the line and the call
 * Test:   tests/shared/test_text_code.c */
#pragma once
#include "reason.h"
#include "result.h"
#include <stdbool.h>
#include <wchar.h>

/* Takes one line, which it may change; false if something is wrong with it, and why. */
typedef bool takes_line(void *to, char *line, char why[REASON_ROOM]);

/* Where that lies which a dance says beside its own text: what: L"faces", L"look" or L"sheet". A dance is <name>.txt, <name>.made, its folder <name>, or the_dance.c in that.
 * Then it is <name>\<what>.c, or if there is none the text <name>.<what>, which a dance has that was made before; whether that is there is not said. Refused if there are both. */
bool text_beside(const wchar_t *dance, const wchar_t *what, wchar_t path[PATH_ROOM], char why[REASON_ROOM]);
bool text_goes_along(const wchar_t *dance, const wchar_t *what, const wchar_t *made, char why[REASON_ROOM]);    /* from beside one dance to beside another, if there is one: code with its library */

bool text_is_code(const wchar_t *path);                      /* by its ending, .c */
bool text_code_read(const wchar_t *source, const char *says, takes_line *take, void *to, char why[REASON_ROOM]);    /* says: what a library of this kind calls its function, as in text_call.h */
