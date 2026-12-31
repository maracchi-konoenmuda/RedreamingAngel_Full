/* differs.h: one part of one dancer, picture by picture: how far ours is off what the maps have; and the stretches in which that is too much.
 * In:     the numbers of each picture, or why there are none
 * Out:    a list of places, and a count of what was looked at and what not
 * Test:   tests/6_check/test_maps_told.c */
#pragma once
#include "found.h"
#include "on_maps.h"

/* One use of the maps. */
struct use {
    const char *what;                /* is looked at */
    double most;                     /* that may be off before it is told; m or degrees */
    const char *unit;
    double units;
    int least;                       /* pictures in a row; fewer are told by nobody */
    int each;                        /* frames from one picture to the next */
    const char *trust;               /* what looking at places of it by eye has shown */
};

/* One row. NAN: that is not known. */
struct differs_at { enum why_not why; double off, maps, ours, estimate; };    /* off: ours against the maps, less than 0 the other way; or how far apart, if there are no two ways */
struct place_told { int dancer; unsigned parts; char who[WHO_ROOM]; struct frames frames; int at; struct differs_at worst; int asked; };    /* parts: bits of enum changed_part; at: the frame that is worst; asked: which of the text's lines owner-asked, or -1 */
struct told { const struct use *use; struct place_told *places; int count; long long looked, not_looked[WHY_NOTS]; };

enum { PLACE_ROOM = 384 };         /* letters */
typedef void (*says_place)(const struct place_told *place, char what[PLACE_ROOM]);
/* first: which frame of the dance the row begins with. */
void differs_add(struct told *told, const struct scene *scene, int dancer, unsigned parts, const char *who, int first, const struct differs_at *row, int count);
void differs_say(struct told *told, const struct dance_text *text, says_place says);
void told_free(struct told *told);
