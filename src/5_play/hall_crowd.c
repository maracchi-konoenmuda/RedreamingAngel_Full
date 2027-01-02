/* hall_crowd.c: moves the crowd to the song's beat: calm, arms and light sticks go from side to side; in the bars that the dance's text names, everyone jumps.
 * In:     who stands where, the dance's text, and the moment of the song
 * Out:    where each body, arm and light stick is at that moment, whatever was before
 * Test:   tests/5_play/test_crowd.c
 *
 * How far everything goes is part of the design that the owner accepted on 29 December 2026. */
#include "hall_crowd.h"

static const float3 SHOULDER = { -0.25f, 1.3f, -0.05f };    /* m, of who hall_people.h describes: the arm turns round it */

/* How far whoever is as keen as anyone moves, calm and in a jump; between the two by how much they jump. */
static const float HOP = 0.025f, HOP_MORE = 0.11f;            /* m, up; and so much more in a jump */
static const float LEAN = 0.05f, LEAN_LESS = 0.5f;            /* radians, to each side; and in a jump this part of it less */
static const float WAVE = 0.42f, WAVE_LESS = 0.7f;            /* the same of the arm */
static const float ARM_OUT = 0.08f;                           /* radians; so far to the right of upright is the middle of its way */
static const float PUMP = 0.34f;                              /* radians; so far down to the right the arm goes in a jump */

/* It comes within half a bar, a quarter before the first of them begins, and goes in the same way. */
static float jumping(const struct dance_text *text, double bar)
{
    double most = 0;
    for (int i = 0; i < text->jump_count; i++) {
        const double in = fmin(fmax((bar - text->jumps[i].first) * 2 + 0.5, 0), 1), out = fmin(fmax((text->jumps[i].last + 1 - bar) * 2 + 0.5, 0), 1);
        most = fmax(most, in * in * (3 - 2 * in) * out * out * (3 - 2 * out));
    }
    return (float)most;
}

struct hall_beat hall_beat_at(const struct dance_text *text, double at)
{
    const double beats = (at - text->first_bar) * text->tempo / 60;
    return (struct hall_beat){ (float)beats, jumping(text, beats / text->beats + 1) };
}

static struct turn to_the_right(float angle) { return turn_about((float3){ 0, 0, 1 }, angle); }

static struct matrix body_at(const struct hall_person *p, float beats, float jumps)
{
    const float hop = fabsf(sinf(HALF_TURN * beats)), side = sinf(HALF_TURN * beats / 2);    /* up once in a beat; to the right and back to the left in four */
    const struct placement moved = { { 0, p->keen * hop * (HOP + HOP_MORE * jumps), 0 }, to_the_right(p->keen * side * LEAN * (1 - LEAN_LESS * jumps)), { 1, 1, 1 } };
    const struct matrix m = matrix_of(&moved);
    return combine(&p->stands, &m);
}

/* As seen from the body. Who jumps pumps the arm once in a beat, down to the right as they come down. */
static struct matrix arm_at(const struct hall_person *p, float beats, float jumps)
{
    const float side = sinf(HALF_TURN * beats / 2), pumps = 0.5f + 0.5f * cosf(WHOLE_TURN * beats);
    const float right = p->aside + p->keen * (side * WAVE * (1 - WAVE_LESS * jumps) + ARM_OUT + PUMP * jumps * pumps);
    const struct placement p_moved = { SHOULDER, to_the_right(right), { 1, 1, 1 } }, back = { { -SHOULDER.x, -SHOULDER.y, -SHOULDER.z }, { .w = 1 }, { 1, 1, 1 } };
    const struct matrix turns = matrix_of(&p_moved), from_shoulder = matrix_of(&back);
    return combine(&turns, &from_shoulder);
}

void hall_crowd_put(const struct hall_list *people, struct hall_beat beat, ID3D12Resource *const shapes[HALL_KINDS], struct gpu_standing *to)
{
    const struct hall_person *p = people->at;
    for (size_t i = 0; i < people->count; i++, p++, to += STAND_FOR_EACH) {
        const float beats = beat.beats - p->late;
        const struct matrix body = body_at(p, beats, beat.jumps), turns = arm_at(p, beats, beat.jumps), arm = combine(&body, &turns);
        to[0] = (struct gpu_standing){ shapes[HALL_BODY], body, HALL_BODY, SEES_SET };
        to[1] = (struct gpu_standing){ shapes[HALL_ARM], arm, HALL_ARM, SEES_SET };
        to[2] = (struct gpu_standing){ shapes[p->kind], arm, (UINT)p->kind, SEES_SET };
    }
}
