/* dance_choices.h: the few things of which a dance chooses one: how far a section is accepted, what a foot does, what a hand reaches, how something hangs, and what leads a move.
 * In:     nothing
 * Out:    a word for each, for the programs (dance_text.h) and for the dance's code (dance_master.h)
 * Test:   tests/shared/test_whole_dance.c
 *
 * They go from the library with a dance's code to the programs as numbers: whoever puts another one between them raises FORM_OF_TOLD in dance_told.h. */
#pragma once

enum accepted { OPEN, OKAYISH, ACCEPTED, WAY_OUT_OPEN, ACCEPTED_STATES };
enum foot_is { FOOT_STANDS, FOOT_IN_AIR, FOOT_DRAGS, FOOT_LIFTED, FOOT_WORDS };
enum reaches { REACHES_CHEEK, REACHES_HIP, REACHES_HAND, REACHES_WORDS };
enum lies { LIES_STRAND, LIES_LONG, LIES_RING, LIES_TIGHT, LIES_ON_HER, LIES_WORDS };
enum body_part { PART_HIPS, PART_CHEST, PART_HEAD, PART_ARMS, PART_HANDS, PART_FEET, BODY_PARTS };
