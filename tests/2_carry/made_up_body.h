/* made_up_body.h: figures with whole bodies, each bone hanging on another as in the game's: one on whose skeleton a movement is stored, and three dancers.
 * In:     where to write them
 * Out:    her file in the form of the earlier project; the three in both outfits, their dances, and their movements as they are stored
 *
 * In all of them limbs lie along the x of their bones, knees and elbows bend about z, and a flat foot looks along y. The dancers are built like the stored
 * figure, but larger, so that whatever goes right with her goes right with them.
 * They stand on their marks all the time. Only what no reading gives goes on moving: fingers, skirt, hair, a ribbon and a face. */
#pragma once
#include "../0_separate/made_up_earlier.h"
#include <math.h>

#ifndef OWN_FOLDER
#define OWN_FOLDER "carry"                                   /* tests run side by side, so that each has its own */
#endif
#define HERE_NARROW "build\\tests\\" OWN_FOLDER
static const wchar_t HERE[] = L"" HERE_NARROW;
static const double LARGER[THREE] = { 1, 1.1, 1.2 };         /* than the stored figure */
enum { FRAMES = 720 };                                       /* of the dance, 12 s */

struct place { double x, y, z; };
struct turn { double x, y, z, w; };
static struct place by(struct place a, double b) { return (struct place){ a.x * b, a.y * b, a.z * b }; }
static struct place sum(struct place a, struct place b) { return (struct place){ a.x + b.x, a.y + b.y, a.z + b.z }; }
static struct place off(struct place a, struct place b) { return sum(a, by(b, -1)); }
static double times_each(struct place a, struct place b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static double length_of(struct place a) { return sqrt(times_each(a, a)); }
static struct place one_long(struct place a) { return by(a, 1 / length_of(a)); }
static struct place square_to(struct place a, struct place b) { return (struct place){ a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x }; }
static struct turn then(struct turn a, struct turn b)        /* first b */
{
    return (struct turn){ a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y, a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x, a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
                          a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z };
}
static struct turn undone(struct turn a) { return (struct turn){ -a.x, -a.y, -a.z, a.w }; }
static struct place turned_by(struct turn a, struct place p)
{
    struct turn t = then(then(a, (struct turn){ p.x, p.y, p.z, 0 }), undone(a));
    return (struct place){ t.x, t.y, t.z };
}
static struct turn round_about(struct place axis, double degrees)
{
    double half = degrees * 3.14159265358979 / 360;
    struct place v = by(one_long(axis), sin(half));
    return (struct turn){ v.x, v.y, v.z, cos(half) };
}
/* What turns x, y and z to there. They have to be square to each other, and right-handed. */
static struct turn to_axes(struct place x, struct place y, struct place z)
{
    double w = 1 + x.x + y.y + z.z, a = 1 + x.x - y.y - z.z, b = 1 - x.x + y.y - z.z, c = 1 - x.x - y.y + z.z;    /* 4 times each number's square; the largest is surest */
    struct turn t = w >= a && w >= b && w >= c ? (struct turn){ y.z - z.y, z.x - x.z, x.y - y.x, w } : a >= b && a >= c ? (struct turn){ a, x.y + y.x, z.x + x.z, y.z - z.y }
                  : b >= c ? (struct turn){ x.y + y.x, b, y.z + z.y, z.x - x.z } : (struct turn){ z.x + x.z, y.z + z.y, c, x.y - y.x };
    double length = sqrt(t.x * t.x + t.y * t.y + t.z * t.z + t.w * t.w);
    return (struct turn){ t.x / length, t.y / length, t.z / length, t.w / length };
}
static double degrees_between(struct place a, struct place b) { return atan2(length_of(square_to(a, b)), times_each(a, b)) * 180 / 3.14159265358979; }

/* ---- The body ---- */

#ifndef MORE_BONES                                           /* a test may have more hang on them, and settings for it */
#define MORE_BONES                                           /* such as TAIL, TIP, */
#define MORE_BUILT { "", 0, { 0, 0, 0 } }                    /* and for each its name, its parent, where it is, and how it lies */
#endif

enum bone { ROOT, ALL, PELVIS, SPINE, SPINE1, SPINE2, NECK, HEAD, THIGH, CALF, FOOT, TOE, CLAVICLE, UPPER_ARM, FOREARM, HAND, FINGER, KNUCKLE, TWIST, TWIST3, EYE, KNEE_FIX, ELBOW, CHEST, CHEST1, CHEST2, CHEST3, CHEST4,
            OF_LEFT, RIGHT = OF_LEFT - THIGH, SKIRT = OF_LEFT + RIGHT, HAIR, MORE_BONES BONES, RIBBON = BONES, MOONLIT_BONES };
enum lies_as { AS_THE_ROOM, AS_A_LEG, AS_AN_ARM, AS_A_CHEST };           /* how its axes are turned as she is built */
struct as_built { const char *name; int parent; struct place at; enum lies_as lies; };
static const struct as_built MORE[] = { MORE_BUILT };
static const struct as_built BODY[OF_LEFT] = {    /* m; from THIGH on those of the left side, and the right one is its mirror picture */
    [ROOT] = { "Bone_Root", -1, { 0, 0, 0 } }, [ALL] = { "", ROOT, { 0, 0.95, 0 } }, [PELVIS] = { " Pelvis", ALL, { 0, 0.95, 0 } }, [SPINE] = { " Spine", PELVIS, { 0, 1.05, 0 } },
    [SPINE1] = { " Spine1", SPINE, { 0, 1.15, 0 } }, [SPINE2] = { " Spine2", SPINE1, { 0, 1.25, 0 } }, [NECK] = { " Neck", SPINE2, { 0, 1.42, 0 } }, [HEAD] = { " Head", NECK, { 0, 1.5, 0 } },
    [THIGH] = { " L Thigh", PELVIS, { -0.1, 0.9, 0 }, AS_A_LEG }, [CALF] = { " L Calf", THIGH, { -0.1, 0.5, 0 }, AS_A_LEG }, [FOOT] = { " L Foot", CALF, { -0.1, 0.1, 0 }, AS_A_LEG },
    [TOE] = { " L Toe0", FOOT, { -0.1, 0.04, 0.12 }, AS_A_LEG }, [CLAVICLE] = { " L Clavicle", SPINE2, { -0.03, 1.38, 0 } },
    [UPPER_ARM] = { " L UpperArm", CLAVICLE, { -0.16, 1.38, 0 }, AS_AN_ARM }, [FOREARM] = { " L Forearm", UPPER_ARM, { -0.368, 1.224, 0 }, AS_AN_ARM },
    [HAND] = { " L Hand", FOREARM, { -0.56, 1.08, 0 }, AS_AN_ARM }, [FINGER] = { " L Finger2", HAND, { -0.632, 1.026, 0 }, AS_AN_ARM }, [KNUCKLE] = { " L Finger21", FINGER, { -0.664, 1.002, 0 }, AS_AN_ARM },
    [TWIST] = { "Skn_L_ForeArm_Twist02", FOREARM, { -0.432, 1.176, 0 }, AS_AN_ARM }, [TWIST3] = { "Skn_L_ForeArm_Twist03", FOREARM, { -0.496, 1.128, 0 }, AS_AN_ARM },
    [EYE] = { "Skn_L_Eye", HEAD, { -0.03, 1.58, 0.08 } }, [KNEE_FIX] = { "Skn_L_Knee_Fix", THIGH, { -0.1, 0.5, 0.05 }, AS_A_LEG },
    [ELBOW] = { "Skn_L_Elbow", UPPER_ARM, { -0.368, 1.224, 0 }, AS_AN_ARM },
    [CHEST] = { "Skn_L_Chest", SPINE2, { -0.07, 1.3, 0.02 } }, [CHEST1] = { "Skn_L_Chest_Cj_01", CHEST, { -0.07, 1.3, 0.04 }, AS_A_CHEST }, [CHEST2] = { "Skn_L_Chest_Cj_02", CHEST, { -0.07, 1.32, 0.06 }, AS_A_CHEST },
    [CHEST3] = { "Skn_L_Chest_Cj_03", CHEST, { -0.07, 1.28, 0.06 }, AS_A_CHEST }, [CHEST4] = { "Skn_L_Chest_Cj_04", CHEST, { -0.07, 1.3, 0.1 }, AS_A_CHEST },
};

struct built { char name[64]; int parent; struct place at, place; struct turn round, turn; };    /* in the room, and as its parent sees it */
static struct built built[MOONLIT_BONES];

/* " L Foot" of the left is " R Foot" of the right, and Skn_L_Eye is Skn_R_Eye. */
static void on_the_right(char *name) { char *l = strstr(name, " L "); if (!l) l = strstr(name, "_L_"); l[1] = 'R'; }

static void build_body(const char *hips)
{
    for (int b = 0; b < MOONLIT_BONES; b++) {
        struct built *to = &built[b];
        int right = b >= OF_LEFT && b < SKIRT, of = right ? b - RIGHT : b;
        enum lies_as lies = b >= SKIRT ? AS_THE_ROOM : BODY[of].lies;
        if (b > HAIR && b < BONES) {
            const struct as_built *more = &MORE[b - HAIR - 1];
            strcpy_s(to->name, sizeof to->name, more->name);
            to->parent = more->parent;
            to->at = more->at;
            lies = more->lies;
        } else if (b >= SKIRT) {
            strcpy_s(to->name, sizeof to->name, b == SKIRT ? "Ctr_Skirt_01" : b == HAIR ? "Ctr_Hair_01" : "Ctr_Ribbon_01");
            to->parent = b == HAIR ? HEAD : PELVIS;
            to->at = built[to->parent].at;
        } else {
            sprintf_s(to->name, sizeof to->name, "%s%s", BODY[of].name[0] == ' ' || !BODY[of].name[0] ? hips : "", BODY[of].name);
            to->parent = BODY[of].parent + (right && BODY[of].parent >= THIGH ? RIGHT : 0);
            to->at = BODY[of].at;
            if (right) { on_the_right(to->name); to->at.x = -to->at.x; }
        }
        struct place ahead = { 0, 0, 1 }, back_along = { right ? -0.8 : 0.8, 0.6, 0 };
        to->round = lies == AS_THE_ROOM ? (struct turn){ 0, 0, 0, 1 } : lies == AS_A_CHEST ? to_axes(by(ahead, -1), (struct place){ 0, 1, 0 }, (struct place){ 1, 0, 0 }) : lies == AS_A_LEG ? to_axes((struct place){ 0, 1, 0 }, ahead, (struct place){ 1, 0, 0 })
                  : to_axes(back_along, by(ahead, -1), square_to(back_along, by(ahead, -1)));
        const struct built *on = to->parent < 0 ? NULL : &built[to->parent];
        to->place = on ? turned_by(undone(on->round), off(to->at, on->at)) : to->at;
        to->turn = on ? then(undone(on->round), to->round) : to->round;
    }
}

/* ---- What is seen of them ---- */

#ifndef MOST_POINTS
#define MOST_POINTS 16                                       /* of a part; a test may hang larger ones on them, which it fills before the files are written */
#define MORE_PARTS                                           /* such as { "Sleeve", HAND, 0 }, */
#endif
struct hung { const char *name; enum bone bone; int count; struct place at[MOST_POINTS]; int triangles; int (*corners)[3]; };    /* m, in the room, as she is built; no triangles: any will do */
#define SHOE(x) { x - 0.04, 0, 0.2 }, { x + 0.04, 0, 0.2 }, { x - 0.04, 0.06, 0.2 }, { x + 0.04, 0.06, 0.2 }, { x - 0.04, 0, 0.1 }, { x + 0.04, 0, 0.1 }
#define HEEL(x) { x - 0.03, 0, -0.05 }, { x + 0.03, 0, -0.05 }, { x - 0.03, 0.08, -0.05 }, { x + 0.03, 0.08, -0.05 }
static const struct place HER_CHEEK = { -0.06, 1.527, 0.07 }, HER_HIP = { -0.15, 1.06, 0.03 };    /* of the left side */
static struct hung PARTS[] = {
    { "Left toes", TOE, 6, { SHOE(-0.1) } }, { "Left heel", FOOT, 4, { HEEL(-0.1) } }, { "Right toes", TOE + RIGHT, 6, { SHOE(0.1) } }, { "Right heel", FOOT + RIGHT, 4, { HEEL(0.1) } },
    { "Skirt", SKIRT, 5, { { -0.15, 1.06, 0.03 }, { 0.15, 1.06, 0.03 }, { 0, 1.06, 0.1 }, { -0.3, 0.6, 0 }, { 0.3, 0.6, 0 } } },    /* its hem stands out further than her hips */
    { "Face", HEAD, 8, { { -0.06, 1.527, 0.07 }, { 0.06, 1.527, 0.07 }, { 0, 1.46, 0.09 }, { 0, 1.64, 0.09 }, { 0, 1.55, 0.12 }, { -0.08, 1.58, 0 }, { 0.08, 1.58, 0 }, { 0, 1.527, 0.09 } } },
    MORE_PARTS
};
enum { FACE = 5 };
static const double LOWER_IN_MOONLIT = 0.003;                /* m; her soles */
#ifndef SOLES_ASIDE_IN_MOONLIT
#define SOLES_ASIDE_IN_MOONLIT 0                             /* m; a test that needs shoes of another shape there sets it before this file */
#endif
static struct place point_of(const struct hung *part, int i, int moonlit)
{
    struct place p = part->at[i];
    if (moonlit && p.y == 0) { p.y -= LOWER_IN_MOONLIT; p.x += SOLES_ASIDE_IN_MOONLIT; }
    return p;
}

static void put_hung(const struct hung *part, double larger, int moonlit, uint32_t material)
{
    const struct built *bone = &built[part->bone];
    put_words(part->name, 64);
    put_number(1);
    uint32_t indices = 3 * (uint32_t)(part->triangles ? part->triangles : part->count - 2);
    put_number((uint32_t)part->count); put_number(1); put_number(indices); put_number(1);
    put_number(UINT32_MAX);
    put_floats(6, (double[]){ 0, 0, 1, 0, 1, 0 });
    for (int i = 0; i < part->count; i++) {
        struct place p = by(turned_by(undone(bone->round), off(point_of(part, i, moonlit), bone->at)), larger);
        put_floats(3, &p.x);
        put_floats(4, (double[]){ 0.25, 0.25, 0.25, 0.25 });
        put_number(0); put_number(0);
        put_floats(4, (double[]){ 1, 0, 0, 0 });
        put_floats(7, (double[]){ 0, 0, 1, 1, 0, 0, 1 });
        put_number(0);
        put_floats(2, (double[]){ 0, 0 });
    }
    put_number(part->bone);
    put_floats(12, (double[]){ 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0 });
    for (int i = 0; i < part->triangles; i++) for (int k = 0; k < 3; k++) put_number((uint32_t)part->corners[i][k]);
    for (uint32_t i = 0; !part->triangles && i + 2 < (uint32_t)part->count; i++) { put_number(i); put_number(i + 1); put_number(i + 2); }
    put_number(0); put_number(indices); put_number(material);
}

#ifndef MORE_SHAPES                                          /* a test may give their faces more shapes, such as "Frowns", */
#define MORE_SHAPES
#endif
static const char *const SHAPES[] = { "Smiles", MORE_SHAPES };
static double (*shaped)(int who, int shape, int f);          /* by which a test has all shapes move, in their dances and in the movement; NULL: only the first does */
static double shape_as_it_is(int who, int shape, int f) { return shaped ? shaped(who, shape, f) : 0.5 + 0.5 * sin(0.03 * f); }
static uint32_t shapes_moved(void) { return shaped ? _countof(SHAPES) : 1; }

static void put_whole_body(double larger, int moonlit)
{
    for (int b = 0; b < (moonlit ? MOONLIT_BONES : BONES); b++) {
        struct place p = by(built[b].place, larger);
        put_words(built[b].name, 64);
        put_number((uint32_t)built[b].parent);
        put_floats(3, &p.x);
        put_floats(4, &built[b].turn.x);
        put_floats(3, (double[]){ 1, 1, 1 });
    }
    if (!moonlit) put_colors("colors", 0);
    put_paint(0);
    put_paint(0);
    number_at(file_size - (876 - 108), 2);                   /* how the second is painted: as a face */
    for (int i = 0; i < _countof(PARTS); i++) put_hung(&PARTS[i], larger, moonlit, i == FACE);
    for (int i = 0; i < _countof(SHAPES); i++) put_shape(SHAPES[i], FACE, 0.01);
}
static uint32_t (*settings_of)(int who, int moonlit, int put);    /* by which a test has settings for what swings on the three; it says how many there are, and puts them if it is asked to; NULL: none */
static uint32_t (*more_clips)(int put);                      /* by which a test has clips for them in their default outfits, besides the one in which they stand; as above */
static void put_counts_of(int moonlit, uint32_t clips)
{
    put_number(moonlit ? MOONLIT_BONES : BONES); put_number(1); put_number(2); put_number(_countof(PARTS)); put_number(_countof(SHAPES)); put_number(clips); put_number(0);
}
static void put_settings_of(int who, int moonlit)            /* and all that follows them */
{
    put_no_felt();
    if (settings_of) settings_of(who, moonlit, 1);
    put_looking();
    put_number(0); put_number(0);
    put_steps();
}

static uint32_t build_dancer(int who)
{
    file_size = 20;
    put_names(who, "Default");
    put_counts_of(0, 1 + (more_clips ? more_clips(0) : 0));
    if (settings_of) number_at(file_size - 4, settings_of(who, 0, 0));
    put_whole_body(LARGER[who], 0);
    put_clip("Stand", 1, 1, UINT32_MAX, 2, 0, 0);
    if (more_clips) more_clips(1);
    put_settings_of(who, 0);
    return close_file(HER_MARK, MADE_UP_VERSION);
}
static uint32_t build_dancer_in_moonlit(int who, uint32_t goes_with)
{
    file_size = 20;
    put_names(who, "Moonlit");
    put_number(goes_with);
    put_counts_of(1, 1);
    if (settings_of) number_at(file_size - 4, settings_of(who, 1, 0));
    for (uint32_t b = 0; b < BONES; b++) put_number(b);
    put_number(UINT32_MAX);                                  /* the ribbon is hers alone */
    put_number(0);                                           /* her texture, */
    for (uint32_t i = 0; i < _countof(SHAPES); i++) put_number(i);    /* her shapes */
    put_number(0);                                           /* and her clip */
    put_whole_body(LARGER[who], 1);
    put_clip("Stand", 1, 1, UINT32_MAX, 2, 0, 0);
    put_settings_of(who, 1);
    return close_file(OUTFIT_MARK, MADE_UP_VERSION);
}

/* In the clip in which the stored figure dances her knees bend, and a small bone goes KNEE_GOES forward for each radian of that. */
enum { LEARNED_FRAMES = 90 };
static const double KNEE_GOES = 0.02;                        /* m */
static void build_stored(int with_dance)
{
    file_size = 20;
    build_body("Bip001");
    put_words("Somebody", 64); put_words("Default", 64);
    put_number(0);
    put_counts_of(0, 2);
    put_whole_body(1, 0);
    put_earlier_clip("Dance", "", with_dance ? 2 : 5, 0, UINT32_MAX, LEARNED_FRAMES, 4, 0, 0);
    for (int side = 0; side <= RIGHT; side += RIGHT) {
        put_track(1, CALF + side, LEARNED_FRAMES);
        for (int f = 0; f < LEARNED_FRAMES; f++) put_floats(4, (double[]){ 0, 0, sin(0.6 * f / LEARNED_FRAMES), cos(0.6 * f / LEARNED_FRAMES) });
        put_track(0, KNEE_FIX + side, LEARNED_FRAMES);
        for (int f = 0; f < LEARNED_FRAMES; f++) {
            struct place p = sum(built[KNEE_FIX + side].place, (struct place){ 0, KNEE_GOES * 1.2 * f / LEARNED_FRAMES, 0 });
            put_floats(3, &p.x);
        }
    }
    put_earlier_clip("Stand", "", 1, 1, UINT32_MAX, 2, 0, 0, 0);
    close_file("CHARACTR", 26);
}

/* ---- How they move until a section is carried over ---- */

static int is_finger(int b) { return b == FINGER || b == KNUCKLE || b == FINGER + RIGHT || b == KNUCKLE + RIGHT; }
static int goes_on(int b) { return is_finger(b) || b >= SKIRT || b == EYE || b == EYE + RIGHT; }
static int swings_later(int b) { return b == SKIRT ? 38 : b == HAIR ? 39 : b == RIBBON ? 40 : b; }    /* so that no two go alike; the skirt has to be this far when an arm is laid into it */
static const double KNEES_BENT = 12;                         /* degrees that thighs and feet are turned for it, and calves twice as much */
static int on_one_leg_until;                                 /* frame; so long their right leg is lifted; 0 if it is not */
enum { STANDS_OTHERWISE = 1, MOVES };
static int (*danced)(int who, int moonlit, int b, int f, struct turn *own);    /* by which a test has bones dance; 0 for those that it leaves as they are; NULL: all of them */
static int now_who, now_moonlit;
static struct turn turn_as_it_is(int b, int f)
{
    struct turn own;
    if (danced && danced(now_who, now_moonlit, b, f, &own)) return own;
    static const double LIFTED = 40;                         /* degrees */
    int of = b >= OF_LEFT && b < SKIRT ? b - RIGHT : b;
    if (b == THIGH + RIGHT && f < on_one_leg_until) return then(built[b].turn, round_about((struct place){ 0, 0, 1 }, -KNEES_BENT - LIFTED));
    if (of >= THIGH && of <= FOOT) return then(built[b].turn, round_about((struct place){ 0, 0, 1 }, of == CALF ? 2 * KNEES_BENT : -KNEES_BENT));
    return goes_on(b) ? then(built[b].turn, round_about((struct place){ 0, 0, 1 }, 10 * sin(0.05 * f + swings_later(b)))) : built[b].turn;
}

static double (*elbow_goes)(int who, int moonlit, int f, int right);    /* m; by which a test has the small bone at an elbow go; NULL: not at all */
static struct place (*hips_go)(int who, int f);              /* by which a test has their hips go, as the stored figure is built; NULL: they stay on their marks */
static struct place place_as_it_is(int b, int f)
{
    struct place p = built[b].place;
    if (hips_go && b == ALL) return hips_go(now_who, f);
    if (elbow_goes && (b == ELBOW || b == ELBOW + RIGHT)) p.y += elbow_goes(now_who, now_moonlit, f, b != ELBOW);
    if (b == ALL) p.y -= 0.8 * (1 - cos(KNEES_BENT * 3.14159265358979 / 180));    /* a leg is 0.8 m long */
    return p;
}

static void write_movement(int who, const wchar_t *folder)                          /* a .motion, on the stored skeleton */
{
    wchar_t name[64];
    file_size = 0;
    build_body("Bip001");
    put("MOTION01", 8);
    put_number(FRAMES); put_float(60); put_number(BONES - ALL); put_number(shapes_moved());
    for (int b = ALL; b < BONES; b++) {
        put_words(built[b].name, 64);
        for (int f = 0; f < FRAMES; f++) { struct place p = place_as_it_is(b, f); struct turn t = turn_as_it_is(b, f); put_floats(3, &p.x); put_floats(4, &t.x); }
    }
    for (uint32_t i = 0; i < shapes_moved(); i++) {
        put_words(SHAPES[i], 64);
        for (int f = 0; f < FRAMES; f++) put_float(shape_as_it_is(who, (int)i, f));
    }
    swprintf_s(name, _countof(name), L"%ls\\%hs.motion", folder, MADE_UP[who].name);
    write_file(HERE, name, file_bytes, file_size);
}

/* What she stands still with has one key only, but for the small bones. In Moonlit she has a movement of her own for the left upper arm and hand and for her chest, as two
 * of the real ones do; how the four bones of a side are turned is borrowed. */
static void put_dance_track(uint32_t moves, int b, double larger)
{
    struct turn own;
    int keys = goes_on(b) || b >= TWIST || (danced && danced(now_who, now_moonlit, b, 0, &own) == MOVES) ? FRAMES : 1;
    put_track(moves, (uint32_t)b, (uint32_t)keys);
    for (int f = 0; f < keys; f++) { struct turn t = turn_as_it_is(b, f); struct place p = by(place_as_it_is(b, f), larger); if (moves) put_floats(4, &t.x); else put_floats(3, &p.x); }
}
static int first_sized = BONES;                              /* by which a test has the dance say how large its last bones are */
static double (*sized)(int b, int f);                        /* and how large, in each frame; NULL: as built, all the time */
static int legs_go_in_moonlit;                               /* whether a test has her legs move by themselves there too, else they are borrowed as well */
static void write_dance_of(int who, const uint32_t made_for[2])
{
    now_who = who;
    now_moonlit = 0;
    begin_dance(made_for[0], FRAMES, 2 * (BONES - ALL) + (BONES - first_sized) + shapes_moved(), 0);
    for (int b = ALL; b < BONES; b++) { put_dance_track(0, b, LARGER[who]); put_dance_track(1, b, LARGER[who]); }
    for (int b = first_sized; b < BONES; b++) {
        put_track(2, (uint32_t)b, sized ? FRAMES : 1);
        for (int f = 0; f < (sized ? FRAMES : 1); f++) { double size = sized ? sized(b, f) : 1; put_floats(3, (double[]){ size, size, size }); }
    }
    for (uint32_t i = 0; i < shapes_moved(); i++) {
        put_track(3, i, FRAMES);
        for (int f = 0; f < FRAMES; f++) put_float(shape_as_it_is(who, (int)i, f));
    }
    close_file(DANCE_MARK, MADE_UP_VERSION);
    write_file(HERE, MADE_UP[who].dance, file_bytes, file_size);
    now_moonlit = 1;
    begin_dance(made_for[1], FRAMES, 3 + 2 * (CHEST4 - CHEST + 1) + (legs_go_in_moonlit ? 2 * (TOE - THIGH + 1) : 0), 0);
    put_dance_track(1, UPPER_ARM, LARGER[who]);
    put_dance_track(1, HAND, LARGER[who]);
    put_dance_track(1, RIBBON, LARGER[who]);
    for (int b = THIGH; legs_go_in_moonlit && b <= TOE; b++) { put_dance_track(1, b, LARGER[who]); put_dance_track(1, b + RIGHT, LARGER[who]); }
    for (int b = CHEST; b <= CHEST4 + RIGHT; b++) if (b <= CHEST4 || b >= CHEST + RIGHT) put_dance_track(b == CHEST || b == CHEST + RIGHT, b, LARGER[who]);
    close_file(DANCE_MARK, MADE_UP_VERSION);
    write_file(HERE, MADE_UP[who].moonlit_dance, file_bytes, file_size);
}

static void write_bodies(void)
{
    for (int who = 0; who < THREE; who++) {
        uint32_t made_for[2];
        build_body(MADE_UP[who].hips);
        made_for[0] = build_dancer(who);
        write_file(HERE, MADE_UP[who].file, file_bytes, file_size);
        made_for[1] = build_dancer_in_moonlit(who, made_for[0]);
        write_file(HERE, MADE_UP[who].moonlit, file_bytes, file_size);
        write_dance_of(who, made_for);
        write_movement(who, L"movement");
        on_one_leg_until = 250;
        write_movement(who, L"on-one-leg");
        on_one_leg_until = 0;
    }
    build_stored(1);
    write_file(HERE, L"stored.character", file_bytes, file_size);
}
