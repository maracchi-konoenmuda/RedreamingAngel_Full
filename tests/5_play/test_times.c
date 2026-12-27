/* test_times.c: checks what the viewer says of how long its pictures take, against the clock and against each other.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"

static const double PICTURE = 1000 / 60.0;    /* ms */

struct spent { double usual, worst, at; };    /* ms, ms, and s since the counting began */
struct times {
    int pictures, too_long;
    double seconds, a_second;
    struct spent apart, computer, card;
};

static struct spent spent(const char **at, const char *what)
{
    struct spent s = { 0 };
    char form[64];
    sprintf_s(form, sizeof form, "%s %%lf ms worst %%lf ms at %%lf s", what);
    *at = *at ? strstr(*at, what) : NULL;
    check(*at && sscanf(*at, form, &s.usual, &s.worst, &s.at) == 3, what);
    return s;
}

/* As written the nth time, counted from 0. */
static struct times times_written(int nth)
{
    struct times t = { 0 };
    const char *at = nth_shown("pictures ", nth);
    check(at && sscanf(at, "pictures %d in %lf s, %lf a second, %d too long", &t.pictures, &t.seconds, &t.a_second, &t.too_long) == 4, "the pictures are counted");
    t.apart = spent(&at, "apart");
    t.computer = spent(&at, "computer");
    t.card = spent(&at, "card");
    return t;
}

int main(void)
{
    const wchar_t *data = made_up_data("times");
    for (int who = 0; who < THREE; who++) write_character(data, who, 1, NO_FAULT);

    /* The computer's own sound card has a hidden run keep the clock's time. No song is begun, so nothing is heard. */
    show("times", data, "0 size 1600 900\n0 card real\n0.5 times\n2.5 times\n2.6 picture stage\n3 times\n");
    struct times first = times_written(0), t = times_written(1), with_a_file = times_written(2);
    check(first.pictures == 30 && t.pictures == 120, "it counts each picture once, and begins anew each time");
    check(t.seconds > 1.9 && t.seconds < 2.1 && fabs(t.a_second * t.seconds - t.pictures) < 1, "by the clock");
    check(fabs(t.apart.usual - PICTURE) < 0.8 && t.apart.worst >= t.apart.usual, "pictures are as far apart as the clock says");
    check(t.computer.usual > 0.01 && t.computer.usual < PICTURE / 2, "waiting does not count as the computer's work");
    check(t.card.usual > 0.001 && t.card.usual < PICTURE && t.card.worst >= t.card.usual, "the graphics card says how long it took");
    check(t.apart.at >= 0 && t.apart.at <= t.seconds && t.card.at >= 0 && t.card.at <= t.seconds, "the worst has its moment");
    check((t.too_long > 0) == (t.apart.worst > PICTURE), "a picture takes too long when there cannot be 60 a second");
    check(with_a_file.apart.worst > t.apart.usual, "a picture that is saved takes longer");

    /* A jump far from any key frame, to where nothing is decoded yet. */
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%s", data, REHEARSAL);
    write_a_video(path, &(struct made_up_video){ .width = 1920, .height = 1080, .frames = 160, .rate = 60 });
    with_video = 1;
    show("times-jump", data, "0.1 times\n0.1 key F7\n0.1 key F7\n0.2 times\n");
    struct times jumped = times_written(1);
    check(jumped.apart.worst > 2 * PICTURE && jumped.computer.worst < jumped.apart.worst / 2, "waiting for the video's frame after a jump does not count as work either");
    return finish();
}
