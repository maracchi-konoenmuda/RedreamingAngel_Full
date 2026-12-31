/* faces_text.c: what a dance says of its faces: who has which face when, who blinks, smiles and sings. None of that stands in here.
 * In:     its faces.c, by the library that was made of it; or a text, line by line. README.md explains the words
 * Out:    what it says, with every moment as a frame of the timeline
 * Test:   tests/4_join/test_faces.c */
#include "faces_text.h"
#include "text_call.h"
#include "text_code.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { LINE = 512, COMES = 27 };                             /* letters; frames, as fast as the game's own faces come if she is happy */

static struct faces_text all;
static const struct dance_text *dance;
static struct part_text *part;                               /* to which the lines belong; NULL before the first */
static struct of_dancer *who;                                /* the same of a dancer in it */
static int which;
static double unit, origin;                                  /* how moments are counted in this part: frames in one, and the frame of 0 */

/* ---- Moments ---- */

static bool number(const char **said, double *to)
{
    char *end;
    *to = strtod(*said, &end);
    if (end == *said) return false;
    *said = end + strspn(end, " \t");
    return true;
}
static bool moment(const char **said, double *frame)         /* as this part counts, or @ and a frame of the timeline */
{
    bool timeline = **said == '@';
    double n;
    *said += timeline;
    if (!number(said, &n)) return false;
    *frame = timeline ? n : origin + n * unit;
    return true;
}
static bool from_to(const char **said, double *from, double *to)
{
    if (!moment(said, from) || **said != '-') return false;
    ++*said;
    return moment(said, to) && *to >= *from;
}
static bool frames(const char **said, struct frames *f)
{
    int end = 0;
    if (sscanf(*said, "%d-%d %n", &f->first, &f->last, &end) != 2 || !end || f->first < 0 || f->last < f->first) return false;
    *said += end;
    return true;
}
static bool whole(const char **said, int *n)
{
    double d;
    if (!number(said, &d) || d != (int)d) return false;
    *n = (int)d;
    return true;
}
static bool name(const char **said, char to[CLIP_ROOM])
{
    int end = 0;
    if (sscanf(*said, "%63s %n", to, &end) != 1) return false;
    *said += end;
    return true;
}
static bool file_name(const char **said, wchar_t to[FILE_ROOM])
{
    char as[FILE_ROOM];
    int end = 0;
    if (sscanf(*said, "%127s %n", as, &end) != 1 || !MultiByteToWideChar(CP_UTF8, 0, as, -1, to, FILE_ROOM)) return false;
    *said += end;
    return true;
}

/* ---- One line ---- */

static bool begin_part(const char **said)
{
    if (all.part_count == MOST_PARTS) return false;
    part = &all.parts[all.part_count++];
    part->lids = 1;
    for (int i = 0; i < MOST_DANCERS; i++) part->of[i].comes = COMES;
    who = NULL;
    unit = 1;
    origin = 0;
    return frames(said, &part->frames);
}
static bool take_counts(const char **said)
{
    char in[CLIP_ROOM];
    int from = 0;
    if (!name(said, in) || (**said && !whole(said, &from))) return false;
    unit = !strcmp(in, "frames") ? 1 : !strcmp(in, "seconds") ? FRAMES_A_SECOND : !strcmp(in, "beats") ? 60 * FRAMES_A_SECOND / dance->tempo : 0;
    origin = from;
    part->whole_frames = !strcmp(in, "seconds");
    return unit > 0;
}
static bool take_made(const char **said)
{
    struct made_text *m = &all.made[all.made_count];
    char word[CLIP_ROOM];
    if (all.made_count++ == MOST_MADE || !name(said, m->name) || !name(said, m->whole)) return false;
    while (name(said, word)) {
        char *to = !strcmp(word, "mouth") ? m->mouth : !strcmp(word, "brows") ? m->brows : !strcmp(word, "eyes") ? m->eyes : NULL;
        if (!strcmp(word, "never-angry")) m->never_angry = true;
        else if (!strcmp(word, "shape")) {
            struct single_shape *one = &m->shapes[m->shape_count];
            if (m->shape_count++ == MOST_SINGLE || !name(said, one->name) || !number(said, &one->much) || !(one->much >= 0 && one->much <= 1)) return false;
        }
        else if (!to || !name(said, to)) return false;
    }
    return true;
}
static bool take_clip(const char **said)
{
    struct clip_text *c = &all.clips[all.clip_count];
    char of[CLIP_ROOM];
    return all.clip_count++ < MOST_CLIPS_ELSEWHERE && name(said, of) && (c->dancer = dance_changes_dancer(dance, of)) >= 0 && name(said, c->clip) && file_name(said, c->file);
}
/* How much of the words is sung, 1 if no number stands there: by the dancer below whom it is said, or by all if none is named yet. */
static bool take_words(const char **said)
{
    double much = 1;
    if (**said && (!number(said, &much) || !(much >= 0 && much <= 1))) return false;
    for (int i = 0; i < MOST_DANCERS; i++) if (!who || who == &part->of[i]) part->of[i].sings_much = much;
    return true;
}
static bool take_sings(const char **said)
{
    struct sings_text *s = &who->sings[who->sings_count];
    return who->sings_count++ < MOST_SINGS && from_to(said, &s->from, &s->to) && number(said, &s->much) && s->much > 0 && s->much <= 1;
}
static bool take_eyes(const char **said, enum eyes_do what)
{
    do {                                                     /* as many blinks as there is room for in a line */
        struct eyes_text *e = &who->eyes[who->eyes_count];
        if (who->eyes_count++ == MOST_EYES) return false;
        e->what = what;
        if (what == EYES_BLINK) { if (!moment(said, &e->from)) return false; }
        else if (!from_to(said, &e->from, &e->to)) return false;
        if (what >= EYES_SHUT) {
            if (!number(said, &e->early) || !number(said, &e->comes) || !number(said, &e->goes) || e->comes <= 0 || e->goes <= 0) return false;
            e->early *= unit;
        }
    } while (what == EYES_BLINK && **said);
    return true;
}
static bool take_turns(const char **said)
{
    if (!number(said, &who->turn_bars) || !number(said, &who->turn_later) || who->turn_bars <= 0) return false;
    while (**said) if (who->turn_count == FACES_IN_TURN || !name(said, who->turns[who->turn_count++])) return false;
    return who->turn_count > 0;
}
static bool take_aside(const char **said)
{
    struct aside_text *a = &who->aside;
    if (!from_to(said, &a->from, &a->to) || !number(said, &a->comes) || !number(said, &a->goes) || !number(said, &a->degrees)) return false;
    a->comes *= unit;
    a->goes *= unit;
    for (int k = 0; k < 3; k++) if (!number(said, &a->about[k])) return false;
    return a->comes > 0 && a->goes > 0 && name(said, a->bones[0]) && name(said, a->bones[1]);
}

static bool of_dancer(const char *word, const char **said, bool *known)
{
    static const char *const EYES[EYES_WORDS] = { "blink", "smile", "wink", "shut", "shut-left", "shut-calm" };
    struct face_text *f = &who->faces[min(who->face_count, MOST_FACES - 1)];
    for (int k = 0; k < EYES_WORDS; k++) if (!strcmp(word, EYES[k])) return take_eyes(said, (enum eyes_do)k);
    if (!strcmp(word, "face")) return who->face_count++ < MOST_FACES && (f->comes = who->comes) > 0 && moment(said, &f->at) && name(said, f->name) && (who->face_count < 2 || f->at >= f[-1].at);
    if (!strcmp(word, "sings")) return take_sings(said);
    if (!strcmp(word, "comes")) return whole(said, &who->comes) && who->comes > 0;
    if (!strcmp(word, "in-turn")) return take_turns(said);
    if (!strcmp(word, "eyes-as-before")) return who->eyes_as_before = true;
    if (!strcmp(word, "eyes-aside")) return take_aside(said);
    return *known = false;
}
static bool of_part(const char *word, const char **said, bool *known)
{
    char dancer[CLIP_ROOM];
    if (!strcmp(word, "dancer")) { if (!name(said, dancer) || (which = dance_changes_dancer(dance, dancer)) < 0) return false; who = &part->of[which]; return true; }
    if (!strcmp(word, "counts")) return take_counts(said);
    if (!strcmp(word, "lives")) return name(said, part->lives) && whole(said, &part->lives_from) && part->lives_from <= part->frames.first;
    if (!strcmp(word, "under")) return name(said, part->under) && whole(said, &part->under_from) && part->under_from <= part->frames.first;
    if (!strcmp(word, "from-before")) return whole(said, &part->from_before) && part->from_before > 0;
    if (!strcmp(word, "into-after")) return whole(said, &part->into_after) && part->into_after > 0;
    if (!strcmp(word, "around")) return whole(said, &part->around) && part->around >= 0;
    if (!strcmp(word, "lids")) return number(said, &part->lids);
    if (!strcmp(word, "words")) return take_words(said);
    if (!strcmp(word, "game")) return moment(said, &part->game_from) && number(said, &part->game_takes) && part->game_takes > 0;
    return who ? of_dancer(word, said, known) : (*known = false);
}
static bool of_all(const char *word, const char **said, bool *known)
{
    struct laid_text *again = &all.again[min(all.again_count, MOST_LAID - 1)], *over = &all.over[min(all.over_count, MOST_LAID - 1)];
    if (!strcmp(word, "before")) return file_name(said, all.before);
    if (!strcmp(word, "words-from")) return file_name(said, all.words) && whole(said, &all.words_from);
    if (!strcmp(word, "vowels")) { while (**said) if (all.vowel_count == MOST_VOWELS || !name(said, all.vowels[all.vowel_count++])) return false; return all.vowel_count > 0; }
    if (!strcmp(word, "corners-left")) return number(said, &all.sings);
    if (!strcmp(word, "smile-by")) return name(said, all.smile[0]) && name(said, all.smile[1]) && name(said, all.smile[2]);
    if (!strcmp(word, "blink-by")) return name(said, all.blink);
    if (!strcmp(word, "made")) return take_made(said);
    if (!strcmp(word, "clip")) return take_clip(said);
    if (!strcmp(word, "part")) return begin_part(said);
    if (!strcmp(word, "again")) return all.again_count++ < MOST_LAID && frames(said, &again->frames) && whole(said, &again->from) && again->from >= 0;
    if (!strcmp(word, "over")) return all.over_count++ < MOST_LAID && frames(said, &over->frames) && whole(said, &over->takes) && over->takes > 0;
    return part ? of_part(word, said, known) : (*known = false);
}

/* ---- One part and the next ---- */

int faces_text_part_at(const struct faces_text *t, int *frame)
{
    int at = 0;
    for (int i = 0; i < t->again_count; i++) if (*frame >= t->again[i].frames.first && *frame <= t->again[i].frames.last) { *frame += t->again[i].from - t->again[i].frames.first; break; }
    for (int p = 1; p < t->part_count; p++) if (*frame >= t->parts[p].frames.first && *frame <= t->parts[p].frames.last) at = p;
    return at;
}

/* A part that comes out of the face before it asks for that one, and one that goes into the next for that. No face may so ask for itself in the end. */
enum { COMES_OUT, GOES_INTO, GOES_OVER };
static bool none_asks_for_itself(char why[REASON_ROOM])
{
    bool known[MOST_PARTS][GOES_OVER] = { 0 };
    int last = -1, asked = 0;
    for (bool more = true; more;) {
        more = false;
        last = -1;
        for (int p = 0; p < all.part_count; p++) for (int way = 0; way < GOES_OVER; way++) {
            if (known[p][way]) continue;
            int frame = way == COMES_OUT ? all.parts[p].frames.first - 1 : all.parts[p].frames.last + 1, from = faces_text_part_at(&all, &frame);
            const struct part_text *other = &all.parts[from];
            bool comes_out = other->from_before && frame < other->frames.first + other->from_before, goes_into = other->into_after && frame > other->frames.last - other->into_after;
            bool goes_over = way == COMES_OUT ? all.parts[p].from_before > 0 : all.parts[p].into_after > 0;
            known[p][way] = !goes_over || ((!comes_out || known[from][COMES_OUT]) && (!goes_into || known[from][GOES_INTO]));
            if (known[p][way]) more = true;
            else { last = p; asked = from; }
        }
    }
    const struct frames *one = &all.parts[min(max(last, 0), asked)].frames, *other = &all.parts[max(last, asked)].frames;
    return last < 0 || refuse(why, "the parts %d-%d and %d-%d each go over into the face of the other; only one of the two can.", one->first, one->last, other->first, other->last);
}

static bool take_line(void *to, char *line, char why[REASON_ROOM])
{
    char word[CLIP_ROOM];
    const char *said = line + strspn(line, " \t");
    bool known = true;
    (void)to;                                                /* there is only one text of faces at a time: all */
    if (!*said || *said == '#' || !name(&said, word)) return true;
    if (!of_all(word, &said, &known)) return known ? refuse(why, "what stands behind \"%s\" is not as it has to be; src/4_join/README.md says how.", word) : refuse(why, "\"%s\" is no word that is known there.", word);
    return !*said || refuse(why, "\"%s\" is too much.", said);
}

static bool take_text(const wchar_t *path, char *why)
{
    char line[LINE], because[REASON_ROOM];
    FILE *file = _wfopen(path, L"r");
    bool right = file || refuse(why, "it cannot be opened.");
    for (int nth = 1; right && fgets(line, sizeof line, file); nth++) {
        if (!strchr(line, '\n') && !feof(file)) { right = refuse(why, "line %d is longer than %d letters.", nth, LINE - 2); break; }
        line[strcspn(line, "\r\n")] = 0;
        right = take_line(NULL, line, because) || refuse(why, "line %d: %s", nth, because);
    }
    if (file) fclose(file);
    return right;
}

const struct faces_text *faces_text_open(const wchar_t *path, const struct dance_text *text, char why[REASON_ROOM])
{
    memset(&all, 0, sizeof all);                             /* too large for a literal, which would go over the stack */
    all.sings = 1;
    dance = text;
    part = NULL;
    who = NULL;
    bool right = text_is_code(path) ? text_code_read(path, FACES_SAY, take_line, NULL, why) : take_text(path, why);
    if (right && !all.part_count) right = refuse(why, "it has no line \"part\".");
    right = right && none_asks_for_itself(why);
    return right ? &all : NULL;
}
