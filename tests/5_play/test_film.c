/* test_film.c: films the empty stage: another color, a camera of its own, a lens that blurs, and beams of light.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"

/* How many of 100 pixels are brighter in the second picture, by more than 15 of 255. */
static double brighter(const struct picture *a, const struct picture *b)
{
    int count = 0;
    for (int y = 0; y < a->height; y++) for (int x = 0; x < a->width; x++) count += pixel(b, x, y)[1] > pixel(a, x, y)[1] + 15;
    return 100.0 * count / a->width / a->height;
}

/* The brightest green around a place. */
static int brightest(const struct picture *p, double right, double down)
{
    int most = 0;
    for (int y = (int)down - 3; y <= (int)down + 3; y++) for (int x = (int)right - 3; x <= (int)right + 3; x++) most = max(most, pixel(p, x, y)[1]);
    return most;
}

int main(void)
{
    const wchar_t *data = made_up_data("film");
    show("film", data, "0 key H\n0 lens 0 1.5 4 0 0 0 27 0\n0 write\n0 picture plain\n"
                       "0 effects 0 0 4.3 1\n0 picture still\n"
                       "0 stage 0.8 0.5 0.6\n0 picture colored\n"
                       "0 effects 0 0.2 4.272 48\n0 picture blurred\n"
                       "0 effects 1 0 4.3 1\n0 picture lit\n"
                       "0 effects 0 0 4.3 1\n0 lens 0 1.5 4 0 0 0 27 90\n0 picture rolled\n");
    struct seen_camera c = camera_written(0);
    check(fabs(c.eye[0]) < 0.001 && fabs(c.eye[1] - 1.5) < 0.001 && fabs(c.eye[2] - 4) < 0.001, "the camera is where the script says");
    c.view = 27;    /* what is written down is the free camera's; the dots below are found only if the picture has this one */

    struct picture plain = open_picture("plain"), still = open_picture("still"), colored = open_picture("colored"),
                   blurred = open_picture("blurred"), lit = open_picture("lit"), rolled = open_picture("rolled");
    check(same_picture(&plain, &still), "effects of no strength change nothing");
    const unsigned char *corner = pixel(&colored, colored.width / 2 + 25, colored.height / 2 + 25);
    check(corner[2] > corner[1] + 20 && corner[2] > corner[0] + 10, "the stage has the color");

    /* The dot in the middle is in focus, one nearer to the camera is not. */
    double right, down;
    project(&colored, &c, (double[3]){ 0, 0, 0 }, &right, &down);
    int sharp = brightest(&colored, right, down), kept = brightest(&blurred, right, down);
    check(sharp - corner[1] > 30 && abs(sharp - kept) <= 6, "what is in focus stays sharp");
    project(&colored, &c, (double[3]){ 0, 0, 1 }, &right, &down);
    int near_sharp = brightest(&colored, right, down), near_blurred = brightest(&blurred, right, down);
    printf("in focus %d and %d; before it %d and %d\n", sharp, kept, near_sharp, near_blurred);
    check(near_sharp - near_blurred > 20, "what lies before the focus is blurred");

    printf("the beams light %.1f of 100 pixels\n", brighter(&colored, &lit));
    check(brighter(&colored, &lit) > 1, "beams light the stage");

    /* Rolled by a quarter, what lay below the middle lies beside it. */
    double below = down - colored.height / 2.0;
    check(near_sharp > corner[1] + 30, "the dot is there, so the view is as high as the script says");
    check(abs(brightest(&rolled, rolled.width / 2.0 - below, rolled.height / 2.0) - near_sharp) <= 12, "the roll turns the picture to the right");
    return finish();
}
