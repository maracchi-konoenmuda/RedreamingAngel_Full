/* carry.c: brings a section that was read from the rehearsal video onto the dancers: first onto the skeleton that the movement is stored on, then its shoes
 *          onto the floor, then onto each one's own bones, and last the hands to where the dance's text says that they are.
 * In:     the name of a section; the dance's text, and in data/ what it names: characters, dances, the movement, readings
 * Out:    in 8_carried_over/<section>/: the movement with this section in it, a dance of each in each outfit, and a dance's text that names them
 * Test:   tests/2_carry/test_carry.c */
#include "cast.h"
#include "keep.h"
#include "memory.h"
#include "onto_her.h"
#include "place.h"
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { LEAST_FRAMES = 100 };             /* a section goes over into what is around it at both ends, and something has to be left between */
enum { EDGE = 12 };                      /* frames at both ends in which a dancer's own bones give way to the dance as it is; the movement does it by itself, but what was worked out for them alone does not */
static const wchar_t FOLDER[] = L"8_carried_over", READ_AGAIN[] = L"7_read_again";

static struct cast cast;

/* ---- What comes out for each ---- */

struct made { struct onto onto; struct moves hers; enum wanted *wanted; };

static bool is_of_legs(const struct skeleton *s, int bone)    /* these stand on the floor, so that nothing may be mixed into them; they give way by themselves */
{
    for (int side = 0; side < SIDES; side++) for (int part = THIGH; part <= TOE; part++) if (s->is[on_side(part, side)] == bone) return true;
    return bone == s->is[HIPS];
}

static void begin_made(struct made *m, struct on_stage *who, const struct dancer *d, struct stretch of)
{
    struct frames longest = cast.stretches[0];
    const struct skeleton *s = &who->skeleton;
    for (int i = 1; i < cast.stretch_count; i++) if (cast.stretches[i].last - cast.stretches[i].first > longest.last - longest.first) longest = cast.stretches[i];
    onto_begin(&m->onto, &cast.stored, who, &d->dance.clip, &who->movement, longest);
    moves_begin(&m->hers, s, of.count);
    m->wanted = room_for(s->count, sizeof *m->wanted);
    for (int i = 0; i < s->count; i++) if (m->onto.same[i] >= 0 && who->moved[m->onto.same[i]]) m->wanted[i] = is_of_legs(s, i) ? WANTED_WHOLLY : WANTED_BY_SHARE;
    for (int side = 0; side < SIDES; side++) for (int k = 0; k < PARTS_OF_WRIST; k++) if (m->onto.wrists[side][k] >= 0) m->wanted[m->onto.wrists[side][k]] = WANTED_BY_SHARE;
    for (int i = 0; i < s->count; i++) if (m->onto.same[i] >= 0) { moves_place(&m->hers, s, i); moves_turn(&m->hers, s, i); }
}

/* The stretches are worked out whole, as the dance as it is was; of each only what lies in the section is taken. */
static void make_hers(struct made *m, const struct on_stage *who, struct frames whole, struct stretch of)
{
    int first = max(whole.first, of.first), last = min(whole.last, of.first + of.count - 1);
    struct moves there;
    if (first > last) return;
    onto_her(&m->onto, &who->movement, whole, &there);
    for (int i = 0; i < who->skeleton.count; i++) {
        if (m->onto.same[i] < 0) continue;
        memcpy(m->hers.places[i] + first - of.first, there.places[i] + first - whole.first, (last - first + 1) * sizeof(struct vec));
        memcpy(m->hers.turns[i] + first - of.first, there.turns[i] + first - whole.first, (last - first + 1) * sizeof(struct quat));
    }
    moves_free(&there);
}

/* ---- Hands that reach something ---- */

static void tell_reach(const struct reach_text *r, const struct dance_text *text, const struct reached *is, int begins)
{
    static const char *const WHAT[REACHES_WORDS] = { "their cheek", "their hip", "the hand of" }, *const SIDE[SIDES] = { "left", "right" };
    bool never = is->held.last < is->held.first;
    printf("  the %s hand of %s is %sat %s%s%s", SIDE[r->side], text->dancers[r->dancer].name, never ? "never wholly " : "", WHAT[r->what], r->what == REACHES_HAND ? " " : "", r->what == REACHES_HAND ? r->whose : "");
    if (never) { printf(": the section goes over into what is around it there\n"); return; }
    printf(" from %d to %d", is->held.first + begins, is->held.last + begins);
    if (is->off > SHORT_NOT_TOLD) printf(", but for up to %.1f cm: %s", is->off * 100, is->too_short ? "the arm does not stretch or bend so far" : "another line has that hand, or the one it goes to, elsewhere");
    printf("\n");
}

static void put_hands(struct made *made, const struct dance_text *text, struct stretch of, const double *share)
{
    struct reaching all[MOST_DANCERS] = { 0 };
    static struct reach_text lines[MOST_LOOKED_UP];
    static struct reached reached[MOST_LOOKED_UP];
    int count = 0, begins = dance_text_frame(text->begins) + of.first;
    for (int i = 0; i < text->reach_count; i++) {
        const struct reach_text *r = &text->reaches[i];
        if (r->frames.last < begins || r->frames.first > begins + of.count - 1) continue;
        lines[count] = *r;
        lines[count].frames = (struct frames){ r->frames.first - begins, r->frames.last - begins };
        count++;
    }
    if (!count) return;
    for (int i = 0; i < cast.count; i++) { all[i] = cast.dancers[i].reaching; all[i].moves = &made[i].hers; }
    reach_put(all, cast.count, lines, count, share, of.count, reached);
    for (int i = 0; i < cast.count; i++) for (int side = 0; side < SIDES; side++) if (all[i].share[side]) onto_her_beside(&made[i].onto, cast.beside, side, all[i].share[side], &made[i].hers);
    for (int i = 0; i < count; i++) tell_reach(&lines[i], text, &reached[i], begins);
    reach_free(all, cast.count);
}

/* ---- The files ---- */

static bool keep_movement(const wchar_t *folder, const char *name, const struct movement *movement, char *why)
{
    wchar_t path[PATH_ROOM];
    swprintf_s(path, PATH_ROOM, L"%s\\%hs.motion", folder, name);
    return bytes_keep_text(&(struct bytes){ movement->bytes, movement->size, movement->size }, path, why);
}

static bool keep_all(const wchar_t *folder, struct made *made, const double *share, const struct asked *asked, char *why)
{
    wchar_t path[PATH_ROOM], name[NAME_OF_DANCE];
    bool right = true;
    for (int i = 0; right && i < cast.count; i++) {
        const struct dancer *d = &cast.dancers[i];
        struct laid_in in = { &made[i].hers, made[i].wanted, share, asked->stretch.first };
        keep_name(name, d->text->name, OUTFIT_DEFAULT);
        swprintf_s(path, PATH_ROOM, L"%s\\%s", folder, name);
        right = keep_movement(folder, d->text->name, &cast.on_stage[i].movement, why) && keep_dance(path, &d->character, &d->dance, &in, why);
        keep_name(name, d->text->name, OUTFIT_MOONLIT);
        swprintf_s(path, PATH_ROOM, L"%s\\%s", folder, name);
        right = right && (!d->text->outfit || keep_dance(path, &d->outfit, &d->outfit_dance, &in, why));
    }
    return right;
}

/* As a dance's text names a folder: from the data folder, with /. */
static bool from_data(const wchar_t *data, const wchar_t *folder, wchar_t to[PATH_ROOM], char *why)
{
    size_t same = 0, ends = 0;
    for (; data[same] && towlower(data[same]) == towlower(folder[same]); same++) if (data[same] == L'\\') ends = same + 1;
    if (!data[same] && (folder[same] == L'\\' || !folder[same])) ends = same + (folder[same] != 0);
    if (!ends) return refuse(why, "%ls is on another drive than the data folder, so that a dance's text cannot name it.", folder);
    to[0] = 0;
    if (data[same] || ends <= same) for (const wchar_t *p = data + ends - (data[ends - 1] != L'\\'); p && *p; p = wcschr(p + 1, L'\\')) wcscat_s(to, PATH_ROOM, L"../");
    if (wcslen(to) + wcslen(folder + ends) >= FILE_ROOM) return refuse(why, "the way from the data folder to %ls is too long for a dance's text; choose another folder by --into.", folder);
    wcscat_s(to, PATH_ROOM, folder + ends);
    for (wchar_t *p = to; *p; p++) if (*p == L'\\') *p = L'/';
    return true;
}

/* ---- A section ---- */

static void carry(const struct asked *asked, struct made *made, double *share)
{
    struct stretch of = asked->stretch;
    const struct dance_text *text = asked->text;
    static struct foot_text feet[MOST_DANCERS][MOST_LOOKED_UP];
    int begins = dance_text_frame(text->begins);
    for (int i = 0; i < cast.count; i++) cast.on_stage[i].said.of = of;
    for (int k = 0; k < text->foot_count; k++) {
        struct on_stage *who = &cast.on_stage[text->feet[k].dancer];
        struct foot_text *own = feet[text->feet[k].dancer], *foot = &own[who->said.count++];
        *foot = text->feet[k];
        foot->frames = (struct frames){ foot->frames.first - begins, foot->frames.last - begins };
        who->said.lines = own;
    }
    for (int f = 0; f < of.count; f++) share[f] = (of.free_in ? 1 : eased((f + 1.0) / (EDGE + 1))) * (of.free_out ? 1 : eased((of.count - f) / (EDGE + 1.0)));
    onto_stored(cast.on_stage, cast.count, &cast.stored, cast.beside, of, text);

    /* Every dancer, and then every stretch of each, by itself: so it is the same however many cores there are. */
    int i, k, stretches = cast.count * cast.stretch_count;
#pragma omp parallel for schedule(dynamic)
    for (i = 0; i < cast.count; i++) {
        struct on_stage *who = &cast.on_stage[i];
        shoes_on_floor(who, &cast.stored, cast.dancers[i].shoes, of);
        movement_put(&who->movement, &cast.stored.skeleton, of.first, &who->moves, who->moved);
        begin_made(&made[i], who, &cast.dancers[i], of);
    }
#pragma omp parallel for schedule(dynamic)
    for (k = 0; k < stretches; k++) {
        int who = k / cast.stretch_count;
        make_hers(&made[who], &cast.on_stage[who], cast.stretches[k % cast.stretch_count], of);
    }
    put_hands(made, text, of, share);
}

static bool find_frames(const struct dance_text *text, const char *section, const wchar_t *frames, struct stretch *of, char *why)
{
    int nth = dance_text_section(text, section), begins = dance_text_frame(text->begins), first, last, end = 0;
    if (frames) {
        if (swscanf_s(frames, L"%d-%d%n", &first, &last, &end) != 2 || frames[end] || first < begins || last < first) return refuse(why, "--frames needs the first and the last frame of the timeline, as in 1200-1440.");
    } else {
        if (nth < 0) return refuse(why, "the dance has no section \"%s\"; for any other frames say --frames.", section);
        first = dance_text_first_frame(text, text->sections[nth].first);
        last = dance_text_first_frame(text, text->sections[nth].last + 1) - 1;
        if (!nth) first = begins;
        if (nth == text->section_count - 1) last = INT_MAX;    /* to the end of the dance */
    }
    *of = (struct stretch){ .first = max(first - begins, 0), .count = last == INT_MAX ? INT_MAX : last - max(first, begins) + 1 };
    return of->count >= LEAST_FRAMES || refuse(why, "these are only %d frames, and %d are needed.", of->count, LEAST_FRAMES);
}

/* How long the dance is stands in the file of the first dancer's movement; asked for before the readings are opened, as these have to cover it. */
static bool end_with_dance(struct stretch *of, const wchar_t *folder, const char *name, char *why)
{
    wchar_t path[PATH_ROOM];
    swprintf_s(path, PATH_ROOM, L"%s\\%hs.motion", folder, name);
    int frames = movement_frames(path);
    if (!frames) return refuse(why, "%ls cannot be read, or is no movement.", path);
    if (of->first + LEAST_FRAMES > frames) return refuse(why, "the movement in %ls is over before.", path);
    of->count = min(of->count, frames - of->first);
    of->free_in = !of->first;
    of->free_out = of->first + of->count == frames;
    return true;
}

/* The next frames of these, from first on, that lie in lines "reading" without a gap; false if there are none. */
static bool next_read(const struct dance_text *t, int first, struct frames of, struct frames *read)
{
    bool found = false;
    for (int k = 0; k < t->reading_count && first <= of.last; k++) {    /* one follows on the other */
        struct frames f = t->readings[k].frames;
        if (f.last < first || f.first > of.last) continue;
        if (found && f.first > read->last + 1) break;
        if (!found) read->first = max(f.first, first);
        read->last = min(f.last, of.last);
        found = true;
    }
    return found;
}

/* What no reading is of does not go by the video, and stays. Of more than one piece the longest is taken. */
static bool keep_to_readings(const struct dance_text *t, struct stretch *of, char *why)
{
    int begins = dance_text_frame(t->begins);
    struct frames all = { of->first + begins, of->first + of->count - 1 + begins }, taken = { 0, -1 }, piece;
    for (int from = all.first; next_read(t, from, all, &piece); from = piece.last + 1) if (piece.last - piece.first > taken.last - taken.first) taken = piece;
    if (taken.last < taken.first) return refuse(why, "the dance's text names no reading of these frames.");
    if (taken.last - taken.first + 1 < LEAST_FRAMES) return refuse(why, "of these frames the dance's text names readings of %d to %d only, and %d are needed.", taken.first, taken.last, LEAST_FRAMES);
    for (int from = all.first; from <= all.last; from = piece.last + 1) {
        if (!next_read(t, from, all, &piece)) piece = (struct frames){ all.last + 1, all.last };
        if (piece.first > from) printf("frames %d to %d stay as they are: the dance's text names no reading of them\n", from, piece.first - 1);
        if (piece.first <= piece.last && piece.first != taken.first)
            printf("frames %d to %d stay as they are: %s\n", piece.first, piece.last, piece.last - piece.first + 1 < LEAST_FRAMES ? "they do not follow on the others that were read, and are too few by themselves"
                                                                                       : "ask for them by --frames, as they do not follow on the others that were read");
        if (piece.first > piece.last) break;
    }
    *of = (struct stretch){ taken.first - begins, taken.last - taken.first + 1, of->free_in && taken.first == all.first, of->free_out && taken.last == all.last };
    return true;
}

struct words { const wchar_t *data, *dance, *into, *frames, *reading, *movement, *section; bool earlier; };

static bool full_path(const wchar_t *of, wchar_t path[MAX_PATH], char *why)
{
    DWORD length = GetFullPathNameW(of, MAX_PATH, path, NULL);
    if (!length || length >= MAX_PATH) return refuse(why, "the path of %ls is not valid.", of);
    if (length > 3 && (path[length - 1] == L'\\' || path[length - 1] == L'/')) path[length - 1] = 0;
    return true;
}
static bool is_there(const wchar_t *path) { return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES; }

static bool make_folder(const wchar_t *folder, const wchar_t *part, char *why)
{
    wchar_t above[PATH_ROOM];
    wcscpy_s(above, PATH_ROOM, folder);
    wchar_t *last = wcsrchr(above, L'\\');
    if (last) { *last = 0; CreateDirectoryW(above, NULL); }
    if (is_there(part)) return refuse(why, "%ls is left from a run that was broken off, or another one is at work there. If none is, delete that folder.", part);
    return CreateDirectoryW(part, NULL) || refuse(why, "%ls cannot be made (error %lu).", part, GetLastError());
}

static bool run(const struct words *w, char *why)
{
    wchar_t data[MAX_PATH], dance[MAX_PATH], into[MAX_PATH], part[PATH_ROOM], movement[PATH_ROOM], reading[PATH_ROOM], named[PATH_ROOM], path[PATH_ROOM], asked_into[PATH_ROOM];
    char section[4 * TEXT_ROOM], because[REASON_ROOM];
    struct asked asked = { .data = data, .movement = movement, .reading = w->earlier ? NULL : reading };
    if (!(w->data ? full_path(w->data, data, why) : place_beside(L"data", data, why)) || !(w->dance ? full_path(w->dance, dance, why) : place_of_dance(dance, why))) return false;
    if (!(asked.text = dance_text_open(dance, because))) return refuse(why, "%ls: %s", dance, because);
    if (!reach_can_be(asked.text, because)) return refuse(why, "%ls: %s", dance, because);
    if (!WideCharToMultiByte(CP_UTF8, 0, w->section, -1, section, sizeof section, NULL, NULL)) return refuse(why, "the name of the section is too long.");
    if (!find_frames(asked.text, section, w->frames, &asked.stretch, why)) return false;
    int nth = dance_text_section(asked.text, section);
    const char *name = nth < 0 ? section : asked.text->sections[nth].name;    /* as the dance's text writes it */
    if (!w->movement && !asked.text->movement[0]) return refuse(why, "the dance's text has no line \"movement\".");
    if (w->movement) wcscpy_s(movement, PATH_ROOM, w->movement); else swprintf_s(movement, PATH_ROOM, L"%s\\%s", data, asked.text->movement);
    if (w->reading) wcscpy_s(reading, PATH_ROOM, w->reading); else swprintf_s(reading, PATH_ROOM, L"%s\\%s\\%hs", data, READ_AGAIN, name);
    swprintf_s(asked_into, PATH_ROOM, L"%s\\%s\\%hs", data, FOLDER, name);
    if (!full_path(w->into ? w->into : asked_into, into, why) || !from_data(data, into, named, why)) return false;
    if (is_there(into)) return refuse(why, "%ls is there already, and nothing is written over. Choose another folder by --into.", into);
    if (!end_with_dance(&asked.stretch, movement, asked.text->dancers[0].name, why) || (w->earlier && !keep_to_readings(asked.text, &asked.stretch, why)) || !cast_open(&cast, &asked, why)) return false;

    int begins = dance_text_frame(asked.text->begins) + asked.stretch.first;
    printf("%s: frames %d to %d, by %ls\n", name, begins, begins + asked.stretch.count - 1, asked.reading ? reading : L"the readings that the dance's text names");
    static struct made made[MOST_DANCERS];
    double *share = room_for(asked.stretch.count, sizeof *share);
    carry(&asked, made, share);

    /* It gets its name once all of it is there. */
    swprintf_s(part, PATH_ROOM, L"%s.part", into);
    const wchar_t *file = wcsrchr(dance, L'\\');
    bool right = make_folder(into, part, why) && keep_all(part, made, share, &asked, why);
    swprintf_s(path, PATH_ROOM, L"%s%s", part, file ? file : dance);
    right = right && keep_text(path, dance, asked.text, named, why) && file_name_it(part, into, why);
    for (int i = 0; i < cast.count; i++) { onto_end(&made[i].onto); moves_free(&made[i].hers); free(made[i].wanted); }
    free(share);
    cast_close(&cast);
    if (right) printf("It is in %ls\nTo see it: build\\RedreamingAngel.exe --dance \"%ls%ls\"\n", into, into, file ? file : dance);
    return right;
}

int wmain(int count, wchar_t **word)
{
    struct words w = { 0 };
    char why[REASON_ROOM];
    bool right = true;
    setlocale(LC_CTYPE, ".UTF8");
    for (int i = 1; i < count && right; i++) {
        const wchar_t **option = !wcscmp(word[i], L"--data") ? &w.data : !wcscmp(word[i], L"--dance") ? &w.dance : !wcscmp(word[i], L"--into") ? &w.into
                               : !wcscmp(word[i], L"--frames") ? &w.frames : !wcscmp(word[i], L"--reading") ? &w.reading : !wcscmp(word[i], L"--movement") ? &w.movement : NULL;
        if (option) { if (i + 1 < count) *option = word[++i]; else right = false; }
        else if (!wcscmp(word[i], L"--earlier")) w.earlier = true;
        else if (!w.section && wcsncmp(word[i], L"--", 2)) w.section = word[i];
        else right = false;
    }
    if (!right || !w.section || (w.earlier && w.reading)) {
        printf("carry [--frames <first>-<last>] [--reading <folder of .reading files> | --earlier] [--movement <folder of .motion files>] [--into <folder>] [--data <folder>] [--dance <file>] <section>\n"
               "--earlier: by the readings that the dance's text names. What is not said is taken from data\\7_read_again\\<section>, from the movement that the text names, and put into data\\8_carried_over\\<section>\n");
        return 1;
    }
    right = run(&w, why);
    printf("%s\n", right ? "The section is carried over." : why);
    return !right;
}
