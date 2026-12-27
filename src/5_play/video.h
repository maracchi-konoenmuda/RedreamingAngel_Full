/* video.h: the rehearsal video, shown beside the dance or hidden.
 * In:     the video's file, and the moment of the song
 * Out:    the frame of that moment, drawn into its place in the window
 * Test:   tests/5_play/test_video.c */
#pragma once
#include "areas.h"
#include "dance_text.h"
#include "speaker.h"

void video_start(const struct dance_text *text, const wchar_t *data);    /* one that is missing or damaged is told, and the dance goes on without it */
void video_stop(void);

void video_show_or_not(void);
bool video_beside(int *width, int *height);    /* whether it is shown, and what size its frames have. False too if it cannot be used */

/* Chooses the frame of a moment, and waits until it is there. True if it did have to wait, and the song may have gone on.
 * If the video can no longer be decoded that is told, and the dance goes on without it. repeated: in the song, as in song.h */
bool video_wait_for(double moment, struct stretch repeated);
void video_draw(ID3D12GraphicsCommandList *list, struct area area);    /* the frame chosen last */
void video_write_down(void);
