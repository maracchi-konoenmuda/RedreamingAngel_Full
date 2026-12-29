/* follows.c: has flesh follow the arms frame after frame, and begins afresh where one is stuck.
 * In:     the cage, the arms, and for one frame after another where both would be (pressed_flesh.h)
 * Out:    how far each node goes
 * Test:   tests/4_press/test_follows.c
 *
 * In flesh.c nothing goes through anything. But in a dance an arm may swing through a corner of her chest within a few frames. Then its double there stays on the wrong side: it is left behind, and presses
 * where no arm is any more. And where cells are jammed they stay behind her bones, and she keeps a dent long after the arm is gone. Whoever begins in that frame, and knows nothing of the frames before, finds the arm on the right side. So as long as one is stuck, that is tried beside it now and then,
 * and what leaves less of an arm in her goes on. The step from one dent to the other is made soft by evened.c. Where the dance puts an arm deeper than her ribs, no beginning helps: there it is seldom tried. */
#include "follows.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const float STUCK = 0.001f;                           /* m; so much of an arm may be left in her, or flesh be behind her bones: an arm is held off her by about as much */
static const float BETTER = 0.85f;                           /* of what is left in: if a fresh beginning leaves more than that, she does not leap for it */
static const float CRUMPLED = 0.1f;                          /* of her volume: nor for one that loses so much more of it. Drawn back far, she may come out of it in folds */
static const float WORSE = 1.5f;                             /* times as much as at the last try: then it is worth another at once. So an arm that sweeps by brings some few tries, and no more */
enum { SELDOM = 4 };                                         /* frames until the next try if it gets no worse. A beginning takes as long as some twenty frames; but an arm that swings by is free again within ten, and until then she would lie wrong */

struct follows {
    const struct flesh_of *of;
    struct flesh *goes_on, *beside;                          /* beside: for beginnings; NULL until one is needed */
    float (*found)[3];                                       /* by that one */
    float tried_at;                                          /* so much was left in at the last try; 0: none since the last frame in which nothing was stuck */
    int since, afresh;                                       /* frames since that try */
};

struct follows *follows_begin(const struct flesh_of *of)
{
    struct follows *f = room_for(1, sizeof *f);
    f->of = of, f->goes_on = flesh_begin(of), f->found = room_for(cage_nodes(of->size), sizeof *f->found);
    return f;
}
void follows_end(struct follows *f)
{
    if (!f) return;
    flesh_end(f->goes_on);
    if (f->beside) flesh_end(f->beside);
    free(f->found), free(f);
}
int follows_afresh(const struct follows *f) { return f->afresh; }

static float stuck_by(const struct flesh_told *told) { return fmaxf(told->left_in, told->behind); }

bool follows_next(struct follows *f, const struct flesh_asked *asked, float (*goes)[3], struct flesh_told *told)
{
    if (!flesh_next(f->goes_on, asked, goes, told)) return false;
    const float by = stuck_by(told);
    if (by <= STUCK) { f->tried_at = 0; return true; }
    f->since++;
    if (f->tried_at > 0 && by < f->tried_at * WORSE && f->since < SELDOM) return true;
    f->since = 0, f->tried_at = by;
    struct flesh_told by_new;
    if (!f->beside) f->beside = flesh_begin(f->of);
    if (!flesh_start(f->beside, asked, f->found, &by_new)) return false;
    if (stuck_by(&by_new) > by * BETTER || by_new.volume < told->volume - CRUMPLED) return true;
    struct flesh *was = f->goes_on;
    f->goes_on = f->beside, f->beside = was;
    memcpy(goes, f->found, cage_nodes(f->of->size) * sizeof *goes);
    *told = by_new;
    f->tried_at = stuck_by(&by_new) > STUCK ? stuck_by(&by_new) : 0;
    f->afresh++;
    return true;
}
