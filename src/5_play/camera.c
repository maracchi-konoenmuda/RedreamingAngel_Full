/* camera.c: turns and moves the free camera.
 * In:     how far the mouse or a key moves it
 * Out:    where its eye is and which way it looks
 * Test:   tests/5_play/test_free_camera.c */
#include "camera.h"
#include "agreed.h"
#include <math.h>

static const float QUARTER = 1.57079633f;           /* 90 degrees */
static const float TURN_PER_PIXEL = 0.005f;         /* a drag over a third of the window turns by some 120 degrees */
static const float CLOSER_PER_NOTCH = 0.9f;     /* seven notches halve the distance */
static const float NEAREST = 0.2f, FARTHEST = 60;   /* m; a hand fills the picture, and the whole stage is small in it */
static const float NEAR_PLANE = 0.05f;              /* m; nearer than the camera ever comes to what it looks at */
static const float TOO_NEAR = 0.1f;                 /* m; what is written at such a place would cover the whole picture */

const float CAMERA_VIEW_DEGREES = 35;               /* narrow, so that bodies are not stretched at the edges */
/* From the audience, at the height of its eyes; all three and the room for their steps are in the picture. */
const struct camera CAMERA_START = { .target = { 0, LOOKED_AT_UP, 0 }, .tilt = AUDIENCE_TILT, .distance = AUDIENCE_DISTANCE };

static float between(float low, float value, float high) { return value < low ? low : value > high ? high : value; }

float camera_half_height(void) { return tanf(CAMERA_VIEW_DEGREES * QUARTER / 180); }

struct camera_view camera_look(const struct camera *c)
{
    /* At exactly 90 degrees the cosine is not quite 0, which would leave the eye beside the target. */
    float level = fabsf(c->tilt) >= QUARTER ? 0 : cosf(c->tilt), rise = sinf(c->tilt);
    float sine = sinf(c->turn), cosine = cosf(c->turn);
    struct camera_view v = {
        .forward = { -sine * level, -rise, -cosine * level },
        .right = { -cosine, 0, sine },
        .up = { -sine * rise, level, -cosine * rise },
    };
    if (c->roll != 0) {
        float along = cosf(c->roll), across = sinf(c->roll);
        for (int i = 0; i < 3; i++) {
            float right = v.right[i], up = v.up[i];
            v.right[i] = right * along + up * across;
            v.up[i] = up * along - right * across;
        }
    }
    for (int i = 0; i < 3; i++) v.eye[i] = c->target[i] - v.forward[i] * c->distance;
    return v;
}

void camera_set(struct camera *c, const float eye[3], const float target[3], float degrees, float roll)
{
    float x = eye[0] - target[0], y = eye[1] - target[1], z = eye[2] - target[2];
    *c = (struct camera){ .target = { target[0], target[1], target[2] }, .turn = atan2f(x, z), .tilt = atan2f(y, sqrtf(x * x + z * z)),
                          .distance = sqrtf(x * x + y * y + z * z), .roll = roll * QUARTER / 90, .narrower = camera_half_height() / tanf(degrees * QUARTER / 180) };
}

static float half_height_of(const struct camera *c) { return camera_half_height() / (c->narrower > 0 ? c->narrower : 1); }    /* of the view, 1 m before the eye */

float camera_degrees(const struct camera *c, struct picture_size p) { return 2 * atanf(half_height_of(c) * (float)p.height / (float)p.view_height) * 90 / QUARTER; }

struct camera_values camera_values(const struct camera *camera, struct picture_size picture)
{
    struct camera_view v = camera_look(camera);
    float share = (float)picture.view_height / (float)picture.height, upwards = share / camera_half_height() * (camera->narrower > 0 ? camera->narrower : 1);
    return (struct camera_values){
        .eye = { v.eye[0], v.eye[1], v.eye[2] }, .across = upwards / ((float)picture.width / (float)picture.height),
        .right = { v.right[0], v.right[1], v.right[2] }, .upwards = upwards,
        .up = { v.up[0], v.up[1], v.up[2] }, .near_plane = camera->nothing_before > 0 ? camera->nothing_before : NEAR_PLANE,
        .forward = { v.forward[0], v.forward[1], v.forward[2] }, .view_share = share,
    };
}

bool camera_sees(const struct camera *camera, const float place[3], struct picture_size picture, struct camera_spot *spot)
{
    struct camera_view v = camera_look(camera);
    float away = 0, right = 0, up = 0;
    for (int k = 0; k < 3; k++) {
        float seen = place[k] - v.eye[k];
        away += seen * v.forward[k]; right += seen * v.right[k]; up += seen * v.up[k];
    }
    if (away < TOO_NEAR) return false;
    float metre = picture.view_height / (2 * half_height_of(camera) * away);
    *spot = (struct camera_spot){ picture.width / 2.0f + right * metre, picture.height / 2.0f - up * metre, metre };
    return spot->x >= 0 && spot->y >= 0 && spot->x <= picture.width && spot->y <= picture.height;
}

void camera_turn(struct camera *c, float pixels_right, float pixels_down)
{
    c->turn = remainderf(c->turn + pixels_right * TURN_PER_PIXEL, 4 * QUARTER);
    c->tilt = between(-QUARTER, c->tilt + pixels_down * TURN_PER_PIXEL, QUARTER);
}

void camera_slide(struct camera *c, float pixels_right, float pixels_down, int view_height)
{
    struct camera_view v = camera_look(c);
    float metres = 2 * half_height_of(c) * c->distance / (float)view_height;    /* of one pixel, at the target */
    for (int i = 0; i < 3; i++) c->target[i] += (v.up[i] * pixels_down - v.right[i] * pixels_right) * metres;
}

void camera_closer(struct camera *c, float notches)
{
    c->distance = between(NEAREST, c->distance * powf(CLOSER_PER_NOTCH, notches), FARTHEST);
}

void camera_go(struct camera *c, float right, float up, float forward)
{
    float sine = sinf(c->turn), cosine = cosf(c->turn);
    c->target[0] += -cosine * right - sine * forward;
    c->target[1] += up;
    c->target[2] += sine * right - cosine * forward;
}
