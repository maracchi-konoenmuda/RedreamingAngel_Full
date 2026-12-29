/* pressed_file.h: how a dancer's flesh gives way in a dance, as press.exe works it out once and the viewer plays it back: written and read.
 * In:     for each frame how far the nodes of a cage go (pressed_flesh.h), and which drawn points go with them
 * Out:    a .pressed file beside her .dance; from it, for any moment, how far each node goes
 * Test:   tests/4_press/test_pressed_file.c */
#pragma once
#include "character.h"
#include "pressed_flesh.h"

/* A drawn point that goes with the cage: in the cell whose least node is cell, and so far on in it each way, from 0 to 1. share: how much it goes along. */
struct pressed_point { uint32_t part, vertex, cell; float on[3], share; };

/* What it is called, beside the dance that she dances in that outfit: as that dance, with .pressed behind it. If the outfit has no dance of its own and borrows that of the default outfit, it is called
 * as the outfit's file, or two outfits would share a name. outfit: NULL, or the file of such an outfit. False if the name is longer than room. */
bool pressed_name(const wchar_t *dance, const wchar_t *outfit, wchar_t *name, size_t room);

/* One file: for one dancer in one outfit. Only stretches of frames in which something presses are in it; in all others nothing moves. */
struct pressed_file;
struct pressed_writer;
struct pressed_writer *pressed_write(const wchar_t *path, const struct character *her, float rate, uint32_t frames, int trunk, struct cage_size size, const float (*built)[3],
                                     const struct pressed_point *points, int point_count, char why[REASON_ROOM]);    /* built: where the nodes are as she was built, seen from the trunk bone */
bool pressed_write_frame(struct pressed_writer *w, uint32_t frame, const float (*goes)[3]);    /* one after another, the later ones later; frames left out are still */
bool pressed_write_end(struct pressed_writer *w, char why[REASON_ROOM]);
void pressed_write_forget(struct pressed_writer *w);         /* instead of the end: no file is written */

struct pressed_file *pressed_open(const wchar_t *path, const struct character *her, char why[REASON_ROOM]);    /* NULL: why says it. It has to be made for this very file of hers */
void pressed_close(struct pressed_file *f);                  /* NULL: nothing to do */
int pressed_trunk(const struct pressed_file *f);
struct cage_size pressed_size(const struct pressed_file *f);
const float (*pressed_built(const struct pressed_file *f))[3];
const struct pressed_point *pressed_points(const struct pressed_file *f, int *count);
bool pressed_at(const struct pressed_file *f, double seconds, float (*goes)[3]);    /* between two frames in between; false if nothing presses then, and goes is left as it is */
