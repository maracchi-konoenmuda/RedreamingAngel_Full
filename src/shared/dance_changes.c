/* dance_changes.c: reads the lines of a dance's text that ask for a change of the dance.
 * In:     a line "change", or a line "shape" that says how a hand is shaped: its word and what stands behind it, one line after another; once all are read, the moves and the dancers that these lines name
 * Out:    when, who, which part, what and how much of each change, or in plain words what is wrong in a line
 * Test:   tests/2_change/test_change_lines.c
 *
 * What kinds of change there are only src/2_change knows: a new one needs nothing here. */
#include "dance_code.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char CHANGE[] = "change", OWNER_ASKED[] = "owner-asked", SHAPE[] = "shape", FOR_ALL[] = "all";

static const struct { const char *word; unsigned parts; } PARTS_SAID[] = {
    { "body", CHANGES_BODY }, { "hips", 1u << CHANGES_HIPS }, { "chest", 1u << CHANGES_CHEST }, { "head", 1u << CHANGES_HEAD },
    { "left-arm", 1u << CHANGES_LEFT_ARM | 1u << CHANGES_LEFT_HAND }, { "right-arm", 1u << CHANGES_RIGHT_ARM | 1u << CHANGES_RIGHT_HAND },
    { "arms", 1u << CHANGES_LEFT_ARM | 1u << CHANGES_RIGHT_ARM | 1u << CHANGES_LEFT_HAND | 1u << CHANGES_RIGHT_HAND },
    { "left-hand", 1u << CHANGES_LEFT_HAND }, { "right-hand", 1u << CHANGES_RIGHT_HAND }, { "hands", 1u << CHANGES_LEFT_HAND | 1u << CHANGES_RIGHT_HAND },
    { "left-leg", 1u << CHANGES_LEFT_LEG | 1u << CHANGES_LEFT_FOOT }, { "right-leg", 1u << CHANGES_RIGHT_LEG | 1u << CHANGES_RIGHT_FOOT },
    { "legs", 1u << CHANGES_LEFT_LEG | 1u << CHANGES_RIGHT_LEG | 1u << CHANGES_LEFT_FOOT | 1u << CHANGES_RIGHT_FOOT },
    { "left-foot", 1u << CHANGES_LEFT_FOOT }, { "right-foot", 1u << CHANGES_RIGHT_FOOT }, { "feet", 1u << CHANGES_LEFT_FOOT | 1u << CHANGES_RIGHT_FOOT },
};

/* ---- One line after another ---- */

/* What is said of a list that is full. */
static const char *too_many(const char *of, int most)
{
    static char says[64];                                    /* letters: enough for the words below and a number */
    sprintf_s(says, sizeof says, "there are too many %s; %d are the most.", of, most);
    return says;
}

/* shape  fist  fingers 80 90 thumb 20 40 30 40 */
static const char *take_shape(struct dance_text *t, const char *said)
{
    struct shape_text *shape = &t->shapes[t->shape_count];
    int end = 0;
    if (t->shape_count == MOST_SHAPES) return too_many("shapes", MOST_SHAPES);
    if (strlen(said) >= sizeof shape->words) return "this is too long; 255 letters are the most.";
    if (sscanf(said, "%63s %n", shape->name, &end) != 1 || !end || !said[end]) return "shape needs a name, and how the fingers of a hand are bent then, as in: shape fist fingers 80 90 thumb 20 40 30 40";
    for (int i = 0; i < t->shape_count; i++) if (!strcmp(t->shapes[i].name, shape->name)) return "there is a shape of that name already.";
    strcpy_s(shape->words, sizeof shape->words, said + end);
    t->shape_count++;
    return NULL;
}

/* owner-asked 5120-5175 all body the way into the next section */
const char *dance_changes_asked(struct dance_text *t, const char *said, int line, const char *file)
{
    struct asked_text *a = &t->asked[t->asked_count];
    if (t->asked_count == MOST_ASKED_FOR) return too_many("lines owner-asked", MOST_ASKED_FOR);
    if (strlen(said) >= CHANGE_ROOM) return "this is too long; 255 letters are the most.";
    *a = (struct asked_text){ .line = line };
    strncpy_s(a->file, sizeof a->file, file, _TRUNCATE);
    strcpy_s(a->said, CHANGE_ROOM, said);
    for (char *tab = a->said; (tab = strchr(tab, '\t')) != NULL;) *tab = ' ';
    t->asked_count++;
    return NULL;
}

bool dance_changes_take(struct dance_text *t, const char *word, const char *said, int line, const char **fault)
{
    *fault = NULL;
    if (!strcmp(word, SHAPE)) { *fault = take_shape(t, said); return true; }
    if (!strcmp(word, OWNER_ASKED)) { *fault = dance_changes_asked(t, said, line, ""); return true; }
    if (strcmp(word, CHANGE)) return false;
    if (!*said) *fault = "nothing stands after this word.";
    else if (t->change_count == MOST_CHANGES) *fault = too_many("changes", MOST_CHANGES);
    else if (strlen(said) >= CHANGE_ROOM) *fault = "this is too long; 255 letters are the most.";
    else {
        struct change_text *c = &t->changes[t->change_count++];
        *c = (struct change_text){ .line = line };
        strcpy_s(c->said, CHANGE_ROOM, said);
        for (char *tab = c->said; (tab = strchr(tab, '\t')) != NULL;) *tab = ' ';
    }
    return true;
}

/* ---- What a line says, once all that it may name is read ---- */

/* The next word; one in quotes may have blanks. False if there is none, or it is too long. */
static bool next_word(const char **at, char *to, size_t room, bool *quoted)
{
    const char *from = *at + strspn(*at, " ");
    size_t length = 0;
    bool within = false;
    *quoted = *from == '"';
    for (; *from && (within || *from != ' '); from++) {
        if (*from == '"') { within = !within; continue; }
        if (length + 1 >= room) return false;
        to[length++] = *from;
    }
    to[length] = 0;
    *at = from;
    return length && !within;
}

bool dance_changes_beat(const struct dance_text *t, int bar, int beat, int tenth, int *frame)
{
    if (bar < 1 || beat < 1 || beat > t->beats) return false;
    *frame = (int)floor((dance_text_bar(t, bar) + (beat - 1 + tenth / 10.0) * 60 / t->tempo) * FRAMES_A_SECOND + 0.5);
    return true;
}

/* A frame, or a bar and a beat of it: 57.2 is the second beat of bar 57, and 57.2.5 half a beat later. */
static bool moment(const struct dance_text *t, const char *said, int *frame, const char **behind)
{
    int bar, beat, tenth = 0, end = 0;
    char *after;
    if (sscanf(said, "%d.%d%n", &bar, &beat, &end) == 2 && end) {
        if (said[end] == '.' && said[end + 1] >= '0' && said[end + 1] <= '9') { tenth = said[end + 1] - '0'; end += 2; }
        *behind = said + end;
        return dance_changes_beat(t, bar, beat, tenth, frame);
    }
    *frame = (int)strtol(said, &after, 10);
    *behind = after;
    return after != said && *frame >= 0;
}

bool dance_changes_when(const struct dance_text *t, const char **at, struct frames *frames, int *move)
{
    char word[MOVE_ROOM];
    const char *behind;
    bool quoted;
    *move = NO_MOVE;
    if (!next_word(at, word, sizeof word, &quoted)) return false;
    if (quoted) {
        *move = dance_move_called(t, word);
        if (*move != NO_MOVE) *frames = t->moves[*move].frames;
        return *move != NO_MOVE;
    }
    if (!moment(t, word, &frames->first, &behind)) return false;
    frames->last = frames->first;
    return !*behind || (*behind == '-' && moment(t, behind + 1, &frames->last, &behind) && !*behind && frames->last >= frames->first);
}

int dance_changes_dancer(const struct dance_text *t, const char *name)
{
    int i = 0;
    while (i < t->dancer_count && strcmp(t->dancers[i].name, name)) i++;
    return i < t->dancer_count ? i : -1;
}

bool dance_changes_who(const struct dance_text *t, char *word, unsigned *who)
{
    char *rest = NULL;
    *who = 0;
    for (char *name = strtok_s(word, ",", &rest); name; name = strtok_s(NULL, ",", &rest)) {
        int which = dance_changes_dancer(t, name);
        if (!strcmp(name, FOR_ALL)) *who |= (1u << t->dancer_count) - 1;
        else if (which < 0) return false;
        else *who |= 1u << which;
    }
    return *who != 0;
}

bool dance_changes_parts(char *word, unsigned *parts)
{
    char *rest = NULL;
    *parts = 0;
    for (char *name = strtok_s(word, ",", &rest); name; name = strtok_s(NULL, ",", &rest)) {
        int i = 0;
        while (i < _countof(PARTS_SAID) && strcmp(name, PARTS_SAID[i].word)) i++;
        if (i == _countof(PARTS_SAID)) return false;
        *parts |= PARTS_SAID[i].parts;
    }
    return *parts != 0;
}

/* What may stand at the end of every change, whatever its kind. False if the word is none of these. */
static bool take_option(const struct dance_text *t, struct change_text *c, const char *word, const char **at, const char **fault)
{
    char value[32];
    const char *behind = value;
    bool quoted, is_by = !strcmp(word, "by"), comes = !strcmp(word, "comes"), goes = !strcmp(word, "goes"), about = !strcmp(word, "about");
    int end = 0;
    if (!is_by && !comes && !goes && !about) return false;
    if (!next_word(at, value, sizeof value, &quoted)) value[0] = 0;
    if (is_by && (sscanf(value, "%lf%n", &c->by, &end) != 1 || value[end] || !(c->by >= 0 && c->by <= MOST_BY))) *fault = "by needs which share of the change is wanted, from 0 for none over 1 for all to 3, as in: by 0.5";
    if (comes || goes) {
        int *frames = comes ? &c->comes : &c->goes;
        if (sscanf(value, "%d%n", frames, &end) != 1 || value[end] || *frames < 1 || *frames > LONGEST_WAY) *fault = "comes and goes need in how many frames, from 1 to 600, as in: comes 12 goes 20";
    }
    if (about) {
        if (!strcmp(value, "key")) c->about = ABOUT_KEY;
        else if (!strcmp(value, "before")) c->about = ABOUT_BEFORE;
        else if (!moment(t, value, &c->about, &behind) || *behind) *fault = "about needs a frame, key for the key pose of the move, or before for the key pose before it, as in: about 640";
    }
    return true;
}

const char *dance_changes_read(const struct dance_text *t, struct change_text *c)
{
    static const char SAYS[] = "change needs when, who, which part, and what is changed, as in: change 600-660 all body turn 20 up; when is frames, bars and beats as in 57.1-57.3, or a written move in quotes";
    const char *at = c->said, *fault = NULL;
    char word[CHANGE_ROOM];
    bool quoted;
    c->by = 1;
    c->comes = c->goes = NOT_SAID;
    c->about = NOT_SAID;
    if (!dance_changes_when(t, &at, &c->frames, &c->move)) return *c->said == '"' ? "there is no move that is called so." : SAYS;
    if (c->move == NO_MOVE && c->frames.last <= c->frames.first) return "this change is over before it begins.";
    if (!next_word(&at, word, sizeof word, &quoted)) return SAYS;
    if (!dance_changes_who(t, word, &c->who)) return "this change is for somebody who is no dancer; it needs all, or names with a comma between them.";
    if (!next_word(&at, word, sizeof word, &quoted)) return SAYS;
    if (!dance_changes_parts(word, &c->parts)) return "the part has to be body, hips, chest, head, left-arm, right-arm, arms, left-hand, right-hand, hands, left-leg, right-leg, legs, left-foot, right-foot or feet, or some of these with a comma between them.";
    if (!next_word(&at, c->kind, sizeof c->kind, &quoted)) return SAYS;
    for (const char *before = at; next_word(&at, word, sizeof word, &quoted); before = at) {
        if (!quoted && take_option(t, c, word, &at, &fault)) { if (fault) return fault; continue; }
        if (strlen(c->words) + (at - before) >= sizeof c->words) return "this is too long.";
        strncat_s(c->words, sizeof c->words, before, at - before);
    }
    return *(at + strspn(at, " ")) ? SAYS : NULL;
}

static const char *settle_asked(const struct dance_text *t, struct asked_text *a)
{
    static const char SAYS[] = "owner-asked needs when, who, which part, and in a few words what was asked, as in: owner-asked 5120-5175 all body the way into the next section; when, who and part are said as in a change";
    const char *at = a->said;
    char word[CHANGE_ROOM];
    bool quoted;
    int move;
    if (!dance_changes_when(t, &at, &a->frames, &move) || !next_word(&at, word, sizeof word, &quoted) || !dance_changes_who(t, word, &a->who)
        || !next_word(&at, word, sizeof word, &quoted) || !dance_changes_parts(word, &a->parts)) return SAYS;
    at += strspn(at, " ");
    if (!*at) return SAYS;
    return strncpy_s(a->what, sizeof a->what, at, _TRUNCATE) ? "this is too long; 127 letters for what was asked are the most." : NULL;
}

const char *dance_changes_named(const struct change_text *c)
{
    enum { AT_ONCE = 4 };                                    /* that one message may name */
    static __declspec(thread) char names[AT_ONCE][TEXT_ROOM + 32];
    static __declspec(thread) int next;
    char *name = names[next = (next + 1) % AT_ONCE];
    sprintf_s(name, sizeof names[0], c->file[0] ? "line %d of %s" : "line %d", c->line, c->file);
    return name;
}

bool dance_changes_settle(struct dance_text *t, char why[REASON_ROOM])
{
    for (int i = 0; i < t->change_count; i++) {
        struct change_text *c = &t->changes[i];
        const char *fault = c->call ? dance_code_settle(t, c) : dance_changes_read(t, c);
        if (fault) return refuse(why, "%s: %s", dance_changes_named(c), fault);
    }
    for (int i = 0; i < t->asked_count; i++) {
        const struct asked_text *a = &t->asked[i];
        const char *fault = settle_asked(t, &t->asked[i]);
        if (fault) return refuse(why, "line %d%s%s: %s", a->line, a->file[0] ? " of " : "", a->file, fault);
    }
    return true;
}

bool dance_changes_one(const struct dance_text *t, const char *said, struct change_text *c, char why[REASON_ROOM])
{
    *c = (struct change_text){ 0 };
    if (strlen(said) >= CHANGE_ROOM) return refuse(why, "this is too long; 255 letters are the most.");
    strcpy_s(c->said, CHANGE_ROOM, said);
    const char *fault = dance_changes_read(t, c);
    return !fault || refuse(why, "%s", fault);
}
