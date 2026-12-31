/* test_otherwise.c: holds how a made-up dancer goes with some bones otherwise, of which alone there are rows, against a whole copy of her dance in which these bones go so.
 * In:     src/2_change/otherwise.c and what it needs
 * Out:    ends with 1 if anything is wrong */
#include <windows.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#undef far                                                   /* words of 16-bit Windows */
#undef near
#include "../shared/made_up_skeleton.h"
#include "../../src/2_change/otherwise.c"

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }

static bool same_as(const struct otherwise *o, const struct danced *whole, bool followed)
{
    struct posed a, b;
    bool same = true;
    posed_begin(&a, whole->s);
    posed_begin(&b, whole->s);
    for (int f = 0; f < FRAMES; f++) {
        if (followed) other_pose_followed(&a, o, f); else other_pose(&a, o, f);
        posed_anew(&b, whole, f);
        same &= same_pose(&a, &b);
    }
    posed_end(&a);
    posed_end(&b);
    return same;
}

int main(void)
{
    enum { FINGER = 40, TURNED = 6 };                        /* of FINGER nothing of the body hangs */
    struct skeleton s = made_up_skeleton();
    struct danced was, whole;
    struct otherwise o, some;
    bool asked[BONES] = { false };
    made_up_dance(&was, &s);
    danced_follow(&was, 0, FRAMES);
    danced_copy(&whole, &was, 0, FRAMES);
    other_begin(&o, &was);
    check(same_as(&o, &whole, false) && same_as(&o, &whole, true), "as long as no bone goes otherwise she goes as before");
    check(!memcmp(&other_rows(&o, FINGER)[5], &danced_at(&was, 5)[FINGER], sizeof(struct on_parent)) && o.count == 1, "rows begin as they were");
    for (int f = 0; f < FRAMES; f++) other_rows(&o, FINGER)[f].turn = danced_at(&whole, f)[FINGER].turn = any_quat();
    other_follow(&o, 0, FRAMES);
    check(s.nth[FINGER] < 0 && o.goes.is == was.is && same_as(&o, &whole, true), "a finger leaves all others where they were, and nothing is worked out for it");
    for (int f = 0; f < FRAMES; f++) other_rows(&o, TURNED)[f].turn = danced_at(&whole, f)[TURNED].turn = any_quat();
    check(same_as(&o, &whole, false), "a pose with two bones otherwise is that of a dance in which they go so, to the last bit");
    other_follow(&o, 0, FRAMES);
    check(same_as(&o, &whole, true) && o.goes.is != was.is, "and so are all frames followed at once");
    check(memcmp(&danced_at(&was, 9)[TURNED].turn, &other_at(&o, 9, TURNED)->turn, sizeof(struct quat)) != 0, "the dance itself stays");

    asked[TURNED] = true;
    for (int f = 0; f < FRAMES; f++) danced_at(&whole, f)[FINGER] = danced_at(&was, f)[FINGER];
    other_only(&some, &o, asked);
    other_follow(&some, 0, FRAMES);
    check(same_as(&some, &whole, true), "with only one of them asked for the other goes as before");
    other_only_end(&some);
    check(o.count == 2 && other_at(&o, 0, TURNED) == o.rows[TURNED], "and the rows are still there");
    other_end(&o);
    danced_free(&whole);
    danced_free(&was);
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
