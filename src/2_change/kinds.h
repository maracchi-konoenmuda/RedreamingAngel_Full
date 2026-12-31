/* kinds.h: what a kind of change is: a word, and a function that says how she would go if the change were wholly there. All else is done for it by lay.c:
 *          who and which part, how softly it comes and goes, by which share, feet that stand, legs that reach, and knees and elbows that bend one way.
 * In:     a line of the dance's text; how one dancer goes in one outfit, as the lines above have made it
 * Out:    how she would go
 * Test:   tests/2_change/test_change.c
 *         What begins with the dance, or one part after another, is tested by tests/2_change/test_change_alive.c.
 *
 * A new kind is a file of its own with one struct kind in it, and its name in the list in kinds.c. Nothing else has to know of it. */
#pragma once
#include "body.h"
#include "otherwise.h"
#include "small_bones.h"
#include "soles.h"

/* Where a change is wholly there, if it is laid on a written move. */
enum when_there {
    AT_KEY_POSE,                     /* it comes on the way to the key pose, stays while she holds that, and goes on the way to the next */
    INTO_THE_NEXT,                   /* the same, but it goes until the next key pose however late that move begins, if not later than two seconds */
    ON_THE_WAY,                      /* only between the two key poses: neither is changed */
};
enum how_it_comes {
    SOFTLY,
    BY_ITSELF,                       /* the kind sees to it, and lay.c lays it on wholly */
    PART_BY_PART,                    /* the same, but in the frames that comes and goes say, as one part goes before the other */
    FRAME_BY_FRAME,                  /* the kind makes its own share of it in each frame, as what lies between both ends would leave the floor; else as SOFTLY, and so never so fast that it jumps */
};
/* What feet do that stand. */
enum feet_do {
    FEET_KEEP_SPOTS,                 /* she steps when she did; a foot that stands may stand elsewhere, but never slides */
    FEET_GO_OVER,                    /* another movement with stands of its own: each foot goes over to it, and back, by a step */
    FEET_IN_TIME,                    /* the same stands, but at another time */
};

struct change;
struct kind {
    const char *word;
    const char *needs;               /* what has to stand behind it, for whoever wrote it otherwise */
    enum when_there there;
    enum how_it_comes comes;
    enum feet_do feet;
    bool (*make)(struct change *c, const char *words, char why[REASON_ROOM]);    /* false: it cannot be, and why */
    bool goes_by_a_pose;             /* and so about, which names one, says something */
    bool moves_ends;                 /* it says where a hand or a foot goes, which the arm or the leg carries: a hand alone cannot */
    bool turns_feet;                 /* it knows what a foot alone does; all others take a foot with its leg */
};
const struct kind *kind_called(const char *word);    /* NULL if there is none */
void kinds_name(char *to, size_t room);              /* all of their words */

/* When: in frames of the timeline. */
struct when { struct frames all, whole; int key, before; };    /* all: its first and last frame are the last that are not changed; key: of its key pose, and of the one before that; NO_FRAME if it is laid on frames */
bool when_of(const struct dance_text *text, const struct change_text *line, const struct kind *kind, struct when *when, char why[REASON_ROOM]);
bool when_from_the_start(const struct when *when);   /* whether it is wholly there from its first frame on, as nothing was before it */
/* Of each of its frames, how much of the change is there: 0 at both ends, and there as slow as can be; but what is there from the start is wholly there from its first frame on.
 * waits: which share of the way to come and to go passes before it begins to. */
void when_share(const struct when *when, double by, double waits, double *share);

/* What a kind has worked out of one line for one dancer that is the same in each of her outfits: made for the first one that is worked on, and taken again for the others. */
struct kept { void *made; void (*let_go)(void *made); };    /* made: NULL as long as there is nothing; let_go: frees it */

struct known_ways;
struct hands;

/* One change, for one dancer in one outfit. Frames are counted from 0, its first one. */
struct change {
    const struct dance_text *text;
    const wchar_t *data;             /* the folder in which what a line names lies */
    const struct change_text *line;
    const struct kind *kind;
    struct when when;
    int count;
    const struct body *her;
    struct small_bones *small_ones;
    struct sole *soles;              /* of both her shoes; see change_soles */
    const struct danced *was;        /* as the lines above have made it: these frames of the block, with where her bones are in the room */
    struct otherwise *to;            /* the same at first; the kind changes it into how she would go. What is not of the parts that are asked for is not taken over */
    double *waits;                   /* of each bone: 0 at first; see when_share. For parts that begin one after another */
    struct vec *ankles[SIDES];       /* where the ankles would be: NULL at first, and as the bones have them. See change_ankles */
    bool legs_made;                  /* the kind has put the legs that are asked for where they are to be, as far as the change is there in each frame: lay.c takes them as they are */
    const struct source *sources; int dancer, outfit;    /* everybody before any change */
    const struct danced *all; int all_first;    /* all frames that are worked on, and which of the timeline is the first */
    const struct danced *all_in_default;    /* the same of her in the default outfit, from which others borrow what they have no movement of their own for */
    const struct hands *hands; const char *hands_why;    /* the dancers' hands as they were read from the video; or NULL, and why */
    bool *looked;                    /* NULL, or of each of these frames, whether it was looked at besides its own: change_pose_at notes it */
    struct kept *kept;
    struct known_ways *known;        /* NULL, or what this line found the last time and may go by to be quicker; see calmest_way.h */
    char *told; size_t told_room;    /* what is to be said of it */
};
struct source { struct body *bodies[OUTFITS]; int begins; };    /* of a dancer; NULL for an outfit that she has not; begins: which frame of the timeline is the dance's first */

bool change_asks(const struct change *c, enum changed_part part);
void change_tell(struct change *c, const char *format, ...);
bool change_about(const struct change *c, int otherwise, int *frame, char why[REASON_ROOM]);    /* the frame of the timeline that it goes by; otherwise: if the line names none */
bool change_frame(const struct change *c, int frame, struct danced *one);      /* she in any frame of the timeline, as the lines above have made it, followed: that frame alone. True if one is to be freed */
void change_pose_at(const struct change *c, int frame, struct posed *p);    /* p: begun with her bones; how she is in any frame of the timeline, as the lines above have made it */
bool change_clip(const struct change *c, const char *name, struct body *there, char why[REASON_ROOM]);    /* she in a clip of her default outfit whose name ends so; there: not to be closed */
static inline struct quat turned_beside(struct quat q) { return (struct quat){ q.x, -q.y, -q.z, q.w }; }    /* a turn as a mirror shows it, in which left is right */
double finger_waits(int finger);                                            /* what share of its way each finger waits before it goes, 0 the thumb to 4 the little finger */
const struct sole *change_soles(const struct change *c);                    /* of the left shoe and of the right one: they hang on how she is built, and so are looked for once and kept */
struct vec *change_ankles(struct change *c, int side);                      /* to be filled for each frame; at first where they were */
double change_arm_lifted(const struct posed *p, int side);                  /* degrees; an arm that hangs along her back is at 0 */
void change_lift_shoulder(struct posed *p, int side, double lifted);        /* a shoulder goes up with its arm, as the animators have it; lifted: how far the arm was, before it was moved in p. Its end has to be put in place anew */
double change_reach(struct posed *p, int side, struct vec to);              /* bends an arm so that its hand comes there, turned as before, and has the shoulder go along; gives back by how much it falls short, m */
void change_follow_arm(struct change *c, struct posed *p, int side, int frame);    /* takes over an arm that was bent or turned in p, with its shoulder and its small bones */
void change_takes_arm(struct change *c, int side);                          /* gives all of these bones rows of their own: to be called before several cores follow an arm, a frame each */
void change_takes_leg(struct otherwise *o, const struct small_bones *small_ones, int side);    /* the same for a leg with its foot, its toes and its small bones */
bool change_ways(const struct change *c, const char *words, struct vec *by, char why[REASON_ROOM]);    /* ways and how many metres each, as in: left 0.1 down 0.03; also along her path or beside it */
struct vec change_ways_in(const struct change *c, const char *words, const struct posed *p);    /* the same, once these words were found right, where own- goes by how she faces in p */
bool change_moments(const struct change *c, const char *words, struct frames *f, int *end);            /* one moment or two, in frames or in bars and beats, as everywhere in a dance's text; but no move, as that says when the whole change is. end: how many letters it took */
struct vec change_way(const struct change *c, const struct posed *p, const char *word);      /* 1 long; left, right, front, back, up or down on the stage, or own-left and so on by which way she faces in that pose; 0 if it is none */
