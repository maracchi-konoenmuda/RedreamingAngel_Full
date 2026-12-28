/* even.c: evens out what shakes from picture to picture, and reads between the pictures.
 * In:     a row of numbers, one for each picture or frame
 * Out:    the row evened out, or one number, or the next stretch of a row
 * Test:   tests/6_check/test_check.c */
#include "even.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const double REACH = 4;    /* widths of the bell curve; what lies further away has less than a thousandth of the weight */

static int mirrored(int i, int count)    /* beyond both ends: 2 1 0 | 0 1 2 3 | 3 2 1 */
{
    int both = 2 * count;
    i = (i % both + both) % both;
    return i < count ? i : both - 1 - i;
}

void even_by(const double *rows, int count, int each, const double *weights, int reach, bool held, double *to)
{
    double all = 0;
    for (int k = 0; k <= 2 * reach; k++) all += weights[k];
    for (int i = 0; i < count; i++) for (int column = 0; column < each; column++) {
        double sum = 0;
        for (int k = -reach; k <= reach; k++) {
            int from = held ? max(0, min(i + k, count - 1)) : mirrored(i + k, count);
            sum += weights[k + reach] * rows[(size_t)from * each + column];
        }
        to[(size_t)i * each + column] = sum / all;
    }
}

void even_columns(const double *rows, int count, int each, double width, bool held, double *to)
{
    int reach = (int)(REACH * width + 0.5);
    double *weights = room_for(2 * (size_t)reach + 1, sizeof *weights);
    for (int k = -reach; k <= reach; k++) weights[k + reach] = exp(-0.5 * k * k / (width * width));
    even_by(rows, count, each, weights, reach, held, to);
    free(weights);
}

void even_gently(const double *rows, int count, int each, double width, bool held, double *to)
{
    int reach = (int)(REACH * width + 0.5);
    double *weights = room_for(2 * (size_t)reach + 1, sizeof *weights);
    for (int k = -reach; k <= reach; k++) weights[k + reach] = exp(-0.5 * k * k / (width * width)) * (3 - k * k / (width * width)) / 2;
    even_by(rows, count, each, weights, reach, held, to);
    free(weights);
}

void even_softly(const double *row, int count, double width, double *to) { even_columns(row, count, 1, width, false, to); }

static int by_size(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return x < y ? -1 : x > y; }
static int by_size_short(const void *a, const void *b) { float x = *(const float *)a, y = *(const float *)b; return x < y ? -1 : x > y; }

double middle_of(const double *row, int count)
{
    double *sorted = room_for(count, sizeof *sorted);
    memcpy(sorted, row, count * sizeof *row);
    qsort(sorted, count, sizeof *sorted, by_size);
    double middle = (sorted[(count - 1) / 2] + sorted[count / 2]) / 2;
    free(sorted);
    return middle;
}

void even_shakes(const double *row, int count, int near_by, double *to)
{
    double *those = room_for(near_by, sizeof *those);
    for (int i = 0; i < count; i++) {
        for (int k = 0; k < near_by; k++) those[k] = row[mirrored(i + k - near_by / 2, count)];
        to[i] = middle_of(those, near_by);
    }
    free(those);
}

void largest_near(const double *row, int count, int near_by, double *to)
{
    for (int i = 0; i < count; i++) {
        to[i] = row[i];
        for (int k = max(i - near_by / 2, 0); k <= min(i + near_by / 2, count - 1); k++) to[i] = fmax(to[i], row[k]);
    }
}

double share_below(float *row, int count, double share)
{
    qsort(row, count, sizeof *row, by_size_short);
    double at = share * (count - 1);
    int before = (int)at;
    return before + 1 < count ? row[before] + ((double)row[before + 1] - row[before]) * (at - before) : row[count - 1];
}

double share_of(const double *row, int count, double share)
{
    double *sorted = room_for(count, sizeof *sorted), at = share * (count - 1);
    memcpy(sorted, row, count * sizeof *row);
    qsort(sorted, count, sizeof *sorted, by_size);
    int before = (int)at;
    double value = before + 1 < count ? sorted[before] + (sorted[before + 1] - sorted[before]) * (at - before) : sorted[count - 1];
    free(sorted);
    return value;
}

double between(double at, const double *places, const double *values, int count)
{
    if (at <= places[0]) return values[0];
    int next = 1;
    while (next < count && places[next] < at) next++;
    if (next == count) return values[count - 1];
    return values[next - 1] + (values[next] - values[next - 1]) * (at - places[next - 1]) / (places[next] - places[next - 1]);
}

double at_picture(const double *row, int count, double picture)
{
    if (picture <= 0) return row[0];
    if (picture >= count - 1) return row[count - 1];
    int before = (int)picture;
    return row[before] + (row[before + 1] - row[before]) * (picture - before);
}

bool next_run(const bool *there, int count, struct run *run)
{
    int i = run->after;
    while (i < count && !there[i]) i++;
    run->first = i;
    while (i < count && there[i]) i++;
    run->after = i;
    return run->first < count;
}
