/* view.c: takes places from our stage or from the camera into the studio, and from the studio into the picture.
 * In:     the studio's camera, how its floor lies on our stage by the dance's text, and places
 * Out:    places in the studio: m, x to the right of the picture, y up from the floor, z away from the camera; and pixels
 * Test:   tests/6_check/test_place.c */
#include "view.h"

static const double NEAREST = 0.1;    /* m; nothing nearer to the lens can be drawn */

struct vec view_from_camera(const struct studio *s, const double seen[3])
{
    double to[3] = { 0 };
    for (int k = 0; k < 3; k++) for (int j = 0; j < 3; j++) to[k] += seen[j] * s->turn[j][k];
    return (struct vec){ to[0], to[1] + s->height, to[2] };
}

struct vec view_from_stage(const struct dance_text *t, struct vector v)    /* the audience, where the camera is, sees +x at its left */
{
    return (struct vec){ (t->studio_x - v.x) / t->studio_larger, v.y / t->studio_larger, (t->studio_z - v.z) / t->studio_larger };
}

bool view_in_picture(const struct studio *s, struct vec p, double at[2])
{
    const double way[3] = { p.x, p.y - s->height, p.z };
    double seen[3] = { 0 };
    for (int j = 0; j < 3; j++) for (int k = 0; k < 3; k++) seen[j] += way[k] * s->turn[j][k];
    if (seen[2] < NEAREST) return false;
    at[0] = s->focal * seen[0] / seen[2] + s->middle[0];
    at[1] = s->focal * seen[1] / seen[2] + s->middle[1];
    return true;
}

bool view_in_video(const struct view *view, struct vec p, double at[2]) { return view_in_picture(&view->studio, minus(p, (struct vec){ view->at.x, 0, view->at.z }), at); }

double view_faces(struct vec l, struct vec r) { return atan2(-(r.z - l.z), -(r.x - l.x)) * DEGREES; }
