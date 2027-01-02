/* drawn.hlsli: the drawn look as formulas: what light, matcaps, metal and shine make of what is painted on a character. Both the plain floor and the ray-traced stage go by them.
 * In:     what is painted at a place of hers, which stuff it is and which way it faces; and "to_light", the way to the drawn light, which whoever includes this has said before
 * Out:    its color
 * Test:   tests/5_play/test_hall_look.c
 *
 * The formulas are the game's, as the earlier viewer has them. */
#include "layout.h"
#include "unit.hlsli"

/* Of each part of three on its own, one or the other. The two compilers have two names for it (docs/adr/0014). */
#ifdef __HLSL_VERSION
#define EACH(is, one, other) select(is, one, other)
#else
#define EACH(is, one, other) ((is) ? (one) : (other))
#endif

/* Set by eye in the earlier viewer: in the game these come from the running program, not from a character's files. */
static const float3 LIGHT = float3(1.23, 1.21, 1.23);
static const float LIGHT_EVERYWHERE = 0.04;
static const float3 LINE_TINT = float3(1, 0.92, 1.05);
/* Set by eye there too. */
static const float IN_SHADOW = 0;                  /* where light does not reach her, she is lit as if turned so far away from it: the first shadow */
static const float EDGE_LIGHT = 1.6;               /* how strong it is */
static const float EDGE_LIGHT_WIDTH = 0.004;       /* m */
static const float EDGE_LIGHT_OWN_HUE = 0.35;      /* how far it leans from the light's hue to the stuff's own */

static const float3 BRIGHTNESS = float3(0.29, 0.6, 0.11);    /* how much of it each of red, green and blue makes */

/* ---- From lit to shadowed ---- */

/* How much of a point lies in each step, together 1; or what each step makes of the light. */
struct steps { float lit, turning, edge, half_shadow, shadow; };
struct tints { float3 lit, turning, edge, half_shadow, shadow; };

static const tints USUAL = { { 1, 1, 1 }, { 0.975, 0.965, 0.985 }, { 0.95, 0.93, 0.965 }, { 0.97, 0.96, 1.05 }, { 0.965, 0.94, 1.07 } };
static const tints SKIN = { { 1, 1, 1 }, { 1, 0.96, 0.95 }, { 1, 0.91, 0.89 }, { 1, 0.97, 0.97 }, { 1, 0.97, 0.98 } };
static const tints HAIR = { { 0.955, 1, 0.975 }, { 0.93, 0.99, 0.96 }, { 0.89, 0.96, 0.935 }, { 0.91, 0.985, 0.965 }, { 0.89, 0.985, 0.97 } };

/* Takes the light a little further round, less so where it faces down. */
float further_round(float facing, float3 normal)
{
    return (1 + facing) * saturate(1.5 + normal.y - 0.5 * min(1, 3 * to_light.y)) - 1;
}

/* light: -1 turned away from it, 1 straight at it. The steps meet at a third either way. */
steps steps_of(float light, float softness)
{
    float s = max(softness, 1e-5);
    float3 slow = float3(3 * light + 3, 3 * light + 1 - 1.5 * s, 3 * light - 1 - 4.5 * s) / (2 - 3 * s);
    float out_of_shadow = (light + 1.0 / 3) / s + 0.5;
    float out_of_half = (light - 1.0 / 3) / s + 0.5;
    steps of;
    of.shadow = saturate(1 - slow.x) + saturate(min(1 - out_of_shadow, slow.x));
    of.half_shadow = saturate(min(out_of_shadow, 1 - slow.y)) + saturate(min(1 - out_of_half, slow.y));
    of.edge = saturate(min(2 - out_of_half, out_of_half));
    of.turning = saturate(min(out_of_half - 1, 1 - slow.z));
    of.lit = saturate(slow.z);
    return of;
}

/* From close by, the shadows keep their hue but not all of their darkness. */
float3 from_close(float3 shade, float metres)
{
    float3 hue = saturate(shade / max(dot(shade, 1.0 / 3), 1e-4));
    return lerp(hue, shade, saturate(0.43725 * metres));
}

float3 light_by(steps of, stuff s, bool is_skin, bool is_hair, float metres)
{
    tints t = USUAL;
    if (is_hair) t = HAIR;
    if (is_skin) t = SKIN;
    /* Shadows take no more than full light, however much brighter it is where it falls. */
    float3 full = LIGHT / max(1, max(LIGHT.r, max(LIGHT.g, LIGHT.b)));
    return LIGHT * (t.lit * of.lit + t.turning * of.turning + t.edge * of.edge) +
           full * (from_close(s.half_shadow, metres) * t.half_shadow * of.half_shadow + from_close(s.shadow, metres) * t.shadow * of.shadow);
}

/* Colors grow richer where the light leaves them. */
float3 enriched(float3 color, float facing, float facing_smooth)
{
    float richest = 1.4375 + 0.2875 * dot(color, BRIGHTNESS);
    float even = saturate(1 - 3 * (facing_smooth - facing));
    even = min(1, 2 * even * sqrt(even));
    float share = lerp(saturate(facing), (facing * 0.5 + 0.5) * even, 0.5);
    float3 rich = pow(max(saturate(color), 1e-5), lerp(richest, 1, share));
    return lerp(lerp(color, rich, 0.5), rich, saturate(facing_smooth));
}

/* As dark as the color of what it goes round is rich. */
float3 line_on(float3 color, float lit)
{
    float high = max(color.r, max(color.g, color.b)), low = min(color.r, min(color.g, color.b));
    float richness = (high - low) / max(high, 1e-4);
    return color * (0.8 - 0.2 * (1 + high - richness)) * (0.5 + 0.5 * lit);
}

/* color: of what it goes round, without the material's own tint; of_stuff: the stuff's line_color. */
float3 line_color_at(float3 normal, float3 forward, float3 color, float3 of_stuff, float3 tint)
{
    /* The line is her far side: turned to the camera, it is lit as what it goes round. */
    float3 turned = unit(normal - 2 * dot(normal, forward) * forward);
    float lit = saturate(10 * (dot(turned, to_light) - 0.28));
    return LINE_TINT * of_stuff * tint * line_on(color, lit) * (min(LIGHT, 1) + LIGHT_EVERYWHERE);
}

/* ---- Hair ---- */

float3 enriched_hair(float3 color)
{
    float brightness = dot(color, BRIGHTNESS);
    return pow(max(color, 1e-5), 1 + 0.4 * brightness) * (1.05 - 0.05 * brightness);
}

/* How much of a brow or an eye is seen through the bangs before it: the less the more one looks at her head from its side.
 * covers: the red of their finish; from a little less than all on they let through at least a third. squarely: the cosine between the way her head looks and the way to the eye. */
float through_bangs(float covers, float squarely)
{
    float through = 1 - saturate(covers);
    return min(3.5 * through, max(through, 0.33)) * saturate((squarely - 0.3) / 0.7);
}

/* ---- What shines ---- */

float3 with_matcap(float3 color, float4 matcap, float painted, stuff s)
{
    float3 tinted = matcap.rgb * s.matcap_tint;
    float share = saturate(s.matcap_opacity * matcap.a * painted);
    float3 over = lerp(0.5, saturate((tinted - 0.5) * s.matcap_strength + tinted), share);
    float3 result = EACH(color >= 0.5, 1 - 2 * (1 - color) * (1 - over), 2 * color * over);
    if (s.matcap_blend == MATCAP_MIXED) result = lerp(color, tinted * s.matcap_strength, share);
    if (s.matcap_blend == MATCAP_ADDED) result = color + tinted * share * s.matcap_strength;
    return result;
}

float shine_at(float3 normal, float3 to_eye, float light, float painted, float gloss, stuff s)
{
    float3 halfway = unit(to_light + to_eye);
    float facing = saturate(0.25 + 0.75 * s.reach * dot(normal, to_light));
    float across = max(0.1, pow(saturate(0.25 + 0.75 * s.reach * dot(to_light, halfway)), 2));
    float bright = saturate(dot(normal, halfway) * 0.5 + 0.5) * saturate(light * 1.5 + 0.5);
    float there = saturate((painted - 1 + bright) / max(s.streak_softness, 1e-5));
    float streak = 100 * there * min(1, 0.16666 / across) * facing;
    float rough = (1 - gloss) * (1 - gloss);
    float tight = pow(saturate(0.25 + 0.75 * s.reach * dot(normal, halfway)), 2) * (rough * rough - 1) + 1.00001;
    float spot = saturate(rough * rough / (tight * tight * across * (4 * rough + 2)) - gloss);
    float round_spot = 100 * painted * saturate(10 * s.spot * spot * facing / max(rough, 1e-5));
    return s.streaks ? streak : round_spot;
}

/* From 0 to 1, how much of an edge is seen where she faces away from the eye so far. seen: the cosine. */
float edge_there(float seen, float metres, bool is_skin)
{
    float from = (is_skin ? 0.75 : 0.65) - 0.45 * min(1, metres / 12);
    return smoothstep(from, from + (is_skin ? 0.2 : 0.3), 1 - seen);
}

/* Strongest where the light comes from behind. */
float3 light_along_edges(float3 normal, float3 to_eye, float metres, float3 matt, float3 color, float metal, stuff s, bool is_skin)
{
    float behind = saturate(0.5 - 0.5 * dot(to_eye, to_light));
    behind *= behind;
    float above = saturate(normal.y * 0.5 + 0.5);
    above = smoothstep(0, 1, is_skin ? above : above * above);
    above *= is_skin ? lerp(1, 0.5, pow(above, 5)) : lerp(0.7, 1, pow(above, 5));
    float lit = 0.05 + 0.95 * saturate(dot(normal, to_light));
    float aside = edge_there(dot(to_eye, normal), metres, is_skin);
    float3 hue = normalize(pow(max(saturate(matt), 1e-4), 0.2));
    float3 reflected = lerp(0.1 * hue, lerp(0.04, color, metal), metal);

    /* The stuff's own hue for it: much stronger than it is written down, and as bright as before. */
    float3 sun = is_skin ? s.sun : dot(s.sun, float3(0.3, 0.6, 0.1)).xxx;
    float3 strong = pow(max(sun, 0), 8);
    float3 own = dot(sun, 0.33) / max(dot(strong, 0.7), 0.01) * strong;
    own = lerp(own, LIGHT, pow(behind, 20));
    float3 light = lerp(LIGHT, own, EDGE_LIGHT_OWN_HUE);

    float far = 1 - 0.7 * saturate(0.2 * metres - 1);
    return EDGE_LIGHT * 48 * s.rim * light * reflected * (behind * 0.5 + 0.5) * above * lit * aside * far;
}

/* What is painted stands for the first stuff at 1, and for the last at 0. */
uint stuff_number(float painted) { return uint(max(0, STUFFS - 1 - floor(STUFFS * saturate(painted)))); }

/* ---- Body, clothes and hair, put together ---- */

struct painted { float3 color, bump, made_of, finish; };    /* the last two from 0 to 1 */

/* How far a bump turns the normal, along tangent and across. bumps: how much of them is seen. */
float2 aside_by_bump(float3 bump, float bumps) { return bumps * (bump.xy * 2 - 1.004); }    /* half, as 8 bits have it, is no bump */
/* front: she is looked at from the side that the normal is on. */
float3 turned_by_bump(float2 aside, float3 normal, float3 tangent, float3 across, bool front)
{
    return unit(aside.x * tangent + aside.y * across + sqrt(1 - min(1, dot(aside, aside))) * (front ? 1 : -1) * normal);
}

/* bump: its blue, which takes the light further round or less far. */
float light_there(float facing, float3 normal, float goes_round, float bump) { return lerp(facing, further_round(facing, normal), goes_round) + bump * 2 - 1; }

/* reached: how much of the light nothing stops on its way. */
float light_reaching(float light, float reached) { return lerp(min(light, IN_SHADOW), light, reached); }

/* Where something shines by itself, the finish has that above a fifth, and the matcap below. */
float matcap_there(float finish, uint glows) { return !glows ? finish : finish <= 0.2 ? min(1, 5.1 * finish) : 0; }

float3 glow_there(float finish, uint glows, stuff s) { return glows ? s.glow * max(0, 1.25 * (finish - 0.2)) : 0; }

/* share: of the matcap, if the material says that it is painted. What is painted, under its matcap, richer where the light leaves it. */
float3 color_there(painted p, float4 matcap, uint matcaps_painted, float share, stuff s, bool is_skin, bool is_hair, float facing, float3 smooth_normal)
{
    float3 color = with_matcap(p.color, matcap, matcaps_painted ? share : 1, s);
    if (!is_skin) color = is_hair ? enriched_hair(color) : enriched(color, facing, dot(smooth_normal, to_light));
    return color;
}

float3 matt_part(float3 color, float metal) { return color * 0.96 * (1 - metal); }

/* Times shine_at, and how much of the light reaches there. */
float3 shine_color(float3 color, float metal, float highlights, stuff s, float3 lit) { return highlights * s.highlight * lerp(0.04, color, metal) * lit; }

float3 with_shine(float3 color, float3 matt, float3 lit, float3 shine) { return matt * lit + shine + max(0, shine - 1) + LIGHT_EVERYWHERE * color; }

static const float EDGE_LIGHT_ON_HAIR = 0.2;
