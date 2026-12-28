/* reading.h: what the AI models read of one dancer in one stretch of the rehearsal video, made ready for the checks.
 * In:     the files of joints, each dancer read once or three ways, the outlines, and the studio's camera
 * Out:    picture by picture: the head, both feet, and whether she is hidden; or why it cannot be used
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "body.h"
#include "dance_text.h"
#include "laid.h"

struct foot_seen { double *speed, *x, *z, *ankle; bool *stands; };    /* speed: of the ball in the picture itself, m/s; where the ball is if it is on the floor, m; how high the ankle is, m; whether it is planted */
struct reading {
    bool is_there;                   /* if not, why says what is wrong */
    char why[REASON_ROOM];
    int pictures;
    double *head;                    /* m; how far to the side it is */
    struct foot_seen feet[SIDES];
    bool *hidden;                    /* behind another; what was read there is a guess */
    struct laid laid;                /* all of her on the studio's floor; it may be missing though the rest is there */
};

/* Whether a foot that goes so fast in the picture, m/s, is planted, picture by picture or frame by frame. */
void foot_stands(const double *speed, int count, bool *stands);

/* readings: room for as many as there are dancers. */
/* False if nothing says how the camera moved: then it is taken as still. */
bool readings_open(const struct dance_text *text, const struct reading_text *of, const wchar_t *data, struct reading *readings);
void readings_close(struct reading *readings, int count);
