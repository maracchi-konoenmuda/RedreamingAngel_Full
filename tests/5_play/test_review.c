/* test_review.c: steps by frame, slows down and repeats a section, all of a made-up dance, and looks at the list of keys.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"

static const double FRAME = 1 / 60.0;

struct now { char song[16], clock[16], repeat[64], section[64]; double at, heard, speed, hips; int bar, beat, frame; };

/* What was written down the nth time, counted from 0; hips: x of Eldreda's. */
static struct now now_written(int nth)
{
    struct now n = { 0 };
    const char *at = nth_shown("\nsong ", nth);
    int read = at ? sscanf(at, "\nsong %15s %lf heard %lf by %15s\nspeed %lf repeat %63[^\n]", n.song, &n.at, &n.heard, n.clock, &n.speed, n.repeat) : 0;
    const char *hips = at ? strstr(at, " hips ") : NULL, *bar = at ? strstr(at, "\nbar ") : NULL;
    read += hips ? sscanf(hips, " hips %lf", &n.hips) : 0;
    read += bar ? sscanf(bar, "\nbar %d beat %d time %*s frame %d marker %*d section %63[^\n]", &n.bar, &n.beat, &n.frame, n.section) : 0;
    check(read == 11, "song, dancers and timeline are written down");
    return n;
}

static int near_to(double a, double b, double by) { return fabs(a - b) <= by; }

/* The song's moment and Eldreda's place agree; her hips go to the right and evenly, with 0.5 m/s from 0.5 s on. */
static int dances_at(const struct now *n, double at, double by) { return near_to(n->at, at, by) && near_to(n->hips, 0.5 * (min(max(n->at, 0.5), 4.5) - 0.5), 0.001); }
/* In the last frames they already come to stand, so only the song's moment tells the frame. */
static int is_frame_of_end(const struct now *n, int frame) { return n->frame == frame && near_to(n->at, frame * FRAME, 0.0001) && !strcmp(n->song, "paused"); }
static int is_frame(const struct now *n, int frame) { return n->frame == frame && dances_at(n, frame * FRAME, 0.0001) && !strcmp(n->song, "paused"); }

static void steps(const wchar_t *data)
{
    show("review-steps", data, "0 key F6\n1 write\n1 key .\n1 write\n1 key .\n1 write\n1 key ,\n1 key ,\n1 key ,\n1 write\n1.5 write\n1.5 key Space\n2 write\n");
    struct now plays = now_written(0), on = now_written(1), two = now_written(2), back = now_written(3), waits = now_written(4), goes_on = now_written(5);
    check(plays.frame == 60 && is_frame(&on, 61), "a step pauses the dance, and goes one frame on");
    check(is_frame(&two, 62) && is_frame(&back, 59), "each step is one frame, both ways");
    check(is_frame(&waits, 59), "it waits there");
    check(!strcmp(goes_on.song, "plays") && dances_at(&goes_on, 59 * FRAME + 0.5, 0.001), "Space goes on from the frame that was stepped to");

    /* 402 pixels from the left is at 1.5001 s, 403 at 1.5039 s: in the middle of a frame. The card has the song run to 1.05 s, in frame 63. */
    show("review-between", data, "0 mouse down 403 690\n0 mouse up 403 690\n0 write\n0 key .\n0 write\n0 mouse down 403 690\n0 mouse up 403 690\n0 key ,\n0 write\n"
                                 "0 card 1.057\n0 key F6\n1 key Space\n1 write\n1 key ,\n1 write\n1 key .\n1 write\n"
                                 "1 mouse down 403 690\n1 key .\n1 write\n1 mouse to 700 690\n1 write\n1 mouse up 700 690\n1 write\n");
    struct now click = now_written(0), after = now_written(1), before = now_written(2), stops = now_written(3), left = now_written(4), right = now_written(5),
               pressed = now_written(6), dragged = now_written(7), let_go = now_written(8);
    check(!near_to(click.at, click.frame * FRAME, 0.001) && is_frame(&after, click.frame + 1) && is_frame(&before, click.frame - 1), "after a click between two frames, steps land on whole ones");
    check(!near_to(stops.at, stops.frame * FRAME, 0.001) && is_frame(&left, stops.frame - 1) && is_frame(&right, stops.frame), "and after a pause between two");
    check(is_frame(&pressed, click.frame + 1) && is_frame(&dragged, pressed.frame) && is_frame(&let_go, pressed.frame), "a step during a drag ends the drag");

    /* All ends at 4.85 s, so that the last frame is 290. */
    show("review-ends", data, "0 key ,\n0 write\n0 mouse down 1200 690\n0 mouse to 1279 690\n0 mouse up 1279 690\n0 key ,\n0 write\n0 key .\n0 key .\n0 key .\n0 write\n"
                              "0 key F6\n5.5 write\n5.5 key ,\n5.5 write\n");
    struct now first = now_written(0), near_end = now_written(1), last = now_written(2), over = now_written(3), from_over = now_written(4);
    check(is_frame(&first, 0), "no step goes before the first frame");
    check(is_frame_of_end(&near_end, 289) && is_frame_of_end(&last, 290), "nor beyond the last");
    check(!strcmp(over.song, "still") && is_frame_of_end(&from_over, 290), "after the end, a step back shows the last frame");

    show("review-held", data, "0 key F7\n0 press .\n0 write\n0.5 press .\n0.55 press .\n0.6 press .\n0.6 write\n0.6 release .\n1 write\n1 press F7\n1 press F7\n1 write\n1 release F7\n"
                              "1 press Shift\n1 press F7\n1 press F7\n1 write\n1 release Shift\n1 press -\n1 press -\n1 press R\n1 press R\n1 write\n");
    struct now once = now_written(0), held = now_written(1), released = now_written(2), next = now_written(3), earlier = now_written(4);
    check(is_frame(&once, 31) && is_frame(&held, 34) && is_frame(&released, 34), "held down, it goes on stepping, until it is let go");
    check(is_frame(&next, 150) && is_frame(&earlier, 30), "a held F7 still goes one section only");
    struct now other_keys = now_written(5);
    check(other_keys.speed == 0.5 && !strcmp(other_keys.repeat, "One"), "nor do the other keys do it again while they are held");
}

/* What the made-up sound card played, as the numbers of the song's samples: -1 for silence. In order, each stretch without a gap in it. */
enum { MOST_STRETCHES = 16 };
struct played { int count; struct { int from, to; } stretches[MOST_STRETCHES]; };
static struct played played_in(const char *name)
{
    struct played p = { 0 };
    wchar_t path[MAX_PATH];
    int16_t sample;
    int last = -2;
    swprintf_s(path, MAX_PATH, L"%s\\%hs.raw", place, name);
    FILE *file = _wfopen(path, L"rb");
    check(file != NULL, "what was played is recorded");
    while (file && fread(&sample, sizeof sample, 1, file) == 1) {
        int now = sample ? sample - numbered_sample(0) : -1;
        if (sample == 0 && last == 19999) now = 20000;    /* this one's number is 0 */
        if (now != last + 1 && !(now == -1 && last == -1)) {
            if (p.count == MOST_STRETCHES) break;
            p.stretches[p.count++].from = now;
        }
        p.stretches[p.count - 1].to = last = now;
    }
    if (file) fclose(file);
    return p;
}
/* In seconds; the sound card is asked once a picture, so sound may begin or end one picture apart. */
static int is_played(const struct played *p, int nth, double from, double to)
{
    int right = nth < p->count && fabs(p->stretches[nth].from - from * SONG_RATE) <= 1 && fabs(p->stretches[nth].to + 1 - to * SONG_RATE) <= 1;
    if (!right) for (int i = 0; i < p->count; i++) printf("played %d: %d to %d\n", i, p->stretches[i].from, p->stretches[i].to);
    return right;
}

static void speeds(const wchar_t *data)
{
    show("review-speeds", data, "0 record heard\n0 write\n0 key F6\n1 key -\n1 write\n2 write\n2 key -\n2 write\n3 key -\n3 write\n4 write\n"
                                "4 key =\n4 write\n4 key =\n4 write\n4 key =\n4.5 write\n4.5 key Space\n4.5 key -\n5 write\n5 key Space\n6 write\n"
                                "6 key Space\n6 key =\n6.5 write\n6.5 key Space\n7 write\n");
    struct now before = now_written(0), slow = now_written(1), half = now_written(2), slower = now_written(3), slowest = now_written(4), quarter = now_written(5),
               up = now_written(6), full = now_written(7), on = now_written(8), paused = now_written(9), slow_again = now_written(10), stops = now_written(11), sounds = now_written(12);
    check(before.speed == 1 && !strcmp(before.repeat, "off"), "at first it is at full speed, and repeats nothing");
    check(slow.speed == 0.5 && dances_at(&slow, 1, 0.0002) && !strcmp(slow.clock, "timer"), "- slows down to half speed, without a leap");
    check(dances_at(&half, 1.5, 0.0002) && !strcmp(half.song, "plays"), "then dance and moment go half as far");
    check(slower.speed == 0.25 && dances_at(&slower, 1.5, 0.0002), "- once more to a quarter");
    check(slowest.speed == 0.25 && dances_at(&slowest, 1.75, 0.0002) && dances_at(&quarter, 2, 0.0002), "which is the slowest");
    check(up.speed == 0.5 && dances_at(&up, 2, 0.0002) && full.speed == 1 && dances_at(&full, 2, 0.0002) && !strcmp(full.clock, "card"), "= goes back to half and to full speed, without a leap");
    check(on.speed == 1 && dances_at(&on, 2.5, 0.0002) && near_to(on.heard, on.at, 0.0002), "which is the fastest");
    check(!strcmp(paused.song, "paused") && dances_at(&paused, 2.5, 0.0002) && dances_at(&slow_again, 3, 0.0002), "the speed can be changed while they are paused");
    check(!strcmp(stops.song, "paused") && dances_at(&stops, 3, 0.0002) && dances_at(&sounds, 3.5, 0.0002) && !strcmp(sounds.clock, "card"), "in both directions");
    struct played p = played_in("heard");
    check(p.count == 3 && is_played(&p, 0, 0, 1) && is_played(&p, 1, 2, 2.5) && is_played(&p, 2, 3, 3.5), "the song is silent in slow motion, and heard again at the moment that is shown");

    show("review-slow", data, "0 record heard\n0 key -\n0 key F6\n2 write\n2 key .\n2 write\n2 key Space\n2 key F7\n3 write\n3 mouse down 403 690\n3 key =\n3.5 write\n3.5 mouse up 403 690\n4 write\n"
                              "4 card none\n4 key -\n5 write\n5 key =\n5.5 write\n");
    struct now begun = now_written(0), stepped = now_written(1), jumped = now_written(2), held = now_written(3), let_go = now_written(4), alone = now_written(5), alone_full = now_written(6);
    check(dances_at(&begun, 1, 0.0002) && is_frame(&stepped, 61) && dances_at(&jumped, 3, 0.0002), "F6, steps and jumps leave it slow");
    check(near_to(held.at, 1.5039, 0.002) && dances_at(&let_go, held.at + 0.5, 0.0002) && !strcmp(let_go.clock, "card"), "changed during a drag, the song waits until it is over");
    check(dances_at(&alone, let_go.at + 0.5, 0.0002) && dances_at(&alone_full, let_go.at + 1, 0.0002), "without a sound card it goes slower too");
    p = played_in("heard");
    check(p.count == 1, "and none of it was heard but the end");
}

/* Bar 1 goes from 0.5 to 2.5 s, bar 2 to 4.5 s; each is a section. */
static void repeats(const wchar_t *data)
{
    show("review-repeat", data, "0 record heard\n0 key F6\n1 key R\n1 write\n2.483333 write\n2.5 write\n4.483333 write\n4.5 write\n4.75 key R\n4.75 write\n6.75 write\n");
    struct now on = now_written(0), last = now_written(1), first = now_written(2), last_again = now_written(3), third = now_written(4), off = now_written(5), beyond = now_written(6);
    check(!strcmp(on.repeat, "One") && dances_at(&on, 1, 0.0002), "R repeats the section, without a leap");
    check(last.frame == 149 && dances_at(&last, 149 * FRAME, 0.0002) && !strcmp(last.section, "One"), "its last frame is shown");
    check(first.frame == 30 && dances_at(&first, 0.5, 0.0002) && first.bar == 1 && first.beat == 1, "and then the first of its first bar, where the next section would begin");
    check(last_again.frame == 149 && third.frame == 30 && !strcmp(third.clock, "card"), "again and again");
    check(!strcmp(off.repeat, "off") && dances_at(&off, 0.75, 0.0002) && dances_at(&beyond, 2.75, 0.0002) && !strcmp(beyond.section, "Two"), "pressed again, they go on into the next section");
    struct played p = played_in("heard");
    check(p.count == 3 && is_played(&p, 0, 0, 2.5) && is_played(&p, 1, 0.5, 2.5) && is_played(&p, 2, 0.5, 2.75), "the song goes along, to the sample, without a gap");

    /* A sound card is handed sound 0.1 s ahead, so that shortly before the end it has already got what is wrong. */
    show("review-late", data, "0 record heard\n0 key F6\n2.45 key R\n2.6 write\n4.45 key R\n4.6 write\n");
    struct now late = now_written(0), late_off = now_written(1);
    check(dances_at(&late, 0.6, 0.0002) && dances_at(&late_off, 2.6, 0.0002), "pressed just before the end, R still holds");
    p = played_in("heard");
    check(is_played(&p, 0, 0, 2.5) && is_played(&p, 1, 0.5, 2.6) && p.count == 2, "for the song too");

    show("review-repeat-slow", data, "0 record heard\n0 key F7\n0 key R\n0 key -\n0 key Space\n3.966667 write\n4 write\n4 key -\n12 write\n12 key =\n12 key =\n14.25 write\n");
    struct now slow_last = now_written(0), slow_first = now_written(1), quarter = now_written(2), full = now_written(3);
    check(slow_last.frame == 149 && dances_at(&slow_first, 0.5, 0.0002) && dances_at(&quarter, 0.5, 0.0002), "in slow motion it repeats too, on its bar");
    check(dances_at(&full, 0.75, 0.0002) && !strcmp(full.clock, "card"), "and goes on repeating at full speed");
    p = played_in("heard");
    check(p.count == 2 && is_played(&p, 0, 0.5, 2.5) && is_played(&p, 1, 0.5, 0.75), "where the song is heard again");
}

static void repeats_and_jumps(const wchar_t *data)
{
    show("review-jumps", data, "0 record heard\n0 key R\n0 write\n0 key F6\n2.75 write\n2.75 key F7\n2.75 write\n5 write\n5 mouse down 403 690\n5 write\n5 mouse up 403 690\n6.25 write\n"
                               "6.25 key F7\n6.25 key F6\n6.25 write\n6.25 key Space\n6.25 key F7\n6.25 key F7\n6.25 key ,\n6.25 write\n6.25 key Space\n6.5 write\n");
    struct now before = now_written(0), begun = now_written(1), jumped = now_written(2), second = now_written(3), pressed = now_written(4), clicked = now_written(5),
               anew = now_written(6), stepped = now_written(7), from_step = now_written(8);
    check(!strcmp(before.repeat, "One"), "R before F6 means the first section");
    check(dances_at(&begun, 0.75, 0.0002), "which is repeated once it is reached");
    check(!strcmp(jumped.repeat, "Two") && dances_at(&jumped, 2.5, 0.0002) && dances_at(&second, 2.75, 0.0002), "after F7, the section that was jumped to is repeated");
    check(!strcmp(pressed.repeat, "One") && dances_at(&clicked, pressed.at + 1.25 - 2, 0.0002), "and so it is after a click");
    check(!strcmp(anew.repeat, "One") && near_to(anew.at, 0, 0.0002), "F6 begins from the beginning, and repeats the first section");
    check(is_frame(&stepped, 149) && !strcmp(stepped.repeat, "One") && dances_at(&from_step, 149 * FRAME + 0.25 - 2, 0.0002), "a step over the edge repeats the section stepped into");

    /* 1200 pixels from the left is at 4.6 s, after the last section. */
    show("review-after", data, "0 mouse down 1200 690\n0 mouse up 1200 690\n0 key R\n0 write\n0 key Space\n1 write\n1 key F6\n4 write\n");
    struct now after = now_written(0), over = now_written(1), next = now_written(2);
    check(!strcmp(after.repeat, "no section") && after.at > 4.5 && !strcmp(over.song, "still"), "after the last section nothing is repeated, and the dance ends");
    check(dances_at(&next, 1, 0.0002) && !strcmp(next.repeat, "One"), "but the next section that is played is");
}

/* Here bar 2 begins at 2.505 s, within frame 150. At half speed two pictures show that frame: of section One at 2.5 s, of section Two at 2.5083 s. */
static void repeats_from_within_a_frame(const wchar_t *data)
{
    char text[sizeof DANCE_TEXT + 2];
    int before = (int)(strstr(DANCE_TEXT, "first-bar 0.5") - DANCE_TEXT) + 13;
    int length = sprintf_s(text, sizeof text, "%.*s05%s", before, DANCE_TEXT, DANCE_TEXT + before);
    write_file(data, L"within.txt", text, (size_t)length);
    dance_file = L"build\\tests\\review-data\\within.txt";
    show("review-within", data, "0 key F6\n0 key -\n5.016666 key R\n5.016666 key Space\n5.016666 write\n5.016666 key .\n5.016666 key ,\n5.016666 write\n5.016666 key Space\n5.516666 write\n"
                                "5.516666 key R\n5.516666 key F6\n10.533332 key R\n10.533332 key ,\n10.533332 write\n10.533332 key .\n10.533332 write\n");
    dance_file = NULL;
    struct now begins = now_written(0), again = now_written(1), goes_on = now_written(2), earlier = now_written(3), edge = now_written(4);
    check(begins.frame == 150 && near_to(begins.at, 2.5083, 0.0001) && !strcmp(begins.section, "Two") && !strcmp(begins.repeat, "Two"), "a section that begins within a frame is shown and repeated from there");
    check(again.frame == 150 && !strcmp(again.section, "Two") && !strcmp(again.repeat, "Two"), "a step on and one back come to the same frame of the same section");
    check(near_to(goes_on.at, 2.755, 0.0002) && !strcmp(goes_on.repeat, "Two"), "and Space goes on from where it begins");
    check(earlier.frame == 149 && !strcmp(earlier.section, "One") && !strcmp(earlier.repeat, "One"), "a frame earlier it is the section before");
    check(edge.frame == 150 && !strcmp(edge.section, "One") && !strcmp(edge.repeat, "One"), "whose last frame is this one too");
}

/* The computer's clock when something was written down the nth time, in seconds. */
static double clock_written(int nth)
{
    double seconds = 0;
    const char *at = nth_shown("\nclock ", nth);
    check(at && sscanf(at, "\nclock %lf", &seconds) == 1, "the clock is written down");
    return seconds;
}

/* Whether a real sound card has played from one moment written down to another. It goes by the computer's clock, and a busy computer may be behind the script by any time. */
static int has_played(int from, int to)
{
    struct now a = now_written(from), b = now_written(to);
    double later = clock_written(to) - clock_written(from), at = 0.5 + fmod(a.heard - 0.5 + later, 2), off = fabs(b.at - at);
    printf("real card: %.3f s later at %.3f s, not %.3f\n", later, b.at, at);
    return dances_at(&b, b.at, 0) && fmin(off, 2 - off) <= 0.1;    /* either side of the end of what is repeated */
}

/* A real one is handed sound by a thread of its own. The song is silent here. */
static void real_card(void)
{
    const wchar_t *data = made_up_data("review-real");
    show("review-real", data, "0 card real\n0 key F6\n1 key R\n2 write\n4 write\n4 key -\n4 write\n5 write\n5 key =\n5 write\n5.5 write\n");
    enum { ONE, ROUND, SLOWER, SLOW, FULL, LATER };
    struct now slower = now_written(SLOWER), slow = now_written(SLOW), full = now_written(FULL);
    if (strcmp(now_written(ONE).clock, "card")) { printf("not tested: this computer has no sound card\n"); return; }
    check(!strcmp(now_written(ROUND).clock, "card") && has_played(ONE, ROUND), "a real sound card repeats the section by its own clock");
    check(!strcmp(slower.clock, "timer") && has_played(ROUND, SLOWER) && dances_at(&slow, slower.at + 0.5, 0.0002), "it slows down from what is heard");
    check(dances_at(&full, slow.at, 0.0002) && !strcmp(full.clock, "card"), "at full speed it is the sound card's again, without a leap");
    check(!strcmp(now_written(LATER).clock, "card") && has_played(FULL, LATER), "and plays on");
}

/* Where two pictures differ; nothing if they do not. */
static RECT difference(const char *one, const char *other)
{
    struct picture a = open_picture(one), b = open_picture(other);
    RECT r = { a.width, a.height, 0, 0 };
    check(a.pixels && b.pixels && a.width == b.width && a.height == b.height, "both pictures are there, of one size");
    if (a.pixels && b.pixels && a.width == b.width && a.height == b.height)
        for (int y = 0; y < a.height; y++)
            for (int x = 0; x < a.width; x++)
                if (memcmp(pixel(&a, x, y), pixel(&b, x, y), 3)) {
                    r.left = min(r.left, x); r.top = min(r.top, y);
                    r.right = max(r.right, x + 1); r.bottom = max(r.bottom, y + 1);
                }
    free(a.pixels);
    free(b.pixels);
    return r.right ? r : (RECT){ 0 };
}

/* The written line lies from 626 + 7 to 626 + 28; the time ends about 275 pixels from the left. */
static void shown_beside_the_time(const wchar_t *data)
{
    show("review-line", data, "0 key F7\n0 picture full\n0 key -\n0 picture half\n0 key -\n0 picture quarter\n0 key =\n0 key =\n0 picture full-again\n"
                              "0 key R\n0 picture repeat\n0 key R\n0 picture off\n");
    static const char *const OTHERS[] = { "half", "quarter", "repeat" };
    for (int i = 0; i < _countof(OTHERS); i++) {
        RECT r = difference("full", OTHERS[i]);
        check(r.right > r.left && r.top >= 633 && r.bottom <= 654 && r.left >= 220 && r.left < 420, "speed and repeat are shown, right of the time");
        if (!(r.right > r.left && r.top >= 633 && r.bottom <= 654 && r.left >= 220 && r.left < 420)) printf("%s: %ld,%ld to %ld,%ld\n", OTHERS[i], r.left, r.top, r.right, r.bottom);
    }
    check(difference("half", "quarter").right, "half and quarter are told apart");
    check(!difference("full", "full-again").right && !difference("full", "off").right, "and shown no longer once they are over");
}

static void list_of_keys(const wchar_t *data)
{
    /* Written out here anew: all that can be pressed or moved. */
    static const char *const ALL[] = { "F1", "F6", "Space", "F7", "Shift+F7", ", (comma)", ". (full stop)", "-", "=", "R", "V", "F2", "F3", "F4", "H", "F12", "Click or drag on the timeline", "Mouse over a section",
                                       "Drag with the left button", "Drag with the right button", "Wheel", "Arrow keys", "Page Up, Page Down", "Home" };
    show("review-keys", data, "0 write\n0 keys\n0 picture without\n0 press F1\n0 press F1\n0 press F1\n0 write\n0 picture with\n0 release F1\n0 key F1\n0 write\n0 picture again\n"
                              "0 size 720 450\n0 picture small-without\n0 key F1\n0 picture small-with\n0 size 1280 720\n0 picture large-again\n");
    for (int i = 0; i < _countof(ALL); i++) {
        char line[80];
        sprintf_s(line, sizeof line, "\nkey %s: ", ALL[i]);
        const char *at = nth_shown(line, 0);
        check(at && at[strlen(line)] >= ' ', "the list tells every key and mouse move, and what it does");
        if (!at) printf("not in the list: %s\n", ALL[i]);
    }
    check(nth_shown("\nkeys hidden", 1) && nth_shown("\nkeys shown", 0) && !nth_shown("\nkeys shown", 1), "F1 shows it and hides it, once for each press");
    RECT large = difference("without", "with"), little = difference("small-without", "small-with");
    check(large.right > 400 && large.bottom > 300 && large.left >= 14 && large.top >= 14 && large.bottom <= 626, "it is shown over the stage, and not over the timeline");
    check(!difference("without", "again").right, "and is gone when it is hidden");
    /* What is too large ends exactly at the timeline, which is drawn over it. */
    check(little.right > 200 && little.right < 720 && little.bottom > 150 && little.bottom < 450 - 94, "in a small window it gets smaller, so that all of it fits");
    check(!difference("with", "large-again").right, "and as large as before when the window is");
}

/* The names are the dance's own. */
static void list_for_other_dancers(const wchar_t *data)
{
    static const char TWO[] = "name Duet\nsong 1_source/song.wav\nvideo 1_source/rehearsal.mp4\ntempo 120\nbeats 4\nfirst-bar 0.5\nclip _Duet\nbegins 0.5\nsection 1-1 open One\n"
                              "dancer Ada\nmark 1 0\nfile 5_characters/Eldreda.character\noutfit 5_characters/Eldreda.Moonlit.outfit\ndancer Bea of the North\nmark -1 0\nfile 5_characters/Lindverne.form\n";
    write_file(data, L"duet.txt", TWO, sizeof TWO - 1);
    dance_file = L"build\\tests\\review-data\\duet.txt";
    show("review-keys-of-two", data, "0 keys\n");
    dance_file = NULL;
    check(strstr(shown, "\nkey F2: changes Ada into Moonlit, or back\n") != NULL, "the list names the dancer whom a key changes");
    check(!strstr(shown, "\nkey F3: ") && !strstr(shown, "\nkey F4: ") && !strstr(shown, "three"), "and tells of no key for one without another outfit, or who is not there");
    check(strstr(shown, "\nkey V: ") && strstr(shown, "\nkey H: "), "the other keys are as they were");
}

int main(void)
{
    const wchar_t *data = made_up_data("review");
    write_a_song(data, 0, 1);
    steps(data);
    speeds(data);
    repeats(data);
    repeats_and_jumps(data);
    repeats_from_within_a_frame(data);
    list_for_other_dancers(data);
    real_card();
    shown_beside_the_time(data);
    list_of_keys(data);
    return finish();
}
