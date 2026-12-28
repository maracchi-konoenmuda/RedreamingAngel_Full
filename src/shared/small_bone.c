/* small_bone.c: how a small bone goes with the joints beside it: learned from how both went in many frames.
 * In:     how joints are turned in a frame, and where the small bone is then
 * Out:    the numbers that say how the joints are bent, and for each number the weight with which it counts for the small bone
 * Test:   tests/3_clear/test_clear.c */
#include "small_bone.h"
#include "memory.h"
#include "solve.h"
#include <stdlib.h>
#include <string.h>

/* For each frame: so much a large weight costs, or two joints that always bend together would get any. Both are numbers of the earlier project, without a reason: how much it holds back a weight, and of
 * how many of 1 of the frames. The larger, the less the small bones go along. */
static const double HELD_BACK = 0.02, OF_FRAMES = 0.05;

void joint_numbers(const struct vec *lines, int joints, const struct joint_pair *pairs, int pair_count, double *to)
{
    const double *line = &lines->x;
    *to++ = 1;
    for (int i = 0; i < 3 * joints; i++) *to++ = line[i];
    for (int i = 0; i < 3 * joints; i++) *to++ = line[i] * line[i];
    for (int p = 0; p < pair_count; p++) for (int k = 0; k < 3; k++) *to++ = line[3 * pairs[p].one + k] * line[3 * pairs[p].other + k];
}

void small_bone_is(struct vec place, struct quat built, struct quat turn, double to[PLACE_AND_TURN])
{
    struct vec line = line_of(both(back(built), turn));
    memcpy(to, &place, sizeof place);
    memcpy(to + 3, &line, sizeof line);
}

void learn_begin(struct learning *l, int numbers) { *l = (struct learning){ .numbers = numbers, .apart = room_for((size_t)numbers * numbers, sizeof *l->apart) }; }
void learn_end(struct learning *l) { free(l->apart); }

void learn_frame(struct learning *l, const double *numbers)
{
    int n = l->numbers;
    for (int i = 0; i < n; i++) for (int k = 0; k <= i; k++) l->apart[(size_t)i * n + k - i + n - 1] += numbers[i] * numbers[k];
    l->frames++;
}

bool learn_ready(struct learning *l)
{
    int n = l->numbers;
    for (int i = 0; i < n; i++) l->apart[(size_t)i * n + n - 1] += HELD_BACK * OF_FRAMES * l->frames;
    return solve_take_apart(l->apart, n, n - 1);
}
void learn_weights(const struct learning *l, double *sums) { solve_for(l->apart, l->numbers, l->numbers - 1, sums); }
