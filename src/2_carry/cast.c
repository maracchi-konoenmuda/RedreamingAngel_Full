/* cast.c: opens all that a section is carried over from: the figure on whose skeleton the movement is stored, the dancers and their dances, and the readings.
 * In:     the dance's text and the private files it names
 * Out:    all of it, ready to be worked with; or in plain words what is wrong with which file
 * Test:   tests/2_carry/test_carry.c */
#include "cast.h"
#include "edges.h"
#include "memory.h"
#include "sole_lines.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef wchar_t path_of[PATH_ROOM];

/* path is also what is told if something is wrong with the file. */
static bool path_to(path_of path, const wchar_t *folder, const wchar_t *file, char *why)
{
    return _snwprintf_s(path, PATH_ROOM, _TRUNCATE, L"%s/%s", folder, file) > 0 || refuse(why, "the path of %ls is too long.", file);
}
static bool blame(const wchar_t *path, const char *because, char *why) { return refuse(why, "%ls: %s", path, because); }

/* ---- The dancers ---- */

static double leg_against(const struct skeleton *her, const struct skeleton *stored) { return thousandth(her->leg / stored->leg); }

static bool open_character(const wchar_t *data, struct dancer *d, char *why)
{
    path_of path;
    char because[REASON_ROOM];
    const struct dancer_text *t = d->text;
    if (!path_to(path, data, t->file, why)) return false;
    if (!character_open(path, &d->character, because)) return blame(path, because, why);
    if (!path_to(path, data, t->dance, why)) return false;
    if (!dance_file_open(path, &d->character, NULL, &d->dance, because)) return blame(path, because, why);
    shoes_take(&d->character, d->shoes);
    if (!t->outfit) return true;
    if (!path_to(path, data, t->outfit, why)) return false;
    if (!character_open_outfit(path, &d->character, &d->outfit, because)) return blame(path, because, why);
    if (!path_to(path, data, t->outfit_dance, why)) return false;
    if (!dance_file_open(path, &d->outfit, &d->dance, &d->outfit_dance, because)) return blame(path, because, why);
    shoes_take(&d->outfit, d->shoes);
    return true;
}

static bool open_movement(const wchar_t *folder, const char *name, const struct cast *cast, const struct dancer *d, struct movement *movement, char *why)
{
    path_of path, file;
    char because[REASON_ROOM];
    swprintf_s(file, PATH_ROOM, L"%hs.motion", name);
    if (!path_to(path, folder, file, why)) return false;
    if (!movement_open(path, &cast->stored.skeleton, movement, because)) return blame(path, because, why);
    if (movement->frames != (int)d->dance.clip.frames) return refuse(why, "%ls has %d frames, and the dance of %s has %u.", path, movement->frames, name, d->dance.clip.frames);
    return true;
}

static bool open_dancer(struct cast *cast, int i, const struct asked *asked, char *why)
{
    struct dancer *d = &cast->dancers[i];
    struct on_stage *who = &cast->on_stage[i];
    char because[REASON_ROOM];
    d->text = &asked->text->dancers[i];
    if (!open_character(asked->data, d, why)) return false;
    if (!skeleton_open(&d->character, &cast->stored.skeleton, &who->skeleton, because)) return refuse(why, "%s: %s", d->text->name, because);
    clip_moves(d->character.stands, &who->skeleton, &who->stands);
    who->larger = leg_against(&who->skeleton, &cast->stored.skeleton);
    who->shoulders = d->text->shoulders;
    who->mark = (struct vec){ d->text->mark_x, 0, d->text->mark_z };
    d->reaching = (struct reaching){ .skeleton = &who->skeleton, .mark = who->mark };
    reach_spots(&d->character, &d->reaching);
    if (d->text->outfit) reach_spots(&d->outfit, &d->reaching);
    return open_movement(asked->movement, d->text->name, cast, d, &who->movement, why);
}

/* ---- What was read of them ---- */

/* What was read, and with it how the studio saw it. outlines: the file of each part that src/1_read made, empty for others.
 * soles: of each dancer and part; no pictures where nothing says how the camera moved, or no outlines are there. */
struct read { struct studio studio; struct camera_moves moves; struct seen (*parts)[MOST_READINGS]; struct sole_lines (*soles)[MOST_READINGS]; path_of outlines[MOST_READINGS]; int count; };

static bool open_parts(const struct asked *asked, struct read *read, char *why)
{
    const struct dance_text *t = asked->text;
    int begins = dance_text_frame(t->begins);
    struct frames f = { asked->stretch.first + begins, asked->stretch.first + asked->stretch.count - 1 + begins };
    path_of path, file;
    char because[REASON_ROOM];
    struct seen (*parts)[MOST_READINGS] = read->parts;
    int *count = &read->count;
    if (asked->reading) {
        *count = 1;
        if (!path_to(read->outlines[0], asked->reading, L"dancers.outlines", why)) return false;
        for (int i = 0; i < t->dancer_count; i++) {
            swprintf_s(file, PATH_ROOM, L"%hs.reading", t->dancers[i].name);
            if (!path_to(path, asked->reading, file, why)) return false;
            if (!seen_open(path, t->dancers[i].name, &parts[i][0], because)) return blame(path, because, why);
        }
        return true;
    }
    for (int k = 0; k < t->reading_count; k++) {
        const struct reading_text *r = &t->readings[k];
        struct seen_outlines outlines;
        path_of folder;
        if (r->frames.last < f.first || r->frames.first > f.last) continue;
        if (!path_to(folder, asked->data, r->folder, why) || !path_to(path, folder, r->outlines, why)) return false;
        if (seen_is_of_read(r->outlines)) {
            bool all = true;
            wcscpy_s(read->outlines[*count], PATH_ROOM, path);
            for (int i = 0; all && i < t->dancer_count; i++) all = seen_open_of_read(folder, t->dancers[i].name, r->begins, &parts[i][*count], because) || blame(folder, because, why);
            ++*count;
            if (!all) return false;
            continue;
        }
        if (!seen_outlines_open(path, &outlines, because)) return blame(path, because, why);
        bool right = true;
        for (int i = 0; right && i < t->dancer_count; i++) {
            struct seen *seen = &parts[i][*count];
            right = seen_open_earlier(folder, t->dancers[i].name, &outlines, t->dancers[i].outline, &read->studio, true, seen, because) || blame(folder, because, why);
            seen->begins = r->begins;
        }
        seen_outlines_free(&outlines);
        ++*count;
        if (!right) return false;
    }
    return true;
}

/* The floor says how far away a shoe is only if it is known where the camera was. Without that all goes by the reading alone, as before. */
static bool put_camera_right(const struct cast *cast, struct read *r, char *why)
{
    char because[REASON_ROOM];
    int with_outlines = 0;
    if (!r->moves.count) { printf("nothing says how the video's camera moved: it is taken as still, and how far away the dancers are from the reading alone\n"); return true; }
    for (int k = 0; k < r->count; k++) {
        struct lowest_edges edges;
        bool has_outlines = r->outlines[k][0] && result_is_there(r->outlines[k]);
        if (r->outlines[k][0] && !has_outlines) printf("%ls is not there: how far away the dancers are goes by the reading alone in its frames\n", r->outlines[k]);
        if (has_outlines && !lowest_edges_open(r->outlines[k], &edges, because)) return blame(r->outlines[k], because, why);
        for (int i = 0; i < cast->count; i++) {
            if (has_outlines && !sole_lines_find(&edges, cast->dancers[i].text->name, &r->parts[i][k], &r->studio, &r->moves, &r->soles[i][k]))
                printf("nobody in %ls is called %s: how far away she is there goes by the reading alone\n", r->outlines[k], cast->dancers[i].text->name);
            seen_as_still(&r->parts[i][k], &r->studio, &r->moves);
        }
        if (has_outlines) lowest_edges_free(&edges);
        with_outlines += has_outlines;
    }
    printf("the video's camera is followed as it moved, and how far away the dancers are goes by %s\n", with_outlines == r->count ? "their soles where these stand"
         : with_outlines ? "their soles where these stand, but in the readings without outlines by the reading alone" : "the reading alone, as there are no outlines");
    return true;
}

static bool take_parts(struct cast *cast, const struct asked *asked, const struct read *r, char *why)
{
    char because[REASON_ROOM];
    for (int i = 0; i < cast->count; i++) {
        struct frames lost[MOST_LOST];
        int lost_count = 0;
        for (int k = 0; k < asked->text->lost_count; k++) {
            if (asked->text->lost[k].dancer != i) continue;
            if (lost_count == MOST_LOST) return refuse(why, "%s has more than %d lines \"lost\".", cast->dancers[i].text->name, MOST_LOST);
            lost[lost_count++] = asked->text->lost[k].frames;
        }
        if (!taken_make(r->parts[i], r->count, &r->studio, asked->text->begins, asked->stretch, lost, lost_count, &cast->on_stage[i].taken, because))
            return refuse(why, "the reading of %s: %s", cast->dancers[i].text->name, because);
        for (int k = 0; k < r->count; k++) if (r->soles[i][k].pictures)
            taken_soles(&cast->on_stage[i].taken, r->soles[i][k].away, r->soles[i][k].pictures, r->parts[i][k].begins, asked->text->begins, asked->stretch);
    }
    return true;
}

/* Where they go over is known only once all of it is read; what is cut off is then left out of the readings too. */
static bool find_edges(struct cast *cast, struct asked *asked, const struct read *r, char *why)
{
    struct stretch of = edges_find(cast->on_stage, cast->count, &cast->stored.skeleton, asked->text, asked->stretch, asked->least);
    if (of.first == asked->stretch.first && of.count == asked->stretch.count) return true;
    asked->stretch = of;
    for (int i = 0; i < cast->count; i++) taken_free(&cast->on_stage[i].taken);
    return take_parts(cast, asked, r, why);
}

static bool open_readings(struct cast *cast, struct asked *asked, char *why)
{
    struct read r = { .parts = room_for(cast->count, sizeof *r.parts), .soles = room_for(cast->count, sizeof *r.soles) };
    path_of path;
    char because[REASON_ROOM];
    bool right = path_to(path, asked->data, asked->text->studio, why) && (studio_open(path, &r.studio, because) || blame(path, because, why))
              && (camera_moves_open(path, &r.moves, because) || refuse(why, "%s", because));
    right = right && open_parts(asked, &r, why) && put_camera_right(cast, &r, why) && take_parts(cast, asked, &r, why) && (!asked->least || find_edges(cast, asked, &r, why));
    for (int i = 0; i < cast->count; i++) {
        for (int k = 0; k < r.count; k++) { seen_free(&r.parts[i][k]); sole_lines_free(&r.soles[i][k]); }
    }
    camera_moves_free(&r.moves);
    free(r.parts);
    free(r.soles);
    return right;
}

/* ---- All of it ---- */

static bool are_whole(const struct cast *cast, const struct asked *asked, const wchar_t *path, char *why)    /* or some frames would not go onto anybody's own bones */
{
    int last = asked->stretch.first + asked->stretch.count - 1, begins = dance_text_frame(asked->text->begins);
    for (int f = asked->stretch.first; f <= last;) {
        int until = f, next = last + 1;
        for (int i = 0; i < cast->stretch_count; i++) {
            struct frames s = cast->stretches[i];
            if (s.first <= f && s.last >= f) until = max(until, s.last + 1);
            else if (s.first > f) next = min(next, s.first);
        }
        if (until == f) return refuse(why, "%ls: none of its stretches has the frames %d to %d of the timeline.", path, f + begins, next - 1 + begins);
        f = until;
    }
    return true;
}

/* Lines "dances <first frame> <how many> <name>"; what others say is not of use here. Without a file it is one stretch. */
static bool open_stretches(struct cast *cast, const struct asked *asked, int frames, char *why)
{
    path_of path;
    char line[512];
    int first, count;
    if (!asked->text->stretches[0]) {
        cast->stretches[cast->stretch_count++] = (struct frames){ 0, frames - 1 };
        return true;
    }
    if (!path_to(path, asked->data, asked->text->stretches, why)) return false;
    FILE *file = _wfopen(path, L"r");
    if (!file) return blame(path, "it cannot be opened.", why);
    bool right = true;
    while (right && fgets(line, sizeof line, file)) {
        if (sscanf(line, "dances %d %d", &first, &count) != 2) continue;
        right = (first >= 0 && count > 1 && first + count <= frames && cast->stretch_count < _countof(cast->stretches)) || blame(path, "one of its stretches is not in the dance.", why);
        if (right) cast->stretches[cast->stretch_count++] = (struct frames){ first, first + count - 1 };
    }
    fclose(file);
    return right && (cast->stretch_count || blame(path, "it has no line \"dances\".", why)) && are_whole(cast, asked, path, why);
}

static bool says_enough(const struct dance_text *t, char *why)
{
    const char *lacks = !t->studio[0] ? "studio" : !t->stored_on[0] ? "stored-on" : t->studio_larger <= 0 ? "studio-floor" : NULL;
    return !lacks || refuse(why, "the dance's text has no line \"%s\".", lacks);
}

bool cast_open(struct cast *cast, struct asked *asked, char why[REASON_ROOM])
{
    path_of path;
    char because[REASON_ROOM];
    *cast = (struct cast){ .count = asked->text->dancer_count };
    if (!says_enough(asked->text, why) || !path_to(path, asked->data, asked->text->stored_on, why)) return false;
    if (!stored_open(path, &cast->stored, because)) return blame(path, because, why);
    cast->beside = beside_learn(&cast->stored);
    for (int i = 0; i < cast->count; i++) if (!open_dancer(cast, i, asked, why)) return false;
    return open_stretches(cast, asked, cast->on_stage[0].movement.frames, why) && open_readings(cast, asked, why);
}

void cast_close(struct cast *cast)
{
    for (int i = 0; i < cast->count; i++) {
        struct dancer *d = &cast->dancers[i];
        struct on_stage *who = &cast->on_stage[i];
        dance_file_close(&d->outfit_dance);
        character_close(&d->outfit);
        dance_file_close(&d->dance);
        character_close(&d->character);
        shoes_free(d->shoes);
        skeleton_free(&who->skeleton);
        moves_free(&who->stands);
        moves_free(&who->moves);
        taken_free(&who->taken);
        movement_close(&who->movement);
        free(who->moved);
    }
    if (cast->beside) beside_free(cast->beside);
    stored_close(&cast->stored);
}
