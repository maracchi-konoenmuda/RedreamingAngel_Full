/* face_book.h: the faces that a dancer has: those of the clips that the game made for her, and those that the text puts together of them.
 * In:     a character; where the text says so, her file of the earlier project; the names of clips, by how they end
 * Out:    how much there is of each shape of her face, in each frame of a clip, or in the one face that a clip stands for
 * Test:   tests/4_join/test_faces.c */
#pragma once
#include "character.h"
#include "faces_text.h"

/* What the game calls some shapes of a face, of all its characters: those that shut both eyes and the left one, and that pull a corner of the mouth up and out. */
static const char EYES_CLOSE[] = "Fac_Eye_Close", LEFT_WINKS[] = "Fac_Eye_L_Wink", LEFT_CORNER_UP[] = "Fac_Mth_L_Up", LEFT_CORNER_OUT[] = "Fac_Mth_L_Out";

struct face_clip { char name[CLIP_ROOM]; int frames; double *keys; };    /* keys: of each frame all shapes, as her file has them in order */
struct face_named { char name[CLIP_ROOM]; double *shapes; };
struct face_book {
    const struct character *her;
    int shapes, dancer;
    bool *mouth, *brows, *eyes, *left_eye, *lids, *angry;    /* of each shape */
    const wchar_t *data;
    const struct faces_text *text;
    int clip_count, face_count;
    struct face_clip *clips;
    struct face_named *faces;
};

void face_book_begin(struct face_book *b, const struct character *her, int dancer, const wchar_t *data, const struct faces_text *text);
void face_book_end(struct face_book *b);
int face_shape(const struct face_book *b, const char *name);    /* -1 if she has none */

/* Both stay until the end. A clip is known by how its name ends, and the first that ends so counts. No keys, or NULL, if she has none; why then says so. */
struct face_clip face_book_clip(struct face_book *b, const char *name, char why[REASON_ROOM]);
/* The face that a clip stands for: where the corners of the mouth are highest and widest. Or one that the text puts together. */
const double *face_book_face(struct face_book *b, const char *name, char why[REASON_ROOM]);
