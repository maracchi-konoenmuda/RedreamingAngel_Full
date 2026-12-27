/* test_video.c: the rehearsal video beside the dance: always the frame of the dance's moment.
 * In:     build\RedreamingAngel.exe and a data folder made up here, with a video in which every frame says its number
 * Out:    what failed; ends with 1 if anything did */
#include "seen_dance.h"

enum { FRAMES = 240, RATE = 60 };    /* 4 s, so that it ends before the dance does */
static const struct made_up_video REHEARSED = { .width = 320, .height = 180, .frames = FRAMES, .rate = RATE };

struct area { int left, top, width, height; };
static const struct area IN_FIRST_WINDOW = { 0, 180, 640, 360 };    /* 1280 by 720: half as wide, 16:9, in the middle of its height */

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

/* The frame of a moment of the song, as the moment is written: with four digits. */
static int frame_of(double at, double rate, int frames)
{
    int frame = (int)floor(at * rate + 0.01);
    return min(frame, frames - 1);
}

/* Compares picture <name> with the moment that was written down the nth time. */
static void right_frame(const char *name, int nth, const char *what)
{
    struct picture p = open_picture(name);
    struct moment m = moment_written(nth);
    int seen = number_seen(&p, IN_FIRST_WINDOW), wanted = frame_of(m.at, RATE, FRAMES);
    if (seen != wanted) printf("%s: frame %d at %.4f s, not %d\n", name, seen, m.at, wanted);
    check(seen == wanted, what);
    free(p.pixels);
}

static void plays_with_the_dance(const wchar_t *data)
{
    show("video-plays", data,
        "0 picture start\n0 write\n"
        "0 key Space\n0.1 picture early\n0.1 write\n1.23 picture later\n1.23 write\n2 key Space\n2.5 picture halted\n2.5 write\n");
    right_frame("start", 0, "at first the video's first frame lies beside the dance");
    right_frame("early", 1, "it plays with the dance");
    right_frame("later", 2, "and goes on so");
    right_frame("halted", 3, "it halts with the dance");
}

int main(void)
{
    const wchar_t *data = made_up_data("video");
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%s", data, REHEARSAL);
    write_a_video(path, &REHEARSED);
    with_video = 1;
    plays_with_the_dance(data);
    return finish();
}
