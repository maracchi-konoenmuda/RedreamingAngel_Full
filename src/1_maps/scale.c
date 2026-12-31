/* scale.c: puts all depth maps on one scale, in metres of the stage: each has a scale and shift of its own, and the room, which stands still, ties them together.
 * In:     the depth maps; the outlines of the dancers, who are left out; the studio's camera, how it moved, and where the walls stand
 * Out:    a .npz as src/shared/maps_file.h reads it: frames, a, b, off: log(metres) = a v + b
 * Test:   tests/1_maps/test_scale.c
 *
 * First each map is laid on the floor, of which the distance is known at every spot. That gives the metres, but a floor alone is seldom seen well enough. So then the middle of what
 * many maps say of each spot of the whole room, walls too, is taken as the room, and each map is laid on that; twice, as the room is then known better. All frames are asked at once. */
#include "floor.h"
#include "maps_file.h"
#include "memory.h"
#include "npz.h"
#include "png.h"
#include "rounds.h"
#include "steps.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

enum { PATH_LONG = 1024 };
enum { EDGE = 16 };                                          /* pixels along the edge of a cut that are left out: there the model has nothing beside it to go by */
enum { LEAST_FLOOR = 150, LEAST_ROOM = 300 };                /* spots that a line has to have, 1 and 2 % of a usual cut */
enum { MOST_ASKED = 500, LEAST_SAY = 16 };                   /* maps that say together how the room is; and how many of them have to say something of a spot */
enum { TURNS = 2 };                                          /* a third one moves nothing by a hundredth of a percent */
enum { FLOORS_AT_A_TIME = 1024 };                            /* frames; what the floor is in each takes 130 KB */
static const double MOST_UNLIKE = 1.6;                       /* times the usual scale. In the rehearsal it goes from 0.87 to 1.3 times; that of its black picture is 4.8 */
enum { MOST_PARTS = 16 };                                    /* how often a camera may slip */

/* The value at each spot that shows the room, NAN at all others. */
static bool read_seen(const wchar_t *folder, int frame, const bool covered[SPOTS], float to[SPOTS], char *why)
{
    wchar_t path[PATH_LONG];
    uint16_t *map;
    int wide, high, left = VIDEO_WIDE, right = -1, top = VIDEO_HIGH, bottom = -1;
    if (_snwprintf_s(path, PATH_LONG, _TRUNCATE, L"%s\\%05d.png", folder, frame) < 0) return refuse(why, "the path of %ls is too long.", folder);
    if (!png_read_deep(path, &map, &wide, &high, why)) return false;
    if (wide != VIDEO_WIDE || high != VIDEO_HIGH) { free(map); return refuse(why, "%ls is not %d by %d pixels.", path, VIDEO_WIDE, VIDEO_HIGH); }
    for (int y = 0; y < high; y++) for (int x = 0; x < wide; x++) if (map[(size_t)y * wide + x] != DEPTH_NOTHING) left = min(left, x), right = max(right, x), top = min(top, y), bottom = y;
    for (int j = 0; j < SPOTS_HIGH; j++) for (int i = 0; i < SPOTS_WIDE; i++) {
        const int n = j * SPOTS_WIDE + i, x = i * SPOT + SPOT / 2, y = j * SPOT + SPOT / 2;
        const uint16_t is = map[(size_t)y * wide + x];
        const bool shows_room = is != DEPTH_NOTHING && !covered[n] && x >= left + EDGE && x <= right - EDGE && y >= top + EDGE && y <= bottom - EDGE && fabs(depth_value(is)) < DEPTH_ENDS;
        to[n] = shows_room ? (float)depth_value(is) : NAN;
    }
    free(map);
    return true;
}

static bool read_all(const struct scaled_from *from, int count, float (*seen)[SPOTS], char *why)
{
    struct outlines o;
    if (!outlines_open(from->outlines, from->first, from->last, true, &o, why)) return false;
    bool right = true;
    int i;
#pragma omp parallel for schedule(dynamic, 8)
    for (i = 0; i < count; i++) {
        char because[REASON_ROOM];
        if (!right || read_seen(from->depth, from->first + i * EACH_FRAME, o.covered[i], seen[i], because)) continue;
#pragma omp critical
        right = refuse(why, "%s", because);
    }
    outlines_free(&o);
    return right;
}

/* ---- Lines ---- */

static int by_size(const void *a, const void *b) { return (*(const double *)a > *(const double *)b) - (*(const double *)a < *(const double *)b); }
static double at_share(double *of, int count, double share)    /* sorts them */
{
    qsort(of, count, sizeof *of, by_size);
    return count ? of[(int)(share * (count - 1))] : NAN;
}

static void by_floor(const struct floor_seen *f, int first, int count, struct line_fit *lines)
{
    float (*targets)[SPOTS] = room_for(FLOORS_AT_A_TIME, sizeof *targets);
    for (int done = 0; done < count; done += FLOORS_AT_A_TIME) {
        const int some = min(count - done, FLOORS_AT_A_TIME);
        int i;
#pragma omp parallel for schedule(dynamic, 8)
        for (i = 0; i < some; i++) floor_targets(f, first + (done + i) * EACH_FRAME, targets[i]);
        rounds_fit(done, some, targets[0], lines + done);
    }
    free(targets);
    for (int i = 0; i < count; i++) if (lines[i].spots < LEAST_FLOOR) lines[i].a = NAN;
}

/* The frames from begin to end, over which the camera stood in one place. False if no floor is seen in enough of them. */
static bool by_room(int begin, int end, struct line_fit *lines)
{
    int *known = room_for(end - begin, sizeof *known), count = 0, asked[MOST_ASKED];
    struct line_fit by[MOST_ASKED], *found = room_for(end - begin, sizeof *found);
    for (int i = begin; i < end; i++) if (!isnan(lines[i].a)) known[count++] = i;
    const int ask = min(count, MOST_ASKED);
    for (int k = 0; k < ask; k++) asked[k] = known[ask > 1 ? (int)((long long)k * (count - 1) / (ask - 1)) : 0], by[k] = lines[asked[k]];    /* evenly over the whole part */
    if (ask >= LEAST_SAY) {
        rounds_agree(asked, ask, by, LEAST_SAY);
        rounds_fit(begin, end - begin, NULL, found);
        for (int i = begin; i < end; i++) if (found[i - begin].spots >= LEAST_ROOM) lines[i] = found[i - begin];
    }
    free(known);
    free(found);
    return ask >= LEAST_SAY;
}

/* A picture that shows no room, such as a black one, gets some line all the same. But all maps show the same room, so their scales are nearly alike. */
static void leave_out_strange(struct line_fit *lines, int first, int count)
{
    double *all = room_for(count, sizeof *all);
    int known = 0;
    for (int i = 0; i < count; i++) if (!isnan(lines[i].a)) all[known++] = lines[i].a;
    const double usual = at_share(all, known, 0.5);
    for (int i = 0; i < count; i++) if (!isnan(lines[i].a) && !(lines[i].a > usual / MOST_UNLIKE && lines[i].a < usual * MOST_UNLIKE)) {
        printf("The map of frame %d shows no room that is known\n", first + i * EACH_FRAME);
        lines[i].a = NAN;
    }
    free(all);
}

static void fill_gaps(struct line_fit *lines, int count)    /* evenly between the frames before and after; off says that such a one was not found */
{
    for (int i = 0; i < count; i++) {
        int before = i - 1, after = i;
        if (!isnan(lines[i].a)) continue;
        while (after < count && isnan(lines[after].a)) after++;
        if (before < 0) lines[i] = lines[after]; else if (after == count) lines[i] = lines[before];
        else {
            const double share = 1.0 / (after - before);     /* those before it are filled already */
            lines[i].a = lines[before].a + share * (lines[after].a - lines[before].a);
            lines[i].b = lines[before].b + share * (lines[after].b - lines[before].b);
        }
        lines[i].off = 1;
    }
}

/* ---- What it says ---- */

static void say_steadiness(const char *when, const struct line_fit *lines, int count)
{
    float *moved = room_for(count, sizeof *moved);
    double *all = room_for(count, sizeof *all), *off = room_for(count, sizeof *off);
    int there = 0, known = 0;
    rounds_apart(lines, moved);
    for (int i = 0; i + 1 < count; i++) if (!isnan(moved[i])) all[there++] = 100 * moved[i];
    for (int i = 0; i < count; i++) if (!isnan(lines[i].a)) off[known++] = 100 * lines[i].off;
    const double middle = at_share(all, there, 0.5), high = at_share(all, there, 0.99), off_middle = at_share(off, known, 0.5);
    printf("%s: from map to map the room moves by %.2f %% in the median, by %.2f %% in one of a hundred; it is off by %.2f %% in the median\n", when, middle, high, off_middle);
    fflush(stdout);
    free(moved);
    free(all);
    free(off);
}

static bool write_scale(const wchar_t *path, int first, int count, const struct line_fit *lines, char *why)
{
    int64_t *frames = room_for(count, sizeof *frames);
    double *a = room_for(count, sizeof *a), *b = room_for(count, sizeof *b), *off = room_for(count, sizeof *off);
    for (int i = 0; i < count; i++) frames[i] = first + (int64_t)i * EACH_FRAME, a[i] = lines[i].a, b[i] = lines[i].b, off[i] = lines[i].off;
    const struct npz_row rows[] = { { "frames", "<i8", frames, 8 }, { "a", "<f8", a, 8 }, { "b", "<f8", b, 8 }, { "off", "<f8", off, 8 } };
    const bool right = npz_keep(path, rows, _countof(rows), count, why);
    free(frames);
    free(a);
    free(b);
    free(off);
    return right;
}

/* ---- All of it ---- */

static bool find_lines(const struct floor_seen *f, int first, int count, struct line_fit *lines, char *why)
{
    int parts[MOST_PARTS + 1] = { 0 }, part_count = 0;       /* where each begins, by the number of the map */
    const int end = first + count * EACH_FRAME;
    for (int at = first; at < end && part_count < MOST_PARTS; ) {
        at = floor_next_slip(f, at, end);
        parts[++part_count] = at == end ? count : (at - first + EACH_FRAME - 1) / EACH_FRAME;
        if (at < end) printf("The camera slipped before frame %d: what is before and after is tied apart\n", first + parts[part_count] * EACH_FRAME);
    }
    if (parts[part_count] != count) return refuse(why, "the camera slips more than %d times, so nothing stands still that ties the maps together.", MOST_PARTS - 1);
    by_floor(f, first, count, lines);
    say_steadiness("By the floor", lines, count);
    for (int turn = 0; turn < TURNS; turn++) for (int p = 0; p < part_count; p++)
        if (!by_room(parts[p], parts[p + 1], lines)) return refuse(why, "from frame %d to %d the floor is seen in fewer than %d maps, so nobody knows how large anything is.", first + parts[p] * EACH_FRAME, first + parts[p + 1] * EACH_FRAME - 1, LEAST_SAY);
    leave_out_strange(lines, first, count);
    fill_gaps(lines, count);
    say_steadiness("By all of the room", lines, count);
    return true;
}

bool scale_maps(const struct scaled_from *from, char why[REASON_ROOM])
{
    const int count = (from->last - from->first) / EACH_FRAME + 1;
    struct floor_seen f;
    if (!floor_open(from->camera, from->room, from->studio_larger, &f, why)) return false;
    float (*seen)[SPOTS] = room_for(count, sizeof *seen);
    struct line_fit *lines = room_for(count, sizeof *lines);
    bool right = read_all(from, count, seen, why);
    if (right) {
        rounds_begin(seen[0], count, SPOTS);
        right = find_lines(&f, from->first, count, lines, why);
        rounds_end();
    }
    right = right && write_scale(from->into, from->first, count, lines, why);
    if (right) printf("%d maps are on one scale: %ls\n", count, from->into);
    free(seen);
    free(lines);
    floor_free(&f);
    return right;
}
