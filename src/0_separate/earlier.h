/* earlier.h: a character's file of the earlier project, which holds her, all her clips and the dance together.
 * In:     a .character, .form or .outfit file of that project, and what the names of certain clips say
 * Out:    what is in it, and what of it stays
 * Test:   tests/0_separate/test_separate.c
 *
 * It is laid out as form.h says of the new files, but for this:
 *     its mark and version are those of EARLIER_FILE, also for an outfit. Between names and counts every file has a number: 0 in that of the default outfit;
 *     a clip begins with file_earlier_clip, and the dance is one of the clips;
 *     what follows the clips says more: beside the counts of states and moves two more, of forms; after the moves the forms, by which one dancer becomes
 *     another in combat; and a gauge of combat, which ends the file. Nothing is left of these in the new ones. */
#pragma once
#include "character.h"
#include "rest.h"

enum { BUTTON_ROOM = 64, WHY_NOT_ROOM = 128 };
struct file_earlier_clip {
    char name[CLIP_NAME_ROOM], plain[NAME_ROOM], group[NAME_ROOM], button[BUTTON_ROOM];
    char why_not[WHY_NOT_ROOM];      /* why it cannot be played: it holds no movement, or it is made for another outfit; empty if it can */
    uint32_t use, goes_round;
    int32_t then;
    uint32_t frames, tracks;
    float rate, length;
    uint32_t leaves_outfit;
    char becomes[NAME_ROOM];         /* whom she turns into, and when; no other dancer does */
    float gone_at;
    uint32_t fights, shows_cat;
};

enum fate { STAYS, IS_THE_DANCE, FIGHTS, HOLDS_NOTHING, FATES };

struct earlier_clip {
    const struct file_earlier_clip *head;
    const uint8_t *tracks;           /* as they lie in the file */
    size_t tracks_size;
    enum fate fate;                  /* one that fights stays if it is asked for */
    int32_t number;                  /* which it is in the new file, or -1 */
};

struct earlier {
    struct character her;            /* its clips: only those that stay and the dance have tracks, those of the default outfit among them */
    struct earlier_clip *clips;      /* as many */
    uint32_t dance;                  /* which of them */
    uint32_t count[FATES];           /* of the clips, how many have each fate */
    uint32_t asked_for;              /* of those that stay, how many fight */
    const uint8_t *body;             /* from the bones to the shapes, as it lies in the file */
    size_t body_size;
    struct rest rest;
    uint32_t form_count;             /* how many others she can become in combat */
    int32_t *states;                 /* of each state, which it is in the new file, or -1 */
};

/* Clips are told by what their names say: those stand in the file, and not in the code. */
struct wanted {
    const char *dance;               /* what the name of the dance's clip ends in */
    const char *keep;                /* NULL, or what stands in the names of clips that stay although they are marked as fighting */
};

bool earlier_is_outfit(const wchar_t *path);    /* false also if it cannot be read */
/* defaults: NULL, or her default outfit if this is another. It has to stay open as long. If the file cannot be parted, gives back false and says why. */
bool earlier_open(const wchar_t *path, const struct wanted *wanted, const struct earlier *defaults, struct earlier *e, char why[REASON_ROOM]);
void earlier_close(struct earlier *e);

bool earlier_move_stays(const struct earlier *e, const struct file_move *move);    /* whether it leads from a state that stays into another */
