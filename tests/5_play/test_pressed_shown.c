/* test_pressed_shown.c: gives the viewer a file by which a made-up dancer's body gives way to one side, and looks in which outfit, in which dance and for how long it does.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. How the parts of a body give way is looked at in test_pressed_in.c */
#include "seen_dance.h"
#include "made_up_driving.h"
#include "made_up_further.h"

/* ---- A file by which all of her body goes aside, in every frame ---- */

static const double ASIDE = 0.1, SEEN_TO = 0.009;            /* m; so far, to her left; a pixel is 8 mm wide there */
enum { SIDES = 8, HER_HIPS = 1, HER_BODY = 0, AT_CHECKSUM = 16 };    /* corners of a box, and of a cage of one cell; the bone that the body hangs on; its number among the parts */

static uint32_t sum_in(const wchar_t *folder, const wchar_t *name)
{
    wchar_t path[MAX_PATH];
    uint32_t head[5] = { 0 };
    swprintf_s(path, MAX_PATH, L"%s\\%s", folder, name);
    FILE *file = _wfopen(path, L"rb");
    if (!file || fread(head, sizeof head, 1, file) != 1) { printf("cannot read %ls\n", path); exit(1); }
    fclose(file);
    return head[AT_CHECKSUM / 4];
}
/* own, in_default: the checksums of the dances that it is for. */
static void write_pressed(const wchar_t *folder, const wchar_t *name, const wchar_t *hers, uint32_t own, uint32_t in_default)
{
    static const double HALF[3] = { 0.3, 0.5, 0.2 }, HER_HALF[3] = { 0.2, 0.4, 0.1 };    /* m; of the cage and of the body in it */
    static const double STEP = 0.000005;                     /* m */
    file_size = 20;
    put_number(sum_in(folder, hers)); put_number(own); put_number(in_default);
    put_float(60); put_number(DANCE_FRAMES); put_number(HER_HIPS);
    put_number(2); put_number(2); put_number(2);
    put_number(SIDES); put_number(SIDES); put_number(DANCE_FRAMES);
    for (int n = 0; n < SIDES; n++) put_floats(3, (double[]){ n & 1 ? HALF[0] : -HALF[0], n & 2 ? HALF[1] : -HALF[1], n & 4 ? HALF[2] : -HALF[2] });
    for (uint32_t i = 0; i < SIDES; i++) {
        put_number(HER_BODY); put_number(i); put_number(0);
        for (int k = 0; k < 3; k++) put_float(0.5 + (i >> k & 1 ? 0.5 : -0.5) * HER_HALF[k] / HALF[k]);
        put_float(1);
    }
    for (uint32_t n = 0; n < SIDES; n++) put_number(n);
    for (uint32_t f = 0; f < DANCE_FRAMES; f++) { put_number(f); put_number(SIDES); }
    for (int i = 0; i < DANCE_FRAMES * SIDES; i++) put((int16_t[]){ (int16_t)(ASIDE / STEP), 0, 0 }, 3 * sizeof(int16_t));
    close_file("SUN PRES", 2);
    write_file(folder, name, file_bytes, file_size);
}
#define BESIDE_IT(name) L"6_characters_and_dance\\Eldreda." name L".pressed"
static const wchar_t *const HER_FILES[] = { BESIDE_IT(L"dance"), BESIDE_IT(L"Moonlit.dance"), BESIDE_IT(L"" FURTHER_NAME L".outfit") };
static void take_away(const wchar_t *folder) { for (int i = 0; i < _countof(HER_FILES); i++) { wchar_t path[MAX_PATH]; swprintf_s(path, MAX_PATH, L"%s\\%s", folder, HER_FILES[i]); DeleteFileW(path); } }
static void press_all(const wchar_t *folder)
{
    const uint32_t own = sum_in(folder, MADE_UP[ELDREDA].dance);
    write_pressed(folder, HER_FILES[0], MADE_UP[ELDREDA].file, own, 0);
    write_pressed(folder, HER_FILES[1], MADE_UP[ELDREDA].moonlit, sum_in(folder, MADE_UP[ELDREDA].moonlit_dance), own);
    write_pressed(folder, HER_FILES[2], FURTHER_FILE, 0, own);
}

/* ---- How far aside her body is seen ---- */

enum { MOST_SEEN = 8 };
struct seen { double edge[MOST_SEEN]; };                     /* m; the left edge of her body in each picture, on the stage */
static struct seen look(const char *name, const wchar_t *data, const char *script, int count)    /* its pictures are called 0, 1 and so on, and each is followed by a write */
{
    struct seen s = { 0 };
    show(name, data, script);
    const struct seen_camera c = camera_written(0);
    for (int i = 0; i < count; i++) {
        char picture[8];
        sprintf_s(picture, sizeof picture, "%d", i);
        struct picture p = open_picture(picture);
        const struct moment m = moment_written(i);
        const double *hips = m.her[ELDREDA].hips;
        double x = hips[0] + 0.6;
        while (x > hips[0] - 0.6 && color_at(&p, &c, x, hips[1] + 0.2, hips[2] + 0.1) == NONE) x -= 0.001;
        s.edge[i] = x;
        free(p.pixels);
    }
    return s;
}
static int is_aside(const struct seen *with, const struct seen *without, int i, double by)
{
    const double is = with->edge[i] - without->edge[i];
    if (!near_to(is, by, SEEN_TO)) printf("picture %d: %.4f m aside, and not %.4f\n", i, is, by);
    return near_to(is, by, SEEN_TO);
}

static void in_each_outfit(const wchar_t *data)
{
    static const char DANCES[] = "0 key F6\n1.5 picture 0\n1.5 write\n1.5 key F2\n1.5 picture 1\n1.5 write\n1.5 key F2\n1.5 picture 2\n1.5 write\n";
    dance_file = text_with_further(data, 0);
    take_away(data);
    const struct seen without = look("pressed-without", data, DANCES, 3);
    press_all(data);
    const struct seen with = look("pressed-with", data, DANCES, 3);
    check(!strstr(shown, "damaged "), "files for the dances that she dances are taken");
    check(is_aside(&with, &without, 0, ASIDE), "her body gives way in her default outfit");
    check(is_aside(&with, &without, 1, ASIDE), "in Moonlit");
    check(is_aside(&with, &without, 2, ASIDE), "and in her further outfit");

    new_try = 0.003;                                         /* another dance of the same name; the old files stay beside it */
    build_dance(ELDREDA, sum_in(data, MADE_UP[ELDREDA].file));
    write_file(data, MADE_UP[ELDREDA].dance, file_bytes, file_size);
    new_try = 0;
    const struct seen other = look("pressed-other", data, DANCES, 3);
    int told = 0;
    while (nth_shown("another dance", told)) told++;
    check(told == 3 && strstr(shown, "damaged 6_characters_and_dance/Eldreda.dance.pressed: it was worked out for another dance"), "of a file for another dance it says so, in each outfit, as all go by the default one's");
    check(is_aside(&other, &without, 0, 0.003) && is_aside(&other, &without, 1, 0.003) && is_aside(&other, &without, 2, 0.003), "and she dances on, and does not give way");
    dance_file = NULL;
}

/* The dance ends while something presses. */
static void as_the_dance_ends(const wchar_t *data)
{
    static const char ENDS[] = "0 key F6\n4.4 picture 0\n4.4 write\n4.575 picture 1\n4.575 write\n4.675 picture 2\n4.675 write\n4.775 picture 3\n4.775 write\n4.9 picture 4\n4.9 write\n";
    static const double UNTIL = 0.35, AFTER[] = { 0, 0.075, 0.175, 0.275, 0.4 };    /* s; so long she takes to come to stand; the pictures after the end of the dance, at 4.5 s */
    write_character(data, ELDREDA, 1, NO_FAULT);
    take_away(data);
    const struct seen without = look("pressed-ends-without", data, ENDS, _countof(AFTER));
    press_all(data);
    const struct seen with = look("pressed-ends", data, ENDS, _countof(AFTER));
    for (int i = 0; i < _countof(AFTER); i++) {
        const double share = fmin(AFTER[i] / UNTIL, 1);
        check(is_aside(&with, &without, i, ASIDE * (1 - share * share * (3 - 2 * share))), "as the dance ends her body comes back as softly as she comes to stand");
    }
}
/* She is driven out of a dance that is stopped. */
static void as_she_is_driven_away(const wchar_t *data)
{
    static const char DRIVEN[] = "0 key F6\n2 key Space\n2 key 1\n2 picture 0\n2 write\n2 press S\n2.0333 picture 1\n2.0333 write\n2.1667 picture 2\n2.1667 write\n2.6 picture 3\n2.6 write\n";
    write_legged(data, ELDREDA, 0);
    take_away(data);
    const struct seen without = look("pressed-driven-without", data, DRIVEN, 4);
    press_all(data);
    const struct seen with = look("pressed-driven", data, DRIVEN, 4);
    const struct moment last = moment_written(3);
    check(!strcmp(last.her[ELDREDA].does, "runs"), "the test itself: she runs");
    check(is_aside(&with, &without, 0, ASIDE), "while the dance is stopped her body stays as it is");
    const double soon = with.edge[1] - without.edge[1], later = with.edge[2] - without.edge[2];
    if (!(soon > 0.7 * ASIDE && later > 0.02 && later < soon - 0.01)) printf("%.4f and %.4f m aside\n", soon, later);
    check(soon > 0.7 * ASIDE && later > 0.02 && later < soon - 0.01, "as she sets out it comes back softly");
    check(is_aside(&with, &without, 3, 0), "until nothing of it is left");
}

int main(void)
{
    const wchar_t *data = made_up_data("pressed-shown");
    write_character(data, ELDREDA, 1, NO_FAULT);
    write_further(data);
    in_each_outfit(data);
    as_the_dance_ends(data);
    as_she_is_driven_away(data);
    return finish();
}
