/* dance_text.c: reads a dance's own text file, and counts its bars and beats.
 * In:     a file such as the one in dances/, which also explains its words
 * Out:    what it says, or in plain words what is wrong in it; and which bar, beat and section a moment is in
 * Test:   tests/5_play/test_timeline.c
 *         What only the check needs is tested by tests/6_check/test_check.c. */
#include "dance_text.h"
#include <windows.h>
#include <math.h>
#include <setjmp.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

static const double SLOWEST = 20, FASTEST = 400;      /* beats a minute; no music is beyond */
static const double LATEST_BEGIN = 600;               /* s; no song and no dance waits so long, so the file is wrong */
static const double LATEST_READING = 3600;            /* s; no song is so long */
static const float FARTHEST_MARK = 100;               /* m; far beyond the floor, so the file is wrong */
enum { MOST_BEATS = 32, MOST_BARS = 1000 };           /* in a bar, and in a song of an hour */
enum { MOST_OUTLINES = 64 };                          /* in a picture of a video; far more than dancers */
static const double SAME_FRAME = 1e-4;                /* of a frame; nor is it here */
static const double BEGINS_WITH_IT = 1e-6;            /* of a frame; a bar that begins this little after one begins with it. Less than SAME_BEAT, or the bar before would be counted there */
static const double SAME_BEAT = 1e-6;                 /* of a beat; the clock is not exact to the last digit */

static struct dance_text text;
static int number;                                    /* of the line that is read */
static char *reason;                                  /* what is wrong, once something is */
static jmp_buf given_up;                              /* where reading ends then, from whatever depth */

/* What a dance has to say once, in the order in which it is asked for if it is missing. The last can be left out. */
enum { NAME, SONG, VIDEO, TEMPO, BEATS, FIRST_BAR, BEGINS, NEEDED, STUDIO = NEEDED, ONCE };
static const char *const ONCE_WORDS[ONCE] = { "name", "song", "video", "tempo", "beats", "first-bar", "begins", "studio" };

static const char *const ACCEPTED_WORDS[ACCEPTED_STATES] = { "open", "okayish", "accepted", "way-out-open" };

__declspec(noreturn) static void wrong(const char *what)
{
    refuse(reason, "line %d: %s", number, what);
    longjmp(given_up, 1);
}

static void take_words(char *to, const char *said)
{
    /* Looked at first, as strcpy_s ends the program without a word when there is no room. */
    if (strlen(said) >= TEXT_ROOM) wrong("this is too long; 63 letters are the most.");
    strcpy_s(to, TEXT_ROOM, said);
}

static void take_name_of_file(wchar_t to[FILE_ROOM], const char *said)
{
    if (!MultiByteToWideChar(CP_UTF8, 0, said, -1, to, FILE_ROOM)) wrong("the name of this file is too long.");
}

static const wchar_t *take_file(const char *said)
{
    wchar_t *file = text.files[text.file_count++];
    take_name_of_file(file, said);
    return file;
}

/* Exactly so many numbers, and nothing after them. */
static bool numbers(const char *said, double *first, double *second)
{
    int end = 0;
    int read = second ? sscanf(said, "%lf %lf %n", first, second, &end) : sscanf(said, "%lf %n", first, &end);
    return read == (second ? 2 : 1) && end && !said[end] && isfinite(*first) && (!second || isfinite(*second));
}

static double one_number(const char *said, double least, double most, const char *needed)
{
    double value;
    if (!numbers(said, &value, NULL) || value < least || value > most) wrong(needed);
    return value;
}

static int one_whole_number(const char *said, int least, int most, const char *needed, const char *needed_whole)
{
    int value = (int)one_number(said, least, most, needed);
    if (strspn(said, "0123456789 ") != strlen(said)) wrong(needed_whole);
    return value;
}

static void take_once(int which, const char *said)
{
    switch (which) {
    case NAME: take_words(text.name, said); break;
    case SONG: text.song = take_file(said); break;
    case VIDEO: text.video = take_file(said); break;
    case TEMPO: text.tempo = one_number(said, SLOWEST, FASTEST, "tempo needs the beats a minute, from 20 to 400."); break;
    case FIRST_BAR: text.first_bar = one_number(said, 0, LATEST_BEGIN, "first-bar needs the seconds at which bar 1 begins, from 0 to 600."); break;
    case BEGINS: text.begins = one_number(said, 0, LATEST_BEGIN, "begins needs the seconds at which the dance begins, from 0 to 600."); break;
    case BEATS: text.beats = one_whole_number(said, 1, MOST_BEATS, "beats needs how many a bar has, from 1 to 32.", "beats needs a whole number."); break;
    case STUDIO: take_name_of_file(text.studio, said); break;
    }
}

static void take_section(const char *said)
{
    if (text.section_count == MOST_SECTIONS) wrong("there are too many sections; 64 are the most.");
    struct section *s = &text.sections[text.section_count];
    char accepted[16];
    int name = 0;
    if (sscanf(said, "%d-%d %15s %n", &s->first, &s->last, accepted, &name) != 3 || !name || !said[name])
        wrong("section needs its bars, what is accepted, and its name, as in: section 9-16 open Verse 1");
    int due = text.section_count ? s[-1].last + 1 : 1;
    char needed[128];
    sprintf_s(needed, sizeof needed, "this section has to begin at bar %d, as sections leave no gap.", due);
    if (s->first != due) wrong(needed);
    if (s->last < s->first) wrong("this section ends before it begins.");
    if (s->last > MOST_BARS) wrong("this section ends beyond bar 1000.");
    int state = 0;
    while (state < ACCEPTED_STATES && strcmp(accepted, ACCEPTED_WORDS[state])) state++;
    if (state == ACCEPTED_STATES) wrong("what is accepted has to be open, okayish, accepted or way-out-open.");
    s->accepted = (enum accepted)state;
    take_words(s->name, said + name);
    text.section_count++;
}

/* One reading after another, so that no frame goes by two of them. */
static void take_reading(const char *said)
{
    if (text.reading_count == MOST_READINGS) wrong("there are too many readings; 64 are the most.");
    struct reading_text *r = &text.readings[text.reading_count];
    char folder[FILE_ROOM], outlines[FILE_ROOM];
    int end = 0;
    if (sscanf(said, "%d-%d %lf %127s %127s %n", &r->frames.first, &r->frames.last, &r->begins, folder, outlines, &end) != 5 || !end || said[end]
        || !(r->begins >= 0 && r->begins <= LATEST_READING))
        wrong("reading needs its frames, the second of its first picture, its folder and the file with the outlines, as in: reading 0-779 0 2_readings/intro outlines.npz");
    if (r->frames.first < 0 || r->frames.last < r->frames.first) wrong("this reading ends before it begins.");
    if (text.reading_count && r->frames.first <= r[-1].frames.last) wrong("this reading begins before the one above it ends.");
    take_name_of_file(r->folder, folder);
    take_name_of_file(r->outlines, outlines);
    text.reading_count++;
}

static void take_hold(const char *said)
{
    if (text.hold_count == MOST_HOLDS) wrong("they hold hands too often; 16 times are the most.");
    struct frames *f = &text.holds[text.hold_count++];
    int end = 0;
    if (sscanf(said, "%d-%d %n", &f->first, &f->last, &end) != 2 || !end || said[end] || f->first < 0 || f->last < f->first)
        wrong("hold-hands needs its first and its last frame, as in: hold-hands 2075-2233");
}

static bool marked[MOST_DANCERS];

/* The files of a dancer, and what is said if one is named twice. */
static const struct { const char *word, *twice; size_t place; } HER_FILES[] = {
    { "file", "this dancer has a file already.", offsetof(struct dancer_text, file) },
    { "dance", "this dancer has a dance already.", offsetof(struct dancer_text, dance) },
    { "outfit", "this dancer has an outfit already.", offsetof(struct dancer_text, outfit) },
    { "outfit-dance", "this dancer has a dance for her outfit already.", offsetof(struct dancer_text, outfit_dance) },
};
static int file_of_dancer(const char *word)    /* -1 if the word is none of these */
{
    for (int i = 0; i < _countof(HER_FILES); i++) if (!strcmp(word, HER_FILES[i].word)) return i;
    return -1;
}
static bool is_of_dancer(const char *word) { return !strcmp(word, "mark") || !strcmp(word, "outline") || file_of_dancer(word) >= 0; }

static void take_dancer(const char *said)
{
    if (text.dancer_count == MOST_DANCERS) wrong("there are too many dancers; 8 are the most.");
    take_words(text.dancers[text.dancer_count++].name, said);
}

static void take_of_dancer(const char *word, const char *said)
{
    if (!text.dancer_count) wrong("a line \"dancer\" with a name has to come before this one.");
    struct dancer_text *d = &text.dancers[text.dancer_count - 1];
    int which = file_of_dancer(word);
    if (which >= 0) {
        const wchar_t **file = (const wchar_t **)((char *)d + HER_FILES[which].place);
        if (*file) wrong(HER_FILES[which].twice);
        *file = take_file(said);
        return;
    }
    if (!strcmp(word, "outline")) {
        static const char NEEDED_OUTLINE[] = "outline needs which of the outlines in a reading is hers, from 1 on.";
        if (d->outline) wrong("this dancer has an outline already.");
        d->outline = one_whole_number(said, 1, MOST_OUTLINES, NEEDED_OUTLINE, NEEDED_OUTLINE);
        return;
    }
    double x, z;
    if (!numbers(said, &x, &z) || fabs(x) > FARTHEST_MARK || fabs(z) > FARTHEST_MARK) wrong("mark needs two numbers of metres, none beyond 100.");
    if (marked[text.dancer_count - 1]) wrong("this dancer has a mark already.");
    marked[text.dancer_count - 1] = true;
    d->mark_x = (float)x;
    d->mark_z = (float)z;
}

/* The words that may stand in it again and again. */
static const struct { const char *word; void (*take)(const char *said); } OFTEN[] = {
    { "section", take_section }, { "dancer", take_dancer }, { "reading", take_reading }, { "hold-hands", take_hold },
};

static void take_line(char *line, bool said_once[ONCE])
{
    char *word = line + strspn(line, " \t"), *end = word + strcspn(word, " \t"), *said = end + strspn(end, " \t");
    if (!*word || *word == '#') return;
    *end = 0;
    for (size_t last = strlen(said); last && strchr(" \t", said[last - 1]); last--) said[last - 1] = 0;
    int which = 0, often = 0;
    while (which < ONCE && strcmp(word, ONCE_WORDS[which])) which++;
    while (often < _countof(OFTEN) && strcmp(word, OFTEN[often].word)) often++;
    char fault[TEXT_ROOM + 64];
    if (which == ONCE && often == _countof(OFTEN) && !is_of_dancer(word)) {
        _snprintf_s(fault, sizeof fault, _TRUNCATE, "there is no word \"%.60s\".", word);
        wrong(fault);
    }
    if (!*said) {
        sprintf_s(fault, sizeof fault, "nothing stands after \"%s\".", word);
        wrong(fault);
    }
    if (which < ONCE) {
        sprintf_s(fault, sizeof fault, "\"%s\" stands here a second time.", word);
        if (said_once[which]) wrong(fault);
        said_once[which] = true;
        take_once(which, said);
    } else if (often < _countof(OFTEN)) OFTEN[often].take(said);
    else take_of_dancer(word, said);
}

static bool read_lines(FILE *in, bool said_once[ONCE])
{
    static const char MARK_OF_UTF8[] = "\xEF\xBB\xBF";    /* some editors put it before the first letter */
    char line[512];
    if (setjmp(given_up)) return false;
    for (number = 1; fgets(line, sizeof line, in); number++) {
        size_t length = strcspn(line, "\r\n");
        if (!line[length] && !feof(in)) wrong("this line is too long.");
        line[length] = 0;
        take_line(number == 1 && !strncmp(line, MARK_OF_UTF8, 3) ? line + 3 : line, said_once);
    }
    return true;
}

static bool says_enough(const bool said_once[ONCE])
{
    for (int i = 0; i < NEEDED; i++) if (!said_once[i]) return refuse(reason, "a line \"%s\" is missing.", ONCE_WORDS[i]);
    if (!text.section_count) return refuse(reason, "it names no section.");
    if (!text.dancer_count) return refuse(reason, "it names no dancer.");
    for (int i = 0; i < text.dancer_count; i++) {
        const struct dancer_text *d = &text.dancers[i];
        const char *lacks = !marked[i] ? "mark" : !d->file ? "file" : !d->dance ? "dance" : d->outfit && !d->outfit_dance ? "outfit-dance"
                          : !d->outfit && d->outfit_dance ? "outfit" : NULL;
        if (lacks) return refuse(reason, "%s has no line \"%s\".", d->name, lacks);
    }
    return true;
}

const struct dance_text *dance_text_open(const wchar_t *path, char why[REASON_ROOM])
{
    bool said_once[ONCE] = { 0 };
    reason = why;
    FILE *in = _wfopen(path, L"r");
    if (!in) { refuse(why, "it cannot be opened."); return NULL; }
    bool read = read_lines(in, said_once);
    fclose(in);
    return read && says_enough(said_once) ? &text : NULL;
}

int dance_text_frame_of(double at, double rate) { return (int)floor(at * rate + SAME_FRAME); }
int dance_text_last_frame(double end, double rate) { return (int)ceil(end * rate - SAME_FRAME) - 1; }
int dance_text_frame(double at) { return dance_text_frame_of(at, FRAMES_A_SECOND); }

double dance_text_bar(const struct dance_text *t, int bar) { return t->first_bar + (bar - 1) * t->beats * 60 / t->tempo; }
int dance_text_first_frame(const struct dance_text *t, int bar) { return (int)ceil(dance_text_bar(t, bar) * FRAMES_A_SECOND - BEGINS_WITH_IT); }

struct count dance_text_count(const struct dance_text *t, double at)
{
    struct count c = { .section = -1 };
    double beats = floor((at - t->first_bar) * t->tempo / 60 + SAME_BEAT);
    if (beats < 0 || beats >= (double)t->sections[t->section_count - 1].last * t->beats) return c;
    c.bar = (int)(beats / t->beats) + 1;
    c.beat = (int)fmod(beats, t->beats) + 1;
    for (int i = 0; i < t->section_count; i++) if (c.bar >= t->sections[i].first && c.bar <= t->sections[i].last) c.section = i;
    return c;
}
