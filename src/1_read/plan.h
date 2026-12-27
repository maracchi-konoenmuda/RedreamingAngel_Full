/* plan.h: what is read: which frames of the video, which dancers, and who is who in them.
 * In:     the dance's text file, the name of a section, and who-is-who.txt
 * Out:    the frames, and where to look for each dancer
 * Test:   tests/1_read/test_read.c */
#pragma once
#include "dance_text.h"
#include "reason.h"

struct stretch { int first, frames; };    /* of the video; the first frame is 0 */

/* The whole frames of a section, and so many before and after it. The motion model sees what comes before and after, so the edge of a reading is worth less. */
const struct section *plan_section(const struct dance_text *text, const char *name, int around, struct stretch *s, char why[REASON_ROOM]);    /* NULL if there is none */

enum { MOST_NAMED = 1024 };               /* lines of who-is-who.txt; some three for each section and dancer are there */
enum { PLACES_ON_HER = 2 };                      /* on somebody: head or chest, and hips or legs */
enum { NOBODY = -1 };                     /* a reflection, or whoever does not dance */
struct named { int frame, dancer; float at[PLACES_ON_HER][2]; };    /* the frame counts from that of the stretch; at: pixels of the video's picture */
struct who_is_who { int count; struct named lines[MOST_NAMED]; };

/* Only what lies in the stretch. Refused if a dancer is not named there: then nobody would know who she is. */
bool plan_who(const wchar_t *path, const struct dance_text *text, struct stretch s, struct who_is_who *who, char why[REASON_ROOM]);
