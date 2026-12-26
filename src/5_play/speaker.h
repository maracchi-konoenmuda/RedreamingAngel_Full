/* speaker.h: plays sound, and says which moment of it is heard. In a hidden run a made-up sound card takes the real one's place.
 * In:     sound as numbers, and from where on to play it
 * Out:    what is heard, and the moment of it
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include <windows.h>
#include <mmreg.h>
#include <stdbool.h>
#include <stdint.h>

struct sound { WAVEFORMATEX format; const uint8_t *samples; size_t size; };

enum speaker_card { CARD_REAL, CARD_MADE_UP, CARD_NONE };
/* rate: how many times as fast as the computer's clock a made-up card runs. Real ones are off by a little, too. */
void speaker_choose(enum speaker_card card, double rate);
void speaker_pass(double seconds);             /* so much time passes for a made-up card */

/* After the sound's end there is silence, and the moment goes on. These give back false if there is no sound card, or no longer. */
bool speaker_start(const struct sound *sound, double from);
bool speaker_go_on(void);
bool speaker_at(double *seconds);              /* what is heard now, in seconds from the sound's beginning */
void speaker_pause(void);
void speaker_stop(void);
