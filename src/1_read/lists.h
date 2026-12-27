/* lists.h: what is not sure in a reading, told and written down: who was hidden or read three ways that do not agree, and who has no name.
 * In:     the readings of all dancers; the people whom SAM 3.1 followed and nobody named
 * Out:    doubts.txt and without-a-name.txt in the folder of the reading, and the same on the screen
 * Test:   tests/1_read/test_read.c */
#pragma once
#include "dance_text.h"
#include "people.h"
#include "plan.h"
#include "reading.h"
#include "work.h"

bool tell_strangers(const struct work *work, const struct stranger *strangers, int count, struct stretch stretch, char why[REASON_ROOM]);
bool tell_doubts(const struct work *work, const struct reading *readings, const struct dance_text *text, char why[REASON_ROOM]);    /* readings: one of each dancer of the dance */
