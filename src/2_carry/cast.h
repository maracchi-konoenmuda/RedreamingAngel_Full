/* cast.h: opens all that a section is carried over from: the figure on whose skeleton the movement is stored, the dancers and their dances, and the readings.
 * In:     the dance's text and the private files it names
 * Out:    all of it, ready to be worked with; or in plain words what is wrong with which file
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "dance_file.h"
#include "onto_stored.h"
#include "reach.h"
#include "result.h"
#include "shoes.h"

struct dancer {
    const struct dancer_text *text;
    struct character character, outfit;
    struct dance dance, outfit_dance;
    struct shoe shoes[SIDES];
    struct reaching reaching;
};
struct cast {
    int count;
    struct stored stored;
    struct beside *beside;
    struct frames stretches[MOST_SECTIONS];          /* in which the movement goes onto each one's own bones, in its frames */
    int stretch_count;
    struct dancer dancers[MOST_DANCERS];
    struct on_stage on_stage[MOST_DANCERS];
};

/* What is asked for. Folders are as they are opened; movement: the one that the section is laid into. */
struct asked {
    const struct dance_text *text;
    const wchar_t *data, *movement, *reading;        /* reading: a folder of .reading files; NULL: the readings that the text names */
    struct stretch stretch;
    int least;                                       /* frames that have to be left if it may give way further in, where the dance is calmer; 0 if it may not */
};

bool cast_open(struct cast *cast, struct asked *asked, char why[REASON_ROOM]);    /* the stretch may be a smaller one afterwards */
void cast_close(struct cast *cast);
