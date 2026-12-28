/* survey.h: goes over all color textures of the clothes, and lists where one may see a fault, the worst first, with close-ups.
 * In:     the wardrobe, and the text of what is never touched
 * Out:    survey.html, survey.txt, the lines that would mend it (survey.look) and a picture of each place in a folder: as it is, and as the card alone would make it
 * Test:   tests/9_clean/test_clean.c */
#pragma once
#include "look_text.h"
#include "wardrobe.h"

enum fault { FAULT_STAIRS, FAULT_BANDS, FAULT_BLOCKS, FAULT_SCRATCHES, FAULTS };
enum { WINDOW_TILES = 6, WINDOW = WINDOW_TILES * TILE };    /* pixels, each way, of what one close-up shows */
struct found_place {
    int garment, x, y;                       /* its left and upper edge */
    enum fault worst;
    double of[FAULTS];                       /* how much there is of each: square millimetres on her, times the levels by which they are off */
    double mm;                               /* how large a pixel is there */
    const char *where;                       /* the bone that most of it goes with */
    bool shared, mirrored;                   /* the same pixels are seen in several places of hers; and in one of them mirrored */
    rgba *is, *tried;                        /* WINDOW by WINDOW; what is not touched is grey */
};
struct survey { struct found_place *places; int count; double all[FAULTS]; };

/* The worst places of one garment, put with those that are there. */
void survey_garment(const struct cloth_table *t, int garment, struct survey *s);
bool survey_of_all(const struct wardrobe *w, const struct look_text *text, struct survey *s, char why[REASON_ROOM]);    /* the worst first */
bool survey_write(const struct survey *s, const struct wardrobe *w, const wchar_t *folder, char why[REASON_ROOM]);
void survey_free(struct survey *s);
