/* hall_reach.h: which lamps can light which part of the hall.
 * In:     the lamps
 * Out:    for each cell of the hall a bit for each lamp, by which the shaders pass over those that cannot reach it
 * Test:   tests/5_play/test_hall.c */
#pragma once
#include "hall_list.h"
#include "hall_layout.h"
#include <stdbool.h>

void hall_reach_find(struct hall_list *reach, const struct hall_list *lamps);    /* reach: of uint, HALL_LAMP_WORDS(lamps) for each cell; hall_layout.h says which cell is which */
