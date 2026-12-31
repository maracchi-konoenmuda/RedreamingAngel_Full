/* covered.h: where the bodies of the dancers of the rehearsal video are in its picture, and what of them may stand before a spot of it.
 * In:     the dancers as the AI models read them, each at the same moment
 * Out:    their joints as the camera saw them; and whether anybody's trunk, head or limb may be nearer to it there
 * Test:   tests/6_check/test_maps_told.c
 *
 * Each part of a body counts as a stick with a thickness. The outlines of the readings do not help here: an arm before one's own chest lies in the same outline. */
#pragma once
#include "laid.h"

struct in_view { struct vec seen; double x, y; };            /* m as the camera sees it, x right, y down, z away; and pixels of the video */
enum { TIPS_OF_HANDS = JOINTS, CROWN = JOINTS + SIDES, HIPS_MIDDLE, ON_VIEW };    /* what is asked for beside the joints */
struct on_view { bool is_there; double focal; struct in_view at[ON_VIEW]; };

struct in_view in_view_of(const struct view *view, struct vec place);
struct on_view on_view_of(const struct laid *laid, int picture);

/* z: how far away the skin of the joint is, m. The limbs that meet in a joint do not count, nor does the trunk for the shoulders and hips. joint: as of one side. */
bool is_covered(const struct on_view all[MOST_DANCERS], int dancers, int who, int joint, int side, double x, double y, double z);
bool is_on_trunk(const struct on_view *own, double x, double y);    /* whether their trunk or head is seen there, or would be without what is before it */
