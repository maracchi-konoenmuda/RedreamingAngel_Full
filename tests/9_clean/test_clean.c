/* test_clean.c: has build\tools\clean.exe look for faults in a made-up cloth and mend it, and looks at the colors that come out; and at them on her, in the viewer.
 * In:     build/tools/clean.exe, build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#define HERE L"build\\tests\\clean"
#define FOLDER "build\\tests\\clean"
#include "made_up_cloth.h"
#include "../shared/compiled_code.h"
#include "../5_play/made_up_hall.h"

/* ---- What is mended, and what stays ---- */

static void of_mending(void)
{
    check(mend_by("texture made_up_cloth\nmend along 48 60 40 100  the edge\n"), "a line of the text is carried out, and its file is as form and reader say");
    const int there = changed_in(48, 60, 88, 160), round = changed_in(48 - ROUND, 60 - ROUND, 88 + ROUND, 160 + ROUND);
    check(there > 40 && changed_in_all() == round, "inside of it the stairs are changed, and beyond it nothing but a soft edge of three pixels, bit by bit");
    bool even = true;
    for (int x = 52; x < 84; x++) { double at_y = 0; for (int y = 74; y < 100; y++) at_y += (LIGHT[0] - mended[0][y * SIDE + x][0]) / (double)(LIGHT[0] - DARK[0]); even &= fabs(100 - at_y - (74.6 + x / 5.0)) < 0.2; }
    check(even, "its edge goes straight on");

    /* The smaller sizes: only what a changed pixel goes into, and as those went. */
    bool only_these = true, same_way = true;
    int smaller = 0;
    for (int size = 1; size < SIZES; size++) for (int y = 0; y < side_of(size); y++) for (int x = 0; x < side_of(size); x++) {
        if (!is_changed(size, x, y)) continue;
        smaller++;
        only_these &= is_changed(size - 1, 2 * x, 2 * y) || is_changed(size - 1, 2 * x + 1, 2 * y) || is_changed(size - 1, 2 * x, 2 * y + 1) || is_changed(size - 1, 2 * x + 1, 2 * y + 1);
        double before = 0, after = 0;
        for (int i = 0; i < 4; i++) { const int at = (2 * y + i / 2) * side_of(size - 1) + 2 * x + i % 2; before += sizes[size - 1][at][0] / 4.0; after += mended[size - 1][at][0] / 4.0; }
        const double went = mended[size][y * side_of(size) + x][0] - was_at(size, x, y)[0];
        if (fabs(after - before) > 8) same_way &= went * (after - before) > 0;
    }
    check(smaller > 0 && only_these, "in the smaller sizes only those pixels are different that a changed one goes into");
    check(same_way, "and they went brighter or darker as those did");

    static color of_place[SIDE * SIDE];
    memcpy(of_place, mended[0], sizeof of_place);

    check(mend_by("# all of it\ntexture made_up_cloth\nmend along all  everything\n"), "all of a texture can be asked for");
    bool as_whole = true;
    for (int y = 60; y < 160; y++) for (int x = 48; x < 88; x++) as_whole &= !memcmp(mended[0][y * SIDE + x], of_place[y * SIDE + x], sizeof(color));
    check(as_whole, "a place that is asked for alone is mended as with all the rest,");
    check(changed_on(&PANEL) > 100 && changed_on(&STRAP) > 40, "then every piece is mended,");
    check(!changed_on(&LOCK) && !changed_on(&SKIN_THERE), "but neither hair nor skin");
    check(changed_in(PANEL.right, 20, PANEL.right + GAP, 170) > 0 && !changed_in(PANEL.right + GAP, 0, STRAP.left - GAP, SIDE), "its colors go on into the gap beside it, so that no seam shows, and end there");

    check(mend_by("texture made_up_cloth\nleave piece 60 30  not this one\nmend along all  everything\n") && !changed_on(&PANEL) && changed_on(&STRAP) > 40, "a piece that is to be left alone is");
    check(mend_by("texture made_up_cloth\nleave 144 16 96 48  not here\nmend along all  everything\n") && !changed_in(144, 16, 240, 64) && changed_in(144, 64, 240, 112) > 10, "and so is a rectangle");
}

static void of_slips(void)
{
    static const struct { const char *look, *says, *what; } SLIPS[] = {
        { "texture made_up_shoe\nleave all  why\n", "Nobody wears a texture called made_up_shoe", "a name that nobody wears" },
        { "texture made_up_cloth\nmend along 200 200 100 100  too far\n", "goes beyond its 256 by 256 pixels", "a place beyond the texture" },
        { "texture made_up_cloth\nleave piece 128 128  the gap\nmend along all  edges\n", "at pixel 128, 128 lies no cloth", "a piece where there is none" },
        { "texture made_up_cloth\nmend sharper all  edges\n", "line 2: mend needs along or even", "a way of mending that is not known" },
        { "mend along all  edges\n", "line 1: a line \"texture\" has to come before", "a line without a texture" },
        { "texture made_up_cloth\nmend along 10 10 20  short\n", "line 2: it has to say where", "a place without its height" },
        { "texture made_up_cloth\nmend along all\n", "line 2: it has to say what lies there", "a line that does not say what for" },
        { "texture made_up_cloth\nleave all  all\n", "nothing to do", "a text that mends nothing" },
    };
    for (int i = 0; i < _countof(SLIPS); i++) {
        char what[128];
        forget(L"slip");
        const bool said_it = clean(SLIPS[i].look, "--into " FOLDER "\\slip") != 0 && strstr(said, SLIPS[i].says);
        if (!said_it) printf("  it said: %s\n", said);
        sprintf_s(what, sizeof what, "%s is refused, it is said why, and nothing is left behind", SLIPS[i].what);
        check(said_it && GetFileAttributesW(HERE L"\\slip") == INVALID_FILE_ATTRIBUTES && GetFileAttributesW(HERE L"\\slip.part") == INVALID_FILE_ATTRIBUTES, what);
    }
}

/* ---- The survey ---- */

static void of_the_survey(void)
{
    char why[REASON_ROOM];
    rgba *close_up = NULL;
    int wide = 0, high = 0;
    forget(L"survey");
    check(clean("texture made_up_cloth\nleave 144 16 96 96  the strap\n", "--survey --into " FOLDER "\\survey") == 0, "the survey runs");
    check(file_has(HERE L"\\survey\\survey.txt", "stairs along an edge     made_up_cloth") && file_has(HERE L"\\survey\\survey.html", "Eldreda, default outfit: stairs along an edge"), "it lists the stairs, and whose they are");
    check(png_read(HERE L"\\survey\\place-01.png", &close_up, &wide, &high, why) && wide == 2 * high + 16, "with a close-up, as it is and as it would be");
    int grey = 0, cloth = 0, different = 0;
    for (int i = 0; close_up && i < high * high; i++) {
        const uint8_t *is = close_up[i / high * wide + i % high], *made = close_up[i / high * wide + i % high + high + 16];
        grey += is[0] == 128 && is[1] == 128 && is[2] == 128;
        cloth += !memcmp(is, DARK, 3) || !memcmp(is, LIGHT, 3);
        different += memcmp(is, made, 3) != 0;
    }
    check(cloth > 0 && grey > 0 && cloth + grey == high * high && different > 0 && different < cloth / 4, "that shows cloth, and grey for all that is never touched");
    free(close_up);
    forget(L"mended");
    check(compile_folder(FOLDER "\\survey") == 0, "what it writes for the dance's look.c compiles");
    check(clean("", "--look " FOLDER "\\survey\\look.c --into " FOLDER "\\mended") == 0 && open_mended(HERE L"\\mended\\made_up_cloth.colors") && changed_on(&PANEL) > 40, "and its calls can be carried out as they are");
}

/* ---- Trials, and places that are used twice ---- */

static void of_trials(void)
{
    static const char TRIAL[] = "texture made_up_cloth\nmend along all  a trial\n";
    write_file(HERE, L"trial.look", TRIAL, strlen(TRIAL));
    forget(L"mended");
    check(clean("texture made_up_cloth\nleave piece 60 30  never\n", "--look " FOLDER "\\trial.look --into " FOLDER "\\mended") == 0 && open_mended(HERE L"\\mended\\made_up_cloth.colors") && !changed_on(&PANEL) && changed_on(&STRAP) > 40,
          "what the dance's own text leaves alone is left alone by the text of a trial too");

    strap_twice = true;
    write_her();
    forget(L"survey"); forget(L"twice");
    check(clean("texture made_up_cloth\nleave piece 60 30  not this\n", "--survey --into " FOLDER "\\survey") == 0 && file_has(HERE L"\\survey\\survey.txt", ", used twice, once mirrored"), "of cloth that is used twice the survey says so");
    check(clean("texture made_up_cloth\npainted 150 20 80 80 twice  a finer weave\n", "--ask") == 0 && strstr(said, "used twice, once mirrored"), "and so does what is put together for a model");
    check(clean("texture made_up_cloth\npainted 20 20 80 80 twice-not  a finer weave\n", "--ask") == 0 && !strstr(said, "used"), "but not of the rest");
    forget(L"twice-not");
    strap_twice = false;
    write_her();
}

/* ---- In the viewer ---- */

/* Of the pixels that the cleaned colors change on the plain floor: the share that they change the same way on the ray-traced stage. */
static double changed_alike(const struct picture *floor, const struct picture *floor_own, const struct picture *hall, const struct picture *hall_own)
{
    enum { CHANGED = 20, CHANGED_THERE = 8 };    /* of 255. The stage's haze makes differences smaller */
    int changed = 0, alike = 0;
    for (int y = 0; y < floor->height; y++) for (int x = 0; x < floor->width; x++) {
        const int here = pixel(floor, x, y)[1] - pixel(floor_own, x, y)[1], there = pixel(hall, x, y)[1] - pixel(hall_own, x, y)[1];
        if (abs(here) < CHANGED) continue;
        changed++;
        alike += here > 0 ? there > CHANGED_THERE : there < -CHANGED_THERE;
    }
    printf("cleaned: %d pixels change on the plain floor, and %d of them on the ray-traced stage\n", changed, alike);
    return changed > 50 ? alike / (double)changed : 0;
}

static void on_the_ray_traced_stage(void)
{
    write_hall(HERE);
    show("clean-hall", HERE, "0 key H\n0 wheel 8\n0 picture floor\n0 key F8\n0 write\n0 picture hall\n0 key C\n0 picture hall-own\n0 key F8\n0 picture floor-own\n");
    if (strstr(shown, "cannot trace rays")) {
        printf("Left out: no graphics card here traces rays, so there is no picture of the hall to look at.\n");
        return;
    }
    const struct picture floor = open_picture("floor"), floor_own = open_picture("floor-own"), hall = open_picture("hall"), hall_own = open_picture("hall-own");
    check(changed_alike(&floor, &floor_own, &hall, &hall_own) > 0.95, "C changes the colors on the ray-traced stage as on the plain floor");
}

static void of_the_viewer(void)
{
    dance_file = HERE L"\\dance.txt";
    static const char SCRIPT[] = "0 key H\n0 wheel 8\n0 write\n0 picture first\n0 key C\n0 write\n0 picture second\n0 key C\n0 picture third\n";
    write_text("");
    show("clean-without", HERE, SCRIPT);
    check(nth_shown("\ncolors of the game", 1) && !nth_shown("\ncolors cleaned", 0), "without a folder of cleaned colors there are only those of the game, whatever is pressed");
    const struct picture today = open_picture("first"), still = open_picture("second");
    check(same_picture(&today, &still), "and C changes nothing");
    mend_by("texture made_up_cloth\nmend along all  everything\n");
    write_text("clean-colors mended\n");
    show("clean-with", HERE, SCRIPT);
    const struct picture cleaned = open_picture("first"), own = open_picture("second"), again = open_picture("third");
    check(nth_shown("\ncolors cleaned", 0) && nth_shown("\ncolors of the game", 0) > nth_shown("\ncolors cleaned", 0), "with one the cleaned ones are seen, until C is pressed");
    check(!same_picture(&cleaned, &own) && same_picture(&own, &today), "with the colors of the game the picture is as it was without any others, bit by bit");
    check(same_picture(&again, &cleaned), "C once more, and the cleaned ones are back");

    on_the_ray_traced_stage();

    /* She gets another cloth of the same name: then the file was made from what is no longer worn. */
    sizes[0][0][0] ^= 2;
    write_her();
    show("clean-other", HERE, "0 write\n");
    check(nth_shown("damaged mended/made_up_cloth.colors: it was made from another texture", 0) && nth_shown("\ncolors of the game", 0), "colors that were made from another texture are not shown, and that is said");
    dance_file = NULL;
}

int main(void)
{
    begin_with_cloth();
    of_mending();
    of_slips();
    of_the_survey();
    of_trials();
    of_the_viewer();
    return finish();
}
