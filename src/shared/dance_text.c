/* dance_text.c: reads a dance that is a text file, one line after another.
 * In:     a file with lines, each a word and what it says
 * Out:    what they say, or in plain words what is wrong, and in which line
 * Test:   tests/5_play/test_timeline.c
 *         What only the check needs is tested by tests/6_check/test_check.c, and what only carrying over needs by tests/2_carry/test_carry.c.
 *         Here a line is only taken apart; what may be said, dance_fill.c knows. The lines of the moves are taken apart by dance_moves.c, what hangs by dance_hangs.c, the changes by dance_changes.c, those that stand in code by
 *         dance_code.c, and what the programs themselves write by written_lines.c. */
#include "dance_code.h"
#include "dance_read.h"
#include "written_lines.h"
#include <windows.h>
#include <math.h>
#include <setjmp.h>
#include <string.h>

static struct filling *filling;
static int number;                                    /* of the line that is read */
static char *reason;                                  /* what is wrong, once something is */
static jmp_buf given_up;                              /* where reading ends then, from whatever depth */

static const char *const ACCEPTED_WORDS[ACCEPTED_STATES] = { "open", "okayish", "accepted", "way-out-open" };

__declspec(noreturn) static void wrong(const char *what)
{
    refuse(reason, "line %d: %s", number, what);
    longjmp(given_up, 1);
}
static void right_if(const char *fault) { if (fault) wrong(fault); }

/* Exactly so many numbers, and nothing after them. */
static bool numbers(const char *said, double *first, double *second)
{
    int end = 0;
    const int read = second ? sscanf(said, "%lf %lf %n", first, second, &end) : sscanf(said, "%lf %n", first, &end);
    return read == (second ? 2 : 1) && end && !said[end];
}
static double one_number(const char *said)            /* no number at all is one that is refused everywhere */
{
    double is;
    return numbers(said, &is, NULL) ? is : HUGE_VAL;
}

/* ---- What is said once ---- */

static void take_once(int which, const char *said)
{
    if (which == ONCE_STUDIO_FLOOR) {
        double larger, x, z;
        int end = 0;
        if (sscanf(said, "%lf %lf %lf %n", &larger, &x, &z, &end) != 3 || !end || said[end]) larger = 0;    /* which is refused */
        right_if(fill_studio_floor(filling, larger, x, z));
    } else if (which == ONCE_TEMPO || which == ONCE_BEATS || which == ONCE_FIRST_BAR || which == ONCE_BEGINS) {
        const double is = one_number(said);
        right_if(fill_once_number(filling, which, is));
        if (which == ONCE_BEATS && strspn(said, "0123456789 ") != strlen(said)) wrong("beats needs a whole number.");
    } else right_if(fill_once_words(filling, which, said));
}

/* ---- Stretches of it ---- */

static int one_of(const char *word, const char *const *words, int count)    /* count if it is none of them */
{
    int i = 0;
    while (i < count && strcmp(word, words[i])) i++;
    return i;
}

static void take_section(const char *said)
{
    char accepted[16];
    int first, last, name = 0;
    if (sscanf(said, "%d-%d %15s %n", &first, &last, accepted, &name) != 3 || !name || !said[name])
        wrong("section needs its bars, what is accepted, and its name, as in: section 9-16 open Verse 1");
    right_if(fill_section(filling, first, last, one_of(accepted, ACCEPTED_WORDS, ACCEPTED_STATES), said + name));
}

static void take_reading(const char *said)
{
    struct frames frames = { 0 };
    double begins = -1;                               /* which is refused */
    char files[2 * FILE_ROOM] = "";
    const bool right = sscanf(said, "%d-%d %lf %255[^\n]", &frames.first, &frames.last, &begins, files) == 4;
    char *outlines = strrchr(files, ' '), *folder_ends = outlines;    /* the last word; before it stands the folder, which is called like a section and so may have blanks */
    while (folder_ends && folder_ends > files && folder_ends[-1] == ' ') folder_ends--;
    if (folder_ends) *folder_ends = 0;
    right_if(fill_reading(filling, frames, right ? begins : -1, outlines ? files : "", outlines ? outlines + 1 : ""));
}

/* A line that says nothing but some frames. */
static void take_these(const char *said, enum fill_frames which)
{
    struct frames f;
    int end = 0;
    if (sscanf(said, "%d-%d %n", &f.first, &f.last, &end) != 2 || !end || said[end]) f = (struct frames){ -1, -1 };    /* which are refused */
    right_if(fill_frames(filling, which, f));
}
static void take_jumps(const char *said)
{
    struct bars b;
    int end = 0;
    if (sscanf(said, "%d-%d %n", &b.first, &b.last, &end) != 2 || !end || said[end]) b = (struct bars){ 0 };    /* which are refused */
    right_if(fill_crowd_jumps(filling, b));
}
static void take_hold(const char *said) { take_these(said, FILL_HOLDS); }
static void take_better(const char *said) { take_these(said, FILL_BETTER); }
static void take_open_again(const char *said) { take_these(said, FILL_OPEN_AGAIN); }

/* ---- What is said of a dancer: always of the one who was named last ---- */

static const char *const SIDE_WORDS[] = { "left", "right" };
static int her(void) { return filling->text.dancer_count - 1; }

/* The frames with which such a line begins; what stands behind them is given back. Without any, these are refused later on. */
static const char *take_frames(const char *said, struct frames *f)
{
    int end = 0;
    if (sscanf(said, "%d-%d %n", &f->first, &f->last, &end) == 2 && end) return said + end;
    *f = (struct frames){ -1, -1 };
    return "";
}

static void take_lost(const char *said)
{
    struct lost_text l = { .dancer = her() };
    if (*take_frames(said, &l.frames)) l.frames.first = -1;    /* something else stands there: refused */
    right_if(fill_lost(filling, &l));
}

/* One way across the stage, one along it, or both. */
static void take_elsewhere(const char *said)
{
    static const struct { const char *word; double x, z; } WAYS[] = { { "left", 1, 0 }, { "right", -1, 0 }, { "front", 0, 1 }, { "back", 0, -1 } };
    struct elsewhere_text e = { .dancer = her() };
    said = take_frames(said, &e.frames);
    while (*said) {
        char word[16];
        double by;
        int end = 0, way = 0;
        const bool is_way = sscanf(said, "%15s %lf %n", word, &by, &end) == 2 && end && by > 0;
        while (is_way && way < _countof(WAYS) && strcmp(word, WAYS[way].word)) way++;
        if (!is_way || way == _countof(WAYS) || (WAYS[way].x ? e.x : e.z)) { e.frames.first = -1; break; }
        e.x += WAYS[way].x * by;
        e.z += WAYS[way].z * by;
        said += end;
    }
    right_if(fill_elsewhere(filling, &e));
}

static void take_foot(const char *said)
{
    static const char *const FOOT_IS[FOOT_WORDS] = { "stands", "air", "drags", "lifted" };
    struct foot_text f = { .dancer = her() };
    char side[16] = "", is[16] = "";
    int end = 0;
    said = take_frames(said, &f.frames);
    if (sscanf(said, "%15s %15s %n", side, is, &end) != 2) end = 0;
    f.side = one_of(side, SIDE_WORDS, _countof(SIDE_WORDS));
    f.is = (enum foot_is)one_of(is, FOOT_IS, FOOT_WORDS);
    f.high = f.is == FOOT_LIFTED ? one_number(said + end) : end && said[end] ? HUGE_VAL : 0;    /* what stands behind another word is refused */
    right_if(fill_foot(filling, &f));
}

static void take_reach(const char *said)
{
    static const char *const WHAT[REACHES_WORDS] = { "cheek", "hip", "hand" };
    struct reach_text r = { .dancer = her() };
    char side[16] = "", what[16] = "", other[16] = "";
    int end = 0, name = 0;
    said = take_frames(said, &r.frames);
    if (sscanf(said, "%15s %15s %n", side, what, &end) != 2) end = 0;
    r.side = one_of(side, SIDE_WORDS, _countof(SIDE_WORDS));
    r.what = (enum reaches)one_of(what, WHAT, REACHES_WORDS);
    said += end;
    if (r.what == REACHES_HAND) {
        if (sscanf(said, "%15s %n", other, &name) != 1) name = 0;
        r.other_side = one_of(other, SIDE_WORDS, _countof(SIDE_WORDS));
        said += name;                                 /* she may come further down in the file */
    }
    if (strlen(said) >= sizeof r.whose) wrong("this is too long; 63 letters are the most.");
    strcpy_s(r.whose, sizeof r.whose, said);
    right_if(fill_reach(filling, &r));
}

static void take_shoulders(const char *said) { right_if(fill_shoulders(filling, her(), one_number(said))); }
static void take_chest_gives(const char *said) { right_if(fill_chest_gives(filling, her(), one_number(said))); }
static void take_takes_off(const char *said) { right_if(fill_takes_off(filling, her(), said)); }
static void take_clips(const char *said) { right_if(fill_her_clips(filling, her(), OUTFIT_DEFAULT, said)); }
static void take_outfit_clips(const char *said) { right_if(fill_her_clips(filling, her(), OUTFIT_MOONLIT, said)); }
static void take_file(const char *said) { right_if(fill_her_file(filling, her(), HER_FILE, said)); }
static void take_dance(const char *said) { right_if(fill_her_file(filling, her(), HER_DANCE, said)); }
static void take_outfit(const char *said) { right_if(fill_her_file(filling, her(), HER_OUTFIT, said)); }
static void take_outfit_dance(const char *said) { right_if(fill_her_file(filling, her(), HER_OUTFIT_DANCE, said)); }
static void take_further_outfit(const char *said) { right_if(fill_her_file(filling, her(), HER_FURTHER_OUTFIT, said)); }
static void take_outline(const char *said)
{
    const double is = one_number(said);
    right_if(fill_outline(filling, her(), strspn(said, "0123456789 ") == strlen(said) && is >= 1 && is < 1000 ? (int)is : 0));    /* 0 is refused; a thousand is far beyond the most, and an int */
}
static void take_mark(const char *said)
{
    double x, z;
    if (!numbers(said, &x, &z)) x = z = HUGE_VAL;     /* which is refused */
    right_if(fill_mark(filling, her(), x, z));
}

static void take_dancer(const char *said) { right_if(fill_dancer(filling, said)); }

/* ---- One line after another ---- */

/* The words that may stand in it again and again. */
static const struct { const char *word; void (*take)(const char *said); bool of_dancer; } OFTEN[] = {
    { "section", take_section }, { "dancer", take_dancer }, { "reading", take_reading }, { "hold-hands", take_hold }, { "better-than-read", take_better }, { "open-again", take_open_again }, { "crowd-jumps", take_jumps },
    { "lost", take_lost, true }, { "foot", take_foot, true }, { "reach", take_reach, true }, { "shoulders", take_shoulders, true }, { "elsewhere", take_elsewhere, true }, { "chest-gives", take_chest_gives, true },
    { "clips", take_clips, true }, { "outfit-clips", take_outfit_clips, true }, { "mark", take_mark, true }, { "outline", take_outline, true }, { "takes-off", take_takes_off, true },
    { "file", take_file, true }, { "dance", take_dance, true }, { "outfit", take_outfit, true }, { "outfit-dance", take_outfit_dance, true }, { "further-outfit", take_further_outfit, true },
};

bool dance_read_line(char *line, char **word, char **said)
{
    char *end;
    *word = line + strspn(line, " \t");
    end = *word + strcspn(*word, " \t");
    *said = end + strspn(end, " \t");
    if (!**word || **word == '#') return false;
    *end = 0;
    for (size_t last = strlen(*said); last && strchr(" \t", (*said)[last - 1]); last--) (*said)[last - 1] = 0;
    return true;
}

static void take_wish(const char *word, const char *said, const char *file)
{
    struct dance_text *t = &filling->text;
    const char *amiss;
    const int before = t->change_count;
    if (dance_changes_take(t, word, said, number, &amiss)) { if (t->change_count > before) strcpy_s(t->changes[before].file, sizeof t->changes->file, file); }
    else if (!dance_code_take(t, word, said, &amiss)) wrong("only \"change\", \"shape\" and \"code\" may stand in this file.");
    right_if(amiss);
}

static void take_line(char *line, const char *only_wishes)
{
    struct dance_text *t = &filling->text;
    char *word, *said, fault[TEXT_ROOM + 64];
    const char *amiss;
    if (!dance_read_line(line, &word, &said)) return;
    if (only_wishes) { take_wish(word, said, only_wishes); return; }
    if (dance_moves_take(t, word, said, &amiss) || dance_hangs_take(t, word, said, &amiss) || dance_changes_take(t, word, said, number, &amiss) || dance_code_take(t, word, said, &amiss) || written_take(t, word, said, &amiss)) {
        right_if(amiss);
        return;
    }
    int often = 0;
    const int which = one_of(word, ONCE_WORDS, ONCE);
    while (often < _countof(OFTEN) && strcmp(word, OFTEN[often].word)) often++;
    if (which == ONCE && often == _countof(OFTEN)) {
        _snprintf_s(fault, sizeof fault, _TRUNCATE, "there is no word \"%.60s\".", word);
        wrong(fault);
    }
    if (!*said) {
        sprintf_s(fault, sizeof fault, "nothing stands after \"%s\".", word);
        wrong(fault);
    }
    if (which < ONCE) {
        right_if(fill_once(filling, which));
        take_once(which, said);
        return;
    }
    if (OFTEN[often].of_dancer && !t->dancer_count) wrong("a line \"dancer\" with a name has to come before this one.");
    OFTEN[often].take(said);
}

static bool read_lines(FILE *in, const char *only_wishes)
{
    static const char MARK_OF_UTF8[] = "\xEF\xBB\xBF";    /* some editors put it before the first letter */
    char line[LINE_LONG];
    if (setjmp(given_up)) return false;
    for (number = 1; fgets(line, sizeof line, in); number++) {
        const size_t length = strcspn(line, "\r\n");
        if (!line[length] && !feof(in)) wrong("this line is too long.");
        line[length] = 0;
        take_line(number == 1 && !strncmp(line, MARK_OF_UTF8, 3) ? line + 3 : line, only_wishes);
    }
    return true;
}

bool dance_read(struct filling *f, const wchar_t *path, bool only_wishes, char why[REASON_ROOM])
{
    char name[TEXT_ROOM] = "";
    const wchar_t *own = wcsrchr(path, L'\\');
    if (only_wishes && !WideCharToMultiByte(CP_UTF8, 0, own ? own + 1 : path, -1, name, sizeof name, NULL, NULL)) return refuse(why, "its name is too long.");
    filling = f;
    reason = why;
    FILE *in = _wfopen(path, L"r");
    if (!in) return refuse(why, "it cannot be opened.");
    const bool read = read_lines(in, only_wishes ? name : NULL);
    fclose(in);
    return read;
}
