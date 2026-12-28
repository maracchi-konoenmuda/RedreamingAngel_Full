/* test_camera_moves.c: a section whose video was filmed by a camera that drifts and slips is carried over to the same places as from one that stands still;
 *                      and how far away a dancer stands is taken from the line of their soles in the picture.
 * In:     build/carry.exe; made-up figures, what is read of made-up dancers, and their outlines
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#define OWN_FOLDER "camera-moves"
#include "run_carry.h"

static struct result still;

static void remove_file(const wchar_t *name) { wchar_t path[MAX_PATH]; swprintf_s(path, MAX_PATH, L"%s\\%s", HERE, name); DeleteFileW(path); }

/* The most that the ball of a foot, or the hips, lie elsewhere over the floor than from a camera that stands still, m, between two moments of the section. */
static double elsewhere(const struct result *r, int bone, double from, double to)
{
    double most = 0;
    for (int who = 0; who < THREE; who++) for (int f = frame_at(from); f <= frame_at(to); f++) {
        struct place way = off(bone_at(r, who, 0, f, bone), bone_at(&still, who, 0, f, bone));
        most = max(most, hypot(way.x, way.z));
    }
    return most;
}
static double feet_elsewhere(const struct result *r) { return max(elsewhere(r, TOE, 0.4, 3.6), elsewhere(r, TOE + RIGHT, 0.4, 3.6)); }

static void a_camera_that_moves(void)
{
    they = (struct changes){ .camera_drifts = 8, .camera_slips = 0.1 };
    write_readings();
    check(carry("not-said") == 0 && strstr(said, "taken as still"), "without a file of how the camera moved it is taken as still, and it says so");
    struct result r = carried("not-said");
    double unsaid = feet_elsewhere(&r);
    free_result(&r);

    write_camera_moves();
    check(carry("said") == 0 && strstr(said, "followed as it moved"), "a section of a camera that drifts and slips is carried over");
    r = carried("said");
    double feet = feet_elsewhere(&r), hips = elsewhere(&r, PELVIS, 0.4, 3.6), turned = 0;
    for (int who = 0; who < THREE; who++) for (int f = frame_at(0.4); f <= frame_at(3.6); f += 5) {
        struct posed a = pose(&r, who, 0, f), b = pose(&still, who, 0, f);
        turned = max(turned, turned_off(&a, HEAD, then(b.round[HEAD], undone(built[HEAD].round))));
    }
    free_result(&r);
    printf("  a camera that drifts by 8 pixels and slips by 10 cm: feet %.2f cm elsewhere, hips %.2f cm, heads turned by %.2f degrees; %.1f cm if it is not said\n", feet * 100, hips * 100, turned, unsaid * 100);
    check(feet < 0.02 && hips < 0.02 && unsaid > 0.04, "feet and hips come to the same places on the floor");
    check(turned < 0.5, "and nobody is tilted by it");

    check(carry_with("", "--earlier Two", "earlier") == 0, "an earlier reading is put right too");
    r = carried("earlier");
    double earlier = feet_elsewhere(&r);
    free_result(&r);
    printf("  from an earlier reading %.2f cm\n", earlier * 100);
    check(earlier < 0.02, "and comes to the same places");

    write_file(HERE, L"camera-moves.txt", "10 0 0 0 0 0 0\n9 0 0 0 0 0 0\n", 34);
    check(carry("wrong-file") != 0 && strstr(said, "camera-moves.txt: its line 2"), "a file that cannot be used is refused, and it says where it is wrong");
    remove_file(L"camera-moves.txt");
    they = (struct changes){ 0 };
    write_readings();
}

/* ---- Outlines ---- */

/* Of each dancer in each picture only the soles, an oval 9 cm wide and 24 cm long about the middle between ankle and ball. */
static uint8_t mask[540][960];
static uint32_t runs[540 * 960];
static uint8_t outlines[32 << 20];
static void write_outlines_of_soles(void)
{
    size_t size = 20;
    int head[3] = { (int)(atof(READING_BEGINS) * 60 + 0.5), PICTURES, THREE };
    memcpy(outlines + size, head, sizeof head); size += sizeof head;
    for (int who = 0; who < THREE; who++, size += 64) { memset(outlines + size, 0, 64); strcpy_s((char *)outlines + size, 64, MADE_UP[who].name); }
    for (int p = 0; p < PICTURES; p++) for (int who = 0; who < THREE; who++) {
        double t = picture_seconds(p);
        struct dancing d = they_dance(t);
        memset(mask, 0, sizeof mask);
        for (int right = 0; right < 2; right++) for (int i = -40; i <= 40; i++) for (int k = -60; k <= 60; k++) {
            double x = i / 40.0, y = k / 60.0, seen[3];
            struct place ankle = d.at[right * J_RIGHT + J_FOOT], ball = d.at[right * J_RIGHT + J_BALL], ahead = one_long((struct place){ ball.x - ankle.x, 0, ball.z - ankle.z });
            if (x * x + y * y > 1) continue;
            double over_x = 0.045 * x * ahead.z + 0.12 * y * ahead.x, over_z = -0.045 * x * ahead.x + 0.12 * y * ahead.z;
            seen_by_moving_camera((double[]){ MADE_UP[who].mark[0] / atof(STUDIO_LARGER) + (ankle.x + ball.x) / 2 + over_x, ball.y - 0.035, MADE_UP[who].mark[1] / atof(STUDIO_LARGER) + (ankle.z + ball.z) / 2 + over_z }, t, seen);
            int column = (int)((seen[0] / seen[2] * FOCAL + MIDDLE[0]) / 2), row = (int)((seen[1] / seen[2] * FOCAL + MIDDLE[1]) / 2);
            if (column >= 0 && column < 960 && row >= 0 && row < 540) mask[row][column] = 1;
        }
        uint32_t count = 0, length = 0;
        uint8_t inside = 0;
        for (int i = 0; i < 540 * 960; i++, length++) if (mask[0][i] != inside) { runs[count++] = length; length = 0; inside = !inside; }
        runs[count++] = length;
        if (size + (count + 1) * 4 > sizeof outlines) { printf("the made-up outlines are too large\n"); exit(1); }
        memcpy(outlines + size, &count, 4);
        memcpy(outlines + size + 4, runs, count * 4);
        size += (count + 1) * 4;
    }
    uint32_t after_mark[3] = { 1, (uint32_t)size, made_up_checksum(outlines + 20, size - 20) };
    memcpy(outlines, "SUN OUTL", 8);
    memcpy(outlines + 8, after_mark, sizeof after_mark);
    write_file(HERE, L"7_read_again\\Two\\dancers.outlines", outlines, size);
}

/* m a frame: how much quicker or slower than they should somebody's hips come nearer or go away. */
static double quickest_wrong(const struct result *r)
{
    double most = 0;
    for (int who = 0; who < THREE; who++) for (int f = frame_at(0.4); f < frame_at(3.6); f++) {
        double was = bone_at(&still, who, 0, f + 1, PELVIS).z - bone_at(&still, who, 0, f, PELVIS).z, is = bone_at(r, who, 0, f + 1, PELVIS).z - bone_at(r, who, 0, f, PELVIS).z;
        most = max(most, fabs(is - was));
    }
    return most;
}

/* While they stand aside the AI model has them 6 in 100 too far away, as in a turn. */
static void how_far_away_by_the_soles(void)
{
    they = (struct changes){ .camera_drifts = 8, .camera_slips = 0.1, .wrong_away = 0.06, .wrong_from = 2.05, .wrong_until = 2.6 };
    write_readings();
    write_camera_moves();
    check(carry("by-reading") == 0 && strstr(said, "there are no outlines"), "without outlines it goes by the reading alone, and it says so");
    struct result r = carried("by-reading");
    double by_reading = max(feet_elsewhere(&r), elsewhere(&r, PELVIS, 0.4, 3.6)), jumps_read = quickest_wrong(&r);
    free_result(&r);
    write_outlines_of_soles();
    check(carry("by-soles") == 0 && strstr(said, "their soles where these stand"), "with outlines it goes by the soles of the shoes");
    r = carried("by-soles");
    double feet = max(elsewhere(&r, TOE, 2.1, 2.6), elsewhere(&r, TOE + RIGHT, 1.5, 3.1)), steps = feet_elsewhere(&r), hips = elsewhere(&r, PELVIS, 0.4, 3.6), jumps = quickest_wrong(&r);    /* while each stands, and on their way too */
    free_result(&r);
    printf("  read 6 in 100 too far away: feet %.1f cm elsewhere, %.1f cm as they step, hips %.1f cm, and these go by %.2f cm a frame at most that they should not; %.1f cm and %.2f cm a frame by the reading alone\n", feet * 100, steps * 100, hips * 100, jumps * 100, by_reading * 100, jumps_read * 100);
    check(feet < 0.03 && steps < 0.06 && hips < 0.05 && by_reading > 0.06, "somebody whose feet stand is as far away as their soles are");
    check(jumps < 0.01 && jumps < jumps_read, "and how far away they are jumps less than by the reading, which has them 17 cm elsewhere within a frame");

    const char *frames = reading_frames;
    reading_frames = "1-2";
    more_text = "reading 210-569 " READING_BEGINS " 7_read_again/Two dancers.outlines\n";
    write_text();
    check(carry_with("", "--earlier Two", "by-named") == 0 && strstr(said, "their soles where these stand"), "a reading that the dance's text names has its soles seen too");
    more_text = "";
    reading_frames = frames;
    r = carried("by-named");
    double named = max(elsewhere(&r, TOE, 2.1, 2.6), elsewhere(&r, TOE + RIGHT, 1.5, 3.1));
    free_result(&r);
    printf("  a reading that the text names: feet %.1f cm elsewhere\n", named * 100);
    check(named < 0.03, "and they stand as far away as those say");
    remove_file(L"7_read_again\\Two\\dancers.outlines");
    remove_file(L"camera-moves.txt");
    they = (struct changes){ 0 };
}

int main(void)
{
    make_all();
    remove_file(L"7_read_again\\Two\\dancers.outlines");
    remove_file(L"camera-moves.txt");
    check(carry("still") == 0, "a section is carried over from a camera that stands still");
    still = carried("still");
    if (!still.movements[0].at) { check(0, "with a movement"); return 1; }
    a_camera_that_moves();
    how_far_away_by_the_soles();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
