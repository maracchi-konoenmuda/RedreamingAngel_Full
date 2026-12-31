/* lines.h: carries out the lines "change" of a dance's text on all dancers, one line after another. For a program that stays open it keeps what each line made and what it went by, so that
 *          after the text was changed only those lines are carried out anew that have to do with it; what comes out is the same as if all were, but for less than anybody could see.
 * In:     the dancers and their dance before any change; the lines of the text as it now is
 * Out:    how each of them goes in each outfit, and what is to be said of each line; or which line cannot be, and why
 * Test:   tests/2_change/test_change.c */
#pragma once
#include "anew.h"
#include "block.h"
#include "calmest_way.h"
#include "hands_file.h"
#include "kinds.h"
#include "sudden.h"
#include "tracks.h"

enum { LINE_TOLD = 1024 };                           /* letters that may be said of a change of one dancer */

struct asked { struct change_text line; const struct kind *kind; struct when when; };    /* line: a copy, as the text may be read anew */
struct changed_bone { int bone; bool place, turn; struct on_parent *rows; };    /* place, turn: which of both goes otherwise */
struct changed_bones { int count; struct changed_bone *of; };
struct made_line { struct asked asked; bool *looked; struct changed_bones others[OUTFITS]; char (*told)[LINE_TOLD]; struct known_ways known; };    /* looked: of each frame that is worked on, whether it went by it; others: the bones that it changed, how they were before in its frames; while it is taken out: how they are with it */
struct worked {                                      /* one dancer in one outfit */
    struct body body;
    struct small_bones *small_ones;
    struct sole *soles;                              /* as soon as a line asks for them */
    struct danced goes;                              /* in all frames of hull, always followed; where her bones are in the room lies in the block */
    struct on_parent **was;                          /* of each bone that a line has changed, its rows before any line did; NULL for all others, and if what each line made is kept */
    int part;                                        /* of the block */
    bool right, is_too_fast;
    int least[SUDDEN_ENDS];
    char why[REASON_ROOM];
};
struct lines {
    const struct dance_text *text;
    const struct dancer *dancers;
    const wchar_t *data;                             /* the folder in which what the text names lies */
    wchar_t hands_name[FILE_ROOM];                   /* of the reading of hands that is open, as the text has it */
    struct hands hands;
    char hands_why[REASON_ROOM];                     /* why there is none, for the line that needs it */
    int begins;                                      /* which frame of the timeline is the dance's first */
    bool keeps;                                      /* the program stays open */
    struct frames of, hull;                          /* frames of the timeline: that are asked for, and in which anything changes; the same if it keeps */
    int asked_count;
    struct asked *asked;
    struct source sources[MOST_DANCERS];
    struct worked works[MOST_DANCERS][OUTFITS];
    struct block block;                              /* where the needed bones of all who are worked on are in the room, in all frames of hull */
    int made_count[MOST_DANCERS];                    /* of each dancer her lines, one after another */
    struct made_line *made[MOST_DANCERS];
    int failed_at[MOST_DANCERS];                     /* the first of asked that cannot be for her; -1 */
    bool *others[MOST_DANCERS];                      /* of each frame of hull, whether she may go otherwise there than before the last time; only if it keeps */
    uint32_t goes_by;                                /* a checksum of what else of the text the lines go by */
};

/* of: which frames of the timeline are worked on. Nothing is opened yet, so that a line that cannot be is refused at once. */
void lines_begin(struct lines *l, const struct dance_text *text, const wchar_t *data, const struct dancer *dancers, int begins, struct frames of, bool keeps);
/* Which lines of the text as it now is lie in these frames. is_free: of each frame of the dance, whether it may be touched; NULL for all. */
bool lines_find(struct lines *l, const bool *is_free, char why[REASON_ROOM]);
/* Carries them out. If it keeps, a line that cannot be is left out, all others are carried out, and it gives back false all the same. */
bool lines_work(struct lines *l, char why[REASON_ROOM]);
/* What was said of a line of the text for a dancer in an outfit; NULL if it is not for her. */
const char *lines_told(const struct lines *l, int asked, int dancer, int outfit);
/* How far a foot is bent on its shin in a frame of hull after all lines: in degrees, all ways together. 0 for whoever no line is for. */
double lines_bend(const struct lines *l, int dancer, int outfit, int side, int frame);
/* Puts how she goes in frames of hull into the keys of her dance. What is as before to the last bit is not written at all; so a bone that stood still goes on doing so. */
bool lines_store(const struct lines *l, int dancer, int outfit, struct tracks *tracks, char why[REASON_ROOM]);

/* How she would go in her default outfit if these came after all lines that were carried out; nothing of it is kept, and several cores may try at once.
 * window: which frames of the timeline goes is of: the lines have to lie in it, with some frames around them. goes: followed, and to be freed in any case. */
bool lines_try(const struct lines *l, int dancer, const struct asked *those, int count, struct frames window, struct danced *goes, char why[REASON_ROOM]);
bool lines_ask(const struct dance_text *text, const struct change_text *line, struct asked *a, char why[REASON_ROOM]);    /* what a line means; false if it means nothing */
