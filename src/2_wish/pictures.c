/* pictures.c: makes one sheet of pictures of the frames that are worked on.
 * In:     the dance as it now is, the rehearsal video and its camera
 * Out:    a .png: of each frame the dancer in the video, ours seen by the same camera, and ours from another side, as large as each other
 * Test:   tests/2_wish/test_pictures.c
 *
 * The camera goes along sideways with our dancer and not with the one in the video, so that somebody who stands elsewhere is seen to do so. The stage is larger than the studio's floor, and ours are not: seen by the
 * studio's camera each is enlarged by as much where she stands, so that she is as tall as the dancer whose steps she takes. */
#include "pictures.h"
#include "camera_moves.h"
#include "canvas.h"
#include "card.h"
#include "drawn.h"
#include "filmed.h"
#include "memory.h"
#include "view.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { SHEET_WIDE = 2000, SHEET_HIGH = 2000, LABEL = 18, HEADLINE = 26, GAP = 6, LARGEST = 760 };    /* pixels; at most */
enum { VIEWS = 3, OURS = 2 };                                /* of each frame, and how many of them are ours */
static const double AROUND_HER = 0.27, STANDS_OFF = 7;       /* m: around her joints is so much of her that no joint tells; and how far off she is seen from another side */
static const struct color PAPER = { 24, 26, 30 }, INK = { 235, 235, 235 }, PALE = { 160, 165, 175 };

static const struct { const wchar_t *word; const char *said; struct vec to_her, up; } FROM[SIDES_SEEN] = {    /* left and right as the audience has them */
    { L"front", "the front", { 0, 0, -1 }, { 0, 1, 0 } }, { L"left", "the left", { -1, 0, 0 }, { 0, 1, 0 } }, { L"right", "the right", { 1, 0, 0 }, { 0, 1, 0 } },
    { L"back", "behind", { 0, 0, 1 }, { 0, 1, 0 } }, { L"top", "above", { 0, -1, 0 }, { 0, 0, -1 } },
};

bool pictures_side(const wchar_t *word, enum seen_from *side)
{
    for (int i = 0; i < SIDES_SEEN; i++) if (!wcscmp(word, FROM[i].word)) { *side = i; return true; }
    return false;
}

/* ---- What is asked for ---- */

struct plan { int first, count, each; uint32_t who; };       /* first: of the timeline */

static struct plan plan_of(const struct at_work *w, const struct pictures_asked *a)
{
    struct plan p = { a->of.first, 0, a->each, a->who };
    const int begins = w->first + w->all.begins, from = w->lines.hull.first - begins;
    int last = a->of.last;
    if (p.first == NO_FRAME) for (int f = 0; f < w->frames; f++) if (w->others[f]) { if (p.first == NO_FRAME) p.first = f + begins; last = f + begins; }
    if (p.first == NO_FRAME) return p;
    for (int i = 0; !a->who && i < w->all.text->dancer_count; i++) for (int f = 0; w->lines.others[i] && f <= w->lines.hull.last - w->lines.hull.first; f++)
        if (w->lines.others[i][f] && f + from + begins >= p.first && f + from + begins <= last) p.who |= 1u << i;
    if (!p.who) p.who = (1u << w->all.text->dancer_count) - 1;
    if (!p.each) p.each = max((last - p.first + MOST_FILMED) / MOST_FILMED, 1);
    p.count = min((last - p.first) / p.each + 1, MOST_FILMED);
    return p;
}

/* ---- The cameras ---- */

struct filming { struct studio studio; struct camera_moves moves; bool is_there; };

static bool open_camera(const struct at_work *w, struct filming *of, char *why)
{
    wchar_t path[2 * MOST_PATH];
    if (of->is_there) return true;
    if (!w->all.text->studio[0] || w->all.text->studio_larger <= 0) return refuse(why, "the dance's text does not say where the video's camera stood: it needs the lines \"studio\" and \"studio-floor\".");
    swprintf_s(path, _countof(path), L"%s/%s", w->all.data, w->all.text->studio);
    return of->is_there = studio_open(path, &of->studio, why) && camera_moves_open(path, &of->moves, why);
}

/* The camera of the video as a matrix: from the stage to pixels of the video. */
static void as_filmed(const struct dance_text *t, const struct view *v, sheet_matrix m, float eye[3])
{
    const struct studio *s = &v->studio;
    const double larger = t->studio_larger, from[3] = { t->studio_x / larger - v->at.x, -s->height, t->studio_z / larger - v->at.z }, goes[3] = { -1 / larger, 1 / larger, -1 / larger };
    double seen[3][4] = { 0 };
    for (int j = 0; j < 3; j++) for (int k = 0; k < 3; k++) { seen[j][k] = s->turn[j][k] * goes[k]; seen[j][3] += s->turn[j][k] * from[k]; }
    for (int k = 0; k < 4; k++) {
        m[0][k] = (float)(s->focal * seen[0][k] + s->middle[0] * seen[2][k]);
        m[1][k] = (float)(s->focal * seen[1][k] + s->middle[1] * seen[2][k]);
        m[2][k] = (float)seen[2][k];
    }
    eye[0] = (float)(t->studio_x - larger * v->at.x), eye[1] = (float)(larger * s->height), eye[2] = (float)(t->studio_z - larger * v->at.z);
}
/* One that looks at her from a side; pixels: of a metre where she stands. middle: which pixel of the tile she is in. */
static void from_side(enum seen_from side, struct vec her, double pixels, const double middle[2], sheet_matrix m, float eye[3])
{
    const struct vec to_her = FROM[side].to_her, up = FROM[side].up, right = across(up, to_her), at = plus_times(her, to_her, -STANDS_OFF);
    const struct vec ways[3] = { plus(times(right, pixels * STANDS_OFF), times(to_her, middle[0])), plus(times(up, -pixels * STANDS_OFF), times(to_her, middle[1])), to_her };
    for (int j = 0; j < 3; j++) { m[j][0] = (float)ways[j].x; m[j][1] = (float)ways[j].y; m[j][2] = (float)ways[j].z; m[j][3] = (float)-inner(ways[j], at); }
    eye[0] = (float)at.x, eye[1] = (float)at.y, eye[2] = (float)at.z;
}
static void on_picture(const sheet_matrix m, struct vec v, double at[2], double *away)
{
    double to[3];
    for (int j = 0; j < 3; j++) to[j] = m[j][0] * v.x + m[j][1] * v.y + m[j][2] * v.z + m[j][3];
    at[0] = to[0] / to[2], at[1] = to[1] / to[2], *away = to[2];
}

/* What of the video each frame shows, in its pixels: as much of it for all, and as high up. */
struct cut { double half, top, bottom, *middle, *a_metre; struct vec *her; };    /* her: the middle of the hips of all who are shown, on the stage; a_metre: pixels of one of hers there */

static struct vec bone_at(const struct matrix *places, int bone) { return (struct vec){ places[bone].row[0][3], places[bone].row[1][3], places[bone].row[2][3] }; }

static struct cut cut_of(const struct at_work *w, const struct plan *p, const struct drawn_poses *poses, const sheet_matrix *cameras)
{
    struct cut c = { 0, INFINITY, -INFINITY, room_for(p->count, sizeof *c.middle), room_for(p->count, sizeof *c.a_metre), room_for(p->count, sizeof *c.her) };
    const double larger = w->all.text->studio_larger;
    double low = INFINITY, high = -INFINITY;
    for (int n = 0; n < p->count; n++) {
        double at[2], away;
        int count = 0;
        for (int i = 0; i < w->all.text->dancer_count; i++) if (p->who >> i & 1) { c.her[n] = plus(c.her[n], bone_at(poses[i].places + (size_t)n * w->all.dancers[i].characters[0].bone_count, w->lines.works[i][0].body.s.is[HIPS])); count++; }
        c.her[n] = times(c.her[n], 1.0 / count);
        on_picture(cameras[n], c.her[n], at, &away);
        c.middle[n] = at[0];
        double beside[2], as_away;
        on_picture(cameras[n], plus(c.her[n], (struct vec){ 0, 1, 0 }), beside, &as_away);
        c.a_metre[n] = fabs(at[1] - beside[1]) * larger;
        for (int i = 0; i < w->all.text->dancer_count; i++) for (int j = 0; (p->who >> i & 1) && j < PARTS_OF_BODY; j++) {
            const int bone = w->lines.works[i][0].body.s.is[j];
            if (bone < 0) continue;
            const struct vec v = bone_at(poses[i].places + (size_t)(p->count + n) * w->all.dancers[i].characters[0].bone_count, bone);
            on_picture(cameras[n], v, at, &away);
            const double around = AROUND_HER * c.a_metre[n];
            c.half = fmax(c.half, fabs(at[0] - c.middle[n]) + around);
            c.top = fmin(c.top, at[1] - around);
            c.bottom = fmax(c.bottom, at[1] + around);
            low = fmin(low, v.y / larger), high = fmax(high, v.y / larger);
        }
    }
    for (int n = 0; n < p->count; n++) c.her[n].y = (low + high) / 2;
    return c;
}
/* By how much smaller she has to be from the side than beside the video, so that all who are shown have room there. 1 if they have. */
static double fits_from(const struct at_work *w, const struct plan *p, const struct drawn_poses *poses, const struct cut *c, enum seen_from side, const double middle[2], double by)
{
    double fits = 1;
    for (int n = 0; n < p->count; n++) {
        const double pixels = c->a_metre[n] * by;
        sheet_matrix m;
        float eye[3];
        from_side(side, c->her[n], pixels, middle, m, eye);
        for (int i = 0; i < w->all.text->dancer_count; i++) for (int j = 0; (p->who >> i & 1) && j < PARTS_OF_BODY; j++) {
            const int bone = w->lines.works[i][0].body.s.is[j];
            double at[2], away;
            if (bone < 0) continue;
            on_picture(m, bone_at(poses[i].places + (size_t)n * w->all.dancers[i].characters[0].bone_count, bone), at, &away);
            for (int k = 0; k < 2; k++) fits = fmin(fits, middle[k] / (fabs(at[k] - middle[k]) + AROUND_HER * pixels));
        }
    }
    return fits;
}
static void cut_leave(struct cut *c) { free(c->middle); free(c->a_metre); free(c->her); }

/* ---- The sheet ---- */

struct layout { int wide, high, across, down; };             /* of a tile, pixels; and frames beside and below each other */
static struct layout lay_out(int count, double wide, double high)    /* as large as they fit */
{
    struct layout best = { 0 };
    for (int across = 1; across <= count; across++) {
        const int down = (count + across - 1) / across;
        const double room_wide = (SHEET_WIDE - GAP) / (double)across - GAP, room_high = (SHEET_HIGH - HEADLINE) / (double)down - LABEL - GAP;
        const double by = fmin(fmin(room_wide / VIEWS / wide, room_high / high), LARGEST / high);
        if (by * high > best.high) best = (struct layout){ (int)(by * wide), (int)(by * high), across, down };
    }
    return best;
}

static void put_tile(struct canvas *c, int left, int top, const uint8_t *tile, int wide, int high)
{
    for (int y = 0; y < high; y++) memcpy(c->pixels + ((size_t)(top + y) * c->wide + left) * 4, tile + (size_t)y * wide * 4, (size_t)wide * 4);
}

static bool draw_ours(const struct at_work *w, const struct plan *p, const struct drawn_poses *poses, const struct sheet_tile *tiles, const struct layout *l, const uint8_t **made, char *why)
{
    static struct card_figure *there[MOST_DANCERS];
    struct card_figure *figures[MOST_DANCERS];
    struct sheet_poses of[MOST_DANCERS];
    struct sheet_asked asked = { 0, p->count * 2, p->count * OURS, l->wide, l->high, of, tiles };
    for (int i = 0; i < w->all.text->dancer_count; i++) {
        if (!(p->who >> i & 1)) continue;
        if (!there[i] && !(there[i] = drawn_begin(&w->all.dancers[i].characters[0]))) return refuse(why, "%s", card()->went_wrong());
        of[asked.figures] = (struct sheet_poses){ poses[i].joints, poses[i].shapes };
        figures[asked.figures++] = there[i];
    }
    card_is_asked();
    *made = card()->figures_draw(figures, &asked);
    card_has_answered();
    return *made || refuse(why, "%s", card()->went_wrong());
}

static void headline(const struct at_work *w, const struct plan *p, enum seen_from side, char *to, size_t room)
{
    size_t at = 0;
    for (int i = 0; i < w->all.text->dancer_count; i++) if (p->who >> i & 1) at += sprintf_s(to + at, room - at, "%s%s", at ? ", " : "", w->all.text->dancers[i].name);
    at += sprintf_s(to + at, room - at, ", frames %d to %d", p->first, p->first + (p->count - 1) * p->each);
    if (p->each > 1) at += sprintf_s(to + at, room - at, ", one in %d", p->each);
    sprintf_s(to + at, room - at, ". Of each: the video; ours from its camera; ours from %s. Hair, cloth and arms in clothes are only right in the whole version", FROM[side].said);
}

static void begin_film(const struct at_work *w, const struct plan *p, const struct studio *s)
{
    wchar_t video[2 * MOST_PATH], log[MAX_PATH], folder[MAX_PATH];
    GetTempPathW(MAX_PATH, folder);
    swprintf_s(log, _countof(log), L"%swish-ffmpeg-%lu.log", folder, GetCurrentProcessId());
    swprintf_s(video, _countof(video), L"%s\\%s", w->all.data, w->all.text->video);
    filmed_begin(video, log, p->first, p->count, p->each, (int)s->size[0], (int)s->size[1]);
}

static struct filming filming;

void pictures_begin(const struct at_work *w, const struct pictures_asked *a)
{
    char why[REASON_ROOM];
    if (a->of.first == NO_FRAME || !open_camera(w, &filming, why)) return;
    const struct plan p = plan_of(w, a);
    begin_film(w, &p, &filming.studio);
}

bool pictures_make(const struct at_work *w, const struct pictures_asked *a, char *says, char *why)
{
    const struct plan p = plan_of(w, a);
    if (!p.count) return refuse(why, "nothing goes otherwise, and no frames are named: say --shown <first>-<last>.");
    if (p.first < w->first + w->all.begins || p.first + (p.count - 1) * p.each >= w->first + w->all.begins + w->frames) return refuse(why, "only frames %d to %d can be shown.", w->first + w->all.begins, w->first + w->all.begins + w->frames - 1);
    if (!card()) return refuse(why, "pictures are drawn by the graphics card, and it cannot be asked.");
    if (!open_camera(w, &filming, why)) return false;
    begin_film(w, &p, &filming.studio);
    struct drawn_poses poses[MOST_DANCERS] = { 0 };
    int *frames = room_for(p.count, sizeof *frames);
    sheet_matrix *cameras = room_for(p.count, sizeof *cameras);
    struct sheet_tile *tiles = room_for((size_t)p.count * OURS, sizeof *tiles);
    for (int n = 0; n < p.count; n++) {
        const struct view v = camera_view(&filming.moves, &filming.studio, p.first + n * p.each);
        frames[n] = p.first + n * p.each - w->all.begins;
        as_filmed(w->all.text, &v, cameras[n], tiles[n * OURS].eye);
    }
    for (int i = 0; i < w->all.text->dancer_count; i++) if (p.who >> i & 1) poses[i] = drawn_take(w, i, frames, p.count, w->all.text->studio_larger);
    struct cut cut = cut_of(w, &p, poses, cameras);
    const struct layout l = lay_out(p.count, 2 * cut.half, cut.bottom - cut.top);
    const double by = l.high / (cut.bottom - cut.top), middle[2] = { l.wide / 2.0, l.high / 2.0 };
    const double fits = fits_from(w, &p, poses, &cut, a->side, middle, by);
    for (int n = 0; n < p.count; n++) {
        struct sheet_tile *same = &tiles[n * OURS], *other = same + 1;
        same->pose = p.count + n;    /* as tall as in the studio */
        other->pose = n;
        for (int k = 0; k < 4; k++) {
            same->camera[0][k] = (float)((cameras[n][0][k] - (cut.middle[n] - cut.half) * cameras[n][2][k]) * by);
            same->camera[1][k] = (float)((cameras[n][1][k] - cut.top * cameras[n][2][k]) * by);
            same->camera[2][k] = cameras[n][2][k];
        }
        from_side(a->side, cut.her[n], cut.a_metre[n] * by * fits, middle, other->camera, other->eye);
    }
    const uint8_t *made = NULL;
    bool right = draw_ours(w, &p, poses, tiles, &l, &made, why);
    const struct filmed *film = filmed_wait(right ? why : says);
    if (right && film) {
        struct canvas c;
        const int cell = VIEWS * l.wide + GAP;
        char words[REASON_ROOM];
        int n;
        canvas_open(GAP + l.across * cell, HEADLINE + l.down * (l.high + LABEL + GAP), PAPER, &c);
#pragma omp parallel for schedule(static)
        for (n = 0; n < p.count; n++) {
            const int left = GAP + n % l.across * cell, top = HEADLINE + LABEL + n / l.across * (l.high + LABEL + GAP);
            for (int y = 0; y < l.high; y++) for (int x = 0; x < l.wide; x++)
                filmed_color(film, n, cut.middle[n] - cut.half + (x + 0.5) / by, cut.top + (y + 0.5) / by, 1 / by, c.pixels + ((size_t)(top + y) * c.wide + left + x) * 4);
            for (int k = 0; k < OURS; k++) put_tile(&c, left + (k + 1) * l.wide, top, made + (size_t)(n * OURS + k) * l.wide * l.high * 4, l.wide, l.high);
        }
        headline(w, &p, a->side, words, sizeof words);
        canvas_words(&c, GAP, HEADLINE / 2, 17, FROM_THERE, PALE, words);
        for (n = 0; n < p.count; n++) {
            char number[16];
            sprintf_s(number, sizeof number, "%d", p.first + n * p.each);
            canvas_words(&c, GAP + n % l.across * cell, HEADLINE + LABEL / 2 + n / l.across * (l.high + LABEL + GAP), 16, FROM_THERE, INK, number);
        }
        right = canvas_save(&c, a->path, why);
        sprintf_s(says, REASON_ROOM, "%d frames from %d on, each picture %d by %d", p.count, p.first, l.wide, l.high);
        canvas_close(&c);
    }
    for (int i = 0; i < MOST_DANCERS; i++) if (poses[i].places) drawn_leave(&poses[i]);
    cut_leave(&cut);
    free(frames);
    free(cameras);
    free(tiles);
    return right && film;
}
