/* people.h: which of the people that SAM 3.1 found is which dancer.
 * In:     a file of the people, and where each dancer is at some moments
 * Out:    a file with an outline of each dancer in each frame; and who has no name
 * Test:   tests/1_read/test_read.c */
#pragma once
#include "bytes.h"
#include "files.h"
#include "mask.h"
#include "plan.h"

enum { FRAMES_FOR_ONE = 2 };    /* SAM 3.1 looks at every second frame; the one after it has the same outlines. A sixtieth of a second moves them by a pixel or two */

struct stranger { int first, last; float x, y; };    /* frames of the stretch, and the middle of the outline at first, in pixels of the picture */
enum { MOST_STRANGERS = 64 };

/* strangers: somebody who was followed for a while and is not named, be it a reflection or a dancer who was lost and found again. */
bool people_name(const wchar_t *people, const struct dance_text *text, const struct who_is_who *who, struct stretch s, struct bytes *outlines,
                 struct stranger strangers[MOST_STRANGERS], int *stranger_count, char why[REASON_ROOM]);

/* A file of outlines, opened. */
struct outlines { const uint8_t *file; struct file_outlines head; const char (*names)[NAME_ROOM]; struct runs *of; };    /* of: frame by frame, dancer by dancer */
bool outlines_open(const wchar_t *path, struct outlines *o, char why[REASON_ROOM]);
struct runs outline_of(const struct outlines *o, int frame, int dancer);
void outlines_close(struct outlines *o);

bool runs_take(struct reader *r, struct runs *runs);    /* the next outline of a file; its why says what is wrong */
