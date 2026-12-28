/* test_pixels.c: works on made-up pictures: color and cover, the nearest border, triangles on a texture, stairs, banding, what lies elsewhere than before, and smaller sizes.
 * In:     src/shared/on_pixels.c and what it needs; build/card.dll if it was built, and a card if there is one
 * Out:    ends with 1 if anything is wrong. The card is asked if there is one, and else C */
#include <windows.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#undef far                                                   /* words of 16-bit Windows */
#undef near
#define CARD_LIBRARY L"..\\card.dll"                         /* a test lies one folder deeper than the programs */
#include "../../src/shared/card.c"
void in_memory_asked_card(double seconds) { (void)seconds; }    /* in place of the memory of make.exe */
#include "../../src/shared/on_pixels.c"
#include "../../src/shared/memory.c"

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }

enum { WIDE = 200, HIGH = 168, PIXELS = WIDE * HIGH };       /* more than some tiles, and the last of them cut off */
enum { ACROSS = (WIDE + TILE - 1) / TILE, TILES = ACROSS * ((HIGH + TILE - 1) / TILE) };
static rgba picture[PIXELS], other[PIXELS], made[PIXELS];
static uint16_t pieces[PIXELS];
static struct painted all_of = { picture, pieces, WIDE, HIGH };

static double by_chance(void) { static unsigned long long is = 20261228; is = is * 6364136223846793005ull + 1442695040888963407ull; return (double)(is >> 40) / (1 << 24); }    /* the same each time; from 0 to 1 */
static size_t at(int x, int y) { return (size_t)y * WIDE + x; }
static void paint(rgba *p, int x, int y, int r, int g, int b) { const rgba c = { (uint8_t)r, (uint8_t)g, (uint8_t)b, 255 }; memcpy(p[at(x, y)], c, sizeof c); }
static void grey(rgba *p, int x, int y, int is) { paint(p, x, y, is, is, is); }
static int off(const uint8_t *a, const uint8_t *b) { return max(max(abs(a[0] - b[0]), abs(a[1] - b[1])), abs(a[2] - b[2])); }
static void all_one_piece(void) { for (int i = 0; i < PIXELS; i++) pieces[i] = 1; }

/* ---- Color and cover ---- */

static void of_cover(void)
{
    static const rgba BLACK[4] = { { 200, 100, 50, 255 }, { 0, 0, 0, 255 }, { 100, 50, 25, 255 }, { 0, 0, 0, 255 } }, WHITE[4] = { { 200, 100, 50, 255 }, { 255, 255, 255, 255 }, { 228, 178, 153, 255 }, { 0, 0, 0, 255 } };
    rgba is[4];
    cover_of(BLACK, WHITE, 4, is);
    check(is[0][3] == 255 && !off(is[0], BLACK[0]), "what looks the same on black and on white covers all, in its own color");
    check(is[1][3] == 0, "where only the ground is seen, nothing covers it");
    check(abs(is[2][3] - 127) <= 1 && abs(is[2][0] - 200) <= 2 && abs(is[2][2] - 50) <= 2, "at a rim half of the ground is seen, and the color is that of the figure and not a darker one");
    check(is[3][3] == 255 && is[3][0] == 0, "black that covers is no hole");
    int most = 0;
    for (int i = 0; i < 100000; i++) {
        enum { IN_PIXEL = 8 };                               /* places in a pixel at which the stage is drawn, each in a color of its own; the picture has their mean */
        const int hers = (int)((IN_PIXEL + 1) * by_chance()), ground = (int)(256 * by_chance());
        rgba black, white, direct, layer;
        for (int k = 0; k < 3; k++) {
            int sum = 0;
            for (int n = 0; n < hers; n++) sum += (int)(256 * by_chance());
            black[k] = (uint8_t)((2 * sum + IN_PIXEL) / (2 * IN_PIXEL));
            white[k] = (uint8_t)((2 * (sum + 255 * (IN_PIXEL - hers)) + IN_PIXEL) / (2 * IN_PIXEL));
            direct[k] = (uint8_t)((2 * (sum + ground * (IN_PIXEL - hers)) + IN_PIXEL) / (2 * IN_PIXEL));
        }
        color_and_cover(black, white, layer);
        for (int k = 0; k < 3; k++) most = max(most, abs(laid_over_by(ground, layer[k], layer[3]) - direct[k]));
    }
    check(most <= 1, "a layer laid over any ground is what was drawn there in one go, at most one level off");
}

/* ---- The nearest border ---- */

static void of_borders(void)
{
    static uint8_t marked[PIXELS], stops[PIXELS];
    static struct way_there ways[PIXELS];
    memset(marked, 0, sizeof marked);
    marked[at(50, 50)] = marked[at(56, 50)] = 1;
    nearest_to_marked(marked, WIDE, HIGH, ways);
    check(!ways[at(50, 50)].x && !ways[at(50, 50)].y, "what is marked itself is nearest to itself");
    check(ways[at(48, 53)].x == 2 && ways[at(48, 53)].y == -3, "from elsewhere it is the way there");
    check(ways[at(53, 50)].x == -3, "of two that are equally near the left one counts");
    check(is_far(ways[at(50, 59)]) && !is_far(ways[at(50, 58)]), "what is more than 8 pixels away is far");

    /* A field that is asked for ends at x = 99; an ink line goes down at x = 101 from row 60 on. */
    for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) { marked[at(x, y)] = x < 100; stops[at(x, y)] = x == 101 && y >= 60; }
    all_one_piece();
    pieces[at(100, 20)] = 0;
    for (int x = 100; x < WIDE; x++) pieces[at(x, 10)] = 2;
    nearest_to_marked(marked, WIDE, HIGH, ways);
    int shares[5];
    for (int k = 0; k < 5; k++) shares[k] = share_of_change(ways[at(99 + k, 40)], stops, pieces, WIDE, 99 + k, 40);
    check(shares[0] == 255 && shares[1] > shares[2] && shares[2] > shares[3] && shares[3] > 0 && shares[4] == 0, "beside what is asked for a change fades away over three pixels");
    check(share_of_change(ways[at(100, 100)], stops, pieces, WIDE, 100, 100) == shares[1], "up to an ink line it fades as well,");
    check(!share_of_change(ways[at(101, 100)], stops, pieces, WIDE, 101, 100) && !share_of_change(ways[at(102, 100)], stops, pieces, WIDE, 102, 100), "but neither on it nor beyond it");
    check(!share_of_change(ways[at(100, 20)], stops, pieces, WIDE, 100, 20) && !share_of_change(ways[at(101, 20)], stops, pieces, WIDE, 101, 20), "nor across what is not to be touched");
    check(!share_of_change(ways[at(100, 10)], stops, pieces, WIDE, 100, 10), "nor over into another piece of the texture");
}

/* ---- Triangles ---- */

static void of_triangles(void)
{
    static int first[PIXELS], how_many[PIXELS];
    static uint8_t turned[PIXELS];
    enum { P = PARTS_OF_PIXEL };
    const struct flat_triangle those[] = {
        { { { 10 * P, 10 * P }, { 60 * P, 10 * P }, { 60 * P, 60 * P } } }, { { { 10 * P, 10 * P }, { 60 * P, 60 * P }, { 10 * P, 60 * P } } },    /* a square, cut right through the middles of its pixels */
        { { { 20 * P, 20 * P }, { 20 * P, 40 * P }, { 40 * P, 20 * P } } },                                                                       /* the other way round, on the same spot */
        { { { (WIDE - 5) * P, 100 * P }, { (WIDE + 5) * P, 100 * P }, { (WIDE - 5) * P, 120 * P } } },                                             /* beyond the right edge */
        { { { 100 * P, 100 * P }, { 120 * P, 100 * P }, { 140 * P, 100 * P } } },                                                                  /* no area */
    };
    triangles_on(those, _countof(those), WIDE, HIGH, first, how_many, turned);
    int once = 0, there = 0;
    for (int y = 0; y < 90; y++) for (int x = 0; x < WIDE; x++) if (x >= 10 && y >= 10 && x < 60 && y < 60) { there++; once += how_many[at(x, y)] == 1 + (x >= 20 && y >= 20 && x + y + 1 < 60); } else once -= how_many[at(x, y)] != 0;
    check(once == there, "two triangles that share an edge leave no pixel of it out, and none lies on both");
    check(first[at(50, 20)] == 0 && first[at(20, 50)] == 1 && first[at(5, 5)] == NOBODY, "of each pixel it is known which lies there first");
    check(turned[at(50, 20)] == TURNS_RIGHT && turned[at(21, 21)] == (TURNS_RIGHT | TURNS_LEFT), "and whether another lies there the other way round, as on what is used mirrored");
    check(first[at(WIDE - 1, 101)] == 3 && first[at(2, 101)] == 3, "what goes beyond the picture comes in again on the other side");
    const bool had_card = card() != NULL;
    triangles_on(those, 0, WIDE, HIGH, first, how_many, turned);
    check(first[at(50, 20)] == NOBODY && !how_many[at(50, 20)] && (card() != NULL) == had_card, "without any triangle nobody lies anywhere, and the card goes on working");
}

/* ---- Stairs ---- */

/* A dark field below a line that rises by one pixel in five, with bare steps; and a white field whose corner is a right angle. */
static bool is_below(int x, int y) { return 5 * (y - 60) > x; }
static void paint_stairs(void)
{
    for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) if (is_below(x, y)) paint(picture, x, y, 40, 60, 90); else paint(picture, x, y, 200, 180, 90);
    for (int y = 0; y < 30; y++) for (int x = 0; x < 80; x++) grey(picture, x, y, 230);
}

/* How far, in pixels, the border lies off a straight line at most: where the column's colors pass the middle. */
static double off_the_line(const rgba *p)
{
    double most = 0;
    for (int x = 40; x < 160; x++) {
        double at_y = 0;
        for (int y = 60 + x / 5 - 6; y < 60 + x / 5 + 8; y++) at_y += (200 - p[at(x, y)][0]) / 160.0;
        most = fmax(most, fabs(60 + x / 5 + 8 - at_y - (60.5 + x / 5.0 + 0.1)));
    }
    return most;
}

static void of_stairs(void)
{
    paint_stairs();
    all_one_piece();
    smoothed_along(&all_of, made);
    const double before = off_the_line(picture), after = off_the_line(made);
    if (after > 0.13) printf("  the border is off its line by %.2f pixels, and was by %.2f\n", after, before);
    check(before > 0.35 && after <= 0.13, "the steps of an edge are gone: it goes straight on");
    bool sharp = true, far_same = true;
    for (int x = 40; x < 160; x++) for (int y = 60 + x / 5 - 9; y < 60 + x / 5 + 12; y++) {
        const int from_line = abs(5 * (y - 60) - x) / 5;
        if (from_line > 2) far_same &= !off(made[at(x, y)], picture[at(x, y)]);
    }
    for (int x = 40; x < 160; x++) { const int y = 60 + x / 5; sharp &= made[at(x, y - 2)][0] >= 195 && made[at(x, y + 3)][0] <= 45; }
    check(sharp && far_same, "it is as sharp as it was: two pixels beside it nothing has changed");
    check(off(made[at(77, 27)], picture[at(77, 27)]) <= 12 && off(made[at(82, 32)], picture[at(82, 32)]) <= 12 && !off(made[at(74, 24)], picture[at(74, 24)]), "a corner stays one");
    bool straight_same = true;
    for (int x = 10; x < 60; x++) for (int y = 26; y < 34; y++) straight_same &= !off(made[at(x, y)], picture[at(x, y)]);
    check(straight_same, "an edge that goes straight along the pixels has no steps, and stays bit by bit");

    /* Half of it may not be touched, and has a color that must not come over. */
    for (int y = 0; y < HIGH; y++) for (int x = 100; x < WIDE; x++) { pieces[at(x, y)] = y < 100 ? 0 : 2; paint(picture, x, y, 255, 0, 255); }
    smoothed_along(&all_of, made);
    bool kept = true, clean = true;
    for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) { if (x >= 100) kept &= !memcmp(made[at(x, y)], picture[at(x, y)], sizeof(rgba)); else clean &= made[at(x, y)][1] >= 60; }
    check(kept, "what is not to be touched stays bit by bit, and so does another piece whose own edges are clean,");
    check(clean, "and none of their color comes over");
}

/* A seam, a row of thin stitches beside an edge with stairs: it goes along with it, and what is smoothed along it would run into one line. */
static void of_a_seam(int darker, int beside, const char *what)
{
    enum { STITCH = 8, STITCH_AND_GAP = 13 };
    paint_stairs();
    for (int x = 0; x < WIDE; x++) if (x % STITCH_AND_GAP < STITCH && 60 + x / 5 - beside > 32) paint(picture, x, 60 + x / 5 - beside, 200 - darker, 180 - darker, 90 - darker);
    all_one_piece();
    smoothed_along(&all_of, made);
    double palest = 1, darkest = 0;
    for (int x = 40; x < 160; x++) {
        double ink = 0;
        const int along = x % STITCH_AND_GAP;
        for (int y = 60 + x / 5 - beside - 2; y <= 60 + x / 5 - beside + 1; y++) ink += (200 - made[at(x, y)][0]) / (double)darker;
        if (along == STITCH / 2) palest = fmin(palest, ink);
        if (along == (STITCH + STITCH_AND_GAP) / 2) darkest = fmax(darkest, ink);
    }
    if (palest < 0.8 || darkest > 0.15) printf("  the palest stitch has %.2f of its ink, and the darkest gap %.2f of it\n", palest, darkest);
    check(palest >= 0.8 && darkest <= 0.15, what);
    check(made[at(100, 60 + 100 / 5)][0] != picture[at(100, 60 + 100 / 5)][0], "while the edge beside it loses its stairs");
}

/* An ink line, two pixels thick, that rises by one in four, on cloth. */
static void of_ink_lines(void)
{
    enum { INK = 25, CLOTH = 200 };
    for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) { const int from = y - 60 - x / 4; grey(picture, x, y, from == 0 || from == 1 ? INK : CLOTH); }
    all_one_piece();
    smoothed_along(&all_of, made);
    int palest = 0, steps_before = 0, steps_after = 0;
    double least = 1e9, most = 0;
    for (int x = 40; x < 160; x++) {
        int darkest = 255;
        double ink = 0;
        for (int y = 50 + x / 4; y < 72 + x / 4; y++) { darkest = min(darkest, made[at(x, y)][0]); ink += (CLOTH - made[at(x, y)][0]) / (double)(CLOTH - INK); }
        palest = max(palest, darkest);
        least = fmin(least, ink); most = fmax(most, ink);
        for (int y = 50 + x / 4; y < 72 + x / 4; y++) { steps_before = max(steps_before, abs(picture[at(x, y)][0] - picture[at(x + 1, y)][0])); steps_after = max(steps_after, abs(made[at(x, y)][0] - made[at(x + 1, y)][0])); }
    }
    if (palest > INK + 20 || least < 1.8 || most > 2.2) printf("  the line is %d at its palest, and from %.2f to %.2f pixels thick\n", palest, least, most);
    check(steps_before == CLOTH - INK && steps_after <= 90, "a thin ink line loses its stairs too,");
    check(palest <= INK + 20, "and stays as black as it was");
    check(least >= 1.8 && most <= 2.2, "and as thick");

    /* A ring of ink, as small as a link of a chain: the way of its edge turns from pixel to pixel. */
    enum { RING = 14, MX = 90, MY = 80, AROUND = 72 };
    for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) { const double away = sqrt((x - MX) * (x - MX) + (y - MY) * (y - MY)); grey(picture, x, y, away >= RING - 1 && away < RING + 1 ? INK : CLOTH); }
    smoothed_along(&all_of, made);
    palest = 0;
    for (int i = 0; i < AROUND; i++) {
        int darkest = 255;
        for (double away = RING - 3; away <= RING + 3; away += 0.25) darkest = min(darkest, made[at((int)floor(MX + away * cos(i * 6.2831853 / AROUND) + 0.5), (int)floor(MY + away * sin(i * 6.2831853 / AROUND) + 0.5))][0]);
        palest = max(palest, darkest);
    }
    if (palest > INK + 20) printf("  the ring is %d at its palest\n", palest);
    check(palest <= INK + 20, "a small ring of ink is as black all round as it was");

    /* Beside the same ring as it would be drawn without stairs: each pixel as much ink as the ring covers of it. */
    enum { FINE = 16 };
    double off_before = 0, off_after = 0, steep_ideal = 0, steep_after = 0;
    static double ideal[PIXELS];
    for (int y = MY - 2 * RING; y < MY + 2 * RING; y++) for (int x = MX - 2 * RING; x < MX + 2 * RING; x++) {
        int covers = 0;
        for (int k = 0; k < FINE * FINE; k++) { const double away = hypot(x - MX + (k % FINE + 0.5) / FINE - 0.5, y - MY + (k / FINE + 0.5) / FINE - 0.5); covers += away >= RING - 1 && away < RING + 1; }
        ideal[at(x, y)] = CLOTH - (double)(CLOTH - INK) * covers / (FINE * FINE);
        off_before += pow(picture[at(x, y)][0] - ideal[at(x, y)], 2);
        off_after += pow(made[at(x, y)][0] - ideal[at(x, y)], 2);
    }
    for (int y = MY - 2 * RING + 1; y < MY + 2 * RING - 1; y++) for (int x = MX - 2 * RING + 1; x < MX + 2 * RING - 1; x++) {
        steep_ideal += hypot(ideal[at(x + 1, y)] - ideal[at(x - 1, y)], ideal[at(x, y + 1)] - ideal[at(x, y - 1)]);
        steep_after += hypot(made[at(x + 1, y)][0] - made[at(x - 1, y)][0], made[at(x, y + 1)][0] - made[at(x, y - 1)][0]);
    }
    const double nearer = sqrt(off_after / off_before), steep = steep_after / steep_ideal;
    if (nearer > 0.85 || fabs(steep - 1) > 0.03) printf("  it is off that by %.2f times what it was, and %.3f times as steep\n", nearer, steep);
    check(nearer <= 0.85, "it is nearer to a ring that was drawn without stairs,");
    check(fabs(steep - 1) <= 0.03, "and as steep at its edges as that one, neither softer nor harder");
}

/* ---- Banding and noise ---- */

static void of_evening(void)
{
    /* Slowly brighter from left to right, in steps of 3 levels every 12 pixels, and with noise; an ink line goes down through it. */
    for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) grey(picture, x, y, x == 90 ? 20 : 80 + 3 * (x / 12) + (int)(3 * by_chance()) - 1);
    all_one_piece();
    smoothed_even(&all_of, made);
    int steps_before = 0, steps_after = 0;
    bool line = true;
    for (int y = 10; y < HIGH - 10; y++) for (int x = 10; x < WIDE - 10; x++) {
        if (x == 90) line &= !memcmp(made[at(x, y)], picture[at(x, y)], sizeof(rgba)) && made[at(89, y)][0] >= 95;
        if (x >= 89 && x <= 90) continue;
        steps_before = max(steps_before, abs(picture[at(x + 1, y)][0] - picture[at(x, y)][0]));
        steps_after = max(steps_after, abs(made[at(x + 1, y)][0] - made[at(x, y)][0]));
    }
    check(steps_before >= 5 && steps_after <= 1, "bands and noise go over evenly, by one level from pixel to pixel");
    check(line, "an ink line across it is the same bit by bit, and nothing of it runs out");
}

/* ---- Faults ---- */

static struct tile_flaws faults[TILES];
static struct tile_flaws faults_together(void)
{
    struct tile_flaws sum = { 0 };
    smoothed_along(&all_of, made);
    flaws_in(&all_of, made, faults);
    for (int i = 0; i < TILES; i++) for (int k = 0; k < (int)(sizeof sum / sizeof(int)); k++) ((int *)&sum)[k] += ((const int *)&faults[i])[k];
    return sum;
}

static void of_faults(void)
{
    all_one_piece();
    paint_stairs();
    struct tile_flaws f = faults_together();
    check(f.asked == PIXELS, "every pixel is looked at once, those of the tiles that are cut off too");
    check(f.stairs > 100 && !f.bands && !f.scratches, "stairs are found as stairs");
    check(faults[at(100, 75) % WIDE / TILE + 75 / TILE * ACROSS].stairs > 10 && !faults[TILES - 1].stairs, "in the tiles where they are");

    for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) grey(picture, x, y, 80 + 3 * (x / 16));
    f = faults_together();
    check(f.bands > 11 * (HIGH - 10) && !f.stairs && !f.scratches, "steps of three levels on a flat place are bands");

    for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) grey(picture, x, y, 80 + (x == 50 && y > 40 && y <= 70 ? 10 : 0));
    f = faults_together();
    check(f.scratches >= 28 && f.scratches <= 32 && !f.bands, "a faint thin line of 30 pixels is a scratch");

    for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) grey(picture, x, y, 80 + (y == 60 + x / 7 ? 10 : 0));
    f = faults_together();
    check(!f.scratches, "one that goes on across the whole cloth is a pleat");

    for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) grey(picture, x, y, 80 + 2 * ((x / 4 + y / 4) % 2));
    f = faults_together();
    check(f.borders_by >= f.borders * 2 * LEVEL && !f.inside_by && f.borders, "what jumps only from one packed block to the next is told from what is inside of one");
}

/* ---- What came back from somewhere ---- */

static void paint_by_chance(rgba *p) { for (int i = 0; i < PIXELS; i++) paint(p, i % WIDE, i / WIDE, (int)(256 * by_chance()), (int)(256 * by_chance()), (int)(256 * by_chance())); }

static void of_what_came_back(void)
{
    static int64_t apart[TILES][WAYS_MOVED];
    static struct tile_tones tones_is[TILES];
    static uint8_t asked[PIXELS];
    const struct painted before = { picture, NULL, WIDE, HIGH }, after = { other, NULL, WIDE, HIGH };
    paint_by_chance(picture);
    for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) memcpy(other[at(x, y)], picture[at(max(x - 1, 0), min(y + 2, HIGH - 1))], sizeof(rgba));
    moved_by(&before, &after, apart);
    const int right_one_up_two = (MOST_MOVED - 2) * (2 * MOST_MOVED + 1) + MOST_MOVED + 1;
    check(!apart[ACROSS + 1][right_one_up_two] && apart[ACROSS + 1][WAYS_MOVED / 2] > 0, "what has moved by some pixels lies there again without a difference");

    memcpy(other, picture, sizeof other);
    for (int y = 40; y < 50; y++) for (int x = 40; x < 50; x++) { asked[at(x, y)] = 1; grey(other, x, y, 0); }
    other[at(35, 35)][1] ^= 16;
    tones_of(&before, &after, asked, TILE, tones_is);
    const struct tile_tones *t = &tones_is[ACROSS + 1], *beside = &tones_is[ACROSS + 2];
    check(t->asked.pixels == 100 && t->beside.pixels == TILE * TILE - 100 && t->beside_by == 16, "a change is told apart by whether it was asked for");
    check(t->asked.after[0] < t->asked.before[0] && !t->asked.after[0] && t->beside.after[0] == t->beside.before[0] && !beside->asked.pixels && !beside->beside_by, "and how much color it has where it was asked for, before and after");

    /* A line of ink, 1 pixel wide, down through what was asked for; and the same gone soft over 3 pixels. */
    for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) { grey(picture, x, y, x == 45 ? 30 : 120); grey(other, x, y, abs(x - 45) <= 1 ? 90 : 120); }
    tones_of(&before, &after, asked, TILE, tones_is);
    check(t->on_lines == 3 * 10 && t->lines_before == 3 * 10 * 90 * LEVEL && t->lines_after == 3 * 10 * 30 * LEVEL, "how much a line and its two sides stand out is counted where it was asked for: here a third is left of it");
}

/* ---- Smaller sizes ---- */

static void of_smaller_sizes(void)
{
    enum { HALF_WIDE = WIDE / 2, HALF_HIGH = HIGH / 2 };
    static rgba was_small[HALF_WIDE * HALF_HIGH], is_small[HALF_WIDE * HALF_HIGH];
    for (int i = 0; i < PIXELS; i++) grey(picture, i % WIDE, i / WIDE, 100);
    memcpy(other, picture, sizeof other);
    for (int i = 0; i < HALF_WIDE * HALF_HIGH; i++) { const rgba c = { 103, 97, 100, 77 }; memcpy(was_small[i], c, sizeof c); }    /* the game's own filter gives somewhat else than the mean */
    for (int y = 20; y < 24; y++) for (int x = 20; x < 24; x++) grey(other, x, y, 200);
    other[at(41, 40)][0] = 0;
    smaller_of(picture, other, was_small, (struct sizes){ WIDE, HIGH, HALF_WIDE, HALF_HIGH }, is_small);
    int changed = 0;
    for (int i = 0; i < HALF_WIDE * HALF_HIGH; i++) changed += memcmp(is_small[i], was_small[i], sizeof(rgba)) != 0;
    const uint8_t *all_four = is_small[10 * HALF_WIDE + 10], *one_of_four = is_small[20 * HALF_WIDE + 20];
    check(changed == 5, "in the next smaller size only those pixels change that a changed one goes into");
    check(abs(all_four[0] - 202) <= 1 && abs(all_four[1] - 199) <= 1 && all_four[3] == 77, "where all four changed it goes along with them, and its alpha stays");
    check(one_of_four[0] < 103 && one_of_four[0] > 85 && one_of_four[1] == 97, "and where one of them did, by a quarter of the light in that color alone");
}

int main(void)
{
    of_cover();
    of_borders();
    of_triangles();
    of_stairs();
    of_a_seam(45, 5, "a seam beside an edge keeps its stitches, and the gaps between them");
    of_a_seam(25, 3, "and so does a faint one that is close to it");
    of_ink_lines();
    of_evening();
    of_faults();
    of_what_came_back();
    of_smaller_sizes();
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
