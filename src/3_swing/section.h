/* section.h: has what hangs on one dancer in one outfit go along with a section of her dance, and lays that on the dance.
 * In:     her file and her dance, which are open; the section; the lines of the dance's text
 * Out:    the dance, whose hair and clothes swing by it in the section and are as they were elsewhere; and how far they went
 * Test:   tests/3_swing/test_hang.c */
#pragma once
#include "led.h"
#include "on_her.h"
#include "sways.h"

enum what_hangs { ALL_BUT_HAIR_ON_HER, HAIR_ON_HER, WHAT_HANGS };    /* in this order, as that hair lies on the rest */
struct swinging {
    const struct dance_text *text;
    struct tracks *dance;
    int dancer, first, last;         /* first, last: of the section, in frames of the stage */
    struct frames of, within;
    const char *only;                /* NULL, or which bones alone are laid on the dance, as name_fits takes it */
    bool still;                      /* it begins hanging still */
    struct hanging hangs;            /* no pieces if there is nothing to do */
    struct stage stage;
    struct led led;
    struct sways sways;
    struct quat *turns;              /* of each frame of the stage all pieces, as what they hang on sees them */
};
struct swung { int pieces; double furthest, joins, moved; };    /* rad: how far one got from how it hangs as she stands; how far one is, where the section begins, from what is there; m: how far hair was moved off her at last */

/* of, within: frames of the dance. It begins some seconds before the section, from how the dance has it there; before the first frame of within, and behind its last, she stands still.
 * only: NULL for all that hangs; or the bones that alone are changed. All else still swings along while it is worked out, but stays in the dance as it is there, and these go back over into what the dance has before the section ends.
 * used: of each line "hangs", whether something hangs by it. The dance is read by the first and changed by the third only, so several may be worked out at the same time. */
bool section_begin(struct swinging *s, const struct character *her, struct tracks *dance, const struct dance_text *text, int dancer, struct frames of, struct frames within, enum what_hangs what, const char *only, bool *used, char why[REASON_ROOM]);
bool section_work_out(struct swinging *s, struct swung *swung, char why[REASON_ROOM]);
bool section_lay(struct swinging *s, struct swung *swung, char why[REASON_ROOM]);
void section_end(struct swinging *s);
