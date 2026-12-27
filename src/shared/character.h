/* character.h: a character's file of the earlier project, read as it is: what is seen of her, how she stands and her dance.
 * In:     a .character file, and an .outfit file that goes with it
 * Out:    her bones, textures, materials, parts and face shapes, and two of her clips; the same of her in the other outfit
 * Test:   tests/5_play/test_dance.c
 *
 * The file is little-endian and holds the structures named file_ below as they are, each list without gaps:
 *     file_head; her name and her outfit's, 64 letters each; a number that is 0 in the file of her default outfit;
 *     how many bones, textures, materials, parts, shapes, clips and cloths there are; then
 *     bones; textures: file_texture, its bytes, and up to 3 more to make them a multiple of 4; materials;
 *     parts: file_part, vertices, joints, indices, patches; shapes: file_shape, shifts;
 *     clips: file_clip, and its tracks: file_track and its keys.
 * What follows, for swinging, looking and driving, is not read.
 *
 * The file of another outfit is the same but for this: the number is the checksum of the file of her default outfit. After the counts it says
 * of each bone, texture, shape and clip, in this order, which of those in that file it is, or -1. Of the textures only those with -1 follow,
 * and in a clip only what the default outfit's has not. */
#pragma once
#include "reason.h"
#include "vertex.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

enum { NAME_ROOM = 64 };

struct file_head { char kind[8]; uint32_t version, length, checksum; };    /* the checksum is the CRC-32 of all that follows */

struct file_bone { char name[NAME_ROOM]; int32_t parent; struct placement built; };    /* a parent, or -1, comes before its children */

struct file_texture { char name[NAME_ROOM]; uint32_t format, width, height, mips, size; };
enum texture_format {                /* the numbers that Direct3D has for them */
    COLORS_LINEAR = 28, COLORS_SRGB = 29,        /* red, green, blue and alpha, a byte each */
    PACKED_BRIGHT = 95, PACKED_LINEAR = 98, PACKED_SRGB = 99,    /* BC6H and BC7 */
};

enum look { LOOK_AS_PAINTED, LOOK_DRAWN, LOOK_FACE, LOOK_EYES, LOOKS };

struct file_material {
    char name[NAME_ROOM];
    int32_t texture;                 /* its colors; -1 for none */
    uint32_t laid_over;              /* 1: lies over what is behind it, as much as its alpha says */
    uint32_t both_sides;             /* 1: is seen from behind too */
    float4 color, piece;             /* as in paint */
    uint32_t look;
    int32_t normals, made_of, finish, matcaps[STUFFS];    /* textures; -1 for none. A drawn look has the first three */
    uint32_t skin, glows, matcaps_painted;                /* these and the next as in paint */
    float bumps, metallic, glossiness, highlights, line_width, line_back;
    struct stuff stuffs[STUFFS];
    int32_t face_map;                /* for LOOK_FACE and LOOK_EYES: a texture, see TEXTURE_FACE_MAP */
    int32_t eye_colors;              /* for LOOK_EYES: a texture of 16 by 16 colors; each piece of the eyes is multiplied by one */
    float2 nose_line;                /* as in paint */
    uint32_t fades;                  /* 1: bangs that let through what shows_through. Only of a drawn look */
    uint32_t shows_through;          /* 1: a brow or the like. Only of a face */
    uint8_t more_look[32];           /* what shines by itself after a texture of its own, and edges of a color of their own; no outfit of the three has them */
};

struct file_joint { uint32_t bone; struct matrix from_mesh; };    /* from_mesh: from where the vertices are given to how the bone sees them */
struct file_patch { uint32_t first, count, material; };         /* indices that share a material; or a material that is none of hers: never seen. See SHADES_FACE */

#define NO_BONE UINT32_MAX
#define SHADES_FACE (UINT32_MAX - 1)    /* a patch with this for a material is never seen: its shadow falls on the face */
enum { PART_SHOWN = 1 };             /* others are weapons and the like */
struct file_part {
    char name[NAME_ROOM];
    uint32_t shown, vertices, joints, indices, patches;
    uint32_t head;                   /* the bone of the head it belongs to, or NO_BONE */
    struct vector faces, top;        /* as that bone sees them: the way the head looks, and up */
};

struct file_shape { char name[NAME_ROOM]; uint32_t part, shifts; };    /* such as a face that shuts its eyes */
struct file_shift { uint32_t vertex; struct vector by; };

enum { CLIP_STAND = 1 };             /* what a clip is for; the others are found by their names */
struct file_clip {
    char name[128], plain[NAME_ROOM], group[NAME_ROOM], button[NAME_ROOM];
    char why_not[128];               /* why it cannot be played; empty if it can */
    uint32_t use, goes_round;
    int32_t then;
    uint32_t frames, tracks;
    float rate, length;              /* frames a second; seconds */
    uint32_t leaves_outfit;
    char becomes[NAME_ROOM];
    float gone_at;
    uint32_t fights, shows_cat;
};

enum track_moves { TRACK_POSITION, TRACK_TURN, TRACK_SCALE, TRACK_SHAPE, TRACKS_USED, TRACKS_KNOWN = 9 };
struct file_track { uint32_t moves, target, keys; };    /* target: a bone or shape; keys: one for each frame, or one for all */

struct texture { const struct file_texture *head; const uint8_t *bytes; int32_t in_default; };    /* which of the default outfit's it is, or -1 */
struct part {
    const struct file_part *head;
    const struct vertex *vertices;
    const struct file_joint *joints;
    const uint32_t *indices;         /* clockwise as seen from the front */
    const struct file_patch *patches;
};
struct shape { const struct file_shape *head; const struct file_shift *shifts; };
struct track { struct file_track head; const float *keys; };
struct clip { const struct file_clip *head; uint32_t number, track_count; struct track *tracks; };    /* number: which clip of the file it is */

struct character {
    const uint8_t *file;             /* the pointers lead into it; those of an outfit into that of the default outfit too */
    const char *name;                /* in the game */
    uint32_t bone_count, texture_count, material_count, part_count, shape_count, clip_count;
    const struct file_bone *bones;
    struct texture *textures;
    const struct file_material *materials;
    struct part *parts;
    struct shape *shapes;
    struct clip stands, dances;
};

/* dance: what the name of the clip that she dances ends in.
 * If the file is damaged or something is missing in it, gives back false and says why in plain words. */
bool character_open(const wchar_t *path, const char *dance, struct character *character, char why[REASON_ROOM]);
/* The same for her in another outfit. What moves her in the default outfit moves her in this one too, and what only this one has goes by
 * its own movement. defaults: she in her default outfit, who has to stay open as long. */
bool character_open_outfit(const wchar_t *path, const struct character *defaults, struct character *character, char why[REASON_ROOM]);
void character_close(struct character *character);

bool texture_is_packed(uint32_t format);                             /* 16 bytes for every 4 by 4 pixels */
uint32_t track_numbers(uint32_t moves);                              /* how many a key has; 0 if there is no such track */
