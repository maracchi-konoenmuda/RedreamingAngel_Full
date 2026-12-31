/* faces_text.h: what a dance says of its faces: who has which face when, who blinks, smiles and sings. None of that stands in here.
 * In:     its faces.c, by the library that was made of it; or a text, line by line. README.md explains the words
 * Out:    what it says, with every moment as a frame of the timeline
 * Test:   tests/4_join/test_faces.c */
#pragma once
#include "dance_text.h"

enum { CLIP_ROOM = 64, MOST_PARTS = 16, MOST_MADE = 64, MOST_CLIPS_ELSEWHERE = 16, MOST_LAID = 16, MOST_FACES = 128, MOST_EYES = 256, FACES_IN_TURN = 8, MOST_VOWELS = 8, SMILE_CLIPS = 3, MOST_SINGLE = 12, MOST_SINGS = 16 };

/* A face that is put together of some that she has: a whole one, and mouth, brows and eyes of others; empty: its own. Then single shapes of her face, and how much there is of each, from 0 to 1. */
struct single_shape { char name[CLIP_ROOM]; double much; };
struct made_text { char name[CLIP_ROOM], whole[CLIP_ROOM], mouth[CLIP_ROOM], brows[CLIP_ROOM], eyes[CLIP_ROOM]; bool never_angry; int shape_count; struct single_shape shapes[MOST_SINGLE]; };
struct clip_text { int dancer; char clip[CLIP_ROOM]; wchar_t file[FILE_ROOM]; };    /* one that only her file of the earlier project has */

struct face_text { double at; int comes; char name[CLIP_ROOM]; };    /* comes: in so many frames */
enum eyes_do { EYES_BLINK, EYES_SMILE, EYES_WINK, EYES_SHUT, EYES_SHUT_LEFT, EYES_SHUT_CALM, EYES_WORDS };
struct eyes_text { enum eyes_do what; double from, to, early, comes, goes; };    /* the last three in frames, only for those that are shut without a clip */
struct sings_text { double from, to, much; };
struct aside_text { double from, to, comes, goes, degrees, about[3]; char bones[2][CLIP_ROOM]; };    /* about: a way as the bone sees it on which hers hang; bones[0] empty: none */

struct of_dancer {
    int comes;                               /* the frames that a line "comes" said last: the faces below it take so long, and those that go round */
    int face_count, eyes_count, turn_count;
    struct face_text faces[MOST_FACES];
    double turn_bars, turn_later;            /* faces that go round: so many bars each, and so many bars later than bar 1 it begins */
    char turns[FACES_IN_TURN][CLIP_ROOM];
    struct eyes_text eyes[MOST_EYES];
    bool eyes_as_before;
    double sings_much;                       /* so much of the words her mouth forms: 0 none, 1 as they are sung */
    int sings_count;
    struct sings_text sings[MOST_SINGS];     /* where she forms more of them than that */
    struct aside_text aside;
};
struct part_text {
    struct frames frames;
    char under[CLIP_ROOM];                   /* a clip that goes round and round below its faces; empty: none */
    int under_from;                          /* the frame in which that begins */
    char lives[CLIP_ROOM];                   /* a clip that goes round and round, of which what mouth and brows do beside its middle face is laid on all of its faces; empty: none */
    int lives_from;                          /* the frame in which that begins */
    int from_before, into_after;             /* frames in which it comes out of the face before it, and goes into the one after it; 0: it does not */
    int around;                              /* frames before and after a blink in which the eyes go over; 0: within it */
    double lids;                             /* no eye is shut further by a face; 1: any may be */
    bool whole_frames;                       /* faces and eyes change on whole frames */
    double game_from, game_takes;            /* frames: from when on the face before is taken, and in how many; takes 0: never */
    struct of_dancer of[MOST_DANCERS];
};
struct laid_text { struct frames frames; int from, takes; };

struct faces_text {
    wchar_t before[FILE_ROOM], words[FILE_ROOM];    /* folders, as seen from the data folder */
    int words_from;                          /* the frame of the first words */
    int vowel_count;
    char vowels[MOST_VOWELS][CLIP_ROOM], smile[SMILE_CLIPS][CLIP_ROOM], blink[CLIP_ROOM];
    double sings;                            /* so much of the corners of a mouth is left while a word has it wide open */
    int made_count, clip_count, part_count, again_count, over_count;
    struct made_text made[MOST_MADE];
    struct clip_text clips[MOST_CLIPS_ELSEWHERE];
    struct part_text parts[MOST_PARTS];      /* the first goes on all the time, and the others are laid over it */
    struct laid_text again[MOST_LAID];       /* what is there is the same as from another frame on */
    struct laid_text over[MOST_LAID];        /* where the other parts lie over the first, and in how many frames they come and go */
};

int faces_text_part_at(const struct faces_text *t, int *frame);    /* the part that lies over the others in a frame; where something is danced again, the frame becomes that of the first time */
const struct faces_text *faces_text_open(const wchar_t *path, const struct dance_text *dance, char why[REASON_ROOM]);    /* NULL if something is wrong in it; why says in which line */
