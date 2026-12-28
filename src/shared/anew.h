/* anew.h: what the steps share that work out some of a dance's section anew: the command, the dancers with their dances, and the folder of its own for what comes out.
 * In:     the words of the command; a dance's text, and in data/ what it names: characters, dances, the movement as it is stored
 * Out:    all of that opened, and which frames are asked for; the dances as they were changed, the movement as it was, and a dance's text that names them
 * Test:   tests/3_clear/test_clear.c */
#pragma once
#include "dance_file.h"
#include "keep.h"
#include "movement.h"
#include "result.h"

struct anew_words { const wchar_t *data, *dance, *into, *frames, *section; };    /* NULL for what was not said */
/* Takes the word at *i, and with an option the one behind it. False if it is none of these, or something is missing. */
bool anew_take_word(struct anew_words *words, int count, wchar_t **word, int *i);

struct dancer { const struct dancer_text *text; int outfits; struct character characters[OUTFITS]; struct dance dances[OUTFITS]; };
struct anew {
    wchar_t data[MOST_PATH], dance[MOST_PATH], into[MOST_PATH], named[PATH_ROOM];    /* named: the folder as a dance's text names it */
    const struct dance_text *text;
    const char *section;
    struct frames of;                        /* that are asked for, in frames of the dance */
    int begins;                              /* which frame of the timeline is the dance's first */
    struct dancer dancers[MOST_DANCERS];
    const char *changed;                     /* NULL, or the lines of the text that say which changes are now in these frames, instead of those that it has */
    struct movement movements[MOST_DANCERS]; /* nothing in it if the movement stays as it is stored; whoever changes it opens it here */
    bool says_nothing;                       /* of where the result is */
    bool *chest_done;                        /* of each frame of the dance, whether the chest goes along there already */
};

/* behind: what the name of the folder has behind that of the section, if no other folder is asked for. Close it in any case. */
bool anew_open(struct anew *a, const struct anew_words *words, const wchar_t *behind, char why[REASON_ROOM]);
bool anew_keep(const struct anew *a, char why[REASON_ROOM]);    /* and says where it is, and how to see it */
void anew_close(struct anew *a);
