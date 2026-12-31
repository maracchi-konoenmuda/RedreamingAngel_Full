/* test_danced.c: holds where all bones of a made-up dance are, worked out for all frames at once, against what the skeleton gives pose by pose.
 * In:     src/shared/danced.c and what it needs
 * Out:    ends with 1 if anything is wrong */
#include <windows.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#undef far                                                   /* words of 16-bit Windows */
#undef near
#include "made_up_skeleton.h"

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }

int main(void)
{
    enum { AT = 71, TURNED = 6 };
    struct skeleton s = made_up_skeleton();
    struct danced d, copy;
    struct posed followed, alone;
    bool same = true;
    made_up_dance(&d, &s);
    posed_begin(&followed, &s);
    posed_begin(&alone, &s);
    danced_follow(&d, 0, FRAMES);
    for (int f = 0; f < FRAMES; f++) {
        for (int i = 0; i < BONES; i++) { alone.place[i] = danced_at(&d, f)[i].place; alone.turn[i] = danced_at(&d, f)[i].turn; }
        posed_follow(&alone);                                /* as skeleton.c has it, one after another */
        posed_of(&followed, &d, f);
        same &= same_pose(&followed, &alone);
    }
    check(same, "all frames at once give each pose as the skeleton has it, to the last bit");
    check(!memcmp(&danced_at(&d, 3)[STILL].turn, &s.turn[STILL], sizeof *s.turn) && !memcmp(&danced_at(&d, 3)[STILL].place, &s.place[STILL], sizeof *s.place), "a bone that the dance does not move is as she was built");

    danced_copy(&copy, &d, AT - 1, 3);
    struct danced part = danced_part(&d, AT - 1, 3);
    posed_of(&followed, &d, AT);
    posed_of(&alone, &part, 1);
    check(same_pose(&followed, &alone), "some frames of it are the same ones");
    danced_at(&d, AT)[TURNED].turn = any_quat();
    check(danced_at(&part, 1) == danced_at(&d, AT) && memcmp(&danced_at(&copy, 1)[TURNED].turn, &danced_at(&part, 1)[TURNED].turn, sizeof(struct quat)), "a part is the same memory, and a copy is not");
    posed_anew(&alone, &d, AT);
    check(!same_pose(&followed, &alone), "a pose that is worked out anew knows of a bone that was turned");
    const struct vec last = danced_is_at(&d, AT, s.needed[s.needed_count - 1]);
    danced_follow(&part, 1, 1);
    posed_of(&followed, &d, AT);
    check(same_pose(&followed, &alone) && long_is(minus(last, danced_is_at(&d, AT, s.needed[s.needed_count - 1]))) > 0, "and once it is followed again all that hangs on that bone is elsewhere");

    alone.place[TURNED] = any_vec(1);                        /* 6 is given no place, 5 is given both */
    alone.place[TURNED - 1] = any_vec(1);
    danced_store(&alone, TURNED, &d, 0);
    danced_store(&alone, TURNED - 1, &d, 0);
    check(!memcmp(&danced_at(&d, 0)[TURNED].place, &s.place[TURNED], sizeof(struct vec)) && !memcmp(&danced_at(&d, 0)[TURNED].turn, &alone.turn[TURNED], sizeof(struct quat)) &&
          !memcmp(&danced_at(&d, 0)[TURNED - 1].place, &alone.place[TURNED - 1], sizeof(struct vec)), "a pose is taken over only as far as the dance moves a bone");
    struct danced like;
    danced_begin_like(&like, &d, 2);
    check(!memcmp(like.placed, d.placed, BONES * sizeof *d.placed) && !memcmp(like.turned, d.turned, BONES * sizeof *d.turned) && !memcmp(copy.placed, d.placed, BONES * sizeof *d.placed) && !memcmp(copy.turned, d.turned, BONES * sizeof *d.turned),
          "a copy and a dance that is begun like another know which bones that one moves, or what is stored in them would be lost");
    danced_free(&like);
    danced_free(&copy);
    danced_free(&d);
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
