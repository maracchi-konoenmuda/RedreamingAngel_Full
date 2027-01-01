/* soles.h: the soles of her shoes under a foot that is turned: how low they are then, and how the foot is raised or lowered so that they stay where they were.
 * In:     a dancer as built; a pose of her, and how foot and toes are to be turned in the room
 * Out:    where the ankle has to be for that
 * Test:   tests/2_change/test_change_roll.c */
#pragma once
#include "body.h"

struct under { struct vec of_foot, of_toes; double toes; };    /* a point of a sole as the foot sees it and as the toes do, and by which share it goes with the toes */
struct sole { struct under *points; int count; struct vec heel; };    /* heel: where the shoe ends behind on the floor, as the foot sees it */

void soles_take(const struct body *b, struct sole soles[SIDES]);
void soles_free(struct sole soles[SIDES]);
double sole_lowest(const struct sole *sole, struct vec ankle, struct quat foot, struct vec ball, struct quat toes);    /* m */
/* at: an ankle that is to be; raised or lowered until the lowest point of the sole is as high as was. */
struct vec sole_set_down(const struct sole *sole, double was, struct vec at, struct quat foot, struct vec ball, struct quat toes);
/* Where the ankle is so that the ball stays where it is in that pose, and the lowest point of the sole as high as there. */
struct vec sole_over_ball(const struct sole *sole, const struct posed *p, int side, struct quat foot, struct quat toes);
struct quat heel_up(struct quat round, double faces, double by);    /* how a foot is turned whose heel goes up over the ball by so many degrees. faces: where its toes point as it stands, radians */
double ball_is_down(double over);    /* over: m, of the ball of a foot over where it stands; 1 up to 2 cm, and less and less up to 7, from where on it is on its way */
/* up: m; in p she is as she was. Gives back where her ankle is to be so that the foot goes up so far, first the heel over the ball and then the ball too, and turns foot and toes in p. */
struct vec foot_up(struct posed *p, const struct sole *sole, int side, double ball_stands, double up);
