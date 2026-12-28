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
    free_result(&r);
    printf("  read 6 in 100 too far away: feet %.1f cm elsewhere, %.1f cm as they step, hips %.1f cm, and these go by %.2f cm a frame at most that they should not; %.1f cm and %.2f cm a frame by the reading alone\n", feet * 100, steps * 100, hips * 100, jumps * 100, by_reading * 100, jumps_read * 100);
    check(feet < 0.03 && steps < 0.06 && hips < 0.05 && by_reading > 0.06, "somebody whose feet stand is as far away as their soles are");
    check(jumps < 0.01 && jumps < jumps_read / 2, "and how far away they are does not jump, though the reading does within a frame");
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
