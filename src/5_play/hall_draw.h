/* hall_draw.h: has the graphics card draw the hall by rays. Each picture builds on those before it; while nothing changes it adds samples to them, and so becomes clean.
 * In:     the hall as hall_set.c read it, the dancers, the camera, and how far the song has come
 * Out:    its picture in the window
 * Test:   tests/5_play/test_hall.c */
#pragma once
#include "areas.h"
#include "gpu_dlss.h"
#include "hall_crowd.h"
#include "hall_dancers.h"
#include "hall_set.h"

/* gpu_rays_start came before. Takes the next piece over to the card, so that the dance can go on between them. What it has taken is freed. figures: those of all outfits, of so many dancers.
 * HALL_REFUSED: the card has no room for it, as why says; then hall_draw_free has to follow. */
enum hall_taken { HALL_MORE_TO_TAKE, HALL_ALL_TAKEN, HALL_REFUSED };
enum hall_taken hall_draw_take(struct hall_set *set, struct figure *const (*figures)[OUTFITS_WORN], int dancers, char why[REASON_ROOM]);
void hall_draw_free(void);                 /* also of a part of it; no picture may still be using it. It can be taken over again */

bool hall_draw_fit(struct picture_size picture, char why[REASON_ROOM]);    /* before each picture, and not in the middle of one: makes what has its size. False: as HALL_REFUSED */
bool hall_draw(ID3D12GraphicsCommandList *list, const struct camera *camera, const struct hall_who *who, struct picture_size picture, struct area where, struct hall_beat beat);    /* false: the card could not, and nothing was drawn */
const char *hall_draw_went_wrong(void);    /* why it was false; NULL if it was not, since the hall was taken over */
void hall_draw_anew(void);                 /* the next picture begins with nothing of those before */
void hall_draw_for_film(bool is);          /* so many samples for each picture as a film has time for, or as the window has */
unsigned hall_draw_samples(void);          /* that each pixel of the last picture has of its own, without those of the pictures before that it builds on */

/* From the next picture on that does not rest; at rest it is always our own gathering. If that way fails, our own cleaning goes on, and hall_draw_why_no_dlss says why. */
void hall_draw_clean_by(enum dlss_way way);
enum dlss_way hall_draw_cleaned_by(void);
const char *hall_draw_why_no_dlss(void);   /* empty: nothing went wrong */
