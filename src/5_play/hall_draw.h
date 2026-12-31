/* hall_draw.h: has the graphics card draw the hall by rays. Each picture builds on those before it; while nothing changes it adds samples to them, and so becomes clean.
 * In:     the hall as hall_set.c read it, the dancers, the camera, and how far the song has come
 * Out:    its picture in the window
 * Test:   tests/5_play/test_hall.c */
#pragma once
#include "areas.h"
#include "hall_crowd.h"
#include "hall_dancers.h"
#include "hall_set.h"

/* gpu_rays_start came before. Takes the next piece over to the card, so that the dance can go on between them; true once it has everything. What it has taken is freed. figures: those of all outfits, of so many dancers. */
bool hall_draw_take(struct hall_set *set, struct figure *const (*figures)[OUTFITS_WORN], int dancers);
void hall_draw_free(void);                 /* also of a part of it; no picture may still be using it */

void hall_draw(ID3D12GraphicsCommandList *list, const struct camera *camera, const struct hall_who *who, struct picture_size picture, struct area where, struct hall_beat beat);
void hall_draw_anew(void);                 /* the next picture begins with nothing of those before */
void hall_draw_for_film(bool is);          /* so many samples for each picture as a film has time for, or as the window has */
unsigned hall_draw_samples(void);          /* that each pixel of the last picture has of its own, without those of the pictures before that it builds on */
