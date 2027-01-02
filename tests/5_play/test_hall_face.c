/* test_hall_face.c: puts the character of flat faces on the ray-traced stage and compares her with the plain floor: faces, eyes, the hair's shade, what is seen through bangs, what is laid over her, and outlines.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. Where no card traces rays, a line says that the pictures were left out */
#include "made_up_faces.h"
#include "made_up_hall.h"

static struct picture on_floor, in_hall, haired_floor, haired_hall;
static struct seen_camera from;

struct where { enum face_of face; double u, v; };
static struct color_seen floor_at(struct where w) { return face_seen_at(&on_floor, &from, w.face, w.u, w.v); }
static struct color_seen hall_at(struct where w) { return face_seen_at(&in_hall, &from, w.face, w.u, w.v); }

static int show_all(void)    /* 0: no card here traces rays */
{
    static const char SCRIPT[] = "0 size 1600 1200\n0 write\n0 picture floor\n0 key F8\n0.5 picture hall\n0.5 write\n";
    const wchar_t *data = faces("hall-face", WITH_MORE, NONE);
    write_hall(data);
    show("hall-face", data, SCRIPT);
    if (strstr(shown, "cannot trace rays")) return 0;
    on_floor = open_picture("floor");
    in_hall = open_picture("hall");
    from = camera_written(0);
    show("hall-face-haired", faces("hall-face", WITH_MORE | WITH_HAIR, NONE), SCRIPT);
    haired_floor = open_picture("floor");
    haired_hall = open_picture("hall");
    return 1;
}

/* times: skin is as bright on both, and all else a fifth brighter on the ray-traced stage. */
static int like_floor(struct where w, double times)
{
    const struct color_seen a = floor_at(w), b = hall_at(w);
    const double f[3] = { a.red, a.green, a.blue }, h[3] = { b.red, b.green, b.blue };
    int same = 1;
    for (int i = 0; i < 3; i++) { const double more = light_of(h[i]) - fmin(1, times * light_of(f[i])); same &= more > -0.025 && more < 0.08; }
    if (!same) printf("face %d at %.2f %.2f: %.0f %.0f %.0f on the plain floor, %.0f %.0f %.0f on the stage\n", w.face, w.u, w.v, f[0], f[1], f[2], h[0], h[1], h[2]);
    return same;
}
static int all_like_floor(const struct where *w, int count, double times)
{
    int same = 0;
    for (int i = 0; i < count; i++) same += like_floor(w[i], times);
    return same == count;
}
#define LIKE_FLOOR(times, ...) all_like_floor((struct where[]){ __VA_ARGS__ }, _countof(((struct where[]){ __VA_ARGS__ })), times)
static const double SKIN_IS = 1, ELSE_IS = 1.2;

static void light_goes_over_them(void)
{
    check(LIKE_FLOOR(SKIN_IS, { AHEAD, 0.1, 0.7 }, { AHEAD, 0.92, 0.7 }, { AHEAD, 0.78, 0.7 }, { TURNED_AWAY, 0.64, 0.7 }, { TURNED_AWAY, 0.5, 0.7 }, { TURNED_PAST, 0.35, 0.7 }, { TURNED_PAST, 0.2, 0.7 }),
          "the light goes over a face as its map says and as the head turns, as on the plain floor");
    check(LIKE_FLOOR(SKIN_IS, { OWN_NUMBERS, 0.5, 0.7 }, { OWN_NUMBERS_OTHERWISE, 0.5, 0.7 }), "where the map is not asked, by each corner's own numbers");
    check(LIKE_FLOOR(SKIN_IS, { UNDER_THE_JAW, 0.1, 0.7 }, { UNDER_THE_JAW, 0.1, 0.1 }), "and under the jaw by the way a point faces");
    check(LIKE_FLOOR(ELSE_IS, { OF_OTHER_STUFF, 0.92, 0.7 }, { OF_OTHER_STUFF, 0.6, 0.3 }), "what is not skin has its own shadow, and is a fifth brighter");
    check(LIKE_FLOOR(SKIN_IS, { WITH_NOSE, 0.3, 0.6 }, { WITH_NOSE, 0.6, 0.6 }, { ASIDE_WITH_NOSE, 0.45, 0.6 }, { ASIDE_WITH_NOSE, 0.6, 0.6 }), "the line of the nose is seen by who looks at it squarely, and by nobody else");
    check(LIKE_FLOOR(SKIN_IS, { AHEAD, 0.3, 0.85 }, { AHEAD, 0.3, 0.7 }, { TURNED_PAST, 0.6, 0.85 }), "and so is the bright spot on it");
}

static int is_green(struct where w) { const struct color_seen c = hall_at(w); return c.green > c.red + 30; }

static void eyes_are_there(void)
{
    const struct color_seen lit = hall_at((struct where){ EYED, 0.4, 0.75 });
    check(lit.green > 120 && lit.red < 90 && lit.blue < 90, "each piece of the eyes has the color of its number");
    check(LIKE_FLOOR(ELSE_IS, { EYED, 0.4, 0.75 }, { EYED, 0.68, 0.75 }), "the light on the eyes goes as on the plain floor");
    check(LIKE_FLOOR(SKIN_IS, { EYED, 0.5, 0.25 }), "what is clear is not seen");
    const struct color_seen upper = hall_at((struct where){ EYED, 0.5, 0.75 });
    check(upper.blue > upper.green + 60 && LIKE_FLOOR(ELSE_IS, { EYED, 0.5, 0.75 }), "of two pieces the one lies over the other that does so on the plain floor");
    check(LIKE_FLOOR(ELSE_IS, { OF_OTHER_STUFF, 0.375, 0.6 }), "none is seen before hair");
    check(is_green((struct where){ EYED, 1.075, 0.75 }) && LIKE_FLOOR(ELSE_IS, { EYED, 1.075, 0.75 }), "but one beside the face is, before the hall");
}

/* How much light the hair takes there, on each stage. */
static double shade_at(const struct picture *without, const struct picture *with, struct where w)
{
    return sum(face_seen_at(without, &from, w.face, w.u, w.v)) - sum(face_seen_at(with, &from, w.face, w.u, w.v));
}
static void hair_shades_them(void)
{
    static const struct where IN_IT[] = { { AHEAD, 0.69, 0.43 }, { AHEAD, 0.585, 0.53 } };
    static const struct where OUTSIDE[] = { { AHEAD, 0.45, 0.68 }, { AHEAD, 0.69, 0.62 }, { AHEAD, 0.5, 0.43 }, { LOOKING_AWAY, 0.17, 0.43 }, { OF_OTHER_STUFF, 0.69, 0.43 } };
    int in_it = 0, outside = 0;
    for (int i = 0; i < _countof(IN_IT); i++) {
        const double floor = shade_at(&on_floor, &haired_floor, IN_IT[i]), hall = shade_at(&in_hall, &haired_hall, IN_IT[i]);
        if (!(floor > 30 && fabs(hall - floor) < 0.3 * floor)) printf("shade %d takes %.0f on the plain floor, and %.0f on the stage\n", i, floor, hall);
        in_it += floor > 30 && fabs(hall - floor) < 0.3 * floor;
    }
    for (int i = 0; i < _countof(OUTSIDE); i++) outside += fabs(shade_at(&in_hall, &haired_hall, OUTSIDE[i])) < 15;
    check(in_it == _countof(IN_IT), "hair throws its shadow on a face, where it does on the plain floor and as dark");
    check(outside == _countof(OUTSIDE), "and nowhere else, nor is the hair seen by what throws it");
}

static void through_bangs(void)
{
    const struct color_seen eye = hall_at((struct where){ UNDER_BANGS, 0.45, 0.6 });
    check(is_green((struct where){ UNDER_BANGS, 0.33, 0.58 }) && LIKE_FLOOR(SKIN_IS, { UNDER_BANGS, 0.33, 0.58 }), "brows show through the bangs");
    check(eye.blue > eye.red + 30 && LIKE_FLOOR(ELSE_IS, { UNDER_BANGS, 0.45, 0.6 }), "and so do eyes");
    check(LIKE_FLOOR(ELSE_IS, { UNDER_BANGS, 0.72, 0.58 }), "the skin beside them does not");
    check(!is_green((struct where){ UNDER_BANGS, 0.375, 0.42 }) && LIKE_FLOOR(ELSE_IS, { UNDER_BANGS, 0.375, 0.42 }), "nor do brows where the bangs are painted to hide them");
    check(!is_green((struct where){ ASIDE_UNDER_BANGS, 0.375, 0.58 }) && LIKE_FLOOR(ELSE_IS, { ASIDE_UNDER_BANGS, 0.375, 0.58 }), "nor when the head looks aside");
    check(!is_green((struct where){ OF_OTHER_STUFF, 0.3, 0.75 }) && LIKE_FLOOR(ELSE_IS, { OF_OTHER_STUFF, 0.3, 0.75 }), "nor through hair that is no bangs");
    check(!is_green((struct where){ TURNED_AWAY, 0.2, 0.27 }) && LIKE_FLOOR(ELSE_IS, { TURNED_AWAY, 0.2, 0.27 }), "nor through the bangs of another dancer");
}

/* ---- What is laid over her ---- */

/* A veil is blue; the haze alone lays less of it over all. */
static int is_blue(struct where w) { return hall_at(w).blue > 75; }
static int veiled(struct where w, double times) { return is_blue(w) && LIKE_FLOOR(times, w); }

static void laid_over_them(void)
{
    check(veiled((struct where){ EYED, 0.125, 0.25 }, SKIN_IS), "what is laid over a face lets as much of it through as on the plain floor");
    check(veiled((struct where){ EYED, 0.5875, 0.85 }, ELSE_IS), "it lies over eyes too");
    check(veiled((struct where){ UNDER_BANGS, 0.7, 0.7 }, ELSE_IS), "and over bangs");
    check(veiled((struct where){ OF_OTHER_STUFF, 0.2, 0.6 }, ELSE_IS), "and over other hair");
    check(LIKE_FLOOR(SKIN_IS, { UNDER_BANGS, 0.2625, 0.575 }), "but where hair lies before it, it is hidden, even by bangs that let a brow through");
    check(LIKE_FLOOR(SKIN_IS, { EYED, 0.125, 0.125 }), "one of one side is not seen from behind");
    check(veiled((struct where){ EYED, 1.075, 0.375 }, ELSE_IS), "and beside her it is seen before the hall");
}

/* ---- Outlines ---- */

/* How wide the piece with its outline is, in pixels, and parts of one: where its red goes over into the face behind it, on both sides. */
static double piece_width(const struct picture *p, const struct seen_camera *c)
{
    double middle[3], x, y, side_x, edges[2];
    face_middle(TURNED_PAST, middle);
    middle[0] -= 0.04; middle[1] -= 0.08; middle[2] += 0.02;
    project(p, c, middle, &x, &y);
    project(p, c, (double[]){ middle[0] + 0.06, middle[1], middle[2] }, &side_x, &y);
    const double beside = fabs(side_x - x);
    for (int side = 0; side < 2; side++) {
        const double way = side ? 1 : -1, inner = pixel_at(p, x, y)[1], outer = pixel_at(p, x + way * beside, y)[1], half = (inner + outer) / 2;
        double before = inner, at = 1;
        for (; at < beside; at++) {
            const double now = pixel_at(p, x + way * at, y)[1];
            if ((now - half) * (outer - inner) > 0) { at -= (now - half) / (now - before); break; }
            before = now;
        }
        edges[side] = at;
    }
    return edges[0] + edges[1];
}

static void outlines(const wchar_t *data)
{
    /* From 0.7 m, 3.5 m and 7 m, straight before the piece: face 2 is in the middle of the upper row, and the piece 4 cm to her left. */
    static const double AWAY[] = { 0.7, 3.5, 7 };
    static char script[1024];
    size_t used = (size_t)sprintf_s(script, sizeof script, "0 size 2560 1440\n");
    double middle[3];
    face_middle(TURNED_PAST, middle);
    for (int i = 0; i < _countof(AWAY); i++)
        used += (size_t)sprintf_s(script + used, sizeof script - used, "%.1f lens %.3f %.3f %.3f %.3f %.3f 0 35 0\n%.1f write\n%.1f picture floor-%d\n%.1f key F8\n%.1f picture hall-%d\n%.1f key F8\n",
                                  0.5 * i, middle[0] - 0.04, middle[1] - 0.08, AWAY[i], middle[0] - 0.04, middle[1] - 0.08, 0.5 * i, 0.5 * i, i, 0.5 * i, 0.5 * i + 0.4, i, 0.5 * i + 0.4);
    show("hall-face-lines", data, script);
    int as_wide = 1, wider = 1;
    for (int i = 0; i < _countof(AWAY); i++) {
        char name[16];
        sprintf_s(name, sizeof name, "floor-%d", i);
        const struct picture a = open_picture(name);
        sprintf_s(name, sizeof name, "hall-%d", i);
        const struct picture b = open_picture(name);
        const struct seen_camera c = camera_written(i);
        const double floor = piece_width(&a, &c), hall = piece_width(&b, &c), bare = 0.06 * a.height / (2 * tan(c.view * 3.14159265358979 / 360) * (AWAY[i] - 0.02));
        if (fabs(floor - hall) > 0.6 || floor < bare + 2) printf("from %.1f m: %.2f pixels on the plain floor, %.2f on the stage, and without an outline %.2f\n", AWAY[i], floor, hall, bare);
        as_wide &= fabs(floor - hall) <= 0.6;
        wider &= floor > bare + 2;
        free(a.pixels); free(b.pixels);
    }
    check(wider, "the test itself: the outline can be measured");
    check(as_wide, "outlines are as wide as on the plain floor, from close by and from afar");
    const struct color_seen skin = hall_at((struct where){ AHEAD, 1.19, 0.5 }), other = hall_at((struct where){ OF_OTHER_STUFF, 1.19, 0.5 });
    check(skin.red > skin.blue + 40 && other.blue > other.red + 40 && LIKE_FLOOR(ELSE_IS, { AHEAD, 1.19, 0.5 }, { OF_OTHER_STUFF, 1.19, 0.5 }), "and in the color of what they go round");
}

int main(void)
{
    if (!show_all()) {
        printf("Left out: no graphics card here traces rays, so there is no picture of the hall to look at.\n");
        return finish();
    }
    light_goes_over_them();
    eyes_are_there();
    hair_shades_them();
    through_bangs();
    laid_over_them();
    outlines(L"build\\tests\\hall-face-data");
    return finish();
}
