/* dancers_hands.h: how a dancer of the rehearsal video bends and spreads her fingers, frame after frame, calmed; and in which frames that is to be trusted.
 * In:     a reading of hands, src/shared/hands_file.h
 * Out:    degrees for each finger, and how much of them counts
 * Test:   tests/2_change/test_change_read_fingers.c */
#pragma once
#include "finger_turn.h"
#include "hands_file.h"

/* Of a finger beside its three joints: how far aside it points, to the little finger's side, from the line that leads from the wrist to the root of the middle finger. The thumb is not among them: its bones are laid out otherwise in the model, and tried on pictures it stood too close to the hand. */
enum { ASIDE = JOINTS, BENT_WAYS };
struct dancers_hand { double (*degrees)[FINGERS][BENT_WAYS], *share; };    /* of each frame; share: 0 where nobody knows, 1 where it is sure, and softly between */

/* first: which frame of the timeline, which counts as the video does. To be freed. */
void dancers_hand_take(const struct hands *h, int dancer, int side, int first, int count, struct dancers_hand *hand);
void dancers_hand_free(struct dancers_hand *hand);
