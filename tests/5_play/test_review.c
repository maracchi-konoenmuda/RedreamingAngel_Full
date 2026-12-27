/* test_review.c: steps by frame, slows down and repeats a section, all of a made-up dance, and looks at the list of keys.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"

static const double FRAME = 1 / 60.0;

struct now { char song[16], clock[16], section[64]; double at, heard, hips; int bar, beat, frame; };

/* What was written down the nth time, counted from 0; hips: x of Eldreda's. */
static struct now now_written(int nth)
{
    struct now n = { 0 };
    const char *at = nth_shown("\nsong ", nth);
    int read = at ? sscanf(at, "\nsong %15s %lf heard %lf by %15s", n.song, &n.at, &n.heard, n.clock) : 0;
    const char *hips = at ? strstr(at, " hips ") : NULL, *bar = at ? strstr(at, "\nbar ") : NULL;
    read += hips ? sscanf(hips, " hips %lf", &n.hips) : 0;
    read += bar ? sscanf(bar, "\nbar %d beat %d time %*s frame %d marker %*d section %63[^\n]", &n.bar, &n.beat, &n.frame, n.section) : 0;
    check(read == 9, "song, dancers and timeline are written down");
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
                              "1 press Shift\n1 press F7\n1 press F7\n1 write\n");
    struct now once = now_written(0), held = now_written(1), released = now_written(2), next = now_written(3), earlier = now_written(4);
    check(is_frame(&once, 31) && is_frame(&held, 34) && is_frame(&released, 34), "held down, it goes on stepping, until it is let go");
    check(is_frame(&next, 150) && is_frame(&earlier, 30), "a held F7 still goes one section only");
}

int main(void)
{
    const wchar_t *data = made_up_data("review");
    steps(data);
    return finish();
}
