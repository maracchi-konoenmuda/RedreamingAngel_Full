/* speaker.h: plays sound, and says which moment of it is heard. In a hidden run a made-up sound card takes the real one's place.
 * In:     sound as numbers, and from where on to play it
 * Out:    what is heard, and the moment of it
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include <windows.h>
#include <mmreg.h>
#include <stdbool.h>
#include <stdint.h>

/* What is repeated; none if both ends are 0. */
struct stretch { double from, to; };
/* Where a moment lies that has run on beyond the end. same: so close to the end it counts as there, as moments are not exact to the last digit. */
double stretch_repeating(struct stretch repeated, double moment, double same);

struct sound { WAVEFORMATEX format; const uint8_t *samples; size_t size; };

enum speaker_card { CARD_REAL, CARD_MADE_UP, CARD_NONE };
/* rate: how many times as fast as the computer's clock a made-up card runs. Real ones are off by a little, too. */
void speaker_choose(enum speaker_card card, double rate);
void speaker_pass(double seconds);             /* so much time passes for a made-up card */
void speaker_record(const wchar_t *path);      /* from now on a made-up card writes down every sample that it plays */

/* After the sound's end there is silence, and the moment goes on. From the end of what is repeated it goes to its beginning, without a gap.
 * These give back false if there is no sound card, or no longer. */
bool speaker_start(const struct sound *sound, double from, struct stretch repeated);    /* both in seconds */
bool speaker_go_on(void);
bool speaker_at(double *seconds);              /* what is heard now, in seconds from the sound's beginning; never back but by repeating */
bool speaker_repeat(struct stretch repeated);  /* from now on; false if other sound than that is on its way already, and it has to be started anew */
void speaker_pause(void);
void speaker_stop(void);
