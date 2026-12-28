/* camera_moves.c: how the camera of the rehearsal video moved, and what was read through it as if it had stood still.
 * In:     the file that src/1_camera writes beside the studio's own; camera_moves.h says how it is laid out
 * Out:    where on the studio's floor a spot of any picture is; a reading as the camera would have seen it if it had never moved
 * Test:   tests/2_carry/test_camera_moves.c */
#include "camera_moves.h"
#include "dance_text.h"
#include "memory.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const wchar_t ENDS_ON[] = L"-moves.txt";    /* instead of .json */
static const double FARTHEST = 100, MOST_TURNED = 45;    /* cm, degrees; a camera that moved further is another one, and its file a wrong one */
static const double SOLE_HIGH = 0.03;              /* m; so high is the ball of a foot in a shoe that stands */
static const double FLOOR_NEAR = 1.3;              /* times as far away as the reading has it: a floor beyond that is not what is seen there */

/* ---- The file ---- */

bool camera_moves_open(const wchar_t *studio_path, struct camera_moves *m, char why[REASON_ROOM])
{
    wchar_t path[2 * 260];
    char line[512];
    const wchar_t *dot = wcsrchr(studio_path, L'.');
    *m = (struct camera_moves){ 0 };
    if (_snwprintf_s(path, _countof(path), _TRUNCATE, L"%.*s%s", dot ? (int)(dot - studio_path) : (int)wcslen(studio_path), studio_path, ENDS_ON) < 0) return refuse(why, "its path is too long.");
    FILE *file = _wfopen(path, L"r");
    if (!file) return errno == ENOENT || refuse(why, "%ls cannot be read.", path);
    bool right = true;
    for (int number = 1; right && fgets(line, sizeof line, file); number++) {
        struct camera_line to;
        double at[3], turned[3];
        if (line[strspn(line, " \t\r\n")] == 0 || line[0] == '#') continue;
        right = sscanf(line, "%d %lf %lf %lf %lf %lf %lf", &to.frame, &at[0], &at[1], &at[2], &turned[0], &turned[1], &turned[2]) == 7
             && (!m->count || to.frame > m->lines[m->count - 1].frame);
        for (int k = 0; right && k < 3; k++) right = fabs(at[k]) <= FARTHEST && fabs(turned[k]) <= MOST_TURNED;
        if (!right) { refuse(why, "%ls: its line %d is no place of the camera later than the one before.", path, number); break; }
        to.at = times(vec_of(at), 0.01);
        to.turned = times(vec_of(turned), 1 / DEGREES);
        m->lines = more_room(m->lines, m->count, sizeof *m->lines);
        m->lines[m->count++] = to;
    }
    fclose(file);
    if (right && !m->count) right = refuse(why, "%ls: it has no place of the camera.", path);
    if (!right) camera_moves_free(m);
    return right;
}

void camera_moves_free(struct camera_moves *m)
{
    free(m->lines);
    *m = (struct camera_moves){ 0 };
}

/* ---- One moment ---- */

static struct vec axis_of(const struct studio *s, int i) { return vec_of(s->turn[i]); }

struct view camera_view(const struct camera_moves *m, const struct studio *still, double frame)
{
    struct view v = { *still, { 0 }, NO_TURN };
    struct vec turned = { 0 };
    if (!m->count) return v;
    int low = 0, high = m->count - 1;
    while (high - low > 1) { int middle = (low + high) / 2; if (m->lines[middle].frame <= frame) low = middle; else high = middle; }
    const struct camera_line *a = &m->lines[low], *b = &m->lines[high];
    double share = b->frame > a->frame ? limit((frame - a->frame) / (b->frame - a->frame), 0, 1) : 0;
    v.at = mix_vecs(a->at, b->at, share);
    turned = mix_vecs(a->turned, b->turned, share);
    v.turned = turn_of(turned);
    v.studio.height += v.at.y;
    for (int i = 0; i < 3; i++) {                              /* where its own axes point to now */
        struct vec was = turn_vec(back(v.turned), (struct vec){ i == 0, i == 1, i == 2 });
        struct vec is = plus(plus(times(axis_of(still, 0), was.x), times(axis_of(still, 1), was.y)), times(axis_of(still, 2), was.z));
        v.studio.turn[i][0] = is.x;
        v.studio.turn[i][1] = is.y;
        v.studio.turn[i][2] = is.z;
    }
    return v;
}

struct vec view_place(const struct view *v, struct vec seen)
{
    const struct studio *s = &v->studio;
    return plus(plus(plus(times(axis_of(s, 0), seen.x), times(axis_of(s, 1), seen.y)), times(axis_of(s, 2), seen.z)), (struct vec){ v->at.x, s->height, v->at.z });
}

void view_floor(const struct view *v, double x, double y, double over_floor, double *floor_x, double *floor_z)
{
    studio_floor(&v->studio, x, y, over_floor, floor_x, floor_z);
    *floor_x += v->at.x;
    *floor_z += v->at.z;
}

/* ---- A reading ---- */

/* From how the camera sees it to how it would if it stood still. */
static struct vec from_still(const struct view *v, const struct studio *still, struct vec seen)
{
    return plus(turn_vec(back(v->turned), seen), (struct vec){ inner(v->at, axis_of(still, 0)), inner(v->at, axis_of(still, 1)), inner(v->at, axis_of(still, 2)) });
}

/* How far away the spot is that is seen there: a toe is by the floor, for the reading knows badly how far away anything is; the rest as it was read. */
static double far_away(const struct view *v, struct vec way, double read, bool is_toe)
{
    double down = -studio_up(&v->studio, (double[]){ way.x, way.y, way.z });
    if (!is_toe || !(down > 0)) return read;
    double floor_is = (v->studio.height - SOLE_HIGH) / down;
    return floor_is < FLOOR_NEAR * read ? floor_is : read;
}

static void way_as_still(const struct seen *s, struct seen_way *w, const struct view *v, const struct studio *still, int p)
{
    const struct studio *is = &v->studio;
    for (int j = 0; j < s->joints; j++) {
        size_t at = (size_t)p * s->joints + j;
        double read = w->places ? w->places[at][2] : 0;
        if (w->points) {
            struct vec way = { (w->points[at][0] - is->middle[0]) / is->focal, (w->points[at][1] - is->middle[1]) / is->focal, 1 };
            struct vec to = from_still(v, still, times(way, far_away(v, way, read, strstr(s->names[j], "Toe") != NULL)));
            w->points[at][0] = still->focal * to.x / to.z + still->middle[0];
            w->points[at][1] = still->focal * to.y / to.z + still->middle[1];
        }
        if (w->places) {
            struct vec to = from_still(v, still, vec_of(w->places[at]));
            w->places[at][0] = to.x;
            w->places[at][1] = to.y;
            w->places[at][2] = to.z;
        }
        if (w->turns) {
            const double *t = w->turns[at];
            struct quat to = both(back(v->turned), (struct quat){ t[0], t[1], t[2], t[3] });
            memcpy(w->turns[at], &to, sizeof to);
        }
    }
}

void seen_as_still(struct seen *s, const struct studio *still, const struct camera_moves *moves)
{
    if (!moves->count) return;
    for (int p = 0; p < s->pictures; p++) {
        struct view v = camera_view(moves, still, s->begins * FRAMES_A_SECOND + p);
        for (int way = 0; way < WAYS_SEEN; way++) way_as_still(s, &s->ways[way], &v, still, p);
        way_as_still(s, &s->one, &v, still, p);
    }
}
