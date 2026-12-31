/* p_test.h: whether two dances are the same with 99.5 % confidence: two tests on the largest distance of any bone in each piece of the dance.
 * In:     these samples, and the bound below which nobody could see a difference
 * Out:    how likely it is that the mean lies at the bound or above it after all; and which share of all such pieces may lie above it at the most
 * Test:   tests/6_same/test_same.c */
#pragma once
#include <stdbool.h>

#define CONFIDENCE 0.995                     /* the owner's number for this test */
#define MOST_ABOVE 0.01                      /* of all pieces: so many may lie above the bound at the most, with that confidence */

struct p_test {
    int count, above;                        /* samples; and those at the bound or above it */
    double mean, spread, largest;            /* spread: of the samples, as if they were some of many: divided by count - 1 */
    double t, p;                             /* p: how likely such samples, or lower ones, would be if the mean of all lay right at the bound */
    double share;                            /* at most so much of all pieces lies above the bound, whatever their distribution is */
    bool mean_passes, share_passes;
};
struct p_test p_test_of(const double *samples, int count, double bound);
int p_test_needs(void);                      /* so many samples, none of them above, make the share small enough */
double p_of_t(double t, int freedom);        /* how likely a t above that is, by Student's distribution */
