/* floor.c: works out how far away the floor of the studio is in a picture of the video, as the camera is known.
 * In:     the camera's file and how it moved, and where the walls stand
 * Out:    at each spot of the picture the logarithm of the distance; and between which frames the camera slipped
 * Test:   tests/1_maps/test_scale.c */
#include "floor.h"
#include <math.h>

/* From one line of camera-moves.txt to the next, m. The camera of the rehearsal trembles by up to 4 cm between two lines, and slipped by more than 6 at once. */
static const double SLIPS = 0.05;

bool floor_open(const wchar_t *camera, const wchar_t *room, double larger, struct floor_seen *f, char why[REASON_ROOM])
{
    *f = (struct floor_seen){ .larger = larger };
    return room_open(camera, room, &f->room, why) && camera_moves_open(camera, &f->moves, why);
}
void floor_free(struct floor_seen *f) { camera_moves_free(&f->moves); }

/* The room as the camera has it at that moment: it stands where it did, but the camera has gone. */
static struct room room_from(const struct floor_seen *f, int frame)
{
    struct room r = f->room;
    const struct view v = camera_view(&f->moves, &f->room.studio, frame);
    r.studio = v.studio;
    for (int i = 0; i < r.edge_count; i++) r.edges[i][0] -= v.at.x, r.edges[i][1] -= v.at.z;
    r.has_mirror = false;                                    /* its foot counts as floor: what lies on it is too little to matter, and the plane of the floor goes on in the mirror */
    return r;
}

void floor_targets(const struct floor_seen *f, int frame, float to[SPOTS])
{
    const struct room r = room_from(f, frame);
    for (int j = 0; j < SPOTS_HIGH; j++) for (int i = 0; i < SPOTS_WIDE; i++) {
        int surface;
        const double away = room_away(&r, i * SPOT + SPOT / 2, j * SPOT + SPOT / 2, &surface);
        to[j * SPOTS_WIDE + i] = away > 0 && surface == FLOOR ? (float)log(away * f->larger) : NAN;
    }
}

int floor_next_slip(const struct floor_seen *f, int from, int until)
{
    for (int i = 1; i < f->moves.count; i++) {
        const struct camera_line *a = &f->moves.lines[i - 1], *b = &f->moves.lines[i];
        const int at = (a->frame + b->frame + 1) / 2;        /* somewhere between both */
        if (at > from && at < until && long_is(minus(b->at, a->at)) > SLIPS) return at;
    }
    return until;
}
