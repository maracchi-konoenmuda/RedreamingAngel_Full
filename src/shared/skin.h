/* skin.h: points of a dancer's skin, clothes and shoes, and where they are in a pose: as the viewer draws them.
 * In:     a character, and which points are wanted, by the bone that moves each most
 * Out:    where these points are
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "bone_name.h"
#include "character.h"

struct point { struct vector place; uint32_t joints[4]; float weights[4]; bool left; };
/* Which side of her: LEFT or RIGHT of bone_name.h. */
static inline bool point_is_of(const struct point *p, int side) { return p->left == (side == LEFT); }
struct skin {
    struct file_joint *joints;
    struct point *points;
    int joint_count, count;
};

/* Of points nearer to each other than same (m) in one part only one is taken; and of those only each so-manieth, in the order of where they are. */
void skin_choose(const struct character *character, bool (*is_wanted)(const char *bone), double same, int each, struct skin *skin);
bool skin_is_clothes(const char *bone);    /* to be wanted: clothes and the body under them, from the waist to the middle of the thighs */
/* The soles of her shoes as she was built, as fine as they are: each millimetre of them counts. */
void skin_choose_soles(const struct character *character, struct skin *skin);
/* All that is painted in such a way, as her face is. */
void skin_choose_look(const struct character *character, enum look look, struct skin *skin);
/* All that is seen of her of which such bones carry more than that share. kept: NULL, or room for all vertices of her shown parts, one part after another: which point each is, or -1. */
void skin_choose_carried(const struct character *character, bool (*carries)(const char *bone), double share, struct skin *skin, int *kept);
void skin_one_of_each(const struct character *character, double same, struct skin *skin);    /* of points nearer to each other than that as she was built, the first */
double point_carried(const struct character *character, const struct skin *skin, int point, bool (*carries)(const char *bone));    /* by which share such bones carry it */
void skin_free(struct skin *skin);

/* places: of each bone, as pose_place gives them. moved: room for as many as there are joints. at: for as many as there are points. */
void skin_place(const struct skin *skin, const struct matrix *places, struct matrix *moved, struct vector *at);
void skin_place_these(const struct skin *skin, const struct matrix *places, const int *these, int count, struct matrix *moved, struct vector *at);    /* only those; the others stay as they are in at */
void skin_as_built(const struct character *character, const struct skin *skin, struct vector *at);    /* where they are if nothing moves her */
