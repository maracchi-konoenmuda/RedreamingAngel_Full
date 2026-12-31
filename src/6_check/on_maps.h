/* on_maps.h: what the depth and facing maps of the rehearsal video show of the dancers, picture by picture, held beside what the AI models read of them and beside ours.
 * In:     the scene, with the readings of the chosen section open; the maps, src/shared/maps_file.h; the hands as WiLoR read them, src/shared/hands_file.h
 * Out:    where the maps have joints, shoes and palms of each dancer; or why they cannot tell it
 * Test:   tests/6_check/test_maps_told.c
 *
 * Only what is in front is in a map. So it is asked first whether anybody's body, by the reading, stands before the part that is meant; and then whether what the map has there fits to the rest of the body. */
#pragma once
#include "hands_file.h"
#include "held_against.h"
#include "maps_file.h"

/* Why the maps tell nothing of a part. The first ones are told first. */
enum why_not { MAPS_TELL, NOT_BY_THE_VIDEO, NO_MAP_OF_IT, IS_HIDDEN, IS_BLURRED, IS_COVERED, IS_OUTSIDE, AT_AN_EDGE, DOES_NOT_FIT, FROM_THE_EDGE, IS_CLOSED, NOT_AGREED, IN_THE_AIR, NO_HANDS, WHY_NOTS };
const char *why_not_said(enum why_not why);

enum { MAP_EACH = 2, HANDS_EACH = 4 };           /* frames: there is a map of every second one, and hands were read as filmed and in all sizes in every fourth */

/* One dancer in one picture. Places are m in the studio, turned as held_against.h has them; angles are degrees from above, 0 to the camera, 90 to the right of the picture, as view_faces. */
struct on_map {
    enum why_not joint_not[JOINTS];              /* only of shoulders, elbows, wrists, hips, knees, ankles and balls of the feet; no other is asked for */
    struct vec joints[JOINTS];                   /* the middle of the joint, not the skin or the cloth before it */
    bool stands[SIDES];                          /* whether the foot is planted, by the reading */
    bool has_shoe[SIDES];
    double shoe[SIDES];                          /* where it points */
    enum why_not palm_not[SIDES];
    struct vec palms[SIDES], models_palm[SIDES]; /* the way out of the palm, 1 long; and as the hand model has it */
};

struct on_maps {
    int first, count;                            /* the first frame of the dance with one, and how many, MAP_EACH frames apart */
    struct on_map *of[MOST_DANCERS];
    int held_first, held_count;                  /* frames of the dance one by one, a little more than the section has */
    struct held *held[MOST_DANCERS];             /* laid is NULL where nothing is known of her or her dancer */
    bool *hidden[MOST_DANCERS];                  /* whether her dancer is behind another then */
    bool *stands[MOST_DANCERS][SIDES];           /* whether that foot is planted */
};
/* measured: one for each dancer, or NULL if she cannot be looked at. hands: NULL if there are none. False if a map that should be there cannot be read. */
bool on_maps_take(const struct scene *scene, const struct maps *maps, const struct hands *hands, const struct measured *const measured[MOST_DANCERS], struct on_maps *on, char why[REASON_ROOM]);
void on_maps_free(struct on_maps *on);
const struct held *on_maps_held(const struct on_maps *on, int dancer, int frame);    /* a frame of the dance; NULL if nothing is known of it */

