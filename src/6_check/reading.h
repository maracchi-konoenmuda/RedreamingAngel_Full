/* reading.h: what the AI models read of one dancer in one stretch of the rehearsal video, made ready for the checks.
 * In:     the files of joints, each dancer read once or three ways, the outlines, and the studio's camera
 * Out:    picture by picture: the head, both feet, and whether she is hidden; or why it cannot be used
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "body.h"
#include "dance_text.h"

struct foot_seen { double *speed, *x, *z, *ankle; };    /* speed: of the ball in the picture itself, m/s; where the ball is if it is on the floor, m; how high the ankle is, m */
struct reading {
    bool is_there;                   /* if not, why says what is wrong */
    char why[REASON_ROOM];
    int pictures;
    double *head;                    /* m; how far to the side it is */
    struct foot_seen feet[SIDES];
    bool *hidden;                    /* behind another; what was read there is a guess */
};

/* readings: room for as many as there are dancers. */
void readings_open(const struct dance_text *text, const struct reading_text *of, const wchar_t *data, struct reading *readings);
void readings_close(struct reading *readings, int count);
