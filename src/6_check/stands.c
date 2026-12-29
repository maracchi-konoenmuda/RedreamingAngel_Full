/* stands.c: how high a dancer's foot is while it stands, by all that she dances.
 * In:     where her joints are in each frame, and as she was built
 * Out:    how high the ball of each foot is then, and how high over it the ankle
 * Test:   tests/6_check/test_check.c */
#include "stands.h"
#include "even.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>

/* A foot is as low as this for a tenth of the dance at least; what is lower still is wrong for a moment. */
static const double STANDS_FOR = 0.1;
static const float AS_LOW = 0.01f;         /* m; the ball of a foot that is no higher over that stands */
void stands_take(struct measured *m, int side)
{
    const struct vector *ball = m->joints[joint_of(TOE, side)], *ankle = m->joints[joint_of(FOOT, side)];
    float *row = room_for(m->frames, sizeof *row);
    int count = 0;
    for (int f = 0; f < m->frames; f++) row[f] = ball[f].y;
    m->ball_stands[side] = share_below(row, m->frames, STANDS_FOR);
    for (int f = 0; f < m->frames; f++) if (fabs(ball[f].y - m->ball_stands[side]) < AS_LOW) row[count++] = ankle[f].y - ball[f].y;
    m->ankle_stands[side] = count ? share_below(row, count, 0.5) : m->built[joint_of(FOOT, side)].y - m->built[joint_of(TOE, side)].y;
    free(row);
}
