/* feet.h: sets the feet down where they stand, keeps them there, and has the hips and the legs go along.
 * In:     where the ankles and hips are as read, which foot stands when, and what the dance's text says of feet that are lifted
 * Out:    where they are to be
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "stands.h"

/* What of the present movement lies at both ends of a stretch: where the ball of each foot is. */
extern const double FOOT_IS_UP;                              /* m; a ball so high over its floor is in the air */
struct ends { struct vec first[SIDES], last[SIDES]; double floor; };    /* floor: m; how high the ball of a foot is that stands */

/* The ball of each foot is set down where it stands, and between two stands it goes as the dancer's does. The hips go along with the foot that carries them. feet: how they are turned in the room. */
void feet_set_down(const struct skeleton *s, struct vec *const ankles[SIDES], struct vec *hips, struct quat *const feet[SIDES], const struct stands stands[SIDES], struct stretch of,
                   const struct ends *ends, const struct foot_text *said, int said_count);

/* Where a leg would be too long the hips go over towards that foot first, and only what is still missing do they go down. offs: from the hips to where the thigh begins. */
void hips_over_feet(const struct skeleton *s, struct vec *hips, struct vec *const offs[SIDES], struct vec *const ankles[SIDES], int count);

/* What of her sole is under the ball and under the heel, as each foot sees it when she stands. */
struct soles { struct vec spots[SIDES][2]; };

/* So that no foot that stands slides or floats: changes how the legs are turned, and where the hips are. m begins at the first frame of the stretch. */
void stand_on_feet(const struct skeleton *s, struct moves *m, const struct soles *soles, struct stretch of, const struct foot_text *said, int said_count);
