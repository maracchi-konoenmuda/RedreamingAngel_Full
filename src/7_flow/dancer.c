/* dancer.c: opens one dancer in one outfit, and finds the bones that are followed and what hangs on her.
 * In:     the files that the dance's text names, in the data folder
 * Out:    her bones, her leg, and each thing that hangs, as strands with the bone that carries them; or why she cannot be measured
 * Test:   tests/7_flow/test_flow.c */
#include "dancer.h"
#include "memory.h"
#include "pose.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool find_bone(struct dancer *d, const char *name, uint32_t *bone)
{
    for (uint32_t i = 0; i < d->character.bone_count; i++) {
        const char *called = name_on_body(d->character.bones[i].name);
        if (called && !strcmp(called, name)) { *bone = i; return true; }
    }
    return refuse(d->why, "she has no bone \"%s\".", name);
}

/* A foot goes as soon as its heel lifts, so its ankle is followed; whether it is planted, its ball tells, as it may swivel on that. */
static bool find_points(struct dancer *d)
{
    static const char *const NAMES[BODY_PARTS][SIDES] = {
        { "Pelvis", "Pelvis" }, { "Spine2", "Spine2" }, { "Head", "Head" }, { "L Forearm", "R Forearm" }, { "L Hand", "R Hand" }, { "L Foot", "R Foot" },
    };
    for (int part = 0; part < BODY_PARTS; part++) for (int side = 0; side < SIDES; side++) if (!find_bone(d, NAMES[part][side], &d->points[part][side])) return false;
    return find_bone(d, "L Toe0", &d->balls[LEFT]) && find_bone(d, "R Toe0", &d->balls[RIGHT]);
}

static bool measure_built(struct dancer *d)
{
    static const struct clip NOTHING_MOVES = { .rate = 1, .length = 1 };
    struct pose pose;
    uint32_t thigh, knee, ankle;
    if (!find_bone(d, "L Thigh", &thigh) || !find_bone(d, "L Calf", &knee) || !find_bone(d, "L Foot", &ankle)) return false;
    if (!pose_create(&d->character, &pose)) stop_for_memory();
    pose_take(&d->character, &NOTHING_MOVES, 0, &pose);
    pose_place(&d->character, (struct spot){ 0 }, &pose);
    struct vector hip = bone_place(&pose.places[thigh]), middle = bone_place(&pose.places[knee]), end = bone_place(&pose.places[ankle]);
    d->leg = (double)vector_length(way_between(hip, middle)) + vector_length(way_between(middle, end));
    d->stands_at = bone_place(&pose.places[d->balls[LEFT]]).y;
    pose_free(&pose);
    return d->leg > 0 || refuse(d->why, "her leg has no length.");
}

static bool *keyed_bones(const struct dancer *d)
{
    bool *keyed = room_for(d->character.bone_count, sizeof *keyed);
    for (uint32_t i = 0; i < d->dance.clip.track_count; i++) {
        const struct file_track *t = &d->dance.clip.tracks[i].head;
        if (t->moves <= TRACK_SCALE && t->keys > 1) keyed[t->target] = true;
    }
    return keyed;
}

static int32_t carrier_of(const struct character *c, int32_t bone)
{
    while (bone > 0 && !name_on_body(c->bones[bone].name)) bone = c->bones[bone].parent;
    return bone;
}

/* A strand for each end of a line, if any of its bones is keyed. */
static void take_strands(const struct character *c, const struct cloth *cloth, const bool *keyed, struct thing *thing)
{
    thing->name = cloth->head->name;
    thing->strands = room_for(cloth->head->nodes, sizeof *thing->strands);
    bool *goes_on = room_for(cloth->head->nodes, sizeof *goes_on);
    for (uint32_t i = 0; i < cloth->head->nodes; i++) if (cloth->nodes[i].parent >= 0) goes_on[cloth->nodes[i].parent] = true;
    for (uint32_t i = 0; i < cloth->head->nodes; i++) {
        const struct file_node *end = &cloth->nodes[i], *first = end;
        bool moves = keyed[end->bone];
        if (goes_on[i]) continue;
        while (first->parent >= 0) { first = &cloth->nodes[first->parent]; moves |= keyed[first->bone]; }
        if (!moves || first == end) continue;
        thing->strands[thing->strand_count++] = (struct strand){ first->bone, end->bone, carrier_of(c, c->bones[first->bone].parent), end->is_end ? end->end : (struct vector){ 0 } };
    }
    free(goes_on);
}

static bool open_files(const wchar_t *data, const wchar_t *file, const wchar_t *dance, const struct dancer *defaults, struct dancer *d)
{
    wchar_t path[2 * MAX_PATH], dance_path[2 * MAX_PATH];
    char why[REASON_ROOM];
    if (_snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s", data, file) < 0 || _snwprintf_s(dance_path, _countof(dance_path), _TRUNCATE, L"%s/%s", data, dance) < 0)
        return refuse(d->why, "the path of %ls is too long.", file);
    if (!(defaults ? character_open_outfit(path, &defaults->character, &d->character, why) : character_open(path, &d->character, why)))
        return refuse(d->why, "%ls: %s", file, why);
    if (!dance_file_open(dance_path, &d->character, defaults ? &defaults->dance : NULL, &d->dance, why)) refuse(d->why, "%ls: %s", dance, why);
    else if (d->dance.clip.rate != FRAMES_A_SECOND) refuse(d->why, "%ls: it has %g frames a second, and %d are needed.", dance, d->dance.clip.rate, FRAMES_A_SECOND);
    else if (find_points(d) && measure_built(d)) return true;
    if (d->dance.file) dance_file_close(&d->dance);
    character_close(&d->character);
    return false;
}

void dancer_open(const wchar_t *data, const wchar_t *file, const wchar_t *dance, const struct dancer *defaults, struct dancer *d)
{
    if (defaults && !defaults->is_there) { strcpy_s(d->why, REASON_ROOM, defaults->why); return; }    /* she wears it over what is hers in every outfit */
    if (!open_files(data, file, dance, defaults, d)) return;
    d->is_there = true;
    bool *keyed = keyed_bones(d);
    d->thing_count = (int)d->character.rest.cloth_count;
    d->things = room_for(d->thing_count, sizeof *d->things);
    for (int i = 0; i < d->thing_count; i++) take_strands(&d->character, &d->character.rest.cloths[i], keyed, &d->things[i]);
    free(keyed);
}

void dancer_close(struct dancer *d)
{
    if (!d->is_there) return;
    for (int i = 0; i < d->thing_count; i++) free(d->things[i].strands);
    free(d->things);
    dance_file_close(&d->dance);
    character_close(&d->character);
    d->is_there = false;
}
