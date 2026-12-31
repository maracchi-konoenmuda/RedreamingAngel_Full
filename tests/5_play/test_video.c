/* test_video.c: the rehearsal video beside the dance: always the frame of the dance's moment.
 * In:     build\RedreamingAngel.exe and a data folder made up here, with a video in which every frame says its number
 * Out:    what failed; ends with 1 if anything did */
#include "seen_dance.h"
#include <stdarg.h>

enum { FRAMES = 240, RATE = 60 };    /* 4 s, so that it ends before the dance does */
static const struct made_up_video REHEARSED = { .width = 320, .height = 180, .frames = FRAMES, .rate = RATE, .key_every = 48, .second = 1 };
static const double WHOLE = 4.85;    /* s; the timeline goes from 0 to here, from 16 pixels right of the window's left to 16 left of its right */

struct area { int left, top, width, height; };
static const struct area IN_SMALL_WINDOW = { 0, 110, 320, 180 };    /* 640 by 400: the video's own size, in the middle of the height */

/* The number that a frame says, read from its ten squares; -1 if it cannot be read. */
static int number_seen(const struct picture *p, struct area a)
{
    int number = 0, white = 0;
    for (int square = 0; square < SQUARES; square++) {
        int x = a.left + (2 * (square % SQUARES_BESIDE) + 1) * a.width / (2 * SQUARES_BESIDE), y = a.top + (2 * (square / SQUARES_BESIDE) + 1) * a.height / 8;
        const unsigned char *at = pixel(p, x, y);
        int light = at[0] > 200 && at[1] > 200 && at[2] > 200;
        if (!light && (at[0] > 55 || at[1] > 55 || at[2] > 55)) return -1;
        white += light;
        if (square < NUMBER_BITS) number |= light << square;
    }
    return white % 2 ? -1 : number;
}

/* ---- Runs that look again and again ---- */

static char script[65536];
static const char *looks[512];    /* what each is to show */
static int look_count;

static void add(const char *line, ...)
{
    va_list values;
    va_start(values, line);
    size_t used = strlen(script);
    vsprintf_s(script + used, sizeof script - used, line, values);
    strcat_s(script, sizeof script, "\n");
    va_end(values);
}
static void begin(void)
{
    script[0] = 0;
    look_count = 0;
    add("0 size 640 400");
}
/* A picture, and the moment that the song has in it. */
static void look(double at, const char *what)
{
    add("%.6f picture look-%d\n%.6f write", at, look_count, at);
    looks[look_count++] = what;
}

/* The frame that belongs to a moment of the song, as the moment is written: with four digits. */
static int frame_of(double at, const struct made_up_video *v)
{
    int frame = (int)floor(at * v->rate / max(1, v->rate_below) + 0.01);
    return min(frame, v->frames - 1);
}
/* What is to be seen for it. */
static int seen_for(int frame, const struct made_up_video *v) { return frame >= v->gap_from && frame < v->gap_to ? v->gap_from - 1 : frame; }

/* Every look shows the frame of its moment, the dancers are in the same one, and the viewer says which frame it is. */
static void run_looks(const char *name, const wchar_t *data, const struct made_up_video *v, int may_be_off)
{
    show(name, data, script);
    for (int i = 0; i < look_count; i++) {
        char file[32];
        int written = -1;
        sprintf_s(file, sizeof file, "look-%d", i);
        struct picture p = open_picture(file);
        struct moment m = moment_written(i);
        const char *line = nth_shown("\nvideo ", i);
        if (line) sscanf(line, "\nvideo shown frame %d", &written);
        int seen = number_seen(&p, IN_SMALL_WINDOW), wanted = seen_for(frame_of(m.at, v), v);
        int together = m.at < DANCED_FROM || m.at > DANCED_FROM + DANCE_SECONDS || strcmp(m.her[0].does, "dances") || all_dance_at(&m, m.at, 0.0005);
        int right = seen >= 0 && abs(seen - wanted) <= may_be_off && seen_for(written, v) == seen && abs(written - frame_of(m.at, v)) <= may_be_off && together;
        if (!right) printf("%s, look %d: frame %d is seen and %d written at %.4f s, not %d\n", name, i, seen, written, m.at, wanted);
        check(right, looks[i]);
        free(p.pixels);
    }
}

/* ---- One clock ---- */

static void plays_with_the_dance(const wchar_t *data)
{
    begin();
    look(0, "at first the video's first frame lies beside the dance");
    add("0 key F6");
    look(0.1, "it plays with the dance");
    look(1.23, "and goes on so");
    add("2 key Space");
    look(2.5, "it halts with the dance");
    add("2.6 key Space");
    look(3, "and goes on with it");
    run_looks("video-plays", data, &REHEARSED, 0);
    check(near_to(moment_written(1).at, 0.1, 0.0002) && near_to(moment_written(3).at, 2, 0.0002) && near_to(moment_written(4).at, 2.4, 0.0002), "the video does not hold up a hidden run");
}

static void steps(const wchar_t *data)
{
    enum { STEPS = 110, SEEN_EVERY = 11 };    /* further back than what is kept, and over two key frames */
    begin();
    add("0 key F6\n3.4 key Space");
    for (int i = 0; i < 2 * STEPS; i++) {
        double at = 3.5 + i / 60.0;
        add("%.6f key %c", at, i < STEPS ? ',' : '.');
        if (i % SEEN_EVERY == 0 || i == STEPS - 1 || i == 2 * STEPS - 1) look(at, i < STEPS ? "every step back shows the frame before" : "every step on shows the next frame");
    }
    run_looks("video-steps", data, &REHEARSED, 0);
    check(near_to(moment_written(look_count - 1).at, 3.4, 0.0002) && near_to(moment_written(look_count / 2 - 1).at, 3.4 - STEPS / 60.0, 0.0002), "as many steps on as back come to the same frame");
}

static void slow_motion(const wchar_t *data)
{
    begin();
    add("0 key F6\n1 key -");
    look(1.5, "at half speed the video is as slow as the dance");
    look(1.516667, "at half speed a frame is seen twice");
    add("2 key -");
    look(3, "at a quarter too");
    look(3.05, "at a quarter too");
    add("3.1 key =\n3.1 key =");
    look(3.6, "and at full speed again");
    run_looks("video-slow", data, &REHEARSED, 0);
    check(near_to(moment_written(0).at, 1.25, 0.0002) && near_to(moment_written(2).at, 1.75, 0.0002), "the dance is slow");
}

static void repeats(const wchar_t *data)
{
    begin();
    add("0 key F7\n0 key R\n0 key Space");    /* One, from 0.5 to 2.5 s */
    for (int round = 0; round < 2; round++)
        for (int i = -2; i < 3; i++) look(2 * (round + 1) + i / 60.0, "where a section is repeated its last frame is followed by its first");
    look(5, "and it goes on so");
    add("5 key -");
    for (int i = -3; i < 4; i++) look(7 + i / 60.0, "so it is in slow motion");    /* at 5 s it is halfway, so at half speed it is there 2 s later */
    run_looks("video-repeats", data, &REHEARSED, 0);
    check(near_to(moment_written(0).at, 0.5 + 2 - 2 / 60.0, 0.0003) && near_to(moment_written(3).at, 0.5 + 1 / 60.0, 0.0003), "the section is repeated");
    check(near_to(moment_written(look_count - 7).at, 2.5 - 1.5 / 60, 0.0005) && near_to(moment_written(look_count - 1).at, 0.5 + 1.5 / 60, 0.0005), "also in slow motion");
}

static double x_of(double at) { return 16 + at * (640 - 32) / WHOLE; }

static void jumps(const wchar_t *data)
{
    begin();
    add("0 key F6\n0.2 key F7");
    look(0.2, "F7 shows the frame at the next section's beginning at once");
    add("0.3 key F7");
    look(0.3, "and so it does once more");
    look(0.4, "from there it plays on");
    add("0.5 press Shift\n0.5 key F7\n0.5 release Shift");
    look(0.5, "Shift+F7 shows the frame where the section begins");
    add("1.5 key F6");
    look(1.5, "F6 shows the first frame");
    look(1.6, "and plays on from it");
    add("1.7 mouse down %d 350", (int)x_of(3.5));
    look(1.7, "a click on the timeline shows the frame of its moment");
    add("1.8 mouse to %d 350\n1.8 mouse to %d 350\n1.8 mouse to %d 350", (int)x_of(1), (int)x_of(3.9), (int)x_of(2.1));
    look(1.8, "a drag shows the frame of where it has come to");
    add("1.9 mouse to %d 350", (int)x_of(0.7));
    look(1.9, "also backwards");
    add("2 mouse up %d 350", (int)x_of(0.7));
    look(2.3, "let go, it plays on from there");
    run_looks("video-jumps", data, &REHEARSED, 0);
    check(moment_written(1).at > 2.49 && moment_written(4).at == 0 && near_to(moment_written(7).at, 2.1, 0.01) && near_to(moment_written(8).at, 0.7, 0.01), "the jumps go where they are meant to");
}

static void beyond_its_end(const wchar_t *data)
{
    begin();
    add("0 key F6");
    look(3.983333, "the last frame comes");
    look(4.2, "and stays while the dance goes on");
    look(4.7, "and once it is over");
    look(5.5, "and long after");
    add("6 key F6\n7 mouse down %d 350", (int)x_of(4.4));
    look(7, "a jump beyond the end shows the last frame too");
    add("7.1 mouse up %d 350\n7.2 key F6", (int)x_of(4.4));
    look(7.2, "and one can go back from there");
    run_looks("video-ends", data, &REHEARSED, 0);
    check(moment_written(1).at > 4.1 && moment_written(4).at > 4.3 && moment_written(5).at == 0, "the video is shorter than the song");
}

static void hides_and_comes_back(const wchar_t *data)
{
    begin();
    add("0 key F6");
    look(0.5, "it plays");
    add("1 key F5\n3 key F5");
    look(3, "shown again, it is at the dance's moment at once");
    look(3.1, "and goes on from there");
    add("3.2 key F5\n3.3 key F6\n3.4 key F5");
    look(3.4, "also after a jump while it was hidden");
    add("3.5 key H");
    look(3.5, "H leaves it where it is");
    run_looks("video-again", data, &REHEARSED, 0);
}

static void other_rates(const wchar_t *data, const wchar_t *path)
{
    static const struct made_up_video RATES[] = {
        { .width = 320, .height = 180, .frames = 120, .rate = 30, .key_every = 30 },
        { .width = 320, .height = 180, .frames = 96, .rate = 24000, .rate_below = 1001 },
    };
    for (int i = 0; i < _countof(RATES); i++) {
        write_a_video(path, &RATES[i]);
        begin();
        add("0 key F6");
        look(0.016667, "a video with fewer frames a second");
        look(0.05, "shows each for longer");
        look(2.2, "and keeps in step with the dance");
        add("2.3 key F6");
        look(2.3, "also after a jump back");
        add("3.3 key F7\n3.4 key Space\n3.4 key ,");
        look(3.4, "and after a step");
        run_looks(i ? "video-24" : "video-30", data, &RATES[i], 0);
    }
}

/* Where frames are left out, the one before them stays until the next one's time. The key frames lie so that a jump into the gap comes from before it. */
static void left_out(const wchar_t *data, const wchar_t *path)
{
    static const struct made_up_video GAP = { .width = 320, .height = 180, .frames = FRAMES, .rate = RATE, .key_every = 48, .gap_from = 125, .gap_to = 140 };
    write_a_video(path, &GAP);
    begin();
    add("0 key F6");
    look(1, "a video that leaves frames out");
    look(2.066667, "shows the last one before the gap");
    look(2.1, "goes on showing it in the gap");
    look(2.316667, "up to its end");
    look(2.333333, "and then the next one at its own time");
    add("2.4 key Space\n2.4 key F6\n2.5 mouse down %d 350\n2.5 key Space", (int)x_of(2.2));
    look(2.5, "so it does after a jump into the gap");
    add("2.6 mouse up %d 350\n2.7 mouse down %d 350\n2.7 mouse up %d 350", (int)x_of(2.2), (int)x_of(2.4), (int)x_of(2.4));
    add("2.7 key Space");
    for (int i = 0; i < 24; i++) {
        double at = 2.8 + i / 60.0;
        add("%.6f key ,", at);
        if (i % 3 == 0) look(at, "and stepping back into it");
    }
    run_looks("video-gap", data, &GAP, 0);
}

/* By the clock of a real sound card. The song is silent, so nothing is heard. */
static void real_card(const wchar_t *data)
{
    begin();
    add("0 card real\n0.1 key F6");
    for (int i = 1; i <= 12; i++) look(0.1 + i / 7.0, "it keeps in step with a real sound card");
    add("1.9 key F7");
    look(1.9, "after a jump it is the frame of where the song has come to meanwhile");
    look(2.1, "after a jump it is the frame of where the song has come to meanwhile");
    run_looks("video-real", data, &REHEARSED, 1);
}

/* A file of the last run, or of one that is going on. */
static size_t read_whole(const char *name, uint8_t *bytes, size_t room)
{
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%hs", place, name);
    FILE *file = _wfopen(path, L"rb");
    size_t size = file ? fread(bytes, 1, room, file) : 0;
    if (file) fclose(file);
    return size;
}

/* How often moments were written down so far, in a run that is still going on. */
static int moments_so_far(void)
{
    static char text[65536];
    size_t size = read_whole("shown.txt", (uint8_t *)text, sizeof text - 1);
    text[size] = 0;
    int count = 0;
    for (const char *at = text; (at = strstr(at, "moment ")) != NULL; at++) count++;
    return count;
}

/* Writes over the whole video once the viewer has shown its first look. Ends with 1 if that was done before the second. */
static DWORD WINAPI spoil(void *path)
{
    static const char NOTHING[4096] = { 0 };
    for (int tries = 0; tries < 1000 && moments_so_far() < 1; tries++) Sleep(5);
    HANDLE file = CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, FILE_FLAG_WRITE_THROUGH, NULL);
    if (file == INVALID_HANDLE_VALUE) return 0;
    DWORD size = GetFileSize(file, NULL), done;
    for (DWORD at = 0; at < size; at += sizeof NOTHING) WriteFile(file, NOTHING, min((DWORD)sizeof NOTHING, size - at), &done, NULL);
    CloseHandle(file);
    return moments_so_far() == 1;
}

/* The disk may halt at any time, or the file go away: once the viewer runs, it has no need of it. */
static void needs_no_disk(const wchar_t *data, wchar_t *path)
{
    begin();
    add("0 card real\n0 key F6");
    look(0.1, "the video plays");
    add("1.5 key F7");
    look(1.6, "and goes on after a jump, though its file is written over");
    DeleteFileW(L"build\\tests\\video-no-disk\\shown.txt");
    CreateDirectoryW(L"build\\tests\\video-no-disk", NULL);
    swprintf_s(place, MAX_PATH, L"build\\tests\\video-no-disk");
    HANDLE thread = CreateThread(NULL, 0, spoil, path, 0, NULL);
    run_looks("video-no-disk", data, &REHEARSED, 1);
    DWORD spoiled = 0;
    WaitForSingleObject(thread, INFINITE);
    GetExitCodeThread(thread, &spoiled);
    CloseHandle(thread);
    check(spoiled, "its file can be written over while the viewer runs");
    write_a_video(path, &REHEARSED);
}

/* ---- What is not to change ---- */

/* The video has a loud sound of its own. */
static void sounds_like_the_song_alone(const wchar_t *data, const wchar_t *path)
{
    static const char HEARD[] = "0 record heard\n0 key F6\n1 key F7\n2 write\n";
    static uint8_t with[1 << 20], without[1 << 20];
    write_a_song(data, 0, 1);
    show("video-heard", data, HEARD);
    size_t size = read_whole("heard.raw", with, sizeof with), loud = 0;
    check(strstr(shown, "video shown") != NULL, "the video plays");
    DeleteFileW(path);
    show("video-not-heard", data, HEARD);
    size_t same = read_whole("heard.raw", without, sizeof without);
    for (size_t i = 0; i < size; i++) loud += with[i] != 0;
    check(size == same && !memcmp(with, without, size) && loud > SONG_RATE, "the song alone is heard, sample for sample");
    write_song(data, 0);
}

static struct picture alone;    /* the dance as it is where there is no video */

/* H, as the names of files that cannot be used lie over the picture. */
static const char LOOKS_ALONE[] = "0 key F6\n1 key H\n1 picture bare\n1.1 key F5\n1.1 write\n1.2 key F5\n1.2 key Space\n1.3 picture halted\n";

static void without_the_file(const wchar_t *data, const wchar_t *path)
{
    DeleteFileW(path);
    show("video-missing", data, LOOKS_ALONE);
    alone = open_picture("bare");
    struct moment m = moment_written(0);
    check(strstr(shown, "missing 1_source/rehearsal.mp4\n") && strstr(shown, "\nvideo none\n"), "a video that is not there is named");
    check(all_dance_at(&m, 1.1, 0.0005), "the dance goes on without it, also when F5 is pressed");
}

static void hidden(const wchar_t *data)
{
    show("video-hidden", data, "0 key F5\n0 key F6\n1 write\n1 key H\n1 picture bare\n1 key F5\n1 picture beside\n");
    struct picture bare = open_picture("bare"), beside = open_picture("beside");
    check(strstr(shown, "\nvideo hidden\n") != NULL, "F5 hides the video");
    check(same_picture(&bare, &alone), "then the dance fills the window, as without a video");
    check(!same_picture(&beside, &alone), "F5 brings it back");
    free(bare.pixels);
    free(beside.pixels);
}

/* A file that is no video that can be shown: the dance has the window for itself. */
static void cannot_use(const char *name, const wchar_t *data, const char *what)
{
    show(name, data, LOOKS_ALONE);
    struct picture bare = open_picture("bare");
    struct moment m = moment_written(0);
    const char *said = strstr(shown, "damaged 1_source/rehearsal.mp4: ");
    int once = said && said[32] > ' ' && !strstr(said + 1, "damaged ");
    if (!once || !strstr(shown, "\nvideo none\n") || !same_picture(&bare, &alone)) printf("%s: %.400s\n", name, shown);
    check(once && strstr(shown, "\nvideo none\n") && same_picture(&bare, &alone) && all_dance_at(&m, 1.1, 0.0005), what);
    free(bare.pixels);
}

static void damaged(const wchar_t *data, const wchar_t *path)
{
    static const char NO_VIDEO[] = "This is no video.";
    write_file(data, REHEARSAL, NO_VIDEO, sizeof NO_VIDEO);
    cannot_use("video-text", data, "a file that is no video is told, and the dance fills the window");
    write_file(data, REHEARSAL, NO_VIDEO, 0);
    cannot_use("video-empty", data, "so is an empty one");
    write_a_video(path, NULL);
    cannot_use("video-sound", data, "and one with sound only");
}

/* The video plays, and from its third second on it can no longer be shown. */
static void breaks_later(const wchar_t *data, const wchar_t *path)
{
    static const struct made_up_video LARGE = { .width = 320, .height = 180, .frames = 120, .rate = RATE, .broadcast = 1 }, SMALL = { .width = 160, .height = 120, .frames = 120, .rate = RATE, .broadcast = 1 };
    static const wchar_t *const PARTS[] = { L"build\\tests\\video-data\\large.ts", L"build\\tests\\video-data\\small.ts" };
    write_a_video(PARTS[0], &LARGE);
    write_a_video(PARTS[1], &SMALL);
    join_videos(path, PARTS[0], PARTS[1]);
    show("video-breaks", data, "0 key F6\n0.5 write\n1.9 write\n1.966667 write\n2.1 write\n2.6 key H\n3 picture broken\n3 write\n3.1 key F6\n3.2 key F5\n4.1 write\n");
    struct picture broken = open_picture("broken");
    struct moment later = moment_written(4), anew = moment_written(5);
    const char *said = strstr(shown, "damaged 1_source/rehearsal.mp4: "), *none = strstr(shown, "\nvideo none\n");
    check(strstr(shown, "\nvideo shown frame 30\n") != NULL, "a video that can be decoded only at first plays at first");
    check(strstr(shown, "\nvideo shown frame 114\n") && strstr(shown, "\nvideo shown frame 118\n") && said && strstr(shown, "frame 118\n") < said, "and up to where it breaks, however early that is noticed");
    check(said && none && said < none && !strstr(said + 1, "damaged "), "then what is wrong is told, once");
    check(all_dance_at(&later, 3, 0.0005) && all_dance_at(&anew, 1, 0.0005), "the dance goes on without it");
    DeleteFileW(path);
    show("video-not-there", data, "0 key F6\n2.6 key H\n3 picture alone\n");
    struct picture without = open_picture("alone");
    check(same_picture(&broken, &without), "and fills the window");
    free(broken.pixels);
    free(without.pixels);
}

/* ---- Where it lies ---- */

enum { NARROWEST_SEEN = 46 };    /* pixels; in a smaller one a square is no wider than a few pixels, and its corners have the colors of what is beside them too */
enum { SEEN_FRAME = 17 };    /* its upper corners and its lower right one are white, its lower left one red */
static const unsigned char BACKGROUND[3] = { 14, 14, 14 };

static int is_background(const struct picture *p, int x, int y) { return !memcmp(pixel(p, x, y), BACKGROUND, 3); }
static int is_bright(const struct picture *p, int x, int y, int red_too)
{
    const unsigned char *at = pixel(p, x, y);
    return at[2] > 150 && (red_too ? at[0] < 100 : at[0] > 150);
}

/* Each corner is a pixel of the video, and what is beside it is not. */
static int lies_at(const struct picture *p, struct area a)
{
    int right = a.left + a.width - 1, below = a.top + a.height - 1, middle = a.left + a.width / 10;
    return is_bright(p, a.left, a.top, 0) && is_bright(p, right, a.top, 0) && is_bright(p, a.left, below, 1) && is_bright(p, right, below, 0)
        && (!a.left || is_background(p, a.left - 1, a.top)) && (right + 1 >= p->width / 2 || is_background(p, right + 1, a.top))
        && (!a.top || is_background(p, middle, a.top - 1)) && (below + 1 >= p->height || is_background(p, middle, below + 1));
}

/* Worked out by hand: half of the window, 16:9, in the middle of the height; or higher, so far as the timeline (94 pixels) is out of its way. */
static const struct { int width, height; struct area video; } WINDOWS[] = {
    { 1280, 720, { 0, 180, 640, 360 } }, { 640, 400, { 0, 110, 320, 180 } }, { 1920, 1080, { 0, 270, 960, 540 } },
    { 800, 1400, { 0, 587, 400, 225 } },     /* high */
    { 1600, 600, { 0, 56, 800, 450 } },      /* moved up */
    { 1600, 500, { 39, 0, 722, 406 } },      /* and smaller than its half */
    { 300, 120, { 52, 0, 46, 26 } },
    { 400, 94, { 0 } }, { 200, 60, { 0 } }, { 30, 400, { 0, 196, 15, 8 } }, { 1, 300, { 0 } }, { 3, 2, { 0 } },    /* nothing can be seen of it, or hardly */
};

static void lies_in_the_left_half(const wchar_t *data)
{
    char with[2048] = "0 key F6\n0.283333 key Space\n0.3 write\n0.3 key H\n";
    for (int i = 0; i < _countof(WINDOWS); i++)
        sprintf_s(with + strlen(with), sizeof with - strlen(with), "%d size %d %d\n%d picture at-%d\n", i + 1, WINDOWS[i].width, WINDOWS[i].height, i + 1, i);
    show("video-places", data, with);
    char seventeenth[32];
    sprintf_s(seventeenth, sizeof seventeenth, "video shown frame %d\n", SEEN_FRAME);
    check(strstr(shown, seventeenth) != NULL, "the frame with bright corners is shown");
    for (int i = 0; i < _countof(WINDOWS); i++) {
        char name[16], what[96];
        const struct area *a = &WINDOWS[i].video;
        sprintf_s(name, sizeof name, "at-%d", i);
        sprintf_s(what, sizeof what, "in a window of %d by %d it has its place in the left half", WINDOWS[i].width, WINDOWS[i].height);
        struct picture p = open_picture(name);
        int right = p.width == WINDOWS[i].width && p.height == WINDOWS[i].height;
        if (a->width >= NARROWEST_SEEN) right = right && lies_at(&p, *a);
        /* Nothing but the background is around it, neither of the video nor of the dance. */
        for (int y = 0; right && y < p.height; y++) for (int x = 0; x < p.width / 2; x++) {
            int inside = x >= a->left && x < a->left + a->width && y >= a->top && y < a->top + a->height;
            if (!inside && !is_background(&p, x, y)) { printf("%s: something at %d, %d\n", name, x, y); right = 0; break; }
        }
        check(right, what);
        free(p.pixels);
    }
}

/* Its colors are those that the textbook gives, and at its own size its edges are sharp. */
static void has_its_colors(const wchar_t *data)
{
    show("video-colors", data, "0 size 640 400\n0 key F6\n0.283333 key Space\n0.3 picture own\n0.4 size 302 300\n0.4 picture smaller\n");
    struct picture p = open_picture("own");
    for (int i = 0; i < PATCH_COUNT; i++) {
        const struct patch *patch = &PATCHES[i];
        const unsigned char *at = pixel(&p, (2 * i + 1) * 320 / 12, 110 + 135);
        int right = abs(at[2] - patch->red) <= 6 && abs(at[1] - patch->green) <= 6 && abs(at[0] - patch->blue) <= 6;
        if (!right) printf("color %d is %d %d %d\n", i, at[2], at[1], at[0]);
        check(right, "a color is as the video has it");
    }
    check(pixel(&p, 63, 130)[1] > 225 && pixel(&p, 64, 130)[1] < 30, "at its own size it is sharp to the pixel");
    free(p.pixels);

    /* 151 wide, the first square, white, goes to 30.2, and black follows: a fifth of pixel 30 is white. The place of its middle would say black. */
    p = open_picture("smaller");
    int light = pixel(&p, 30, 120)[1];
    if (abs(light - 51) > 12) printf("a fifth white is %d\n", light);
    check(abs(light - 51) <= 12, "made smaller, a pixel is the mean of all that lies in it");
    free(p.pixels);
}

/* The dance has the right half; its camera sees as much sideways as in a 16:9 picture of that width. */
static void dances_in_the_right_half(const wchar_t *data)
{
    static const struct { int width, height; double high; } SIZES[] = { { 1280, 720, 360 }, { 800, 1400, 225 }, { 1600, 300, 300 } };    /* high: what the lens reaches over */
    write_character(data, ELDREDA, 1, NO_FAULT);
    for (int i = 0; i < _countof(SIZES); i++) {
        char lines[256];
        sprintf_s(lines, sizeof lines, "0 size %d %d\n0 key F6\n1.5 key Space\n1.6 key H\n1.6 picture dances\n1.6 write\n", SIZES[i].width, SIZES[i].height);
        show("video-dance", data, lines);
        struct picture p = open_picture("dances"), half = right_half(&p);
        struct seen_camera c = camera_written(0);
        double view = 2 * atan(tan(16.0755 * 3.14159265358979 / 360) * p.height / SIZES[i].high) * 180 / 3.14159265358979;
        check(near_to(c.view, view, 0.051), "the view that is written reaches over the whole height");
        c.view = view;
        double x = hips_x(ELDREDA, 1.5), z = hips_z(ELDREDA, 1.5) + 0.1;
        int right = color_at(&half, &c, x - 0.15, 1, z) == RED && color_at(&half, &c, x + 0.15, 1, z) == CYAN
                 && color_at(&half, &c, x - 0.3, 1, z) == NONE && color_at(&half, &c, x + 0.3, 1, z) == NONE;
        check(right, "she dances in the right half, where the camera sees her there");
        free(p.pixels);
        free(half.pixels);
    }
    write_character(data, ELDREDA, 0, NO_FAULT);
}

int main(void)
{
    const wchar_t *data = made_up_data("video");
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%s", data, REHEARSAL);
    write_a_video(path, &REHEARSED);
    with_video = 1;
    plays_with_the_dance(data);
    steps(data);
    slow_motion(data);
    repeats(data);
    jumps(data);
    beyond_its_end(data);
    hides_and_comes_back(data);
    real_card(data);
    needs_no_disk(data, path);
    lies_in_the_left_half(data);
    has_its_colors(data);
    dances_in_the_right_half(data);
    sounds_like_the_song_alone(data, path);
    without_the_file(data, path);
    damaged(data, path);
    breaks_later(data, path);
    write_a_video(path, &REHEARSED);
    hidden(data);
    other_rates(data, path);
    left_out(data, path);
    free(alone.pixels);
    return finish();
}
