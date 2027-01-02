/* shutter.c: takes a screenshot when F12 is pressed, and says where it is.
 * In:     that F12 is pressed, and how to draw what is seen
 * Out:    the screenshot, with words in its corner; a notice for the window
 * Test:   tests/5_play/test_screenshot.c */
#include "shutter.h"
#include "notice.h"
#include "screenshot.h"
#include "song.h"

static const struct dance_text *text;
static const wchar_t *folder;
static bool pressed;
static wchar_t said[SAID_ROOM];

void shutter_start(const struct dance_text *of, const wchar_t *into) { text = of; folder = into; }
void shutter_press(void) { pressed = true; }

static void take_pixels(const unsigned char *pixels, int width, int height, UINT row_bytes)
{
    screenshot_save(folder, text, song_at(), pixels, width, height, row_bytes, said);
}

/* Without markings there are no words in the corner. */
void shutter_take(struct window_size window, const struct camera *camera, bool bare, void (*draw)(struct window_size window, const struct words *corner))
{
    if (!pressed) return;
    pressed = false;
    wchar_t about[ABOUT_ROOM];
    screenshot_about(text, song_at(), camera, about);
    struct words corner = notice_in_corner(about, window);
    draw(window, &corner);
    gpu_end_unseen(take_pixels);
    gpu_finish();
    words_free(&corner);
    if (!bare) notice_write_down("screenshot says", about, " | ");

    notice_say(said, window);
}
