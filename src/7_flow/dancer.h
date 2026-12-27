/* dancer.h: one dancer in one outfit with her dance: the bones that are followed, the length of her leg, and what hangs on her.
 * In:     the files that the dance's text names, in the data folder
 * Out:    her points, her leg, and each thing that hangs, as strands with the bone that carries them; or why she cannot be measured
 * Test:   tests/7_flow/test_flow.c */
#pragma once
#include "dance_file.h"
#include "dance_text.h"
#include "bone_name.h"

/* A strand goes from the bone at which it hangs to its end. */
struct strand { int32_t from, to, carrier; struct vector end; };    /* end: as seen from the bone "to"; carrier: the bone of the body itself that carries it */
struct thing { const char *name; int strand_count; struct strand *strands; };    /* by the settings for swinging in her file; without a strand if the dance keys nothing of it */

struct dancer {
    bool is_there;                   /* if not, why says what is wrong */
    char why[REASON_ROOM];
    struct character character;
    struct dance dance;
    uint32_t points[BODY_PARTS][SIDES];    /* the bones that are followed for each part; of hips, chest and head there is one, which is there twice */
    uint32_t balls[SIDES];           /* of her feet */
    double stands_at;                /* m; how high the ball of a foot that stands is, as she was built */
    double leg;                      /* m, from hip to ankle along the knee */
    int thing_count;
    struct thing *things;
};

/* defaults: NULL, or she in her default outfit, if this is another one. She has to stay open as long. */
void dancer_open(const wchar_t *data, const wchar_t *file, const wchar_t *dance, const struct dancer *defaults, struct dancer *her);
void dancer_close(struct dancer *her);
