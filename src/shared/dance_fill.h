/* dance_fill.h: puts what a dance says into the structure that all programs go by, one thing after another, and refuses what cannot be.
 * In:     one thing that is said, already taken apart: by dance_master.c from the dance's code, or by dance_text.c and those beside it from a text
 * Out:    struct dance_text; or in plain words what is wrong with what was said
 * Test:   tests/shared/test_whole_dance.c
 *         That the same is refused in a text is tested where its lines are: tests/5_play/test_timeline.c, tests/2_carry/test_carry.c, tests/3_swing/test_hang.c, tests/7_flow/test_flow.c.
 *
 * Each function gives back NULL, or what is wrong. */
#pragma once
#include "dance_text.h"

/* What a dance says once. All but the last nine are needed. */
enum once { ONCE_NAME, ONCE_SONG, ONCE_VIDEO, ONCE_TEMPO, ONCE_BEATS, ONCE_FIRST_BAR, ONCE_BEGINS, ONCE_NEEDED,
            ONCE_STUDIO = ONCE_NEEDED, ONCE_STORED_ON, ONCE_MOVEMENT, ONCE_STRETCHES, ONCE_STUDIO_FLOOR, ONCE_CLEAN_COLORS, ONCE_BIG_SCREEN, ONCE_HANDS_READ, ONCE_MAPS, ONCE };
extern const char *const ONCE_WORDS[ONCE];                           /* as a text says them, and as a person is told of them */

struct filling { struct dance_text text; bool said_once[ONCE], marked[MOST_DANCERS]; };

struct filling *fill_begins(void);                                   /* an empty one. There is only one at a time */
const struct dance_text *fill_ends(struct filling *f, char why[REASON_ROOM]);    /* once all is said: NULL if something is missing, or names what is not there. What it gives back is a copy, and stays until the program ends */

const char *fill_once(struct filling *f, enum once which);           /* that this is said now; wrong if it was said already */
const char *fill_once_words(struct filling *f, enum once which, const char *said);    /* a name, a file or a folder */
const char *fill_once_number(struct filling *f, enum once which, double is);          /* tempo, beats, first-bar, begins */
const char *fill_studio_floor(struct filling *f, double larger, double x, double z);

const char *fill_section(struct filling *f, int first, int last, enum accepted accepted, const char *name);
const char *fill_reading(struct filling *f, struct frames frames, double begins, const char *folder, const char *outlines);
enum fill_frames { FILL_HOLDS, FILL_BETTER, FILL_OPEN_AGAIN };        /* what says nothing but some frames */
const char *fill_frames(struct filling *f, enum fill_frames which, struct frames frames);
const char *fill_crowd_jumps(struct filling *f, struct bars bars);

/* A dancer, and what is said of her. her: which of dance_text.dancers. */
enum her_file { HER_FILE, HER_DANCE, HER_OUTFIT, HER_OUTFIT_DANCE, HER_FURTHER_OUTFIT, HER_FILES };
const char *fill_dancer(struct filling *f, const char *name);
const char *fill_her_file(struct filling *f, int her, enum her_file which, const char *file);
const char *fill_her_clips(struct filling *f, int her, enum outfit outfit, const char *file);
const char *fill_takes_off(struct filling *f, int her, const char *parts);
const char *fill_mark(struct filling *f, int her, double x, double z);
const char *fill_outline(struct filling *f, int her, int nth);
const char *fill_shoulders(struct filling *f, int her, double degrees);
const char *fill_chest_gives(struct filling *f, int her, double metres);

/* What was looked up for her, or is wanted otherwise. The dancer stands in what is given. */
const char *fill_lost(struct filling *f, const struct lost_text *is);
const char *fill_elsewhere(struct filling *f, const struct elsewhere_text *is);
const char *fill_foot(struct filling *f, const struct foot_text *is);
const char *fill_reach(struct filling *f, const struct reach_text *is);

/* ---- dance_fill_moves.c: the moves. What a move tells and so on is of the last one ---- */
const char *fill_move(struct dance_text *t, struct frames frames, enum body_part lead, const char *name);
const char *fill_move_tells(struct dance_text *t, const char *said);
const char *fill_move_like(struct dance_text *t, const char *said);
const char *fill_move_held(struct dance_text *t, int until);

/* ---- dance_fill_hangs.c: what hangs on a dancer ---- */
const char *fill_hangs(struct dance_text *t, const struct hangs_text *is);
const char *fill_hangs_too(struct dance_text *t, const struct hangs_too_text *is);
const char *fill_turns_with(struct dance_text *t, const struct turns_with_text *is);
const char *fill_lies_on(struct dance_text *t, int her, bool only_behind, const char *bones);
const char *fill_sways(struct dance_text *t, const struct sways_text *is);
const char *fill_kept_off(struct dance_text *t, const struct kept_off_text *is);
const char *fill_goes_together(struct dance_text *t, const struct goes_together_text *is);
const char *fill_turns_at_most(struct dance_text *t, int her, const char *bones, double degrees);
