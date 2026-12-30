/* scene.h: all that the checks look at: the dancers in both outfits as they were measured, and the section that is looked over.
 * In:     the dance's text and the private files it names
 * Out:    what was measured of each dancer in each outfit, or why she cannot be looked at
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "foot_table.h"
#include "found.h"
#include "in_chest.h"
#include "measure.h"
#include "reading.h"

struct scene {
    const struct dance_text *text;
    struct frames section;           /* frames of the dance, the first is 0 */
    bool is_clip;                    /* the game's own clip is danced in it, and the dancers in the video do not dance that */
    struct body bodies[MOST_DANCERS][OUTFITS_WORN];    /* the further outfit only of whoever has a chest that gives way: she dances the same in it, but her sleeves and what lies on her chest are others */
    struct measured measured[MOST_DANCERS][OUTFITS];
    struct in_chest in_chests[MOST_DANCERS][OUTFITS_WORN];    /* the same */
    const wchar_t *data;
    bool is_read[MOST_READINGS];     /* only those that the chosen sections need */
    bool is_told_still;              /* whether it was said that nothing says how the video's camera moved */
    struct reading readings[MOST_READINGS][MOST_DANCERS];
    struct foot_table foot_table;    /* where the dancers' feet point */
};

/* beside: NULL, or the same dancers in another dance, which is open already: what both have in common is measured only once. */
void scene_open(struct scene *scene, const struct dance_text *text, const wchar_t *data, const struct scene *beside);
void scene_close(struct scene *scene);
struct frames scene_frames(const struct scene *scene, struct frames timeline);    /* the same, counted from the dance's first frame, which is 0 */
/* Has the first section take in what is before it, and the last end with the dance. Opens the readings that go into it. */
void scene_choose(struct scene *scene, int section);
void scene_read(struct scene *scene);    /* opens the readings that go into its section, and are not open yet */
/* Whether the chosen section needs it: it goes into the section or comes near to it. Others may be open too, if all sections are looked over. */
bool scene_needs(const struct scene *scene, int reading);

/* Whether she can be looked at in this outfit. If not, that goes into found, but for a further outfit that she has not. */
bool scene_shows(const struct scene *scene, int dancer, int outfit, struct found *found);
/* What was measured of her in this outfit, not the further one; NULL if she cannot be looked at. What cannot be looked at goes into found. */
const struct measured *scene_look(const struct scene *scene, int dancer, int outfit, struct found *found);

void scene_not(const struct scene *scene, struct found *found, int outfit, const char *who, const char *why);    /* it could not be looked at in the whole section */

enum { SOMEBODY = -1 };
void scene_whose(const struct scene *scene, int dancer, int side, const char *part, char who[WHO_ROOM]);    /* such as "<her name>'s left arm". side: LEFT, RIGHT, or SOMEBODY for neither */
