/* at_work.h: a stretch of the dance that somebody works on: all of it stays in memory, and after a line "change" was put otherwise only the frames that it touches are worked out again.
 * In:     the dance before its changes, and a dance's text with lines "change" that somebody goes on writing in
 * Out:    how all dancers go with these lines and with their weight; which frames go otherwise than before; or in plain words what cannot be
 * Test:   tests/2_wish/test_wish.c */
#pragma once
#include "lines.h"
#include "weights.h"

struct at_work {
    struct anew all;                             /* the dances in it are those before any change */
    const struct dance_text *carried;            /* what the text of the dance that was carried over says; all.text is what somebody writes in by now */
    wchar_t text[MOST_PATH];                     /* the file that somebody writes in */
    bool *is_free;                               /* of each frame of the dance, whether it may be touched */
    struct lines lines;
    int first, frames;                           /* which are weighed: some more on both sides than are worked on; first: of the dance */
    struct danced before[MOST_DANCERS];           /* with the changes and without the weight, in the default outfit */
    struct danced goes[MOST_DANCERS];             /* with both */
    double *is;                                  /* the numbers that give them their weight */
    struct weighed_times times, opened;           /* how it came out the last time, and when it was opened */
    struct w_figure figures[MOST_DANCERS];
    bool *others;                                /* of each of these frames, whether anybody goes otherwise there since the last time */
    bool *theirs;                                /* the same of each dancer by herself */
    uint8_t *touched;                            /* of each frame of each dancer, whom she pushed against or held since it was opened: a bit for each */
    double took_lines, took_weight;              /* s */
};

/* words: as for change.exe; its dance is the one that was carried over. text: the file with the lines, or NULL if they are those of that dance. */
bool at_work_open(struct at_work *w, const struct anew_words *words, const wchar_t *text, char why[REASON_ROOM]);
/* Reads the text anew. more: lines that are tried behind all others, each with its end, or "". False if a line cannot be, and why: all others hold all the same. */
bool at_work_again(struct at_work *w, const char *more, char why[REASON_ROOM]);
/* The whole dance as it now is, into a folder of its own: to be compared, not to go on from. */
bool at_work_keep(const struct at_work *w, const wchar_t *into, char why[REASON_ROOM]);
