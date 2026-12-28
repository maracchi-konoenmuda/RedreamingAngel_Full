/* made_up_dancing.h: what the dancers of the rehearsal video do, and what the AI models would have read of it, as both kinds of reading have it.
 * In:     where to write it, and what a test changes in how they dance
 * Out:    where their joints are at any time, on our stage's axes; the .reading files, and those of an earlier reading
 *
 * They stand; from 0.9 s of the section on they step aside to their right, left foot last to land, turn, go down in their knees and lift an arm; and then back.
 * They are built like the figure of the AI model. The camera stands FAR_AWAY before the middle of the studio. */
#pragma once
#include "made_up_body.h"
#include "../6_check/made_up_studio.h"

/* s of the song. The outlines have the second dancer nearly gone in pictures 120 to 159: from 5.9 to 6.55 s. */
#define SONG_BEGINS "0.5069"
#define READING_BEGINS "3.9"
static const double SECTION_BEGINS = 4.5;

enum joint { J_HIPS, J_SPINE1, J_SPINE2, J_CHEST, J_NECK1, J_NECK2, J_HEAD, J_SHOULDER, J_ARM, J_FOREARM, J_HAND, J_LEG, J_SHIN, J_FOOT, J_BALL, J_TIPS, J_LEFT_END,
             J_RIGHT = J_LEFT_END - J_SHOULDER, JOINTS = J_LEFT_END + J_RIGHT };
static const char *const JOINT_NAMES[J_LEFT_END] = { "Hips", "Spine1", "Spine2", "Chest", "Neck1", "Neck2", "Head", "Shoulder", "Arm", "ForeArm", "Hand", "Leg", "Shin", "Foot", "ToeBase", "ToeEnd" };
struct dancing { struct place at[JOINTS]; struct turn turned[JOINTS]; };    /* turned: from a figure that stands with its arms held out */

static struct changes {                                      /* all 0: nothing is */
    double sinks;                                            /* m */
    double further;                                          /* m that they step aside more */
    double creeps;                                           /* m; so long_now their right foot goes back while it seems to stand, from 1.95 to 2.95 s of the section on */
    double wrong_away, wrong_from, wrong_until;              /* so many of 1 farther away they seem to be; s of the section */
    double jumps_when_hidden;                                /* m aside, while the second one is hidden */
    double circles;                                          /* so often their right arm goes round, from 1.45 to 1.95 s */
    double twisted;                                          /* degrees that the right hand is turned about the forearm */
    double later;                                            /* s; so much later in the song all of it is, in the .reading files */
    double swings;                                           /* degrees that the right arm swings ahead and up, all as fast, from 2.05 to 2.35 s of the section; there it stops dead */
    double trembles;                                         /* degrees that all of a reading has the right hand go to and fro, once in eleven pictures */
    double hands_up;                                         /* degrees that the hands are bent */
    double on_tip;                                           /* degrees that the left foot is tipped over its ball, from 2 to 2.65 s of the section; at 90 it stands on its tip */
    int on_both;                                             /* 1: so is the right one; 2: only that one */
    double tips_sooner;                                      /* s; so much sooner it is tipped, and stays so until then */
    double trails;                                           /* degrees that the left foot points down more in the middle of a step */
    int blunts;                                              /* 1: the left foot steps aside from BLUNT_FROM to BLUNT_UNTIL as fast all the way, and stops dead; what is read has both ends blunted, as the AI model does */
    double steps_lower;                                      /* m; so much less than 10 cm a foot comes up in a step */
    double flickers;                                         /* m that one of the three ways has legs and head elsewhere, for seven pictures, again and again */
    double shakes;                                           /* m at most that all of a reading goes to and fro against the hips, once in eleven pictures */
    double jumps_away;                                       /* m that one of the three ways has all of a dancer further away, for seven pictures, again and again */
    int only_stand;                                          /* 1: they do nothing else, all the time */
    double shifts;                                           /* m that all of a reading has both legs further away and nearer against the hips, twice in a second */
    double bounces;                                          /* m that the hips go down and up again, twice in a second, over feet that stand; what is read has the feet go up with them by half of it */
    double nods;                                             /* degrees that all of a reading has the head go to and fro, once in eleven pictures */
    double longer_feet;                                      /* m that it is further from the ankle to the ball of a foot, as on flat shoes */
    int paces;                                               /* 1: they pace to their right and back instead, and cross their feet on the way */
    double pivots;                                           /* degrees that the left foot turns on its ball, from 2.05 to 2.5 s of the section; back as it steps back */
    double camera_drifts;                                    /* pixels that all of the picture goes up, evenly from the reading's first picture to its last */
    double camera_slips;                                     /* m that the camera sinks, from 2.3 to 2.4 s of the section, and stays there */
    double neck;                                             /* degrees that neck and head are leant to their left, from 1.4 to 1.9 s of the section, and back from 2.5 s on */
    double leaps;                                            /* m that all of them comes up in a leap, from 2.1 to 2.6 s of the section */
    double at_once;                                          /* s; so much sooner the left foot steps aside, after the right one: by 0.15 it lifts as that one lands */
    double right_back;                                       /* m; so far back their right foot steps as it steps aside, from 0.9 to 1.4 s of the section, until 3.2 s */
    double right_further;                                    /* m; from its first step on, from 0.9 to 1.4 s of the section, the right foot is read so much further away */
} they;

static double soft(double x) { x = min(max(x, 0), 1); return x * x * (3 - 2 * x); }
static double from_to(double t, double from, double to) { return soft((t - from) / (to - from)); }
static const double ASIDE = 0.3, TURNED = 20, DOWN = 0.05, HIPS_HIGH = 0.965;    /* m, degrees, m, m */
static const double THERE_FROM = 2.05, THERE_UNTIL = 2.65;    /* s of the section: they stand still in between */

/* Where a foot goes from step to step, if they pace: s of the section, and m to their right and ahead of where it stands at first. In between they stand crossed, from 1.1 to 1.2 s and from 1.8 to 1.9 s. */
static const struct pace { double from, until, x, z; } PACES[2][4] = { { { 0.85, 1.1, 0.5, 0.14 }, { 1.9, 2.15, 0, 0 } }, { { 0.5, 0.75, 0.2, 0 }, { 1.2, 1.45, 0.5, 0 }, { 1.55, 1.8, 0.12, -0.14 }, { 2.3, 2.55, 0, 0 } } };
static const double BLUNT_FROM = 1.5, BLUNT_UNTIL = 1.8;     /* s of the section */
static double blunted(double t)
{
    enum { WIDE = 8 };                                       /* pictures, to each side */
    double all = 0;
    for (int k = -WIDE; k <= WIDE; k++) all += min(max((t + k / 60.0 - BLUNT_FROM) / (BLUNT_UNTIL - BLUNT_FROM), 0), 1);
    return all / (2 * WIDE + 1);
}
static struct place paced(double t, int right)               /* y: how high it is lifted */
{
    struct place at = { 0 };
    for (int i = 0; i < 4 && PACES[right][i].until > 0; i++) {
        struct pace to = PACES[right][i];
        double gone = from_to(t, to.from, to.until);
        at.x += (to.x - at.x) * gone;
        at.z += (to.z - at.z) * gone;
        at.y += 0.1 * sin(3.14159265358979 * gone);
    }
    return at;
}

static struct place between(struct place a, struct place b, double share) { return one_long(sum(by(a, 1 - share), by(b, share))); }

/* A limb that begins there: how its two halves are turned. rests: how it lies in the figure that stands; hinge: about what it bends then. */
static struct turn lies_now(struct place rests, struct place hinge, struct place now, struct place hinge_now)
{
    struct turn was = to_axes(rests, square_to(hinge, rests), hinge), is = to_axes(now, square_to(hinge_now, now), hinge_now);
    return then(is, undone(was));
}

static const double LEAPS_FROM = 2.1, LEAPS_UNTIL = 2.6;
static double leapt(double t)                                /* m */
{
    double gone = min(max((t - LEAPS_FROM) / (LEAPS_UNTIL - LEAPS_FROM), 0), 1);
    return they.leaps * 4 * gone * (1 - gone);
}

static double bounced;                                       /* m that the hips are down now by they.bounces */

static struct dancing they_dance(double t)                   /* t: s of the section; where they are is seen from their mark */
{
    struct dancing d;
    double there = from_to(t, 0.9, 2) - from_to(t, 2.7, 3.6), lifted = from_to(t, 1, 2) - from_to(t, 2.7, 3.7);
    struct turn whole = round_about((struct place){ 0, 1, 0 }, TURNED * there);
    struct place hips = { (ASIDE + they.further) * there, HIPS_HIGH - (DOWN + they.sinks) * there, 0 };
    hips.y += leapt(t) - bounced;
    if (they.paces) {
        struct place left = paced(t, 0), right = paced(t, 1);
        there = lifted = 0;
        whole = round_about((struct place){ 0, 1, 0 }, 0);
        hips = (struct place){ (left.x + right.x) / 2, HIPS_HIGH - 0.1 * (from_to(t, 0.1, 0.5) - from_to(t, 2.6, 3)), (left.z + right.z) / 2 };
    }
    for (int j = 0; j < JOINTS; j++) { d.turned[j] = whole; d.at[j] = hips; }
    static const double OVER_HIPS[J_SHOULDER] = { 0, 0.1, 0.2, 0.3, 0.45, 0.5, 0.55 };
    for (int j = 0; j < J_SHOULDER; j++) d.at[j].y += OVER_HIPS[j];
    struct turn leant = then(round_about((struct place){ 0, 0, 1 }, -they.neck * (from_to(t, 1.4, 1.9) - from_to(t, 2.5, 3))), whole);
    for (int j = J_NECK2; j <= J_HEAD; j++) { d.turned[j] = leant; d.at[j] = sum(d.at[J_NECK1], turned_by(leant, (struct place){ 0, OVER_HIPS[j] - OVER_HIPS[J_NECK1], 0 })); }
    for (int right = 0; right < 2; right++) {
        int from = right * J_RIGHT;
        double way = right ? 1 : -1, step = right ? from_to(t, 0.9, 1.4) - from_to(t, 3.2, 3.6) : (they.blunts ? blunted(t) : from_to(t, 1.5 - they.at_once, 2 - they.at_once)) - from_to(t, 2.7, 3.1);
        struct place rests = { way, 0, 0 }, hinge = { 0, -way, 0 };
        /* the arms: hanging, and the left one lifted */
        double up = right ? 0 : lifted;
        struct place u = between((struct place){ way * 0.15, -0.98, 0.05 }, (struct place){ -0.9, 0.1, 0.4 }, up), v = between((struct place){ way * 0.1, -0.85, 0.45 }, (struct place){ -0.5, 0.3, 0.8 }, up);
        struct place bends = one_long(square_to(u, v));
        struct turn round = round_about((struct place){ 1, 0, 0 }, right ? 360 * they.circles * from_to(t, 1.45, 1.95) - they.swings * min(max((t - 2.05) / 0.3, 0), 1) : 0);
        u = turned_by(round, u);
        v = turned_by(round, v);
        bends = turned_by(round, bends);
        d.turned[from + J_ARM] = then(whole, lies_now(rests, hinge, u, bends));
        d.turned[from + J_FOREARM] = d.turned[from + J_HAND] = then(whole, lies_now(rests, hinge, v, bends));
        d.turned[from + J_HAND] = then(d.turned[from + J_HAND], round_about((struct place){ 0, 0, 1 }, way * they.hands_up));
        if (right) d.turned[from + J_HAND] = then(d.turned[from + J_HAND], round_about((struct place){ 1, 0, 0 }, they.twisted));
        d.at[from + J_SHOULDER] = sum(hips, turned_by(whole, (struct place){ way * 0.03, 0.42, 0 }));
        d.at[from + J_ARM] = sum(hips, turned_by(whole, (struct place){ way * 0.16, 0.42, 0 }));
        d.at[from + J_FOREARM] = sum(d.at[from + J_ARM], by(turned_by(whole, u), 0.26));
        d.at[from + J_HAND] = sum(d.at[from + J_FOREARM], by(turned_by(whole, v), 0.24));
        /* the legs: from the hips to a foot that points ahead all the time */
        double high = (0.1 - they.steps_lower) * sin(3.14159265358979 * step), creeps = right ? they.creeps * from_to(t, 1.95, 2.95) : 0;
        struct place hip = sum(hips, turned_by(whole, (struct place){ way * 0.09, -0.082, 0 })), ankle = { way * 0.09 + (ASIDE + they.further) * step, 0.083 + high, -creeps * (t < 3.2 ? 1 : step) - (right ? they.right_back * step : 0) };
        if (they.paces) ankle = sum((struct place){ way * 0.09, 0.083, 0 }, paced(t, right));
        ankle.y += (they.bounces - bounced) / 2 + leapt(t);
        const struct place to_ball = { 0, -0.048, 0.13 + they.longer_feet };
        struct turn tips = round_about((struct place){ 1, 0, 0 }, ((right ? !they.on_both : they.on_both == 2) ? 0 : they.on_tip * (from_to(t, 2 - they.tips_sooner, 2.3 - they.tips_sooner) - from_to(t, 2.35, 2.65))) + (right ? 0 : they.trails * sin(3.14159265358979 * step)));
        tips = then(round_about((struct place){ 0, 1, 0 }, right ? 0 : they.pivots * (from_to(t, 2.05, 2.5) - from_to(t, 2.7, 3.1))), tips);
        ankle = sum(ankle, off(to_ball, turned_by(tips, to_ball)));
        struct place leg = off(ankle, hip), along = one_long(leg), ahead = { 0, 0, 1 };
        double long_now = length_of(leg), a = 0.415, b = 0.385, x = (a * a - b * b + long_now * long_now) / (2 * long_now), y = sqrt(max(a * a - x * x, 0));
        struct place out = one_long(off(ahead, by(along, times_each(ahead, along)))), knee = sum(hip, sum(by(along, x), by(out, y))), about = square_to(along, out);
        d.at[from + J_LEG] = hip;
        d.at[from + J_SHIN] = knee;
        d.at[from + J_FOOT] = ankle;
        d.at[from + J_BALL] = sum(ankle, turned_by(tips, to_ball));
        d.at[from + J_TIPS] = sum(ankle, turned_by(tips, (struct place){ 0, -0.064, 0.2 + they.longer_feet }));
        d.turned[from + J_LEG] = lies_now((struct place){ 0, -1, 0 }, (struct place){ -1, 0, 0 }, one_long(off(knee, hip)), about);
        d.turned[from + J_SHIN] = lies_now((struct place){ 0, -1, 0 }, (struct place){ -1, 0, 0 }, one_long(off(ankle, knee)), about);
        for (int j = J_FOOT; j <= J_TIPS; j++) d.turned[from + j] = tips;
    }
    return d;
}

/* ---- As it was read ---- */

#define STUDIO_LARGER "1.1"
static float places[PICTURES][JOINTS][3], points[PICTURES][JOINTS][3];
static double turns[PICTURES][JOINTS][4];

static double picture_seconds(int picture) { return atof(READING_BEGINS) + picture / 60.0 - SECTION_BEGINS; }
static int is_hidden(int who, int picture) { return who == LINDVERNE && picture >= 120 && picture < 160; }

/* How the camera itself goes: turned about its axis to the right by so many radians, and sunk by so many m. */
static double camera_turned(double t) { return they.camera_drifts / FOCAL * (t - picture_seconds(0)) / (picture_seconds(PICTURES - 1) - picture_seconds(0)); }
static double camera_sunk(double t) { return they.camera_slips * from_to(t, 2.3, 2.4); }
static void seen_by_moving_camera(const double at[3], double t, double seen[3])
{
    double still[3], c = cos(camera_turned(t)), s = sin(camera_turned(t));
    seen_by_camera((double[]){ at[0], at[1] + camera_sunk(t), at[2] }, still);
    seen[0] = still[0];
    seen[1] = still[1] * c - still[2] * s;
    seen[2] = still[1] * s + still[2] * c;
}
/* The same as src/1_camera would write it. */
static void write_camera_moves(void)
{
    static char text[1 << 16];
    int size = sprintf_s(text, sizeof text, "# made up\n");
    for (int p = 0; p < PICTURES; p += 3) {
        double t = picture_seconds(p);
        size += sprintf_s(text + size, sizeof text - size, "%d 0 %.5f 0  %.6f 0 0  0.5 0.5\n", (int)(atof(READING_BEGINS) * 60 + 0.5) + p, -100 * camera_sunk(t), camera_turned(t) * 180 / 3.14159265358979);
    }
    write_file(HERE, L"camera-moves.txt", text, (size_t)size);
}

static void read_her(int who)
{
    static const struct place AXES[2] = { { -1, 0, 0 }, { 0, 1, 0 } };    /* the figure of the AI model has its left at x, and looks along z */
    for (int p = 0; p < PICTURES; p++) {
        double t = picture_seconds(p);
        double hips[3];
        bounced = they.bounces * pow(sin(2 * 3.14159265358979 * t), 2);
        struct dancing d = they_dance(they.only_stand ? 0 : t);
        for (int j = 0; j < JOINTS; j++) {
            double at[3] = { MADE_UP[who].mark[0] / atof(STUDIO_LARGER) + d.at[j].x, d.at[j].y, MADE_UP[who].mark[1] / atof(STUDIO_LARGER) + d.at[j].z }, seen[3], axes[3][3];
            if (is_hidden(who, p)) at[0] += they.jumps_when_hidden;
            seen_by_moving_camera(at, t, seen);
            if (!j) memcpy(hips, seen, sizeof hips);
            for (int k = 0; k < 3; k++) places[p][j][k] = (float)(seen[k] + (t >= they.wrong_from && t < they.wrong_until ? hips[k] * they.wrong_away : 0));
            if (j >= J_SHIN + J_RIGHT) places[p][j][2] += (float)(they.right_further * from_to(t, 0.9, 1.4));
            points[p][j][0] = (float)(seen[0] / seen[2] * FOCAL + MIDDLE[0]);
            points[p][j][1] = (float)(seen[1] / seen[2] * FOCAL + MIDDLE[1]);
            points[p][j][2] = 1;
            for (int k = 0; k < 2; k++) {                    /* a direction is seen as from the camera itself */
                struct place way = turned_by(d.turned[j], AXES[k]);
                seen_by_moving_camera((double[]){ way.x, way.y + HIGH - camera_sunk(t), way.z + FAR_AWAY }, t, axes[k]);
            }
            struct place x = { axes[0][0], axes[0][1], axes[0][2] }, y = { axes[1][0], axes[1][1], axes[1][2] };
            struct turn turned = to_axes(x, y, square_to(x, y));
            if (j == J_HEAD) turned = then(turned, round_about((struct place){ 1, 0, 0 }, they.nods * sin(p * 0.55)));
            if (j == J_HAND + J_RIGHT) turned = then(turned, round_about((struct place){ 0, 0, 1 }, they.trembles * sin(p * 0.55)));
            memcpy(turns[p][j], &turned, sizeof turned);
        }
    }
}

/* As one of the three ways has them. */
static void put_places(int way)
{
    static float now[PICTURES][JOINTS][3];
    memcpy(now, places, sizeof now);
    for (int p = 0; p < PICTURES; p++) for (int j = 0; j < JOINTS; j++) for (int k = 0; k < 3; k++) {
        if (way == 0 && p / 7 % 2 && k == 2) now[p][j][k] += (float)they.jumps_away;
        if (!j) continue;
        if (j >= J_LEG && (j - J_LEG) % (J_LEFT_END - J_SHOULDER) < J_LEFT_END - J_LEG && k == 2) now[p][j][k] += (float)(they.shifts * sin(p * 0.21));
        if (way == 0 && p / 7 % 2 && (j >= J_LEG || j == J_HEAD)) now[p][j][k] += (float)(they.flickers * (k == 2 ? 1 : 0.3));
        now[p][j][k] += (float)(they.shakes * sin(p * 0.55 + 1.7 * k));
    }
    put(now, sizeof now);
}
static void joint_name(int j, char name[64]) { sprintf_s(name, 64, "%s%s", j < J_SHOULDER ? "" : j < J_LEFT_END ? "Left" : "Right", JOINT_NAMES[j < J_LEFT_END ? j : j - J_RIGHT]); }

static void write_new_reading(int who)
{
    wchar_t file[64];
    char name[64];
    file_size = 20;
    put_words(MADE_UP[who].name, 64);
    put_number((uint32_t)floor((atof(READING_BEGINS) + they.later) * 60 + 0.5)); put_number(PICTURES); put_number(JOINTS);
    put_floats(3, (double[]){ FOCAL, MIDDLE[0], MIDDLE[1] });
    for (int j = 0; j < JOINTS; j++) { joint_name(j, name); put_words(name, 64); }
    for (int j = 0; j < JOINTS; j++) put_floats(3, (double[]){ 0, 0, 0 });
    for (int way = -1; way < 3; way++) {                     /* those made one, and then each of the three */
        put_places(way);
        for (int p = 0; p < PICTURES; p++) for (int j = 0; j < JOINTS; j++) put_floats(4, turns[p][j]);
        if (way >= 0) { put(points, sizeof points); continue; }
        for (int p = 0; p < PICTURES; p++) put_number(is_hidden(who, p));
        for (int p = 0; p < PICTURES; p++) put_number(1000);
    }
    close_file("SUN READ", 1);
    swprintf_s(file, _countof(file), L"7_read_again\\Two\\%hs.reading", MADE_UP[who].name);
    write_file(HERE, file, file_bytes, file_size);
}
static void write_earlier_reading(int who)
{
    static uint32_t names[JOINTS][24];
    wchar_t file[64];
    char name[64], shape[2][32];
    memset(names, 0, sizeof names);
    for (int j = 0; j < JOINTS; j++) { joint_name(j, name); for (int k = 0; name[k]; k++) names[j][k] = (uint32_t)name[k]; }
    sprintf_s(shape[0], sizeof shape[0], "(%d,)", JOINTS);
    sprintf_s(shape[1], sizeof shape[1], "(%d, %d, 3)", PICTURES, JOINTS);
    file_size = 0;
    put_array("names.npy", "<U24", shape[0], names, sizeof names);
    put_array("points.npy", "<f4", shape[1], points, sizeof points);
    put_array("camera.npy", "<f4", shape[1], places, sizeof places);
    shape[1][strlen(shape[1]) - 2] = '4';
    put_array("turned.npy", "<f8", shape[1], turns, sizeof turns);
    swprintf_s(file, _countof(file), L"reading\\%hs-joints.npz", MADE_UP[who].name);
    close_npz(HERE, file);
}
static void write_readings(void)
{
    for (int who = 0; who < THREE; who++) { read_her(who); write_new_reading(who); write_earlier_reading(who); }
}
