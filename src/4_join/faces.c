/* faces.c: which face each dancer has in any frame, as the text of the faces says. A frame goes by the text alone, so a section can be asked for by itself.
 * In:     the text; the dancers; the dance as it was before it had faces, and the movement whose mouths have the words
 * Out:    how much there is of each shape of a face
 * Test:   tests/4_join/test_faces.c */
#include "faces.h"
#include "exact.h"
#include "memory.h"
#include "words.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

static const double SINGS_GOES = 8;                          /* frames in which her mouth begins to form the words before a line "sings", and ends after it */
enum { EYES_GO = 4 };                                        /* frames in which the eyes go over into a blink and out of it */
static const double SHUT = 0.9;                              /* of how far a smile shuts the eyes; from there on they count as shut */
static const char *const CORNERS[] = { LEFT_CORNER_UP, "Fac_Mth_L_Down", "Fac_Mth_L_In", LEFT_CORNER_OUT, "Fac_Mth_R_Up", "Fac_Mth_R_Down", "Fac_Mth_R_In", "Fac_Mth_R_Out" };

struct found { const double *faces[MOST_FACES], *turns[FACES_IN_TURN]; struct face_clip under, lives; };    /* what the names of a part are for a dancer */
struct face_of {
    struct face_book book;
    struct words words;
    struct dance before;
    const float **was;                                       /* of each shape its keys before; NULL if there is nothing of it */
    bool *was_still;
    int vowels[MOST_VOWELS], corners[_countof(CORNERS)];     /* which shapes they are, or -1 */
    struct found found[MOST_PARTS];
    struct face_clip blink, smile[SMILE_CLIPS];              /* smile: she shuts her eyes, has them shut, and opens them */
    int down, shut_at, leaves;                               /* in which frame of these clips the eyes are furthest shut; are shut; and are so for the last time */
};
struct faces { const struct faces_text *text; const struct dance_text *dance; int begins, count; struct face_of of[MOST_DANCERS]; };

/* ---- What the text names ---- */

static bool find_eyes(struct face_of *d, const struct faces_text *t, const bool *does, char *why)    /* only what is asked for, as not everybody has all of these clips */
{
    bool blinks = does[EYES_BLINK] || does[EYES_SHUT_CALM], smiles = does[EYES_SMILE] || does[EYES_WINK], shuts = smiles || does[EYES_SHUT] || does[EYES_SHUT_LEFT];
    int close = face_shape(&d->book, EYES_CLOSE), left = face_shape(&d->book, LEFT_WINKS), n = d->book.shapes;
    if (blinks && !(d->blink = face_book_clip(&d->book, t->blink, why)).keys) return false;
    for (int f = 1; blinks && close >= 0 && f < d->blink.frames; f++) if (d->blink.keys[f * n + close] > d->blink.keys[d->down * n + close]) d->down = f;
    for (int k = 0; k < SMILE_CLIPS; k++) if ((k == 1 ? shuts : smiles) && !(d->smile[k] = face_book_clip(&d->book, t->smile[k], why)).keys) return false;
    if (!smiles || left < 0) return true;
    double shut = SHUT * d->smile[1].keys[left];
    while (d->shut_at + 1 < d->smile[0].frames && d->smile[0].keys[d->shut_at * n + left] < shut) d->shut_at++;
    while (d->leaves + 1 < d->smile[2].frames && d->smile[2].keys[(d->leaves + 1) * n + left] >= shut) d->leaves++;
    return true;
}

static bool find_named(struct face_of *d, const struct faces_text *t, int dancer, char *why)
{
    bool does[EYES_WORDS] = { false };
    for (int p = 0; p < t->part_count; p++) {
        const struct part_text *part = &t->parts[p];
        const struct of_dancer *of = &part->of[dancer];
        struct found *found = &d->found[p];
        for (int i = 0; i < of->face_count; i++) if (!(found->faces[i] = face_book_face(&d->book, of->faces[i].name, why))) return false;
        for (int i = 0; i < of->turn_count; i++) if (!(found->turns[i] = face_book_face(&d->book, of->turns[i], why))) return false;
        if (part->under[0] && !(found->under = face_book_clip(&d->book, part->under, why)).keys) return false;
        if (part->lives[0] && !(found->lives = face_book_clip(&d->book, part->lives, why)).keys) return false;
        if (!part->under[0] && !of->face_count && !of->turn_count) return refuse(why, "in the part %d-%d she has no face.", part->frames.first, part->frames.last);
        for (int i = 0; i < of->eyes_count; i++) does[of->eyes[i].what] = true;
    }
    return find_eyes(d, t, does, why);
}

static bool open_before(struct face_of *d, const struct anew *a, const struct faces_text *t, int dancer, char *why)
{
    wchar_t path[PATH_ROOM], name[NAME_OF_DANCE];
    char because[REASON_ROOM];
    bool wanted = false;
    for (int p = 0; p < t->part_count; p++) wanted = wanted || t->parts[p].game_takes > 0 || t->parts[p].of[dancer].eyes_as_before || t->parts[p].of[dancer].aside.bones[0][0];
    if (!wanted) return true;
    if (!t->before[0]) return refuse(why, "it has no line \"before\", and one is needed for \"game\", \"eyes-as-before\" and \"eyes-aside\".");
    keep_name(name, a->text->dancers[dancer].name, OUTFIT_DEFAULT);
    swprintf_s(path, PATH_ROOM, L"%s/%s/%s", a->data, t->before, name);
    if (!dance_file_open(path, &a->dancers[dancer].characters[0], NULL, &d->before, because)) return refuse(why, "%ls: %s", path, because);
    if (d->before.clip.frames != a->dancers[dancer].dances[0].clip.frames) return refuse(why, "%ls: it is not as long as the dance.", path);
    d->was = room_for(d->book.shapes, sizeof *d->was);
    d->was_still = room_for(d->book.shapes, sizeof *d->was_still);
    for (uint32_t i = 0; i < d->before.clip.track_count; i++) {
        const struct track *track = &d->before.clip.tracks[i];
        if (track->head.moves != TRACK_SHAPE) continue;
        d->was[track->head.target] = track->keys;
        d->was_still[track->head.target] = track->head.keys == 1;
    }
    return true;
}

static bool open_words(struct face_of *d, const struct anew *a, const struct faces_text *t, int dancer, char *why)
{
    wchar_t path[PATH_ROOM];
    bool wanted = false;
    for (int p = 0; p < t->part_count; p++) wanted = wanted || t->parts[p].of[dancer].sings_much > 0 || t->parts[p].of[dancer].sings_count;
    for (int k = 0; k < t->vowel_count; k++) d->vowels[k] = face_shape(&d->book, t->vowels[k]);
    for (int k = 0; k < _countof(CORNERS); k++) d->corners[k] = face_shape(&d->book, CORNERS[k]);
    if (!wanted) return true;
    if (!t->words[0]) return refuse(why, "it has no line \"words-from\", and one is needed for \"words\".");
    swprintf_s(path, PATH_ROOM, L"%s/%s/%hs.motion", a->data, t->words, a->text->dancers[dancer].name);
    return words_open(path, t, &d->words, why);
}

struct faces *faces_open(const struct anew *a, const struct faces_text *t, char why[REASON_ROOM])
{
    struct faces *all = room_for(1, sizeof *all);
    char because[REASON_ROOM];
    *all = (struct faces){ .text = t, .dance = a->text, .begins = a->begins, .count = a->text->dancer_count };
    for (int i = 0; i < all->count; i++) {
        struct face_of *d = &all->of[i];
        face_book_begin(&d->book, &a->dancers[i].characters[0], i, a->data, t);
        if (find_named(d, t, i, because) && open_before(d, a, t, i, because) && open_words(d, a, t, i, because)) continue;
        refuse(why, "the faces of %s: %s", a->text->dancers[i].name, because);
        faces_close(all);
        return NULL;
    }
    return all;
}

void faces_close(struct faces *all)
{
    for (int i = 0; all && i < all->count; i++) {
        struct face_of *d = &all->of[i];
        face_book_end(&d->book);
        words_close(&d->words);
        if (d->before.file) dance_file_close(&d->before);
        free((void *)d->was);
        free(d->was_still);
    }
    free(all);
}

const struct dance_text *faces_dance(const struct faces *all) { return all->dance; }
const struct dance *faces_before(const struct faces *all, int dancer) { return all->of[dancer].before.file ? &all->of[dancer].before : NULL; }

/* ---- One frame ---- */

struct asked { const struct faces *all; const struct face_of *d; int dancer; };

static double before(const struct asked *a, int shape, int frame)
{
    int f = frame - a->all->begins, last = (int)a->d->before.clip.frames - 1;
    return a->d->was[shape] ? a->d->was[shape][a->d->was_still[shape] ? 0 : min(max(f, 0), last)] : 0;
}

/* From the face that she has some of the way to another. lids: no lid goes further than this. */
static void go_to(const struct face_book *b, double *now, const double *face, double share, double lids)
{
    if (share <= 0) return;
    for (int i = 0; i < b->shapes; i++) now[i] += ((b->lids[i] ? min(face[i], lids) : face[i]) - now[i]) * share;
}

static void take_turns(const struct asked *a, const struct part_text *p, const struct found *found, int frame, double *now)
{
    const struct of_dancer *of = &p->of[a->dancer];
    const struct dance_text *t = a->all->dance;
    double bar = t->beats * 60 / t->tempo, at = frame - a->all->begins + (t->begins - t->first_bar) * FRAMES_A_SECOND;    /* frames since bar 1 */
    for (int k = 0;; k++) {
        double since = at - (k * of->turn_bars + of->turn_later) * bar * FRAMES_A_SECOND;
        if (k && since <= 0) return;
        go_to(&a->d->book, now, found->turns[k % of->turn_count], k ? eased(since / of->comes) : 1, p->lids);
    }
}

/* So much of the words her mouth forms in a frame: what goes for the whole part, or more where a line "sings" says so. */
static double much_sung(const struct of_dancer *of, int frame)
{
    double much = of->sings_much;
    for (int i = 0; i < of->sings_count; i++) {
        const struct sings_text *s = &of->sings[i];
        much = max(much, s->much * eased((frame - s->from) / SINGS_GOES + 1) * (1 - eased((frame - s->to) / SINGS_GOES)));
    }
    return much;
}

/* much: so much of each word her mouth forms, and by so much the corners give way. */
static void sing(const struct asked *a, int frame, double much, double *now)
{
    const struct face_of *d = a->d;
    int row = frame - a->all->text->words_from;
    double widest = 0;
    if (row < 0 || row >= d->words.frames) return;
    for (int k = 0; k < a->all->text->vowel_count; k++) {
        double open = d->words.vowels[k] ? d->words.vowels[k][row] * much : 0;
        if (d->vowels[k] >= 0) now[d->vowels[k]] += open;
        widest = max(widest, open);
    }
    for (int k = 0; k < _countof(CORNERS); k++) if (d->corners[k] >= 0) now[d->corners[k]] *= 1 - (1 - a->all->text->sings) * widest;
}

/* What mouth and brows do in a clip beside its middle face, so that a face that stays is no mask. The eyes have blinks of their own. */
static void live(const struct face_book *b, const struct face_clip *c, int frame, double *now)
{
    int round = max(c->frames - 1, 1), f = (frame % round + round) % round;    /* its last frame is its first, and a part may begin after the frame that is asked for */
    for (int i = 0; i < b->shapes; i++) {
        double middle = 0;
        if (!b->mouth[i] && !b->brows[i]) continue;
        for (int k = 0; k < round; k++) middle += c->keys[(size_t)k * b->shapes + i] / round;
        now[i] = max(now[i] + c->keys[(size_t)f * b->shapes + i] - middle, min(now[i], 0));    /* there is no less than nothing of a shape, unless the face has it so */
    }
}

static const double *row_of(const struct face_clip *c, int shapes, int f) { return c->keys + (size_t)min(max(f, 0), c->frames - 1) * shapes; }

/* A blink, or eyes that are shut for a while, laid over the eyes that she has. */
static void move_eyes(const struct asked *a, const struct part_text *p, const struct eyes_text *e, int frame, double *now)
{
    const struct face_of *d = a->d;
    const struct face_book *b = &d->book;
    double from = p->whole_frames ? nearbyint(e->from) : e->from, to = p->whole_frames ? nearbyint(e->to) : e->to, share;
    const double *one, *other = NULL, *less = NULL;
    if (e->what == EYES_BLINK) {
        int k = (int)nearbyint(frame - from) + d->down;
        share = min((double)(k + p->around) / EYES_GO, (double)(d->blink.frames - 1 - k + p->around) / EYES_GO);
        one = row_of(&d->blink, b->shapes, k);
    } else if (e->what >= EYES_SHUT) {
        share = eased((frame - from + e->early) / e->comes) * (1 - eased((frame - to) / e->goes));
        one = e->what == EYES_SHUT_CALM ? row_of(&d->blink, b->shapes, d->down) : d->smile[1].keys;    /* calmly as in the middle of a blink, or arched as in a smile */
    } else {
        int comes = d->shut_at + frame - (int)nearbyint(from), goes = d->leaves + frame - (int)nearbyint(to);
        share = min((double)(comes + p->around) / EYES_GO, (double)(d->smile[2].frames - 1 - goes + p->around) / EYES_GO);
        one = row_of(&d->smile[0], b->shapes, comes);
        other = row_of(&d->smile[2], b->shapes, goes);
        less = d->smile[1].keys;
    }
    const bool *those = e->what == EYES_WINK || e->what == EYES_SHUT_LEFT ? b->left_eye : b->eyes;
    share = limit(share, 0, 1);
    for (int i = 0; share > 0 && i < b->shapes; i++) if (those[i]) now[i] += ((other ? one[i] + other[i] - less[i] : one[i]) - now[i]) * share;
}

static void finished(const struct asked *a, int frame, double *now);

static void face_of_part(const struct asked *a, int part, int frame, double *now)
{
    const struct part_text *p = &a->all->text->parts[part];
    const struct of_dancer *of = &p->of[a->dancer];
    const struct found *found = &a->d->found[part];
    const struct face_book *b = &a->d->book;
    bool begun = p->under[0] != 0;
    double *other = room_for(b->shapes, sizeof *other);
    if (begun) memcpy(now, row_of(&found->under, b->shapes, (frame - p->under_from) % max(found->under.frames - 1, 1)), b->shapes * sizeof *now);    /* its last frame is its first */
    if (p->from_before && frame < p->frames.first + p->from_before) {
        double share = eased((double)(frame - p->frames.first) / p->from_before);
        finished(a, p->frames.first - 1, other);
        for (int i = 0; i < b->shapes; i++) now[i] = other[i] * (1 - share) + now[i] * share;
    }
    if (of->turn_count) { take_turns(a, p, found, frame, now); begun = true; }
    for (int i = 0; i < of->face_count; i++) {
        double at = p->whole_frames ? nearbyint(of->faces[i].at) : of->faces[i].at;
        go_to(b, now, found->faces[i], begun || i ? eased((frame - at) / of->faces[i].comes) : 1, p->lids);
    }
    if (p->lives[0]) live(b, &found->lives, frame - p->lives_from, now);
    double sung = much_sung(of, frame);
    if (sung > 0) sing(a, frame, sung, now);
    for (int i = 0; of->eyes_as_before && i < b->shapes; i++) if (b->eyes[i]) now[i] = before(a, i, frame);
    for (int i = 0; i < of->eyes_count; i++) move_eyes(a, p, &of->eyes[i], frame, now);
    double games = p->game_takes > 0 ? eased((frame - p->game_from) / p->game_takes) : 0;
    for (int i = 0; games > 0 && i < b->shapes; i++) now[i] = now[i] * (1 - games) + before(a, i, frame) * games;
    for (int i = 0; sung > 0 && i < b->shapes; i++) now[i] = limit(now[i], -1, 1);    /* a word on top of a face may be more than there is */
    if (p->into_after && frame > p->frames.last - p->into_after) {
        double share = eased((double)(frame - (p->frames.last + 1 - p->into_after)) / p->into_after);
        finished(a, p->frames.last + 1, other);
        for (int i = 0; i < b->shapes; i++) now[i] = now[i] * (1 - share) + other[i] * share;
    }
    free(other);
}

/* The face of the part that lies over the first one there. */
static void finished(const struct asked *a, int frame, double *now)
{
    const struct faces_text *t = a->all->text;
    int part = faces_text_part_at(t, &frame);
    face_of_part(a, part, frame, now);
}

void face_in(const struct faces *all, int dancer, int frame, double *shapes)
{
    const struct asked a = { all, &all->of[dancer], dancer };
    int n = a.d->book.shapes;
    double *other = room_for(n, sizeof *other);
    face_of_part(&a, 0, frame, shapes);
    for (int i = 0; i < all->text->over_count; i++) {
        const struct laid_text *o = &all->text->over[i];
        if (frame < o->frames.first || frame > o->frames.last) continue;
        double comes = o->frames.first <= all->begins ? 1 : eased((frame - o->frames.first + 1.0) / o->takes);    /* nothing was before the dance from which it could come */
        double share = comes * eased((o->frames.last + 1.0 - frame) / o->takes);
        finished(&a, frame, other);
        for (int k = 0; k < n; k++) shapes[k] = shapes[k] * (1 - share) + other[k] * share;
    }
    free(other);
}
