/* reading.c: takes what the AI models read of the dancers in one stretch of the rehearsal video, and makes it ready for the checks.
 * In:     the files of joints, each dancer read once or three ways, the outlines, and the studio's camera
 * Out:    picture by picture: the head, both feet, and whether she is hidden; or why it cannot be used
 * Test:   tests/6_check/test_check.c */
#include "reading.h"
#include "even.h"
#include "memory.h"
#include "seen.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const double BALL_OVER_FLOOR = 0.03;        /* m; so high is the ball of a foot in a shoe that stands */
enum { ANKLE_SHAKES = 7 };                         /* pictures; an ankle shakes more than the ball does in the picture */
static const double SPOT_EVENED = 2, ANKLE_EVENED = 2;    /* pictures; no more than takes the shaking away, or a quick step looks slow */

static const char SKULL[] = "Head";
static const char *const ANKLES[SIDES] = { "LeftFoot", "RightFoot" };

/* m/s, in the picture: a dancer's foot is planted once it is slower than the first, until it is faster than the second. There are two, as one whose
 * speed shakes about a single number would stand and go by turns. */
static const double STANDS_BELOW = 0.26, STANDS_UNTIL = 0.48;
enum { SHORTEST_STAND = FRAMES_A_SECOND / 10 };    /* frames; a foot that turns round in the air is slow for less */

void foot_stands(const double *speed, int count, bool *stands)
{
    bool now = false, *slow = room_for(count, sizeof *slow);
    for (int i = 0; i < count; i++) {
        slow[i] = now = speed[i] < (now ? STANDS_UNTIL : STANDS_BELOW);
        stands[i] = false;
    }
    for (struct run r = { 0 }; next_run(slow, count, &r);) if (r.after - r.first >= SHORTEST_STAND) for (int i = r.first; i < r.after; i++) stands[i] = true;
    free(slow);
}

/* On the floor, the line of sight tells surer than the joints where a foot is. */
static void take_foot(const struct seen *seen, const struct studio *studio, int side, struct foot_seen *foot)
{
    int pictures = seen->pictures;
    double *x = room_for(pictures, sizeof *x), *y = room_for(pictures, sizeof *y), *raw_x = room_for(pictures, sizeof *raw_x), *raw_z = room_for(pictures, sizeof *raw_z);
    *foot = (struct foot_seen){ room_for(pictures, sizeof *x), room_for(pictures, sizeof *x), room_for(pictures, sizeof *x), room_for(pictures, sizeof *x), room_for(pictures, sizeof(bool)) };
    seen_ball(seen, side, x, y);
    seen_speed(seen, studio, x, y, foot->speed);
    foot_stands(foot->speed, pictures, foot->stands);
    for (int p = 0; p < pictures; p++) studio_floor(studio, x[p], y[p], BALL_OVER_FLOOR, &raw_x[p], &raw_z[p]);
    even_softly(raw_x, pictures, SPOT_EVENED, foot->x);
    even_softly(raw_z, pictures, SPOT_EVENED, foot->z);
    free(x);
    free(y);
    free(raw_x);
    free(raw_z);
}

static void take_dancer(const struct seen *seen, const struct studio *studio, struct reading *r)
{
    int pictures = r->pictures = seen->pictures, skull = seen_joint(seen, SKULL);
    double *aside = room_for(pictures, sizeof *aside), *away = room_for(pictures, sizeof *away), *ankles[SIDES], *even = room_for(pictures, sizeof *even);
    for (int side = 0; side < SIDES; side++) {
        int ankle = seen_joint(seen, ANKLES[side]);
        take_foot(seen, studio, side, &r->feet[side]);
        ankles[side] = room_for(pictures, sizeof *ankles[side]);
        for (int p = 0; p < pictures; p++) ankles[side][p] = studio_up(studio, seen->one.places[(size_t)p * seen->joints + ankle]);
    }
    r->head = room_for(pictures, sizeof *r->head);
    for (int p = 0; p < pictures; p++) {
        const double *at = seen->one.places[(size_t)p * seen->joints + skull];
        aside[p] = at[0] / at[2];
        away[p] = at[2];
    }
    double how_far = middle_of(away, pictures);    /* one for all: how far away she seems shakes */
    for (int p = 0; p < pictures; p++) r->head[p] = aside[p] * how_far;
    for (int side = 0; side < SIDES; side++) {
        even_shakes(ankles[side], pictures, ANKLE_SHAKES, even);
        even_softly(even, pictures, ANKLE_EVENED, r->feet[side].ankle);
        free(ankles[side]);
    }
    free(aside);
    free(away);
    free(even);
}

static bool open_dancer(const wchar_t *folder, const struct reading_text *of, const struct dancer_text *who, const struct studio *studio, const struct camera_moves *moves, const struct seen_outlines *outlines, struct reading *r)
{
    struct seen seen;
    char wrong[REASON_ROOM];
    if (!(seen_is_of_read(of->outlines) ? seen_open_of_read(folder, who->name, of->begins, &seen, r->why)
                                        : seen_open_earlier(folder, who->name, of->begins, outlines, who->outline, studio, false, &seen, r->why))) return false;
    bool right = seen_has_feet(&seen, wrong) || refuse(r->why, "as the reading of %s cannot be used: %s", who->name, wrong);
    for (int i = -1; right && i < SIDES; i++) {
        const char *joint = i < 0 ? SKULL : ANKLES[i];
        if (seen_joint(&seen, joint) < 0) right = refuse(r->why, "as the reading of %s has no joint \"%s\"", who->name, joint);
    }
    if (right) {
        seen_as_still(&seen, studio, moves);
        take_dancer(&seen, studio, r);
        laid_take(&seen, studio, moves, (double *[]){ r->feet[LEFT].x, r->feet[RIGHT].x }, (double *[]){ r->feet[LEFT].z, r->feet[RIGHT].z }, (bool *[]){ r->feet[LEFT].stands, r->feet[RIGHT].stands }, &r->laid);
        r->hidden = seen.hidden;
        seen.hidden = NULL;    /* it goes on in r */
    }
    seen_free(&seen);
    return right;
}

/* What all dancers need: the camera and how it moved, and of an earlier reading the outlines; a newer one says itself where she is hidden. */
static bool open_common(const struct dance_text *text, const struct reading_text *of, const wchar_t *data, struct studio *studio, struct camera_moves *moves, struct seen_outlines *outlines, char *why)
{
    wchar_t path[2 * MAX_PATH];
    char wrong[REASON_ROOM];
    if (!text->studio[0]) return refuse(why, "as the dance's text has no line \"studio\"");
    _snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s", data, text->studio);
    if (!studio_open(path, studio, wrong)) return refuse(why, "as %ls cannot be used: %s", text->studio, wrong);
    if (!camera_moves_open(path, moves, wrong)) return refuse(why, "as how the camera moved cannot be used: %s", wrong);
    if (seen_is_of_read(of->outlines)) return true;
    _snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s/%s", data, of->folder, of->outlines);
    if (!seen_outlines_open(path, outlines, wrong)) return refuse(why, "as %ls/%ls cannot be used: %s", of->folder, of->outlines, wrong);
    return true;
}

bool readings_open(const struct dance_text *text, const struct reading_text *of, const wchar_t *data, struct reading *readings)
{
    struct studio studio;
    struct camera_moves moves = { 0 };
    struct seen_outlines outlines = { 0 };
    char why[REASON_ROOM];
    wchar_t folder[2 * MAX_PATH];
    bool right = open_common(text, of, data, &studio, &moves, &outlines, why);
    _snwprintf_s(folder, _countof(folder), _TRUNCATE, L"%s/%s", data, of->folder);
    for (int i = 0; i < text->dancer_count; i++) {
        readings[i] = (struct reading){ 0 };
        if (right) readings[i].is_there = open_dancer(folder, of, &text->dancers[i], &studio, &moves, &outlines, &readings[i]);
        else strcpy_s(readings[i].why, REASON_ROOM, why);
    }
    bool says_moves = !right || moves.count;    /* if they cannot be used at all, that is told instead */
    camera_moves_free(&moves);
    seen_outlines_free(&outlines);
    return says_moves;
}

void readings_close(struct reading *readings, int count)
{
    for (int i = 0; i < count; i++) {
        struct reading *r = &readings[i];
        for (int side = 0; side < SIDES; side++) { free(r->feet[side].speed); free(r->feet[side].x); free(r->feet[side].z); free(r->feet[side].ankle); free(r->feet[side].stands); }
        laid_free(&r->laid);
        free(r->head);
        free(r->hidden);
        *r = (struct reading){ 0 };
    }
}
