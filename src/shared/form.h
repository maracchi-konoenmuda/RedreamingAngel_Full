/* form.h: how the files of a character, of her other outfit and of her dance are laid out, number by number.
 * In:     nothing
 * Out:    the structures that lie in the files, in the order that is written down here
 * Test:   tests/5_play/test_dance.c
 *
 * All three are little-endian and hold the structures named file_ below as they are, each list without gaps. Each begins with file_head.
 *
 * A character's file, .character, "SUN BODY":
 *     file_head; her name in the game and her outfit's, NAME_ROOM letters each; seven counts, 4 bytes each: bones, textures, materials, parts,
 *     shapes, clips and cloths; then
 *     bones; textures: file_texture, its bytes, and up to 3 more to make them a multiple of 4; materials;
 *     parts: file_part, vertices, joints, indices, patches; shapes: file_shape, shifts;
 *     clips: file_clip, and its tracks: file_track and its keys;
 *     for swinging: file_swing; cloths: file_cloth, nodes, bumps, links, sways;
 *     for looking, which no program reads yet but src/0_separate, that only takes it over: file_looking;
 *     for driving: how many states and moves there are, 4 bytes each; file_steps; states: file_state, 4 bytes for each of its frames (enum feet), and its
 *     extras; moves, by the state they begin in: of those that fit, the first counts.
 *
 * The file of another outfit, .outfit, "SUN OUTF", is the same but for this: between names and counts stands the checksum of the character's file
 * that it goes with. After the counts it says of each bone, texture, shape and clip, in this order, which of those in that file it is, or -1,
 * 4 bytes each. Of the textures only those with -1 follow, and in a clip only what the default outfit's has not. But a clip that is not as long as the default outfit's
 * holds all of its movement: so it is with a clip of the menus of two of them.
 *
 * A dance's file, .dance, "SUN DANC": file_head, file_dance, and its tracks: file_track and its keys. That of another outfit holds only what the
 * dance of the default outfit does not move, as clips do.
 *
 * Where a name below is unknown, nobody has found out yet what it says. */
#pragma once
#include "vertex.h"
#include <stdint.h>

enum { NAME_ROOM = 64, CLIP_NAME_ROOM = 128 };

struct file_head { char mark[8]; uint32_t version, length, checksum; };    /* length: of the whole file; the checksum is the CRC-32 of all that follows */

struct file_bone { char name[NAME_ROOM]; int32_t parent; struct placement built; };    /* a parent, or -1, comes before its children */

struct file_texture { char name[NAME_ROOM]; uint32_t format, width, height, mips, size; };
enum texture_format {                /* the numbers that Direct3D has for them */
    COLORS_LINEAR = 28, COLORS_SRGB = 29,        /* red, green, blue and alpha, a byte each */
    PACKED_BRIGHT = 95, PACKED_LINEAR = 98, PACKED_SRGB = 99,    /* BC6H and BC7 */
};

enum look { LOOK_AS_PAINTED, LOOK_DRAWN, LOOK_FACE, LOOK_EYES, LOOKS };

struct file_material {
    char name[NAME_ROOM];
    int32_t texture;                 /* its colors; -1 for none. In faces the alpha says where the line of the nose lies: 0 where it is drawn whole */
    uint32_t laid_over;              /* 1: lies over what is behind it, as much as its alpha says */
    uint32_t both_sides;             /* 1: is seen from behind too */
    float4 color;                    /* multiplies the texture */
    float4 piece;                    /* the piece of the textures that is used: width and height, left and first row; the whole is 1 by 1 */
    uint32_t look;                   /* enum look */

    /* Textures, -1 for none. A drawn look has the first three. */
    int32_t normals;                 /* red, green: the way it faces; blue: lighter or darker than its place would have it */
    int32_t made_of;                 /* red: which stuff, the first from 0.8 up, the last below 0.2; green: metal; blue: where it shines */
    int32_t finish;                  /* red: of bangs, how much they cover; green: gloss; blue: what glows and matcaps_painted say */
    int32_t matcaps[STUFFS];         /* of each stuff a picture of a ball made of it */

    uint32_t skin;                   /* which of the stuffs is skin; STUFFS for none */
    uint32_t glows;                  /* 1: the finish says where it shines by itself, and there no matcap is seen */
    uint32_t matcaps_painted;        /* 1: the finish says where the matcaps are seen; 0: everywhere */
    float bumps, metallic, glossiness, highlights;    /* how much there is of each; they multiply what the textures say */
    float line_width;                /* of the outline: so many times as thick as the usual one; 0 for none */
    float line_back;                 /* m; so far a vertex's marks may push the outline back */
    struct stuff stuffs[STUFFS];
    int32_t face_map;                /* a texture, for LOOK_FACE and LOOK_EYES. Red: how far round her head the light may go before a point is in shadow;
                                        green: how softly the shadow begins; blue: the spot on her nose; alpha: 0 where it is the way she faces that counts */
    int32_t eye_colors;              /* for LOOK_EYES: a texture of 16 by 16 colors; each piece of the eyes is multiplied by one */
    float2 nose_line;                /* how squarely one must look at her for it, seen from below and from her height; 1 is straight at her */
    uint32_t fades;                  /* 1: bangs that let through what shows_through. Only of a drawn look */
    uint32_t shows_through;          /* 1: a brow or the like. Only of a face */
    uint8_t more_look[32];           /* what shines by itself after a texture of its own, and edges of a color of their own; no outfit of the three has them */
};

struct file_joint { uint32_t bone; struct matrix from_mesh; };    /* from_mesh: from where the vertices are given to how the bone sees them */
struct file_patch { uint32_t first, count, material; };         /* indices that share a material; or a material that is none of hers: never seen. See SHADES_FACE */

#define NO_BONE UINT32_MAX
#define SHADES_FACE (UINT32_MAX - 1)    /* a patch with this for a material is never seen: its shadow falls on the face */
enum { PART_SHOWN = 1 };             /* others are weapons and the like */
struct file_part {                   /* indices: 4 bytes each, clockwise as seen from the front */
    char name[NAME_ROOM];
    uint32_t shown, vertices, joints, indices, patches;
    uint32_t head;                   /* the bone of the head it belongs to, or NO_BONE */
    struct vector faces, top;        /* as that bone sees them: the way the head looks, and up */
};

struct file_shape { char name[NAME_ROOM]; uint32_t part, shifts; };    /* such as a face that shuts its eyes */
struct file_shift { uint32_t vertex; struct vector by; };

enum { CLIP_STAND = 1 };             /* what a clip is for: she stands. 2 to 5 are others */
struct file_clip {
    char name[CLIP_NAME_ROOM];       /* in the game */
    char plain[NAME_ROOM], group[NAME_ROOM];    /* the same in plain words, and what it belongs to */
    uint32_t use, goes_round;        /* goes_round: 1: its end is its beginning */
    int32_t then;                    /* the clip that follows it, or -1 */
    uint32_t frames, tracks;
    float rate, length;              /* frames a second; seconds */
    uint32_t leaves_outfit;          /* only in an outfit's file: 1: it leaves still some of what only this outfit has, which is left to swing */
};

struct file_dance {
    uint32_t made_for;               /* the checksum of the character's or outfit's file that it moves */
    uint32_t frames, tracks;
    float rate, length;              /* these and the next as in file_clip */
    uint32_t leaves_outfit;
};

/* The first four are of her pose. A clip that takes her somewhere, or turns her as a whole, does so by her hips, and says it once more in the next two: how
 * far she is from where the clip began, and turned round y. What the others move is not read: blink, seen, camera. */
enum track_moves { TRACK_POSITION, TRACK_TURN, TRACK_SCALE, TRACK_SHAPE, TRACKS_OF_POSE, TRACK_WAY = TRACKS_OF_POSE, TRACK_WAY_TURN, TRACKS_USED, TRACKS_KNOWN = 9 };
struct file_track { uint32_t moves, target, keys; };    /* target: a bone or shape; keys: one for each frame, or one for all. See track_numbers */

/* ---- For swinging: the game's own settings, and read as in the earlier project, where docs/what-swings.md says how that was found.
 * What is called a share here is of the way, or of the speed, within one of the game's steps, a thirtieth of a second: from 0 to below 1 ---- */

/* How much of her own movement reaches what swings: only so much of this bone's in one of the game's steps. With more than that all goes along with her. */
struct file_swing { int32_t bone; float way, turn; };    /* bone: -1 if all of it does; m, radians */

struct file_cloth {                  /* one piece of what swings: lines from node to node, each with a bone along it */
    char name[NAME_ROOM];
    uint32_t nodes, bumps, links, sways;
    float weight;                    /* how much of its weight it feels */
    float sideways, up, turning;     /* how much it goes along with what it hangs on, without swinging: from 0 to 1 of how that moves, and turns */
};
struct file_node {                   /* one of its bones, or the end of the last one in a line, which is no bone */
    int32_t bone;                    /* of an end: the bone that it is the end of */
    int32_t parent;                  /* the node that it hangs from, an earlier one of this cloth; or -1: then it stays where the clip has it */
    uint32_t is_end;
    struct vector end;               /* where the end is, as seen from the bone */
    struct vector facing;            /* where the bone's flat side faces, as seen from it */
    float radius;                    /* m, that it keeps from a bump */
    float mass;                      /* which of two neighbors gives way more */
    float drop;                      /* so much of the cloth's weight */
    float slowing;                   /* the share that it loses of its speed over against her, */
    float follows;                   /* for which so much of how she moves it counts */
    float to_pose, straight, flat;   /* of the line that leads to it, the shares of the way: to where the clip has it; into line with the one before; into the plane of its flat side */
    float furthest, turns_back;      /* radians from where the clip has it; and the share that it is turned back of what is beyond that */
};
struct file_bump { int32_t bone; struct vector from; float from_radius; struct vector to; float to_radius; };    /* what the cloth is kept out of; m */
struct file_link { int32_t nodes[2]; float stretched, squeezed; };    /* keeps two nodes as far apart as the clip has them: the shares of the way back, if they are too far or too near */
struct file_sway {                   /* one of its bones goes to and fro by itself, for ever */
    int32_t node;
    float seconds;                   /* once there and back */
    float up[2], sideways[2];        /* radians, from where the clip has it: between which two angles; up is where its flat side faces */
    float up_starts, sideways_starts;    /* how many times it has gone there and back at 0 s; only what is beyond a whole one counts */
};

/* ---- For looking; taken over from the earlier project's files, and not read yet ---- */

struct file_looking { int32_t bones[4]; float unknown[6]; };                            /* how head and eyes turn to what she looks at */

/* ---- For driving. What the numbers say was worked out from the files of the three: it holds for every state and move of theirs ---- */

struct file_steps {
    int32_t bones[8];                /* thigh, calf, foot and toes of the left leg, then of the right. The toes' bone is where the ball of the foot is */
    float unknown[24];
    float turns_back, turns_on_spot; /* radians: asked to go further aside than this she turns by a clip: when she runs, and when she stands and is to walk */
    float unknown_2[2];
};

enum state_kind { STATE_STANDS, STATE_STARTS, STATE_GOES, STATE_STOPS, STATE_TURNS_BACK, STATE_TURNS_ON_SPOT, STATE_KINDS };
enum pace { PACE_WALK, PACE_RUN, PACE_SPRINT, PACES };
enum feet { FOOT_LEFT = 1, FOOT_RIGHT = 2 };                                               /* bits: those that stand */
struct file_state { char name[NAME_ROOM]; uint32_t clip, kind, pace, frames, extras; };    /* After it, of each frame, which feet stand.
                                                                                           No state that is left has extras */
struct file_extra { uint32_t unknown[4]; };

/* What she is asked for; one of them at a time. */
enum asks {
    ASKS_NOTHING = 1, ASKS_WALK = 2, ASKS_RUN = 4, ASKS_SPRINT = 8,
    ASKS_BACK = 16,                  /* to run or sprint, by more than turns_back aside of where she faces */
    ASKS_LEFT = 32, ASKS_RIGHT = 64, /* while she stands: to walk, by more than turns_on_spot aside */
};
struct file_move {                   /* from one state into another */
    uint32_t from, first, last;      /* while the clip of the one is in these frames */
    uint32_t unknown_number;         /* 14 from running to sprinting and back, otherwise 0 */
    uint32_t asked;                  /* enum asks: if she is asked for any of these */
    uint32_t unknown_zero;
    uint32_t to;
    uint32_t at_one_frame;           /* 1: first is last */
    float unknown_float;             /* 0 */
    float begins, begins_by;         /* the other's clip begins at so many seconds, and so many more for each second of this one's */
    float fades;                     /* s, in which the one goes over into the other */
};
