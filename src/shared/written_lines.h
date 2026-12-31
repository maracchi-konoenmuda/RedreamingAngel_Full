/* written_lines.h: the lines of a dance's text that the programs write themselves: what was made in which frames, and where the dance lies as it was before.
 * In:     such a line; or a dance's text that was just written, the frames that were made anew, and the lines that hold for them now
 * Out:    what the line says; the text with these lines. A line about frames that were made anew holds no more: it goes, or is cut to the frames that are left
 * Test:   tests/2_change/test_change_lines.c
 *
 *     changed     <first>-<last> <checksum> <folder>                              change.exe: the dance before the changes that are in these frames
 *     changed-by  <first>-<last> <what the line "change" said>                    change.exe: one of these changes, for who reads the text
 *     made        <first>-<last> <checksum> <folder> | <checksum> <folder>        make.exe: the dance, and the movement as it was stored, before these frames were made anew
 *     chest-done  <first>-<last>                                                  clear.exe --chest: here the chest goes along, and elbows went out for it */
#pragma once
#include "dance_text.h"

enum { WRITTEN_LONG = 4096 };                         /* bytes of such a line, with its end: what a wish said and two long folders go into it */
enum written_word { WRITES_CHANGED = 1, WRITES_CHANGED_BY = 2, WRITES_MADE = 4, WRITES_CHEST_DONE = 8 };    /* some of them, added up */

/* A line that one of the programs wrote: false if the word is none of theirs. fault: what is wrong in it, or NULL. */
bool written_take(struct dance_text *text, const char *word, const char *said, const char **fault);

/* Takes the lines with these words out of a text for the frames that were made anew, and puts others before its first dancer; in a record, which names none, at its end. lines: each with its end; "" for none. */
bool written_put(const wchar_t *path, struct frames anew, unsigned words, const char *lines, char why[REASON_ROOM]);

/* These add a line to others. False if there is no room for it. */
bool written_changed(char *lines, size_t room, struct frames of, const struct lies_at *dance);
bool written_changed_by(char *lines, size_t room, struct frames of, const char *said);
bool written_made(char *lines, size_t room, struct frames of, const struct lies_at *dance, const struct lies_at *movement);
bool written_chest_done(char *lines, size_t room, struct frames of);

/* In which frames a text says that the chest is done: of each one from first on, so many. They stay as they are if there is no such text. */
void written_chests_in(const wchar_t *path, int first, int count, bool *done);
