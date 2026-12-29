/* press.c: works out once how the dancers' flesh gives way where their own arms press into it, for the review room to play back.
 * In:     a dance's text, and in data/ what it names: characters, outfits, dances. Whose line chest-gives says more than 0 gives way
 * Out:    of each of these dancers, in each outfit that she dances in, a .pressed file beside her dance (src/shared/pressed_file.h); how much was left undone, and when
 * Test:   tests/4_press/test_press.c */
#include "cage.h"
#include "card.h"
#include "dance_file.h"
#include "evened.h"
#include "follows.h"
#include "memory.h"
#include "place.h"
#include "result.h"
#include "said_words.h"
#include <windows.h>
#include <limits.h>
#include <locale.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const float LEFT_IN_IS_TOLD = 0.001f;                 /* m; what is less is not seen, as the arm is held off her that far */
static const float MM = 1000, PERCENT = 100;
enum { AT_ONCE = 5 };                                        /* so many dancers in an outfit are worked on side by side: these fill the card, and more only wait for each other */
enum { FADES = 24 };                                         /* frames before and after those that are asked for: in 0.4 s a dent of 7 cm comes and goes by less than 5 mm a frame */
static const float HALF_TURN = 3.14159265f;                  /* radians */

struct words { const wchar_t *data, *dance, *into, *frames, *section; };
struct place { wchar_t data[MOST_PATH], dance[MOST_PATH], into[MOST_PATH]; const struct dance_text *text; struct frames of; int begins; };    /* into: empty if each file is to lie beside its dance. of: in frames of the timeline */

/* What is said of a file at last. */
struct told {
    int first, pressed, stretches;                           /* frames in which something gives way */
    int left_frames, most_left_at, went_at;
    int afresh;                                              /* so often an arm was stuck, and a fresh beginning went on */
    const char *most_left_by;                                /* the bone of the arm that is left in most; NULL if only that much is known */
    struct vector most_left_where;                           /* m, as the bone of her spine sees it that all goes by */
    float most_left, went, least_volume, most_volume, smallest;    /* went: m; so far a node went from one frame to the next at most, as the bone of her spine sees it, beyond what her bones carried it */
};

/* ---- One dancer in one outfit ---- */

static float longest_of(const float (*now)[3], const float (*was)[3], int count)
{
    float most = 0;
    for (int n = 0; n < count; n++) most = fmaxf(most, vecf_long(vecf_less(vecf_is(now[n][0], now[n][1], now[n][2]), vecf_is(was[n][0], was[n][1], was[n][2]))));
    return most;
}
static bool any_goes(const float (*goes)[3], int count)
{
    for (int n = 0; n < count; n++) if (goes[n][0] || goes[n][1] || goes[n][2]) return true;
    return false;
}
/* left_in: m, by flesh.h. drawn: of the frame as it is written. */
static void count_in(struct told *t, const struct cage *c, int frame, float left_in, const struct drawn_told *drawn, bool goes, bool went_before, float went)
{
    if (goes) { if (!t->pressed) t->first = frame; t->pressed++; t->stretches += !went_before; }
    const bool deeper = left_in > DRAWN_SEES;          /* where an arm did not come out of the cage at all */
    const float left = deeper ? left_in : drawn->deep;
    t->left_frames += left > LEFT_IN_IS_TOLD;
    if (left > t->most_left) { t->most_left = left; t->most_left_at = frame; t->most_left_by = deeper || drawn->point < 0 ? NULL : cage_arm_bone(c, drawn->point); t->most_left_where = drawn->at; }
    if (went > t->went) { t->went = went; t->went_at = frame; }
    t->least_volume = fminf(t->least_volume, drawn->volume);
    t->most_volume = fmaxf(t->most_volume, drawn->volume);
    t->smallest = fminf(t->smallest, drawn->smallest);
}

/* How much of a dent is there: all of it in the frames that are asked for. The dance goes on before and after them, and there it comes and goes softly, or her chest would leap. */
static float is_there(struct frames of, int frame)
{
    const int beyond = max(max(of.first - frame, frame - of.last), 0);
    return 0.5f + 0.5f * cosf(HALF_TURN * (float)beyond / (FADES + 1));
}

/* Frame after frame. From the first one on in which an arm is near the flesh is never let go of: once nothing presses any more and it is at rest, a frame costs nearly nothing.
 * of: in frames of the dance. False if the card has failed: then all has to be done again, and flesh.c does it in C. */
static bool work_out(const struct cage *c, const struct clip *clip, struct frames of, struct pressed_writer *to, struct told *t)
{
    const int nodes = cage_nodes(c->flesh.size);
    float (*rest)[3] = room_for(nodes, sizeof *rest), (*arms)[3] = room_for((size_t)c->flesh.arm_points + 1, sizeof *arms), (*goes)[3] = room_for(nodes, sizeof *goes), (*were)[3] = room_for(nodes, sizeof *were);
    const struct frames all = of.last < of.first ? of : (struct frames){ max(of.first - FADES, 0), min(of.last + FADES, (int)clip->frames - 1) };
    float *left_in = room_for(max(all.last - all.first + 1, 0), sizeof *left_in);    /* of each frame, as they are evened some frames later */
    struct pose pose;
    struct follows *flesh = NULL;
    struct evened *evened = evened_begin(c);
    struct drawn_told drawn;
    bool right = true, went_before = false;
    int given = all.first;
    if (!pose_create(c->her, &pose)) stop_for_memory();
    *t = (struct told){ .least_volume = 1, .most_volume = 1, .smallest = 1 };
    for (int f = all.first; f <= all.last && right; f++) {
        struct flesh_told now = { 0 };
        pose_take(c->her, clip, f / (double)clip->rate, &pose);
        pose_place(c->her, (struct spot){ 0 }, &pose);
        cage_place(c, pose.places, rest, arms);
        const struct flesh_asked asked = { rest, arms };
        if (!flesh && cage_is_touched(c, rest, arms)) flesh = follows_begin(&c->flesh);
        if (flesh) right = follows_next(flesh, &asked, goes, &now);
        if (!right) break;
        left_in[f - all.first] = now.left_in;
        evened_take(evened, pose.places, rest, arms, flesh && (now.touching || any_goes(goes, nodes)) ? goes : NULL);
        if (f == all.last) evened_over(evened);
        while (evened_give(evened, goes, &drawn)) {
            const float there = is_there(of, given);
            if (there < 1) for (int n = 0; n < nodes; n++) for (int k = 0; k < 3; k++) goes[n][k] *= there;
            const bool any = any_goes(goes, nodes);
            if (given >= of.first && given <= of.last) count_in(t, c, given, left_in[given - all.first], &drawn, any, went_before, given == of.first ? 0 : longest_of(goes, were, nodes));
            if (any) pressed_write_frame(to, (uint32_t)given, goes);    /* what is wrong with it, pressed_write_end says */
            memcpy(were, goes, nodes * sizeof *were);
            went_before = any && given >= of.first, given++;
        }
    }
    if (flesh) t->afresh = follows_afresh(flesh);
    follows_end(flesh);
    evened_free(evened);
    pose_free(&pose);
    free(rest), free(arms), free(goes), free(were), free(left_in);
    return right;
}

static void say(const struct told *t, const struct cage *c, int begins, double seconds)
{
    const struct cage_size s = c->flesh.size;
    if (!t->pressed) { printf("    no arm presses into her; %.1f s\n", seconds); return; }
    printf("    %d frames in %d stretch%s give way, from %d on; %d nodes, %d points go with them, %d triangles of her arms; %.1f s\n", t->pressed, t->stretches, t->stretches > 1 ? "es" : "", t->first + begins, cage_nodes(s), c->point_count, c->flesh.arm_triangles, seconds);
    printf("    a node goes by up to %.1f mm more than her bones carry it from one frame to the next, at %d; volume %.1f to %.1f %%, the smallest cell %.0f %%\n", t->went * MM, t->went_at + begins, t->least_volume * PERCENT, t->most_volume * PERCENT, t->smallest * PERCENT);
    char there[128] = "";                                    /* a bone and three numbers: far less than that */
    if (t->most_left_by) sprintf_s(there, sizeof there, ", there by %s, %.0f %.0f %.0f mm from %s", t->most_left_by, t->most_left_where.x * MM, t->most_left_where.y * MM, t->most_left_where.z * MM, c->her->bones[c->trunk].name);
    if (t->left_frames) printf("    " SAYS_STILL " IN HER: an arm by up to %.1f mm, at %d%s; by more than %.0f mm in %d frames\n", t->most_left * MM, t->most_left_at + begins, there, LEFT_IN_IS_TOLD * MM, t->left_frames);
    else printf("    every arm got to where it was to be\n");
    if (t->afresh) printf("    %d times an arm was stuck, and flesh went on from a fresh beginning\n", t->afresh);
}

/* One dancer in one outfit, from her files to what is said of her. */
struct worn {
    struct character her;
    struct dance dance;
    const char *name;
    const wchar_t *outfit;                                   /* as the text names its file; NULL: the default one */
    struct danced danced_by;                                 /* the files of that dance */
    const wchar_t *named, *borrowed;                         /* her dance as the text names it, by which the file is called; NULL, or her outfit's file if she has no dance of her own in it */
    struct cage cage;
    struct told told;
    double seconds;
    bool opened, danced, soft, right;
    char why[REASON_ROOM];
};

static void press_one(const struct place *p, struct worn *w)
{
    wchar_t name[PATH_ROOM], path[PATH_ROOM], because_of[PATH_ROOM];
    char because[REASON_ROOM];
    struct pose built;
    const struct cage *c = &w->cage;
    const ULONGLONG began = GetTickCount64();
    const int last = (int)w->dance.clip.frames - 1;
    const struct frames of = { max(p->of.first - p->begins, 0), p->of.last == INT_MAX ? last : min(p->of.last - p->begins, last) };
    if (!pressed_name(w->named, w->borrowed, name, PATH_ROOM)) { refuse(w->why, "the name of %ls is too long.", w->named); return; }
    const wchar_t *file = name;
    for (const wchar_t *at = name; *at; at++) if (*at == L'/' || *at == L'\\') file = at + 1;
    if (p->into[0]) swprintf_s(path, PATH_ROOM, L"%s\\%s", p->into, file); else swprintf_s(path, PATH_ROOM, L"%s/%s", p->data, name);
    wcscpy_s(because_of, PATH_ROOM, path);
    w->right = true;
    w->soft = cage_begin(&w->cage, &w->her);
    if (!w->soft) return;
    if (!pose_create(&w->her, &built)) stop_for_memory();
    float (*nodes)[3] = room_for(cage_nodes(c->flesh.size), sizeof *nodes), (*arms)[3] = room_for((size_t)c->flesh.arm_points + 1, sizeof *arms);
    pose_take(&w->her, &NOTHING_MOVES, 0, &built);
    pose_place(&w->her, (struct spot){ 0 }, &built);
    cage_place(c, built.places, nodes, arms);
    bool done = false;
    for (int again = 0; w->right && !done && again < 2; again++) {    /* the second time if the card failed */
        struct pressed_writer *to = pressed_write(path, &w->her, w->danced_by, w->dance.clip.rate, w->dance.clip.frames, c->trunk, c->flesh.size, nodes, c->points, c->point_count, because);
        if (!to) { w->right = refuse(w->why, "%ls: %s", because_of, because); break; }
        done = work_out(c, &w->dance.clip, of, to, &w->told);
        if (!done) pressed_write_forget(to);
        else if (!pressed_write_end(to, because)) w->right = refuse(w->why, "%ls: %s", because_of, because);
    }
    if (w->right && !done) w->right = refuse(w->why, "%ls could not be worked out.", because_of);
    w->seconds = (GetTickCount64() - began) / 1000.0;
    free(nodes), free(arms);
    pose_free(&built);
}

/* ---- All of them ---- */

/* defaults: NULL, or she in her default outfit, from which she takes what the outfit does not bring, and her dance if the outfit has none of its own. They have to stay as long. */
static bool open_worn(const struct place *p, const struct dancer_text *t, const wchar_t *outfit, const wchar_t *file, const struct worn *defaults, struct worn *w, char *why)
{
    wchar_t path[PATH_ROOM];
    char because[REASON_ROOM];
    w->name = t->name, w->outfit = outfit, w->named = file ? file : t->dance, w->borrowed = file ? NULL : outfit;
    swprintf_s(path, PATH_ROOM, L"%s/%s", p->data, outfit ? outfit : t->file);
    w->opened = defaults ? character_open_outfit(path, &defaults->her, &w->her, because) : character_open_without(path, t->takes_off, &w->her, because);
    if (!w->opened) return refuse(why, "%ls: %s", path, because);
    const struct dance *in_default = defaults ? &defaults->dance : NULL;
    if (file) swprintf_s(path, PATH_ROOM, L"%s/%s", p->data, file);
    w->danced = file ? dance_file_open(path, &w->her, in_default, &w->dance, because) : dance_file_borrow(&w->her, in_default, &w->dance, because);
    if (!w->danced) return refuse(why, "%ls: %s", path, because);
    w->danced_by = pressed_danced(&w->dance, in_default);
    return true;
}
static bool open_dancer(const struct place *p, const struct dancer_text *t, struct worn *all, int *count, char *why)
{
    const struct worn *defaults = &all[*count];
    if (!open_worn(p, t, NULL, t->dance, NULL, &all[(*count)++], why)) return false;
    if (t->outfit && !open_worn(p, t, t->outfit, t->outfit_dance, defaults, &all[(*count)++], why)) return false;
    return !t->further_outfit || open_worn(p, t, t->further_outfit, NULL, defaults, &all[(*count)++], why);
}
/* What is pressed is asked of the card by each on its own, and what cores there are is shared out among them. */
static bool press_all(const struct place *p, struct worn *all, int count, char *why)
{
    const int side_by_side = min(count, AT_ONCE), cores = max(omp_get_max_threads() / max(side_by_side, 1), 1);
    card();                                                  /* looked for once, before several ask */
    omp_set_nested(true);
    int i;                                                   /* OpenMP wants it from outside the loop, in C */
#pragma omp parallel for schedule(dynamic, 1) num_threads(side_by_side)
    for (i = 0; i < count; i++) { omp_set_num_threads(cores); press_one(p, &all[i]); }
    for (i = 0; i < count; i++) {
        const struct worn *w = &all[i];
        if (w->outfit) printf("  %s, %ls\n", w->name, w->outfit); else printf("  %s, %s\n", w->name, OUTFIT_NAMES[OUTFIT_DEFAULT]);
        if (!w->right) return refuse(why, "%s", w->why);
        if (w->soft) say(&w->told, &w->cage, p->begins, w->seconds); else printf("    nothing gives way: she has no chest that is soft\n");
    }
    return true;
}

/* ---- The command ---- */

static bool begin(struct place *p, const struct words *w, char *why)
{
    static char section[4 * TEXT_ROOM];
    char because[REASON_ROOM];
    const bool all = !w->section || !_wcsicmp(w->section, L"all");
    if (!(w->data ? result_path(w->data, p->data, why) : place_beside(L"data", p->data, why)) || !(w->dance ? result_path(w->dance, p->dance, why) : place_of_dance(p->dance, why))) return false;
    if (!(p->text = dance_text_open(p->dance, because))) return refuse(why, "%ls: %s", p->dance, because);
    p->begins = dance_text_frame(p->text->begins);
    if (!all && !WideCharToMultiByte(CP_UTF8, 0, w->section, -1, section, sizeof section, NULL, NULL)) return refuse(why, "the name of the section is too long.");
    if (all && !w->frames) p->of = (struct frames){ 0, INT_MAX };
    else if (!result_frames(p->text, all ? p->text->sections[0].name : section, w->frames, &p->of, why)) return false;
    if (!w->into) return true;
    return result_path(w->into, p->into, why) && (result_is_there(p->into) || CreateDirectoryW(p->into, NULL) || refuse(why, "%ls cannot be made (error %lu).", p->into, GetLastError()));
}

int wmain(int count, wchar_t **word)
{
    static struct place p;
    struct words w = { 0 };
    char why[REASON_ROOM];
    bool right = true;
    setlocale(LC_CTYPE, ".UTF8");
    for (int i = 1; i < count && right; i++) {
        const wchar_t **option = !wcscmp(word[i], L"--data") ? &w.data : !wcscmp(word[i], L"--dance") ? &w.dance : !wcscmp(word[i], L"--into") ? &w.into : !wcscmp(word[i], L"--frames") ? &w.frames : NULL;
        if (option) { if (i + 1 < count) *option = word[++i]; else right = false; }
        else if (!w.section && wcsncmp(word[i], L"--", 2)) w.section = word[i];
        else right = false;
    }
    if (!right) {
        printf("press [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] [<section>|all]\nWorks out how the chest of each dancer whose text has a line chest-gives gives way to her arms. What is not said is put beside her dance, and what lay there is replaced. In frames that are not asked for nothing gives way, but that a dent at the first or last one comes and goes within 0.4 s beyond it\n");
        return 1;
    }
    right = begin(&p, &w, why);
    if (right) printf("How flesh gives way, frames %d to ", max(p.of.first, p.begins));
    if (right) { if (p.of.last == INT_MAX) printf("the end\n"); else printf("%d\n", p.of.last); }
    fflush(stdout);
    static struct worn all[MOST_DANCERS * OUTFITS_WORN];
    int pressed = 0;
    for (int i = 0; right && i < p.text->dancer_count; i++) if (p.text->dancers[i].chest_gives > 0) right = open_dancer(&p, &p.text->dancers[i], all, &pressed, why);
    right = right && press_all(&p, all, pressed, why);
    for (int i = pressed - 1; i >= 0; i--) {                 /* the outfits before what they take from */
        if (all[i].soft) cage_free(&all[i].cage);
        if (all[i].danced) dance_file_close(&all[i].dance);
        if (all[i].opened) character_close(&all[i].her);
    }
    printf("%s\n", !right ? why : pressed ? "The flesh gives way." : "No dancer of this dance has a line chest-gives: nothing is to be done.");
    return !right;
}
