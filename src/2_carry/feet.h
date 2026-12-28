/* feet.h: sets the feet down where they stand, keeps them there, and has the hips and the legs go along.
 * In:     where the ankles, the balls of the feet and the hips are as read, which foot stands when, and what the dance's text says of feet that are lifted
 * Out:    where they are to be
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "stances.h"

extern const double FOOT_IS_UP;                              /* m; a ball so high over its floor is in the air */

/* What of the present movement lies at both ends of a stretch: where the ball of each foot is. */
struct ends { struct vec first[SIDES], last[SIDES]; double floor; };    /* floor: m; how high the ball of a foot is that stands */

/* Hips and legs in the room, frame by frame, in m. balls: of the dancer's feet, which are not as long as ours; offs: from the hips to where the thighs begin. */
struct legs_at { struct vec *hips, *ankles[SIDES], *balls[SIDES], *offs[SIDES]; };

/* The ball of each foot is set down where it stands, and between two stands it goes as the dancer's does. The hips go along with the foot that carries them. A foot that a leg of ours could not reach comes nearer.
 * l: as the dancer has them; hips and ankles are changed, and of the balls only the place over the floor counts. feet: how they are turned in the room. fast: how each goes in the picture, m/s.
 * Says how far they had to stand otherwise to each other than the dancer's. */
struct stance_off feet_set_down(const struct skeleton *s, struct legs_at *l, struct quat *const feet[SIDES], double *const fast[SIDES], const struct stands stands[SIDES], const struct ends *ends,
                                const struct said_of_feet *said);

/* Where a leg would be too long the hips go over towards that foot first, and only what is still missing do they go down. offs: from the hips to where the thigh begins. */
void hips_over_feet(const struct skeleton *s, struct vec *hips, struct vec *const offs[SIDES], struct vec *const ankles[SIDES], int count);

/* What of her sole is under the ball and under the heel, as each foot sees it when she stands. */
struct soles { struct vec spots[SIDES][2]; };

/* So that no foot that stands slides or floats: changes how the legs are turned, and where the hips are. m begins at the first frame of the stretch. */
void stand_on_feet(const struct skeleton *s, struct moves *m, const struct soles *soles, const struct said_of_feet *said);
