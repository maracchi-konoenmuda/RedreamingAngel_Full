/* character.h: a character: what is seen of her in one of her outfits, and the game's clips for her. Her dance is a file of its own: dance_file.h.
 * In:     a .character file, and an .outfit file that goes with it; form.h says how they are laid out
 * Out:    her bones, textures, materials, parts, face shapes and clips, and how she is driven; the same of her in the other outfit
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include "clip.h"
#include "rest.h"

struct texture { const struct file_texture *head; const uint8_t *bytes; int32_t in_default; };    /* which of the default outfit's it is, or -1 */
struct part {
    const struct file_part *head;
    const struct vertex *vertices;
    const struct file_joint *joints;
    const uint32_t *indices;
    const struct file_patch *patches;
    bool shown;                      /* no weapon or the like, and she has not taken it off */
};
struct shape { const struct file_shape *head; const struct file_shift *shifts; };

enum { MOST_THINGS = 4096 };         /* of each kind, bones among them; no character of the game has a tenth of it */
struct character {
    const uint8_t *file;             /* the pointers lead into it; those of an outfit into that of the default outfit too */
    const struct character *defaults;    /* she in her default outfit, if this is another one */
    const char *name;                /* in the game; NAME_ROOM letters on, that of her outfit */
    uint32_t bone_count, texture_count, material_count, part_count, shape_count, clip_count, cloth_count;
    const struct file_bone *bones;
    struct texture *textures;
    const struct file_material *materials;
    struct part *parts;
    struct shape *shapes;
    struct clip *clips;
    const struct clip *stands;       /* the one in which she stands */
    /* These only if defaults is there. Of each of her things, which of the default outfit's it is, or -1: */
    const int32_t *bones_in_default, *textures_in_default, *shapes_in_default, *clips_in_default;
    int32_t *bones_here, *shapes_here;           /* of each of the default outfit's bones and shapes, which of hers it is, or -1 */
    struct rest rest;                /* for swinging, looking and driving. Without a state she cannot be driven */
};

/* If the file is damaged or something is missing in it, gives back false and says why in plain words. */
bool character_open(const wchar_t *path, struct character *character, char why[REASON_ROOM]);
/* The same without some of her clothes. takes_off: the name of these parts, in which * stands for any letters; empty if she wears all. If it names none of hers, that is wrong too. */
bool character_open_without(const wchar_t *path, const char *takes_off, struct character *character, char why[REASON_ROOM]);
/* The same for her in another outfit. What moves her in the default outfit moves her in this one too, and what only this one has goes by
 * its own movement. defaults: she in her default outfit, who has to stay open as long. */
bool character_open_outfit(const wchar_t *path, const struct character *defaults, struct character *character, char why[REASON_ROOM]);
void character_close(struct character *character);

bool texture_is_packed(uint32_t format);                             /* 16 bytes for every 4 by 4 pixels */
uint64_t texture_size(const struct file_texture *t);                 /* bytes of all its sizes together, by its format, width, height and mips; 0 if there can be no such texture */
int character_bone_of_body(const struct character *c, const char *name);    /* called so whoever has it, such as L Hand; -1 if there is none */
