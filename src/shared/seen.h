/* seen.h: what the AI models saw of one dancer in a stretch of the rehearsal video, from either kind of reading: a .reading, or an earlier one.
 * In:     a .reading; or the files of joints of an earlier reading, one for each way she was read, and the outlines by which that was done
 * Out:    her joints, picture by picture; whether she is hidden; and how her feet go in the picture itself; or why it cannot be used
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "form.h"
#include "reason.h"
#include "studio.h"
#include <stdbool.h>

enum { WAYS_SEEN = 3 };                       /* as filmed, mirrored, and with more of the picture round her. Of an earlier reading only the first is always there */

struct seen_way { double (*places)[3], (*turns)[4], (*points)[3]; };    /* picture by picture, joint by joint; NULL if she was not read that way. What was mirrored is turned back */
struct seen {
    double begins;                            /* s of the song; the first picture */
    int pictures, joints;
    char (*names)[NAME_ROOM];
    struct seen_way ways[WAYS_SEEN], one;     /* one: those made one, without points. Metres as the camera sees them, x right, y down, z away; turns x, y, z, w; points in pixels, x, y, and how sure, about 0 to 1 */
    bool *hidden;                             /* behind another, or not found: what was read there is a guess */
};

bool seen_open(const wchar_t *path, const char *dancer, struct seen *seen, char why[REASON_ROOM]);    /* dancer: whose reading it has to be */

/* What src/1_read made, as a line "reading" names it: its outlines tell the one kind from the other. begins: when the line says that the first picture is, s of the song. */
bool seen_is_of_read(const wchar_t *outlines);
bool seen_open_of_read(const wchar_t *folder, const char *dancer, double begins, struct seen *seen, char why[REASON_ROOM]);

/* The outlines of a stretch of an earlier reading. dancers: of how many there are any. */
struct seen_outlines { int pictures, dancers; double *areas; };          /* picture by picture, dancer by dancer: how many dots are hers */
bool seen_outlines_open(const wchar_t *path, struct seen_outlines *outlines, char why[REASON_ROOM]);
void seen_outlines_free(struct seen_outlines *outlines);

/* outline: which of them is hers, from 1 on. begins: when its first picture is, s of the song: the files do not say it, but the line "reading" does.
 * with_turns: whether anybody asks how the joints are turned. */
bool seen_open_earlier(const wchar_t *folder, const char *name, double begins, const struct seen_outlines *outlines, int outline, const struct studio *studio, bool with_turns,
                       struct seen *seen, char why[REASON_ROOM]);
void seen_free(struct seen *seen);

int seen_joint(const struct seen *seen, const char *name);              /* -1 if there is none */

/* Where a foot stands the picture is surer than the joints, as the studio's camera hardly moves within a stand. */
bool seen_has_feet(const struct seen *seen, char why[REASON_ROOM]);      /* whether the joints are there that the next two ask for */
void seen_ball(const struct seen *seen, int side, double *x, double *y);                             /* where the ball of a foot is in the picture, in pixels, evened out */
void seen_speed(const struct seen *seen, const struct studio *studio, const double *x, const double *y, double *speed);    /* how fast that goes, in m/s at her distance */
