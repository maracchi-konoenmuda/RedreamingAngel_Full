/* p_test.c: whether two dances are the same with 99.5 % confidence.
 * In:     the largest distance of any bone in each piece of the dance, and the bound
 * Out:    Student's t-test to one side, and a test that asks for no distribution
 * Test:   tests/6_same/test_same.c */
#include "p_test.h"
#include <math.h>

/* The share of the beta distribution up to x, by its continued fraction (Lentz's way). */
static double fraction(double a, double b, double x)
{
    enum { MOST_STEPS = 10000 };             /* it takes some dozen */
    static const double DONE = 1e-15, NOT_NOTHING = 1e-300;
    double c = 1, d = 1 - (a + b) * x / (a + 1);
    d = 1 / (fabs(d) < NOT_NOTHING ? NOT_NOTHING : d);
    double is = d;
    for (int m = 1; m <= MOST_STEPS; m++) {
        double steps[2] = { m * (b - m) * x / ((a + 2 * m - 1) * (a + 2 * m)), -(a + m) * (a + b + m) * x / ((a + 2 * m) * (a + 2 * m + 1)) }, by = 1;
        for (int k = 0; k < 2; k++) {
            d = 1 + steps[k] * d;
            c = 1 + steps[k] / c;
            d = 1 / (fabs(d) < NOT_NOTHING ? NOT_NOTHING : d);
            if (fabs(c) < NOT_NOTHING) c = NOT_NOTHING;
            is *= by = c * d;
        }
        if (fabs(by - 1) < DONE) break;
    }
    return is;
}
static double beta_up_to(double a, double b, double x)
{
    if (x <= 0 || x >= 1) return x >= 1;
    const double front = exp(lgamma(a + b) - lgamma(a) - lgamma(b) + a * log(x) + b * log1p(-x));
    return x < (a + 1) / (a + b + 2) ? front * fraction(a, b, x) / a : 1 - front * fraction(b, a, 1 - x) / b;    /* whichever converges */
}
double p_of_t(double t, int freedom)
{
    const double beyond = beta_up_to(freedom / 2.0, 0.5, freedom / (freedom + t * t)) / 2;
    return t >= 0 ? beyond : 1 - beyond;
}

struct p_test p_test_of(const double *samples, int count, double bound)
{
    struct p_test r = { .count = count, .p = 1, .share = 1 };
    if (!count) return r;
    double squares = 0;
    for (int i = 0; i < count; i++) {
        r.mean += samples[i] / count;
        r.above += !(samples[i] < bound);    /* what is no number is above */
        if (!(samples[i] <= r.largest)) r.largest = samples[i];
    }
    for (int i = 0; i < count; i++) squares += (samples[i] - r.mean) * (samples[i] - r.mean);
    r.spread = count > 1 ? sqrt(squares / (count - 1)) : 0;
    if (r.spread > 0) {
        r.t = (bound - r.mean) / (r.spread / sqrt(count));
        r.p = p_of_t(r.t, count - 1);
    } else if (count > 1 && r.mean < bound) { r.t = INFINITY; r.p = 0; }    /* all alike, such as all 0: nothing is left to chance */
    if (!r.above) r.share = 1 - pow(1 - CONFIDENCE, 1.0 / count);
    r.mean_passes = r.p < 1 - CONFIDENCE;
    r.share_passes = !r.above && r.share <= MOST_ABOVE;
    return r;
}

int p_test_needs(void) { return (int)ceil(log(1 - CONFIDENCE) / log(1 - MOST_ABOVE)); }
