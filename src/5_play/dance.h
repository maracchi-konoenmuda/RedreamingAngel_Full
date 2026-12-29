/* dance.h: the dancers on their marks: they stand, and dance to the song. The song's moment alone says how they are, but for who is driven.
 * In:     the dance's text, the files it names, from the data folder; when to begin, to stop, to go on, where to go, how fast, and what to repeat;
 *         what a driven one is asked for
 * Out:    the pose of each
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include "dance_text.h"
#include "drive.h"
#include "dent.h"
#include "speaker.h"

void dance_start(const struct dance_text *text, const wchar_t *data);    /* a file that is missing or damaged is told, and the others go on without it */
void dance_begin_chests(void);            /* works out beside the picture how their chests give way. Once all else is there that the program needs at the start: this takes over a gigabyte for a while */
bool dance_stop(void);                    /* false if something is still being worked out: then the program has to end by report_leave */

void dance_begin(void);                   /* with the song, from the beginning */
void dance_pause_or_go_on(void);

/* With the song, whether it plays or is paused. While they stand, it is paused there. holds: it waits until dance_let_go. */
void dance_go_to(double seconds, bool holds);
void dance_let_go(void);
void dance_go_to_section(int by);         /* to the first whole frame of the next (1) or of the one before (-1) */
void dance_step(int by);                  /* pauses, and goes so many frames on, or back, but not beyond the first and the last */

/* Slower (-1) or faster (1), within these. But at full speed a timer is the clock, and the song is silent. */
struct speed { double times; const wchar_t *name; };
const struct speed *dance_speed(void);
void dance_change_speed(int by);

/* The section of the moment is played again and again, from the bar it begins on, and so is every other that is gone to after that.
 * Before the first section that one is next; after the last there is none, and the dance ends. */
void dance_repeat_or_not(void);
bool dance_repeats(void);
struct stretch dance_repeated(void);      /* in the song, from the moment on; none if both ends are 0 */

/* Only while the song is still or paused: from then on she is driven, and goes on as she is asked until she is asked for something else. Once the song goes
 * on or to another moment, all are back in the dance, or on their marks. */
void dance_ask(int dancer, struct asked asked);

double dance_length(void);                /* s, from the song's beginning to the latest of three: the song's end, the last section's, and when they stand again */
void dance_pass(double seconds);          /* so much time has passed */

/* Dancers are counted in the order of the text. */
const struct character *dance_character(int dancer, enum outfit outfit);    /* NULL without its file */
enum outfit dance_outfit(int dancer);                   /* that she wears now */
const struct pose *dance_pose(int dancer);              /* as she is now, in that; only if her file is there */

/* How her chest gives way to her arms in that pose, which is that of dance_pose; NULL if it does not. Of each it holds until she is asked for again. It is worked out beside the picture after the start,
 * and she is drawn as without until it is there; then it comes softly. */
const struct dent *dance_dent(int dancer, const struct pose *pose);
void dance_wait_for_chests(void);         /* of the outfits that are worn now, until they are there, and there at once in whole: for a run that has to be the same each time. Whose there is no memory for stays as without */

/* The song and where they are in the dance stay as they are. V passes over who has no Moonlit outfit. */
void dance_change_outfit(int dancer);     /* into the next of those that she has: from the default into Moonlit, the further one, and back; there may be no such dancer */
void dance_change_outfits(void);          /* all into Moonlit, unless all of them wear it already */
void dance_write_down(void);
void dance_write_joints(void);            /* a line for each dancer: the moment, and where hips, head, hands and feet are, and which way she faces */
void dance_write_feet(void);              /* a line for each who is driven: where the balls of her feet are, which are planted, which way she faces, and where her hips are */
void dance_write_chests(void);            /* a line for each whose chest gives way in what she wears: by how much of what her arms ask for, and the how manieth it was to be worked out, 0 if it is not yet */
void dance_write_swing(void);             /* a line for each bone with settings for swinging: how much of the clips leaves it to swing, and from where to where it lies */
