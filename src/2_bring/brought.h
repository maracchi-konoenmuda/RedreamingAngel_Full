/* brought.h: one dancer in one outfit in some frames of her dance, as a clip of hers has them that was made elsewhere.
 * In:     she and her dance; the same character in the earlier project's form, with that clip; which of its frames goes with the dance's first
 * Out:    her dance with the clip's keys, bone by bone by their names; what stays as it was
 * Test:   tests/2_bring/test_bring.c */
#pragma once
#include "earlier.h"
#include "tracks.h"
#include "way.h"

struct leaves { int count; char **bones; };       /* bones that stay as they were: names, in which * stands for any letters and ? for one */
bool leaves_it(const struct leaves *leaves, const char *bone);

struct brought {
    struct body her, theirs;                      /* the same bones; the one as she dances, the other as the clip has it */
    struct dance *dance;
    const struct clip *clip;
    struct frames of;                             /* of the dance */
    int earlier;                                  /* so many frames before the dance's own the clip has the same moment: frame f of the dance is its frame f - earlier */
    const struct leaves *leaves;
    struct small_bones *small_ones;
    struct danced was, to, goes;                  /* from the frame before these to the one behind them */
    bool *is_set;                                 /* of each bone: its turn is worked out for this body, and is not the clip's own; NULL if that is so of none */
    int left;                                     /* how many of the things that move her stay */
};

/* like: whose names are used, so that the same bone is called the same with all. in_the_room: her chest is turned in the room as in the clip, whatever her hips do. Refused if the clip is of other bones, or moves others than the dance does, or has not all of these frames. */
bool brought_begin(struct brought *b, const struct character *her, struct dance *dance, const struct earlier *from, const struct skeleton *like, struct frames of, int earlier, const struct leaves *leaves, bool in_the_room, char why[REASON_ROOM]);
void brought_lead(struct brought *b, const struct way *way, struct way_told told[SIDES]);
void brought_store(const struct brought *b, const struct way *way, struct tracks *tracks);    /* once all of her outfits are led, as one borrows from the other */
