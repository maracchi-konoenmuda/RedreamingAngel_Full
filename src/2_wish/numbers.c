/* numbers.c: finds the numbers of lines "change" that bring a dancer of ours nearest to the one in the video.
 * In:     the dance as it now is, and lines in which "?" stands wherever a number is looked for
 * Out:    the same lines with numbers, how near she is with them and was before, or why there are none
 * Test:   tests/2_wish/test_numbers.c
 *
 * Each try carries the lines out by the very code that carries them out later, so no try can promise what the line then does not do: how far her joints bend, that feet stand and that nothing jumps is seen to
 * there. All frames count at once. How all of them go with each number is tried side by side on all cores; that gives one small system of equations, whose answer is tried in several lengths, side by side too, and
 * so on until nothing gets better. It begins at nothing, and at the best of many wild guesses, as an arm may come to a place by two ways. A try takes a few milliseconds and there are some hundred of them: no work
 * for the graphics card (docs/adr/0010-all-frames-at-once-as-matrices.md: what a few hundred sums settle stays in C). But whether an arm lies in her as she is drawn is asked of thousands of points against thousands
 * of triangles, so all tries that go side by side ask that together, in one question to the card. */
#include "numbers.h"
#include "arms_in.h"
#include "beside.h"
#include "body_limits.h"
#include "drawn.h"
#include "figure.h"
#include "memory.h"
#include "on_stage.h"
#include "weighed_pose.h"
#include "weighed_pulls.h"
#include <windows.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- What is looked for ---- */

enum { METRES, DEGREES_OF, FRAMES_OF, SHARES, SORTS };
static const struct { const char *form; double begins, least, most, step, about; } SORT[SORTS] = {    /* step: by which it is tried how all goes with it; about: as much as is usual, so that metres and degrees weigh alike */
    [METRES] = { "%.3f", 0, -0.6, 0.6, 0.01, 0.1 }, [DEGREES_OF] = { "%.1f", 0, -120, 120, 2, 30 }, [FRAMES_OF] = { "%.0f", 12, 2, 60, 2, 10 }, [SHARES] = { "%.2f", 1, 0, 3, 0.05, 0.5 },
};
static const double ROLLS_MOST = 40;                         /* degrees; a foot rolls only the way that is said, and not further */
struct sought { int sort, nth; double begins, least, most; };    /* nth: which of the "?" it is, from 0 on */

struct search {
    const struct at_work *w;
    char *const *lines;
    int line_count, count, dancer;
    struct sought wanted[MOST_WANTED];
    struct frames window, of;                                /* of the timeline: what is tried, and what counts */
    struct beside *beside;
    struct vec *weight;                                      /* by how much each joint goes elsewhere for her weight, as it now is */
    struct weighed others;                                   /* all three as they now are, by which it is told whether an arm is in somebody */
    struct arms_in arms;                                     /* the same as she is drawn, of her own arms in her */
    int each;                                                /* so manieth frame is asked for that */
};
struct tried { double *lefts, all; bool can; char why[REASON_ROOM]; struct in_pose_of *poses; };    /* lefts: all that is wrong, squared and summed in all; poses: while it is not yet asked how deep her arms are in her */

static int frames_of(const struct search *s) { return s->of.last - s->of.first + 1; }
static int poses_of(const struct search *s) { return (frames_of(s) + s->each - 1) / s->each; }
static int arms_at(const struct search *s) { return frames_of(s) * (3 * BESIDE_JOINTS + 1) + s->count; }    /* where among what is wrong her arms begin, the last of it */
static int lefts_of(const struct search *s) { return arms_at(s) + SIDES * poses_of(s); }

/* Which of the "?" a word is: one of a line in the text is the next, and one that comes from a call says it behind the "?", as options may stand in another order there. -1 if it is none. */
static int which_of(const char *word, int next)
{
    if (*word != '?') return -1;
    return !word[1] ? next : !word[1 + strspn(word + 1, "0123456789")] ? atoi(word + 1) : -1;
}

/* Which sort of number a "?" stands for goes by the kind of the line and by the word before it. */
static bool take_wanted(struct search *s, const char *line, char *why)
{
    char words[CHANGE_ROOM], kind[16] = "", before[32] = "", *rest = NULL;
    int nth = 0;
    size_t room = strlen(line) + LONGEST_NUMBER;
    for (const char *c = line; *c; c++) if (*c == '?') room += LONGEST_NUMBER;
    if (room >= CHANGE_ROOM) return refuse(why, "this line is too long with its numbers: \"%s\".", line);
    strcpy_s(words, sizeof words, line);
    for (char *word = strtok_s(words, " ", &rest); word; word = strtok_s(NULL, " ", &rest), nth++) {
        if (nth == 3) strcpy_s(kind, sizeof kind, strlen(word) < sizeof kind ? word : "");
        const int which = which_of(word, s->count);
        if (which >= 0) {
            const bool of_frames = !strcmp(before, "comes") || !strcmp(before, "goes"), rolls = !strcmp(kind, "roll");
            const int sort = of_frames ? FRAMES_OF : !strcmp(before, "by") ? SHARES : !strcmp(kind, "place") ? METRES : !strcmp(kind, "turn") || rolls ? DEGREES_OF : SORTS;
            if (nth < 4 || sort == SORTS) return refuse(why, "a number can be found for turn, place and roll, and behind comes, goes and by; not in \"%s\".", line);
            if (s->count == MOST_WANTED) return refuse(why, "too many numbers are looked for; %d are the most.", MOST_WANTED);
            for (int k = 0; k < s->count; k++) if (s->wanted[k].nth == which) return refuse(why, "one \"?\" is asked for more than once, as in something that is counted through; give each a line of its own.");
            if (which >= MOST_WANTED) return refuse(why, "a \"?\" has to stand by itself, and nothing be calculated with it.");
            const bool is_roll = rolls && sort == DEGREES_OF;
            s->wanted[s->count++] = (struct sought){ sort, which, is_roll ? ROLLS_MOST / 4 : SORT[sort].begins, is_roll ? 0 : SORT[sort].least, is_roll ? ROLLS_MOST : SORT[sort].most };
        } else if (strchr(word, '?')) return refuse(why, "a \"?\" has to stand by itself, as in: turn ? left");
        strcpy_s(before, sizeof before, strlen(word) < sizeof before ? word : "");
    }
    return true;
}

/* A number as it is given: rounded, so that what is tried is what is given. */
static void say_number(const struct search *s, int k, double is, char to[LONGEST_NUMBER])
{
    char said[32];
    sprintf_s(said, sizeof said, SORT[s->wanted[k].sort].form, is);
    strcpy_s(to, LONGEST_NUMBER, strtod(said, NULL) == 0 ? "0" : said);
}

/* The nth line with these numbers in it. at: which number is next. */
static void write_line(const struct search *s, int nth, const double *x, int *at, char to[CHANGE_ROOM])
{
    size_t used = 0;
    for (const char *c = s->lines[nth]; *c && used + LONGEST_NUMBER < CHANGE_ROOM; c++) {
        if (*c != '?') { to[used++] = *c; continue; }
        char said[LONGEST_NUMBER];
        say_number(s, *at, x[*at], said);
        used += sprintf_s(to + used, CHANGE_ROOM - used, "%s", said);
        c += strspn(c + 1, "0123456789");
        ++*at;
    }
    to[used] = 0;
}
static bool ask_all(const struct search *s, const double *x, struct asked asked[MOST_SOLVED], char *why)
{
    int at = 0;
    for (int k = 0; k < s->line_count; k++) {
        char line[CHANGE_ROOM];
        struct change_text one;
        write_line(s, k, x, &at, line);
        if (!dance_changes_one(s->w->all.text, line, &one, why) || !lines_ask(s->w->all.text, &one, &asked[k], why)) return false;
    }
    return true;
}

/* ---- One try ---- */

/* How deep she is in herself or in another in one frame, all places together, m. */
static double deep_in(const struct weighed *all, int her, int f)
{
    struct w_pulls u;
    double sum = 0;
    u.push_count = 0;
    memset(u.wrong, 0, sizeof u.wrong);
    w_through(all, her * all->frames + f, &u);
    for (int k = 0; k < u.push_count; k++) { const double off = u.pushes[k].off / all->firm.through; sum += off * off; }
    return sqrt(sum);
}

static void take_frame(const struct at_work *w, const struct weighed *all, int her, const struct posed *p, int f)
{
    const int i = her * all->frames + f;
    struct w_given *g = (struct w_given *)&all->given[i];
    figure_seen(&w->lines.works[her][0].body, &w->figures[her], p, on_stage_mark(w, her), g->place, g->turn);
    w_take_pose(all, i);
}

static const double BACK_COUNTS = 0.2, WHOLE_COUNTS = 1.0, IN_COUNTS = 6, IN_HER_COUNTS = 12, NUMBER_COUNTS = 0.006;    /* against a joint that is off in the picture: how far away it is, which nobody sees well; where the whole body is, as the dancer steps along where ours may stand; how deep she is in somebody, and how much deeper than it may be an arm is in her as she is drawn; and how large a number is, so that one that does nothing stays small */

/* All but how deep her arms are in her. */
static struct tried try_it(const struct search *s, const double *x)
{
    struct tried t = { .lefts = room_for(lefts_of(s), sizeof *t.lefts), .all = INFINITY };
    struct asked asked[MOST_SOLVED];
    struct danced goes;
    const int n = frames_of(s), from = s->of.first - s->window.first;
    if (!ask_all(s, x, asked, t.why)) return t;
    if (!lines_try(&s->w->lines, s->dancer, asked, s->line_count, s->window, &goes, t.why)) { danced_free(&goes); return t; }
    const struct skeleton *sk = &s->w->lines.works[s->dancer][0].body.s;
    struct vec *joints = room_for((size_t)ALL_JOINTS * n, sizeof *joints);
    struct off_by *off = room_for((size_t)BESIDE_JOINTS * n, sizeof *off);
    struct posed p;
    struct weighed all = s->others;                          /* the others stand where they stand; only she is taken anew */
    struct w_given *given = room_for(w_all(&all), sizeof *given);
    memcpy(given, s->others.given, w_all(&all) * sizeof *given);
    all.given = given;
    all.poses = room_for(w_all(&all), sizeof *all.poses);
    memcpy(all.poses, s->others.poses, w_all(&all) * sizeof *all.poses);
    posed_begin(&p, sk);
    int at = 0;
    t.all = 0;
    for (int f = 0; f < n; f++) {
        posed_of(&p, &goes, from + f);
        for (int j = 0; j < ALL_JOINTS; j++) joints[(size_t)j * n + f] = plus(plus(p.at[on_stage_bone(sk, j)], on_stage_mark(s->w, s->dancer)), s->weight[(size_t)j * n + f]);
        take_frame(s->w, &all, s->dancer, &p, f);
        t.lefts[at++] = IN_COUNTS * deep_in(&all, s->dancer, f);
    }
    beside_off(s->beside, joints, off);
    for (int k = 0; k < BESIDE_JOINTS * n; k++) {
        const double counts = !off[k].is_shown ? 0 : k % BESIDE_JOINTS == BESIDE_JOINTS - 1 ? WHOLE_COUNTS : 1;
        t.lefts[at++] = counts * off[k].right;
        t.lefts[at++] = counts * off[k].down;
        t.lefts[at++] = counts * BACK_COUNTS * off[k].back;
    }
    for (int k = 0; k < s->count; k++) t.lefts[at++] = NUMBER_COUNTS * sqrt(n) * (x[k] - s->wanted[k].begins) / SORT[s->wanted[k].sort].about;
    struct pose pose;
    if (!pose_create(s->arms.her, &pose)) stop_for_memory();
    t.poses = room_for(poses_of(s), sizeof *t.poses);
    for (int i = 0; i < poses_of(s); i++) {
        drawn_pose(s->w, s->dancer, &goes, from + i * s->each, s->of.first - s->w->all.begins + i * s->each, &pose);
        pose_place(s->arms.her, (struct spot){ 0 }, &pose);
        t.poses[i] = arms_in_take(&s->arms, &pose);
    }
    pose_free(&pose);
    t.can = true;
    posed_end(&p);
    free(given);
    free(all.poses);
    free(joints);
    free(off);
    danced_free(&goes);
    return t;
}

/* Many at once: x has count rows of s->count numbers. */
static void try_all(const struct search *s, const double *x, int count, struct tried *t)
{
    int i;
#pragma omp parallel for schedule(dynamic, 1)
    for (i = 0; i < count; i++) t[i] = try_it(s, x + (size_t)i * s->count);
    const int poses = poses_of(s);
    struct in_pose_of *all = room_for((size_t)count * poses, sizeof *all);
    double (*deep)[SIDES] = room_for((size_t)count * poses, sizeof *deep);
    int asked = 0;
    for (i = 0; i < count; i++) if (t[i].can) { memcpy(all + asked, t[i].poses, poses * sizeof *all); asked += poses; }
    arms_in_ask(&s->arms, all, asked, deep);
    const double (*of)[SIDES] = (const double (*)[SIDES])deep;
    for (i = 0; i < count; i++) {
        if (!t[i].can) continue;
        t[i].all = 0;
        for (int k = 0; k < poses; k++, of++) for (int side = 0; side < SIDES; side++) t[i].lefts[arms_at(s) + k * SIDES + side] = IN_HER_COUNTS * sqrt(s->each) * (*of)[side];
        for (int k = 0; k < lefts_of(s); k++) t[i].all += t[i].lefts[k] * t[i].lefts[k];
        for (int k = 0; k < poses; k++) arms_in_leave(&t[i].poses[k]);
        free(t[i].poses);
        t[i].poses = NULL;
    }
    free(all);
    free(deep);
}

/* ---- The search ---- */

enum { ROUNDS_MOST = 12, LENGTHS = 12, WILD = 32, FOLLOWED = 2 };    /* rounds; steps that are tried side by side; guesses, and how many of them are followed */
static const double HARDLY_BETTER = 0.002;                   /* of all that is wrong */
static const double EACH_LENGTH = 4;                         /* so many times as careful is one step as the one before it; */
enum { AS_CAREFUL = 6 };                                     /* and this one weighs care as much as what is wrong: some are bolder, as many more careful */
static const double LEAST_WAY = 1e-6, NEVER_NOTHING = 1e-9;  /* for a number that changes nothing: the system still has an answer, and leaves it where it is */
static const double WILD_BY = 1.3, WILD_FRAMES_BY = 0.6;     /* of what is usual of its sort; frames less, or most guesses would be cut off at the least that can be */

static double held_in(const struct sought *w, double x) { return fmin(fmax(x, w->least), w->most); }

/* Solves a small system that is the same both ways, in place; false if it has no answer. */
static bool solve_small(double *a, double *b, int n)
{
    for (int i = 0; i < n; i++) {
        for (int k = 0; k <= i; k++) {
            double sum = a[i * n + k];
            for (int m = 0; m < k; m++) sum -= a[i * n + m] * a[k * n + m];
            if (i == k) { if (sum <= 0) return false; a[i * n + i] = sqrt(sum); } else a[i * n + k] = sum / a[k * n + k];
        }
    }
    for (int i = 0; i < n; i++) { for (int m = 0; m < i; m++) b[i] -= a[i * n + m] * b[m]; b[i] /= a[i * n + i]; }
    for (int i = n - 1; i >= 0; i--) { for (int m = i + 1; m < n; m++) b[i] -= a[m * n + i] * b[m]; b[i] /= a[i * n + i]; }
    return true;
}

/* From one way on to the best that is near it. x, best: go along. */
static void follow(const struct search *s, double *x, struct tried *best, int *tries)
{
    const int n = s->count, lefts = lefts_of(s);
    double *many = room_for((size_t)max(n, LENGTHS) * n, sizeof *many), *ways = room_for((size_t)n * lefts, sizeof *ways), *whole = room_for((size_t)n * n, sizeof *whole), *back = room_for(n, sizeof *back), *a = room_for((size_t)n * n, sizeof *a);
    struct tried *t = room_for(max(n, LENGTHS), sizeof *t);
    for (int round = 0; round < ROUNDS_MOST; round++) {
        for (int k = 0; k < n; k++) {
            memcpy(many + (size_t)k * n, x, n * sizeof *x);
            const double step = SORT[s->wanted[k].sort].step;
            many[k * n + k] += x[k] + step > s->wanted[k].most ? -step : step;
        }
        try_all(s, many, n, t);
        *tries += n;
        for (int k = 0; k < n; k++) {
            const double by = (many[k * n + k] - x[k]) / SORT[s->wanted[k].sort].about;
            for (int i = 0; i < lefts; i++) ways[(size_t)k * lefts + i] = t[k].can ? (t[k].lefts[i] - best->lefts[i]) / by : 0;    /* what she cannot do that way stays as it is */
            free(t[k].lefts);
        }
        for (int k = 0; k < n; k++) {
            back[k] = 0;
            for (int i = 0; i < lefts; i++) back[k] -= ways[(size_t)k * lefts + i] * best->lefts[i];
            for (int m = 0; m <= k; m++) { double sum = 0; for (int i = 0; i < lefts; i++) sum += ways[(size_t)k * lefts + i] * ways[(size_t)m * lefts + i]; whole[k * n + m] = whole[m * n + k] = sum; }
        }
        for (int l = 0; l < LENGTHS; l++) {                  /* the more careful the shorter, and the more along what is wrongest */
            const double careful = pow(EACH_LENGTH, l - AS_CAREFUL);
            double *to = many + (size_t)l * n;
            memcpy(a, whole, (size_t)n * n * sizeof *a);
            memcpy(to, back, n * sizeof *to);
            for (int k = 0; k < n; k++) a[k * n + k] += careful * fmax(whole[k * n + k], LEAST_WAY) + NEVER_NOTHING;
            const bool can = solve_small(a, to, n);
            for (int k = 0; k < n; k++) to[k] = held_in(&s->wanted[k], x[k] + (can ? to[k] * SORT[s->wanted[k].sort].about : 0));
        }
        try_all(s, many, LENGTHS, t);
        *tries += LENGTHS;
        int least = -1;
        for (int l = 0; l < LENGTHS; l++) if (t[l].can && t[l].all < (least < 0 ? best->all : t[least].all)) least = l;
        const double was = best->all;
        if (least >= 0) { memcpy(x, many + (size_t)least * n, n * sizeof *x); free(best->lefts); *best = t[least]; t[least].lefts = NULL; }
        for (int l = 0; l < LENGTHS; l++) free(t[l].lefts);
        if (least < 0 || was - best->all < HARDLY_BETTER * was) break;
    }
    free(many);
    free(ways);
    free(whole);
    free(back);
    free(a);
    free(t);
}

static double chance(uint32_t *seed) { *seed = *seed * 1664525u + 1013904223u; return (*seed >> 8) / 16777216.0; }    /* the same ones each time, so that the same question has the same answer */

static bool search(const struct search *s, double *best_x, struct tried *best, int *tries, char *why)
{
    const int n = s->count;
    double *x = room_for((size_t)WILD * max(n, 1), sizeof *x);
    struct tried t[WILD];
    uint32_t seed = 1;
    for (int i = 0; i < WILD; i++) for (int k = 0; k < n; k++) {    /* the first is none: there she is as she is now */
        const struct sought *w = &s->wanted[k];
        x[i * n + k] = i ? held_in(w, w->begins + (2 * chance(&seed) - 1) * (w->sort == FRAMES_OF ? WILD_FRAMES_BY : WILD_BY) * SORT[w->sort].about) : w->begins;
    }
    const int guesses = n ? WILD : 1;
    try_all(s, x, guesses, t);
    *tries = guesses;
    *best = (struct tried){ .all = INFINITY };
    for (int f = 0; f < FOLLOWED; f++) {
        int from = -1;
        if (!f && t[0].can) from = 0;
        for (int i = 0; from != 0 && i < guesses; i++) if (t[i].can && t[i].lefts && (from < 0 || t[i].all < t[from].all)) from = i;
        if (from < 0) break;
        struct tried one = t[from];
        t[from].lefts = NULL;
        t[from].can = false;
        if (n) follow(s, x + (size_t)from * n, &one, tries);
        if (one.all < best->all) { free(best->lefts); *best = one; memcpy(best_x, x + (size_t)from * n, n * sizeof *x); }
        else free(one.lefts);
    }
    const bool right = best->can || refuse(why, "%s", t[0].why);
    for (int i = 0; i < guesses; i++) free(t[i].lefts);
    free(x);
    return right;
}

/* ---- What is said of it ---- */

static const double NOT_MOVED = 0.002;                       /* m, at the most in any frame: such a joint is not told of */
/* How far off the joints are on average that go otherwise, cm; and how deep she is in somebody at the most. */
static void say_how_near(const struct search *s, const struct tried *was, const struct tried *is, char *to, size_t room)
{
    const int n = s->of.last - s->of.first + 1;
    size_t used = 0;
    double deep[2] = { 0 };
    for (int f = 0; f < n; f++) deep[0] = fmax(deep[0], was->lefts[f] / IN_COUNTS), deep[1] = fmax(deep[1], is->lefts[f] / IN_COUNTS);
    for (int k = 0; k < BESIDE_JOINTS; k++) {
        const double counts = k == BESIDE_JOINTS - 1 ? WHOLE_COUNTS : 1;
        double sums[2] = { 0 }, moved = 0;
        int shown = 0;
        for (int f = 0; f < n; f++) {
            const double *a = was->lefts + n + 3 * ((size_t)f * BESIDE_JOINTS + k), *b = is->lefts + n + 3 * ((size_t)f * BESIDE_JOINTS + k);
            if (a[0] == 0 && a[1] == 0) continue;
            shown++;
            sums[0] += hypot(a[0], a[1]);
            sums[1] += hypot(b[0], b[1]);
            moved = fmax(moved, hypot(a[0] - b[0], a[1] - b[1]));
        }
        if (moved < NOT_MOVED) continue;
        used += sprintf_s(to + used, room - used, "%s%s %.1f cm, was %.1f, seen in %d of %d frames", used ? "; " : "", BESIDE_NAMES[k], sums[1] / counts / shown * 100, sums[0] / counts / shown * 100, shown, n);
    }
    if (!used) used += sprintf_s(to, room, "no joint that the video shows goes otherwise");
    double arms[2] = { 0 };
    for (int k = arms_at(s); k < lefts_of(s); k++) arms[0] = fmax(arms[0], was->lefts[k] / IN_HER_COUNTS), arms[1] = fmax(arms[1], is->lefts[k] / IN_HER_COUNTS);
    sprintf_s(to + used, room - used, "; deepest in a body %.0f mm, was %.0f; an arm in her as she is drawn %.0f mm deeper than it may be, was %.0f", deep[1] * 1000, deep[0] * 1000, arms[1] * 1000, arms[0] * 1000);
}

/* ---- From outside ---- */

static void open_others(struct search *s)
{
    const struct at_work *w = s->w;
    const int dancers = w->all.text->dancer_count, n = s->of.last - s->of.first + 1;
    struct w_given *given = room_for((size_t)dancers * n, sizeof *given);
    s->others = (struct weighed){ .dancers = dancers, .frames = n, .sees_all = true, .frame = 1.0 / FRAMES_A_SECOND, .limits = PULLED, .firm = FIRM, .figures = w->figures, .given = given };
    s->others.is = room_for((size_t)dancers * n * NUMBERS, sizeof *s->others.is);
    s->others.poses = room_for((size_t)dancers * n, sizeof *s->others.poses);
    for (int her = 0; her < dancers; her++) {
        struct posed p;
        posed_begin(&p, &w->lines.works[her][0].body.s);
        for (int f = 0; f < n; f++) {
            given[her * n + f].stand[LEFT] = given[her * n + f].stand[RIGHT] = -1;
            posed_anew(&p, &w->goes[her], s->of.first - w->all.begins - w->first + f);
            take_frame(w, &s->others, her, &p, f);
        }
        posed_end(&p);
    }
}

static bool open_search(struct search *s, char *why)
{
    const struct at_work *w = s->w;
    struct asked asked[MOST_SOLVED];
    double x[MOST_WANTED];
    enum { AROUND_IT = 12 };                                 /* frames beside the lines that a line may look at */
    for (int k = 0; k < s->line_count; k++) if (!take_wanted(s, s->lines[k], why)) return false;
    for (int k = 0; k < s->count; k++) x[k] = s->wanted[k].begins;
    if (!ask_all(s, x, asked, why)) return false;
    const unsigned who = asked[0].line.who;
    s->of = asked[0].when.all;
    for (int k = 0; k < s->line_count; k++) {
        if (asked[k].line.who != who || (who & (who - 1))) return refuse(why, "numbers are found for one dancer at a time.");
        s->of = (struct frames){ min(s->of.first, asked[k].when.all.first), max(s->of.last, asked[k].when.all.last) };
    }
    while (!(who >> s->dancer & 1)) s->dancer++;
    const struct frames hull = w->lines.hull;
    if (s->of.first < hull.first || s->of.last > hull.last) return refuse(why, "only frames %d to %d are open.", hull.first, hull.last);
    s->window = (struct frames){ max(s->of.first - AROUND_IT, hull.first), min(s->of.last + AROUND_IT, hull.last) };
    struct vec built[ALL_JOINTS];
    on_stage_built(w, s->dancer, built);
    enum { AROUND = 60 };                                    /* frames; so long on both sides it is looked at how she stands usually */
    const struct frames around = { max(s->of.first - AROUND, hull.first), min(s->of.last + AROUND, hull.last) };
    if (!(s->beside = beside_open(w->all.text, w->all.data, s->dancer, s->of, around, built, why))) return false;
    const int n = frames_of(s), begins = w->all.begins + w->first, first = s->of.first - begins, all_around = around.last - around.first + 1;
    struct vec *all = room_for((size_t)ALL_JOINTS * w->frames, sizeof *all), *before = room_for((size_t)ALL_JOINTS * n, sizeof *before);
    on_stage_joints(w, s->dancer, &w->goes[s->dancer], 0, w->frames, all);
    beside_stands(s->beside, all, w->frames);
    on_stage_joints(w, s->dancer, &w->goes[s->dancer], around.first - begins, all_around, all);
    beside_place(s->beside, all);                            /* with her weight, and without the lines in question */
    s->weight = room_for((size_t)ALL_JOINTS * n, sizeof *s->weight);
    on_stage_joints(w, s->dancer, &w->goes[s->dancer], first, n, s->weight);
    on_stage_joints(w, s->dancer, &w->before[s->dancer], first, n, before);
    for (int i = 0; i < ALL_JOINTS * n; i++) s->weight[i] = minus(s->weight[i], before[i]);
    free(all);
    free(before);
    open_others(s);
    enum { POSES_MOST = 24 };                                /* of one try: enough, as an arm stays in her for some frames */
    s->each = (n + POSES_MOST - 1) / POSES_MOST;
    return arms_in_open(&s->arms, &w->all.dancers[s->dancer].characters[0], w->all.text->dancers[s->dancer].chest_gives, why);
}

bool numbers_find(const struct at_work *w, char *const *lines, int count, struct numbers *found, char *why)
{
    struct search s = { .w = w, .lines = lines, .line_count = count };
    double x[MOST_WANTED] = { 0 };
    struct tried best = { 0 }, was = { 0 };
    char because[REASON_ROOM];
    *found = (struct numbers){ .count = count };
    if (count > MOST_SOLVED) return refuse(why, "too many lines; %d are the most.", MOST_SOLVED);
    omp_set_nested(0);                                       /* each try has a core of its own; what a line would share out within it would only stand in the way */
    bool right = open_search(&s, because) && search(&s, x, &best, &found->tried, because);
    if (right) {
        struct search none = s, every = s;                   /* what is said of it goes by every frame */
        none.each = every.each = 1;
        none.line_count = 0;
        free(best.lefts);
        try_all(&none, x, 1, &was);
        try_all(&every, x, 1, &best);
        say_how_near(&every, &was, &best, found->says, sizeof found->says);
        for (int k = 0, at = 0; k < count; k++) { char line[CHANGE_ROOM]; write_line(&s, k, x, &at, line); sprintf_s(found->lines[k], sizeof found->lines[k], "change %s", line); }
        found->number_count = s.count;
        for (int k = 0; k < s.count; k++) say_number(&s, k, x[k], found->numbers[s.wanted[k].nth]);
    } else refuse(why, "%s", because);
    free(best.lefts);
    free(was.lefts);
    free(s.weight);
    free((void *)s.others.given);
    free(s.others.is);
    free(s.others.poses);
    beside_close(s.beside);
    arms_in_close(&s.arms);
    return right;
}
