/* whose.h: what of a dancer her trunk is, what her chest, what hangs on both, and what her arms are: by the bones that each drawn point goes with.
 * In:     her file, with one outfit
 * Out:    of each bone and each drawn point, whose it is; and where points are that go with several bones
 * Test:   tests/4_press/test_cage.c */
#pragma once
#include "character.h"
#include "space.h"

enum whose { NOBODY, OF_TRUNK, HANGS_ON_TRUNK, OF_ARM };     /* NOBODY: head, hair, legs */

struct sorted {
    const struct character *her;
    uint8_t *whose;                                          /* of each bone: enum whose */
    bool *is_chest;                                          /* of each bone: it carries what is soft */
    int hangs_on[2], trunk;                                  /* the bones on her ribs that both sides of her chest hang on, and the one of her spine that these hang on; -1 if she has no such chest */
};
void sorted_begin(struct sorted *s, const struct character *her);
void sorted_free(struct sorted *s);

float share_whose(const struct sorted *s, const struct part *part, uint32_t vertex, enum whose whose);    /* 0 to 1 */
float share_of_chest(const struct sorted *s, const struct part *part, uint32_t vertex);
bool is_seen(const struct sorted *s, const struct file_patch *patch);

/* Points that each go with some bones: a pull says how much with one of them, and where that bone sees the point, times that much. So no more than sums are left for each frame. */
struct pull { int bone; float at[3], share; };
struct carried { int count, *first; struct pull *pulls; };   /* the pulls of point i: from first[i] to before first[i + 1] */
void carried_add(struct carried *c, const struct pull *pulls, int count);    /* one more point */
void carried_free(struct carried *c);
/* seen: of each bone, what takes places from it to where they are asked for. */
void carried_place(const struct carried *c, const struct matrix *seen, float (*at)[3]);

int pulls_of(const struct part *part, uint32_t vertex, struct pull pulls[4]);    /* of a drawn point: how many there are */
struct vector place_pulled(const struct matrix *seen, const struct pull *pulls, int count);

struct matrix undone(const struct matrix *m);                /* back from where that leads, whatever the sizes in it are */
struct matrix *seen_from(const struct character *her, const struct matrix *places, int bone);    /* all bones, as that one sees them; free it */
