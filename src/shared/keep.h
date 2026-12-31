/* keep.h: writes what comes out: a dance with a section that goes otherwise, the movement as it is stored, and a dance's text that names them.
 * In:     a dance as it is, and how her bones go in some of its frames; a dance's text
 * Out:    files in a folder of their own. All that is not carried over is the same in them, bit by bit
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "bytes.h"
#include "dance_file.h"
#include "dance_text.h"
#include "result.h"
#include "skeleton.h"

/* What is laid into a dance: frames from first on. Of a bone that is not wanted, or does not move in hers, nothing changes. share: of each frame, how much
 * comes from hers and not from the dance as it is; a bone that is wholly wanted is taken as it is in all of them. */
enum wanted { NOT_WANTED, WANTED_BY_SHARE, WANTED_WHOLLY };
struct laid_in { const struct moves *hers; const enum wanted *wanted; const double *share; int first; };

/* her: in the outfit whose dance it is; the bones of hers are those of her default outfit. in: NULL to write the dance as it is. */
bool keep_dance(const wchar_t *path, const struct character *her, const struct dance *dance, const struct laid_in *in, char why[REASON_ROOM]);

enum { NAME_OF_DANCE = TEXT_ROOM + 16 };             /* letters */
void keep_name(wchar_t name[NAME_OF_DANCE], const char *dancer, enum outfit outfit);    /* of the file of a dance */

/* What lies beside a made dance and says which it is: for a dance in code its record, with the code beside it (dance_record.h); for one that is a text, that text as it is, but its dances are now those of a folder, as seen from the data folder. movement: so is its movement.
 * path: called as dance_record_name has it. What it says of its faces goes along, if there is something. */
bool keep_text(const wchar_t *path, const wchar_t *source, const struct dance_text *text, const wchar_t *folder, bool movement, char why[REASON_ROOM]);
