/* dance_count.c: counts the bars, beats and frames of a dance, and finds a section by its number or name.
 * In:     what its text file says of tempo, bars and sections; a moment of the song
 * Out:    which bar, beat, section and frame that is, and when a bar begins
 * Test:   tests/5_play/test_timeline.c */
#include "dance_text.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const double SAME_FRAME = 1e-4;                /* of a frame; nor is it here */
static const double BEGINS_WITH_IT = 1e-6;            /* of a frame; a bar that begins this little after one begins with it. Less than SAME_BEAT, or the bar before would be counted there */
static const double SAME_BEAT = 1e-6;                 /* of a beat; the clock is not exact to the last digit */

int dance_text_section(const struct dance_text *t, const char *asked)
{
    char *end;
    long nth = strtol(asked, &end, 10);
    if (end != asked && !*end) return nth >= 1 && nth <= t->section_count ? (int)nth - 1 : -1;
    for (int i = 0; i < t->section_count; i++) if (!_stricmp(asked, t->sections[i].name)) return i;
    return -1;
}

int dance_text_frame_of(double at, double rate) { return (int)floor(at * rate + SAME_FRAME); }
int dance_text_last_frame(double end, double rate) { return (int)ceil(end * rate - SAME_FRAME) - 1; }
int dance_text_frame(double at) { return dance_text_frame_of(at, FRAMES_A_SECOND); }

double dance_text_bar(const struct dance_text *t, int bar) { return t->first_bar + (bar - 1) * t->beats * 60 / t->tempo; }
int dance_text_first_frame(const struct dance_text *t, int bar) { return (int)ceil(dance_text_bar(t, bar) * FRAMES_A_SECOND - BEGINS_WITH_IT); }

struct count dance_text_count(const struct dance_text *t, double at)
{
    struct count c = { .section = -1 };
    double beats = floor((at - t->first_bar) * t->tempo / 60 + SAME_BEAT);
    if (beats < 0 || beats >= (double)t->sections[t->section_count - 1].last * t->beats) return c;
    c.bar = (int)(beats / t->beats) + 1;
    c.beat = (int)fmod(beats, t->beats) + 1;
    for (int i = 0; i < t->section_count; i++) if (c.bar >= t->sections[i].first && c.bar <= t->sections[i].last) c.section = i;
    return c;
}
