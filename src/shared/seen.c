/* seen.c: what the AI models saw of one dancer in a stretch of the rehearsal video, from either kind of reading: a .reading, or an earlier one.
 * In:     a .reading; or the files of joints of an earlier reading, one for each way she was read, and the outlines by which that was done
 * Out:    her joints, picture by picture; whether she is hidden; and how her feet go in the picture itself; or why it cannot be used
 * Test:   tests/6_check/test_check.c */
#include "seen.h"
#include "bone_name.h"
#include "dance_text.h"
#include "even.h"
#include "memory.h"
#include "npz.h"
#include "reading_file.h"
#include "steady.h"
#include <intrin.h>
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

_Static_assert(WAYS_SEEN == WAYS, "the same ways as in a .reading");
static const wchar_t *const ENDINGS[WAYS] = { L"-joints.npz", L"-mirror-joints.npz", L"-wide-joints.npz" };

static const double LEAST_SEEN = 0.45;             /* of her outline; if there is less than that of the most within a second before and after, she is hidden */
enum { SECOND_AROUND = 2 * FRAMES_A_SECOND + 1, SHAKES = 5 };    /* pictures */
static const double BALL_EVENED = 1.6;             /* pictures; no more than takes the shaking away, or a quick step looks slow */
static const double UP_IN_PICTURE = 1.5;           /* a way up the picture counts more, as the floor is seen at a slant */
enum { HIPS };                                     /* the first of all joints; the others are taken against it */

int seen_joint(const struct seen *s, const char *name)
{
    for (int i = 0; i < s->joints; i++) if (!strcmp(s->names[i], name)) return i;
    return -1;
}

/* ---- Those made one ---- */

/* Where she is as a whole is taken as a way of sight and how far away; the rest against her hips, for a camera sees worst how far away somebody is. */
static void make_one_place(const struct seen *s, int p, double (*places)[3])
{
    double hips[3][WAYS], root[3];
    int count = 0;
    size_t at = (size_t)p * s->joints;
    memset(places, 0, s->joints * sizeof *places);
    for (int way = 0; way < WAYS; way++) {
        if (!s->ways[way].places) continue;
        const double (*of)[3] = s->ways[way].places + at;
        hips[0][count] = of[HIPS][0] / of[HIPS][2];
        hips[1][count] = of[HIPS][1] / of[HIPS][2];
        hips[2][count++] = of[HIPS][2];
        for (int i = 0; i < s->joints; i++) for (int k = 0; k < 3; k++) places[i][k] += of[i][k] - of[HIPS][k];
    }
    for (int k = 0; k < 3; k++) root[k] = middle_of(hips[k], count);
    root[0] *= root[2];
    root[1] *= root[2];
    for (int i = 0; i < s->joints; i++) for (int k = 0; k < 3; k++) places[i][k] = root[k] + places[i][k] / count;
}

static void make_one_turn(const struct seen *s, size_t at, double turn[4])
{
    const double *first = s->ways[AS_FILMED].turns[at];
    double sum[4] = { 0 }, length = 0;
    for (int way = 0; way < WAYS; way++) {
        if (!s->ways[way].turns) continue;
        const double *t = s->ways[way].turns[at];
        double same = first[0] * t[0] + first[1] * t[1] + first[2] * t[2] + first[3] * t[3] < 0 ? -1 : 1;    /* a turn has two quaternions */
        for (int k = 0; k < 4; k++) sum[k] += same * t[k];
    }
    for (int k = 0; k < 4; k++) length += sum[k] * sum[k];
    for (int k = 0; k < 4; k++) turn[k] = sum[k] / sqrt(length);
}

static void make_one(struct seen *s, bool with_turns)
{
    size_t all = (size_t)s->pictures * s->joints;
    s->one.places = room_for(all, sizeof *s->one.places);
    for (int p = 0; p < s->pictures; p++) make_one_place(s, p, s->one.places + (size_t)p * s->joints);
    if (!with_turns) return;
    s->one.turns = room_for(all, sizeof *s->one.turns);
    for (size_t i = 0; i < all; i++) make_one_turn(s, i, s->one.turns[i]);
}

/* ---- A .reading ---- */

static void take_way(const struct seen *s, const struct joints *from, const float (*points)[3], struct seen_way *to)
{
    size_t all = (size_t)s->pictures * s->joints;
    *to = (struct seen_way){ room_for(all, sizeof *to->places), room_for(all, sizeof *to->turns), points ? room_for(all, sizeof *to->points) : NULL };
    for (size_t i = 0; i < all; i++) {
        for (int k = 0; k < 3; k++) to->places[i][k] = from->places[i][k];
        for (int k = 0; k < 4; k++) to->turns[i][k] = from->turns[i][k];
        for (int k = 0; points && k < 3; k++) to->points[i][k] = points[i][k];
    }
}

bool seen_open(const wchar_t *path, const char *dancer, struct seen *s, char why[REASON_ROOM])
{
    struct reading r;
    *s = (struct seen){ 0 };
    if (!reading_open(path, &r, why)) return false;
    if (strncmp(r.head->dancer, dancer, NAME_ROOM)) {
        refuse(why, "it is a reading of %.*s, and not of %s.", NAME_ROOM, r.head->dancer, dancer);
        reading_close(&r);
        return false;
    }
    *s = (struct seen){ .begins = (double)r.head->first / FRAMES_A_SECOND, .pictures = r.head->frames, .joints = r.head->joints };
    s->names = room_for(s->joints, sizeof *s->names);
    memcpy(s->names, r.bones.names, s->joints * sizeof *s->names);
    take_way(s, &r.one, NULL, &s->one);
    for (int way = 0; way < WAYS; way++) take_way(s, &r.ways[way], r.points[way], &s->ways[way]);
    steady_make_one(s);
    s->hidden = room_for(s->pictures, sizeof *s->hidden);
    for (int p = 0; p < s->pictures; p++) s->hidden[p] = (r.doubts[p] & (HIDDEN | NOT_FOUND)) != 0;
    reading_close(&r);
    return true;
}

bool seen_is_of_read(const wchar_t *outlines)
{
    static const wchar_t ENDS[] = L".outlines";
    size_t length = wcslen(outlines), of_it = _countof(ENDS) - 1;
    return length > of_it && !wcscmp(outlines + length - of_it, ENDS);
}

bool seen_open_of_read(const wchar_t *folder, const char *dancer, double begins, struct seen *s, char why[REASON_ROOM])
{
    static const double SAME = 0.5 / FRAMES_A_SECOND;        /* s; half a picture */
    wchar_t path[2 * MAX_PATH], wide[TEXT_ROOM];
    char wrong[REASON_ROOM];
    MultiByteToWideChar(CP_UTF8, 0, dancer, -1, wide, TEXT_ROOM);
    if (_snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s.reading", folder, wide) < 0) return refuse(why, "as the path of a reading of hers is too long");
    if (!seen_open(path, dancer, s, wrong)) return refuse(why, "as %s.reading cannot be used: %s", dancer, wrong);
    if (fabs(s->begins - begins) <= SAME) return true;
    refuse(why, "as %s.reading begins at %.3f s of the song, and by the dance's text at %.3f", dancer, s->begins, begins);
    seen_free(s);
    return false;
}

/* ---- An earlier reading ---- */

static void take_names(const struct array *names, struct seen *s)    /* 4 bytes for each letter */
{
    size_t room = min(names->each / 4, NAME_ROOM - 1);
    s->joints = (int)names->shape[0];
    s->names = room_for(s->joints, sizeof *s->names);
    for (int i = 0; i < s->joints; i++) {
        const uint32_t *letters = (const uint32_t *)(names->bytes + i * names->each);
        for (size_t k = 0; k < room; k++) s->names[i][k] = (char)letters[k];
    }
}

/* In a mirror her left is her right. */
static int on_other_side(const struct seen *s, int joint)
{
    static const char *const SIDES_OF[SIDES] = { "Left", "Right" };
    char other[2 * NAME_ROOM];
    const char *name = s->names[joint];
    for (int side = 0; side < SIDES; side++) {
        size_t length = strlen(SIDES_OF[side]);
        if (strncmp(name, SIDES_OF[side], length)) continue;
        sprintf_s(other, sizeof other, "%s%s", SIDES_OF[1 - side], name + length);
        return seen_joint(s, other);
    }
    return joint;
}

static bool take_joints(const struct npz *z, bool is_mirrored, bool with_turns, double last_column, struct seen *s, struct seen_way *w, char *why)
{
    struct array names = { 0 }, camera = { 0 }, points = { 0 }, turned = { 0 };
    bool right = npz_take(z, "names.npy", "<U", 1, &names, why) && npz_take(z, "camera.npy", "<f4", 3, &camera, why) && npz_take(z, "points.npy", "<f4", 3, &points, why)
              && (!with_turns || npz_take(z, "turned.npy", "<f8", 3, &turned, why));
    if (right && (!names.shape[0] || !camera.shape[0] || camera.shape[1] != names.shape[0] || camera.shape[2] != 3 || memcmp(camera.shape, points.shape, sizeof camera.shape)
                  || (with_turns && (turned.shape[0] != camera.shape[0] || turned.shape[1] != camera.shape[1] || turned.shape[2] != 4))))
        right = refuse(why, "its names, places and points do not go together.");
    if (right && !s->names) { take_names(&names, s); s->pictures = (int)camera.shape[0]; }
    if (right && (camera.shape[0] != (size_t)s->pictures || names.shape[0] != (size_t)s->joints)) right = refuse(why, "it has not as many pictures and joints as the first reading.");
    if (right) {
        size_t all = (size_t)s->pictures * s->joints;
        const float *place = (const float *)camera.bytes, *point = (const float *)points.bytes;
        const double *turn = (const double *)turned.bytes;
        *w = (struct seen_way){ room_for(all, sizeof *w->places), with_turns ? room_for(all, sizeof *w->turns) : NULL, room_for(all, sizeof *w->points) };
        for (int i = 0; right && i < s->joints; i++) {
            int from = is_mirrored ? on_other_side(s, i) : i;
            if (from < 0) { right = refuse(why, "joint \"%s\" has none on the other side.", s->names[i]); break; }
            for (int p = 0; p < s->pictures; p++) {
                size_t to = (size_t)p * s->joints + i, of = (size_t)p * s->joints + from;
                for (int k = 0; k < 3; k++) w->places[to][k] = k == 0 && is_mirrored ? -place[3 * of] : place[3 * of + k];
                w->points[to][0] = is_mirrored ? last_column - point[3 * of] : point[3 * of];
                w->points[to][1] = point[3 * of + 1];
                w->points[to][2] = point[3 * of + 2];
                for (int k = 0; with_turns && k < 4; k++) w->turns[to][k] = is_mirrored && (k == 1 || k == 2) ? -turn[4 * of + k] : turn[4 * of + k];
            }
        }
    }
    array_free(&names);
    array_free(&camera);
    array_free(&points);
    array_free(&turned);
    return right;
}

static bool open_way(const wchar_t *folder, const char *name, int way, bool with_turns, double last_column, struct seen *s, char *why)
{
    wchar_t path[2 * MAX_PATH], wide[TEXT_ROOM];
    struct npz z;
    char wrong[REASON_ROOM];
    MultiByteToWideChar(CP_UTF8, 0, name, -1, wide, TEXT_ROOM);
    if (_snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s%s", folder, wide, ENDINGS[way]) < 0) return refuse(why, "as the path of a reading of hers is too long");
    if (way != AS_FILMED && GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES) return true;    /* she was read only once */
    bool right = npz_open(path, &z, wrong) && take_joints(&z, way == MIRRORED, with_turns, last_column, s, &s->ways[way], wrong);
    if (!right) refuse(why, "as %s%ls cannot be used: %s", name, ENDINGS[way], wrong);
    npz_close(&z);
    return right;
}

/* outlines: pictures, dancers, rows, and bytes of eight dots each. */
bool seen_outlines_open(const wchar_t *path, struct seen_outlines *o, char why[REASON_ROOM])
{
    struct npz z = { 0 };
    struct array masks = { 0 };
    *o = (struct seen_outlines){ 0 };
    bool right = npz_open(path, &z, why) && npz_take(&z, "masks.npy", "|u1", 4, &masks, why);
    if (right) {
        size_t size = masks.shape[2] * masks.shape[3];
        *o = (struct seen_outlines){ (int)masks.shape[0], (int)masks.shape[1], room_for(masks.shape[0] * masks.shape[1], sizeof *o->areas) };
        for (size_t n = 0; n < masks.shape[0] * masks.shape[1]; n++) {
            const uint8_t *at = masks.bytes + n * size;
            size_t i = 0;
            long long count = 0;
            for (uint64_t eight; i + sizeof eight <= size; i += sizeof eight) { memcpy(&eight, at + i, sizeof eight); count += __popcnt64(eight); }
            for (; i < size; i++) count += __popcnt(at[i]);
            o->areas[n] = (double)count;
        }
    }
    array_free(&masks);
    npz_close(&z);
    return right;
}

void seen_outlines_free(struct seen_outlines *o)
{
    free(o->areas);
    *o = (struct seen_outlines){ 0 };
}

/* A picture in which hardly anything of her outline is left. */
static void take_hidden(const struct seen_outlines *o, int which, struct seen *s)
{
    double *dots = room_for(s->pictures, sizeof *dots), *even = room_for(s->pictures, sizeof *even), *most = room_for(s->pictures, sizeof *most);
    s->hidden = room_for(s->pictures, sizeof *s->hidden);
    for (int p = 0; p < s->pictures; p++) dots[p] = o->areas[p * o->dancers + which];
    even_shakes(dots, s->pictures, SHAKES, even);
    largest_near(even, s->pictures, SECOND_AROUND, most);
    for (int p = 0; p < s->pictures; p++) s->hidden[p] = even[p] < LEAST_SEEN * most[p] || !(most[p] > 0);
    free(dots);
    free(even);
    free(most);
}

bool seen_open_earlier(const wchar_t *folder, const char *name, double begins, const struct seen_outlines *o, int outline, const struct studio *studio, bool with_turns,
                       struct seen *s, char why[REASON_ROOM])
{
    bool right = true;
    *s = (struct seen){ .begins = begins };
    for (int way = 0; way < WAYS && right; way++) right = open_way(folder, name, way, with_turns, studio->size[0] - 1, s, why);
    if (right && !outline) right = refuse(why, "as the dance's text has no line \"outline\" for her");
    if (right && (outline > o->dancers || o->pictures != s->pictures)) right = refuse(why, "as the outlines are not of these pictures and dancers");
    if (right) {
        make_one(s, with_turns);
        take_hidden(o, outline - 1, s);
    } else seen_free(s);
    return right;
}

static void free_way(struct seen_way *w)
{
    free(w->places);
    free(w->turns);
    free(w->points);
}

void seen_free(struct seen *s)
{
    for (int way = 0; way < WAYS; way++) free_way(&s->ways[way]);
    free_way(&s->one);
    free(s->names);
    free(s->hidden);
    *s = (struct seen){ 0 };
}

/* ---- Her feet in the picture ---- */

static const char *const BALL_BETWEEN[SIDES][2] = { { "LeftToeBase", "LeftToeEnd" }, { "RightToeBase", "RightToeEnd" } };    /* the middle of the toes and their tips */

bool seen_has_feet(const struct seen *s, char why[REASON_ROOM])
{
    for (int side = 0; side < SIDES; side++) for (int i = 0; i < 2; i++)
        if (seen_joint(s, BALL_BETWEEN[side][i]) < 0) return refuse(why, "it has no joint \"%s\".", BALL_BETWEEN[side][i]);
    return true;
}

void seen_ball(const struct seen *s, int side, double *x, double *y)
{
    double *raw = room_for(s->pictures, sizeof *raw), *even = room_for(s->pictures, sizeof *even), *const to[2] = { x, y };
    int first = seen_joint(s, BALL_BETWEEN[side][0]), second = seen_joint(s, BALL_BETWEEN[side][1]);
    for (int axis = 0; axis < 2; axis++) {
        for (int p = 0; p < s->pictures; p++) {
            double those[WAYS];
            int count = 0;
            size_t at = (size_t)p * s->joints;
            for (int way = 0; way < WAYS; way++) if (s->ways[way].points) those[count++] = (s->ways[way].points[at + first][axis] + s->ways[way].points[at + second][axis]) / 2;
            raw[p] = middle_of(those, count);
        }
        even_shakes(raw, s->pictures, SHAKES, even);
        even_softly(even, s->pictures, BALL_EVENED, to[axis]);
    }
    free(raw);
    free(even);
}

static double faster(const double *row, int count, int i)    /* by how much it grows from picture to picture there */
{
    int before = max(i - 1, 0), after = min(i + 1, count - 1);
    return after > before ? (row[after] - row[before]) / (after - before) : 0;
}

void seen_speed(const struct seen *s, const struct studio *studio, const double *x, const double *y, double *speed)
{
    for (int p = 0; p < s->pictures; p++) {
        double pixel = s->ways[AS_FILMED].places[(size_t)p * s->joints + HIPS][2] / studio->focal;    /* m, at her distance */
        speed[p] = hypot(faster(x, s->pictures, p) * pixel * FRAMES_A_SECOND, faster(y, s->pictures, p) * pixel * FRAMES_A_SECOND * UP_IN_PICTURE);
    }
}
