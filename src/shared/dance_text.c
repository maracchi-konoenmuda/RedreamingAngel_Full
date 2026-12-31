/* dance_text.c: reads a dance's own text file.
 * In:     a file such as the one in dances/, which also explains its words
 * Out:    what it says, or in plain words what is wrong in it
 * Test:   tests/5_play/test_timeline.c
 *         What only the check needs is tested by tests/6_check/test_check.c, and what only carrying over needs by tests/2_carry/test_carry.c.
 *         The moves are read by dance_moves.c, what hangs by dance_hangs.c, the changes by dance_changes.c, and what the programs themselves
 *         write by written_lines.c. */
#include "dance_text.h"
#include "memory.h"
#include "written_lines.h"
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
static const double LARGEST = 10;                     /* times that a studio may be laid out on the stage */
static const double HIGHEST_FOOT = 2, MOST_SHOULDERS = 45, FARTHEST_ELSEWHERE = 1, MOST_CHEST_GIVES = 0.06;    /* m, degrees, m, m; nobody lifts a foot or a shoulder so far, who goes further off dances another dance, and deeper than half of what is soft of a chest an arm would lie on her ribs */

const char *const OUTFIT_NAMES[OUTFITS] = { "default outfit", "Moonlit" };

static struct dance_text text;
static int number;                                    /* of the line that is read */
static char *reason;                                  /* what is wrong, once something is */
static jmp_buf given_up;                              /* where reading ends then, from whatever depth */

/* What a dance has to say once, in the order in which it is asked for if it is missing. From studio on it can be left out. */
enum { NAME, SONG, VIDEO, TEMPO, BEATS, FIRST_BAR, BEGINS, NEEDED, STUDIO = NEEDED, STORED_ON, MOVEMENT, STRETCHES, STUDIO_FLOOR, CLEAN_COLORS, BIG_SCREEN, HANDS_READ, ONCE };
static const char *const ONCE_WORDS[ONCE] = { "name", "song", "video", "tempo", "beats", "first-bar", "begins", "studio", "stored-on", "movement", "stretches", "studio-floor", "clean-colors", "big-screen", "hands-read" };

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

static void take_studio_floor(const char *said)
{
    int end = 0;
    if (sscanf(said, "%lf %lf %lf %n", &text.studio_larger, &text.studio_x, &text.studio_z, &end) != 3 || !end || said[end]
        || !(text.studio_larger > 0 && text.studio_larger <= LARGEST && fabs(text.studio_x) <= FARTHEST_MARK && fabs(text.studio_z) <= FARTHEST_MARK))
        wrong("studio-floor needs how many times as large it lies on our stage, and where its middle is there, x and z in metres, as in: studio-floor 1.1 0.5 2");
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
    case STORED_ON: take_name_of_file(text.stored_on, said); break;
    case MOVEMENT: take_name_of_file(text.movement, said); break;
    case STRETCHES: take_name_of_file(text.stretches, said); break;
    case STUDIO_FLOOR: take_studio_floor(said); break;
    case CLEAN_COLORS: take_name_of_file(text.clean_colors, said); break;
    case BIG_SCREEN: take_name_of_file(text.big_screen, said); break;
    case HANDS_READ: take_name_of_file(text.hands_read, said); break;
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
    char files[2 * FILE_ROOM] = "";
    bool right = sscanf(said, "%d-%d %lf %255[^\n]", &r->frames.first, &r->frames.last, &r->begins, files) == 4 && r->begins >= 0 && r->begins <= LATEST_READING;
    char *outlines = strrchr(files, ' '), *folder_ends = outlines;    /* the last word; before it stands the folder, which is called like a section and so may have blanks */
    while (folder_ends && folder_ends > files && folder_ends[-1] == ' ') folder_ends--;
    if (!right || !outlines || !outlines[1] || folder_ends == files)
        wrong("reading needs its frames, the second of its first picture, its folder and the file with the outlines, as in: reading 600-1199 10 readings/part-2 outlines.npz");
    if (r->frames.first < 0 || r->frames.last < r->frames.first) wrong("this reading ends before it begins.");
    if (text.reading_count && r->frames.first <= r[-1].frames.last) wrong("this reading begins before the one above it ends.");
    take_name_of_file(r->outlines, outlines + 1);
    *folder_ends = 0;
    take_name_of_file(r->folder, files);
    text.reading_count++;
}

static void take_hold(const char *said)
{
    if (text.hold_count == MOST_HOLDS) wrong("they hold hands too often; 16 times are the most.");
    struct frames *f = &text.holds[text.hold_count++];
    int end = 0;
    if (sscanf(said, "%d-%d %n", &f->first, &f->last, &end) != 2 || !end || said[end] || f->first < 0 || f->last < f->first)
        wrong("hold-hands needs its first and its last frame, as in: hold-hands 1200-1290");
}

static void take_jumps(const char *said)
{
    if (text.jump_count == MOST_JUMPS) wrong("the crowd jumps too often; 64 times are the most.");
    struct bars *b = &text.jumps[text.jump_count++];
    int end = 0;
    if (sscanf(said, "%d-%d %n", &b->first, &b->last, &end) != 2 || !end || said[end] || b->first < 1 || b->last < b->first)
        wrong("crowd-jumps needs its first and its last bar, as in: crowd-jumps 29-64");
}

/* A line that says nothing but some frames. */
static void take_these(const char *said, struct frames *these, int *count, const char *needed)
{
    if (*count == MOST_READINGS) wrong("there are too many such lines; 64 are the most.");
    struct frames *f = &these[(*count)++];
    int end = 0;
    if (sscanf(said, "%d-%d %n", &f->first, &f->last, &end) != 2 || !end || said[end] || f->first < 0 || f->last < f->first) wrong(needed);
}
static void take_better(const char *said) { take_these(said, text.better, &text.better_count, "better-than-read needs its first and its last frame, as in: better-than-read 1200-1290"); }
static void take_open_again(const char *said) { take_these(said, text.open_again, &text.open_again_count, "open-again needs its first and its last frame, as in: open-again 1200-1290"); }

/* ---- What was looked up for a dancer, or is wanted otherwise than it was read ---- */

static int one_of(const char *word, const char *const *words, int count)    /* count if it is none of them */
{
    int i = 0;
    while (i < count && strcmp(word, words[i])) i++;
    return i;
}
static const char *const SIDE_WORDS[] = { "left", "right" };

/* The frames with which such a line begins. Gives back what stands behind them. */
static const char *take_frames(const char *said, struct frames *f, const int *count, const char *needed)
{
    int end = 0;
    if (*count == MOST_LOOKED_UP) wrong("there are too many such lines; 256 are the most.");
    if (sscanf(said, "%d-%d %n", &f->first, &f->last, &end) != 2 || !end || f->first < 0 || f->last <= f->first) wrong(needed);
    return said + end;
}

static void take_lost(const char *said)
{
    static const char LOST[] = "lost needs the first and the last frame in which she cannot be seen, as in: lost 1200-1290";
    struct lost_text *l = &text.lost[text.lost_count];
    if (*take_frames(said, &l->frames, &text.lost_count, LOST)) wrong(LOST);
    l->dancer = text.dancer_count - 1;
    text.lost_count++;
}

/* One way across the stage, one along it, or both. */
static void take_elsewhere(const char *said)
{
    static const struct { const char *word; double x, z; } WAYS[] = { { "left", 1, 0 }, { "right", -1, 0 }, { "front", 0, 1 }, { "back", 0, -1 } };
    static const char ELSEWHERE[] = "elsewhere needs its frames, and left, right, front or back with up to 1 m each, as in: elsewhere 2600-2650 right 0.2 back 0.1";
    struct elsewhere_text *e = &text.elsewheres[text.elsewhere_count];
    said = take_frames(said, &e->frames, &text.elsewhere_count, ELSEWHERE);
    do {
        char word[16];
        double by;
        int end = 0, way = 0;
        if (sscanf(said, "%15s %lf %n", word, &by, &end) != 2 || !end || !(by > 0 && by <= FARTHEST_ELSEWHERE)) wrong(ELSEWHERE);
        while (way < _countof(WAYS) && strcmp(word, WAYS[way].word)) way++;
        if (way == _countof(WAYS) || (WAYS[way].x ? e->x : e->z)) wrong(ELSEWHERE);
        e->x += WAYS[way].x * by;
        e->z += WAYS[way].z * by;
        said += end;
    } while (*said);
    e->dancer = text.dancer_count - 1;
    text.elsewhere_count++;
}

static void take_foot(const char *said)
{
    static const char *const FOOT_IS[FOOT_WORDS] = { "stands", "air", "drags", "lifted" };
    static const char FOOT[] = "foot needs its frames, which foot, and stands, air, drags, or lifted and how many metres high, as in: foot 2600-2650 left lifted 0.06";
    struct foot_text *f = &text.feet[text.foot_count];
    char side[16], is[16];
    int end = 0;
    said = take_frames(said, &f->frames, &text.foot_count, FOOT);
    if (sscanf(said, "%15s %15s %n", side, is, &end) != 2 || !end) wrong(FOOT);
    f->side = one_of(side, SIDE_WORDS, _countof(SIDE_WORDS));
    f->is = (enum foot_is)one_of(is, FOOT_IS, FOOT_WORDS);
    if (f->side == _countof(SIDE_WORDS) || f->is == FOOT_WORDS || (f->is != FOOT_LIFTED && said[end])) wrong(FOOT);
    if (f->is == FOOT_LIFTED) f->high = one_number(said + end, 0, HIGHEST_FOOT, FOOT);
    f->dancer = text.dancer_count - 1;
    text.foot_count++;
}

static void take_reach(const char *said)
{
    static const char *const WHAT[REACHES_WORDS] = { "cheek", "hip", "hand" };
    static const char REACH[] = "reach needs its frames, which hand, and cheek, hip, or hand with the side and the name of another dancer, as in: reach 2600-2650 left hand right <her name>";
    struct reach_text *r = &text.reaches[text.reach_count];
    char side[16], what[16], other[16];
    int end = 0, name = 0;
    said = take_frames(said, &r->frames, &text.reach_count, REACH);
    if (sscanf(said, "%15s %15s %n", side, what, &end) != 2 || !end) wrong(REACH);
    r->side = one_of(side, SIDE_WORDS, _countof(SIDE_WORDS));
    r->what = (enum reaches)one_of(what, WHAT, REACHES_WORDS);
    if (r->side == _countof(SIDE_WORDS) || r->what == REACHES_WORDS || (r->what != REACHES_HAND && said[end])) wrong(REACH);
    if (r->what == REACHES_HAND) {
        if (sscanf(said + end, "%15s %n", other, &name) != 1 || !name || !said[end + name]) wrong(REACH);
        r->other_side = one_of(other, SIDE_WORDS, _countof(SIDE_WORDS));
        if (r->other_side == _countof(SIDE_WORDS)) wrong(REACH);
        take_words(r->whose, said + end + name);    /* she may come further down in the file */
    }
    r->dancer = text.dancer_count - 1;
    text.reach_count++;
}

static void take_shoulders(const char *said)
{
    text.dancers[text.dancer_count - 1].shoulders = (float)one_number(said, -MOST_SHOULDERS, MOST_SHOULDERS, "shoulders needs by how many degrees they are to go higher, up to 45.");
}

static void take_chest_gives(const char *said)
{
    static const char NEEDED[] = "chest-gives needs how many metres deep an arm of hers may press into her chest, up to 0.06.";
    if (text.dancers[text.dancer_count - 1].chest_gives > 0) wrong("this dancer has a line \"chest-gives\" already.");
    text.dancers[text.dancer_count - 1].chest_gives = (float)one_number(said, 0, MOST_CHEST_GIVES, NEEDED);
}

static bool find_whose(void)
{
    for (int i = 0; i < text.reach_count; i++) {
        struct reach_text *r = &text.reaches[i];
        if (r->what != REACHES_HAND) continue;
        for (r->other = 0; r->other < text.dancer_count && strcmp(text.dancers[r->other].name, r->whose);) r->other++;
        if (r->other == text.dancer_count || r->other == r->dancer) return refuse(reason, "a hand of %s is to reach one of %s, who is no other dancer.", text.dancers[r->dancer].name, r->whose);
    }
    return true;
}

static const struct { const char *word; void (*take)(const char *said); } OF_DANCER[] = {
    { "lost", take_lost }, { "foot", take_foot }, { "reach", take_reach }, { "shoulders", take_shoulders },
    { "elsewhere", take_elsewhere }, { "chest-gives", take_chest_gives },
};
static int looked_up(const char *word)    /* which of these it is, or as many as there are */
{
    int i = 0;
    while (i < _countof(OF_DANCER) && strcmp(word, OF_DANCER[i].word)) i++;
    return i;
}

static bool marked[MOST_DANCERS];

/* The files of a dancer, and what is said if one is named twice. */
static const struct { const char *word, *twice; size_t place; } HER_FILES[] = {
    { "file", "this dancer has a file already.", offsetof(struct dancer_text, file) },
    { "dance", "this dancer has a dance already.", offsetof(struct dancer_text, dance) },
    { "outfit", "this dancer has an outfit already.", offsetof(struct dancer_text, outfit) },
    { "outfit-dance", "this dancer has a dance for her outfit already.", offsetof(struct dancer_text, outfit_dance) },
    { "further-outfit", "this dancer has a further outfit already.", offsetof(struct dancer_text, further_outfit) },
};
static int file_of_dancer(const char *word)    /* -1 if the word is none of these */
{
    for (int i = 0; i < _countof(HER_FILES); i++) if (!strcmp(word, HER_FILES[i].word)) return i;
    return -1;
}
static int clips_of(const char *word) { return !strcmp(word, "clips") ? OUTFIT_DEFAULT : !strcmp(word, "outfit-clips") ? OUTFIT_MOONLIT : -1; }    /* of which outfit */
static bool is_of_dancer(const char *word) { return clips_of(word) >= 0 || !strcmp(word, "mark") || !strcmp(word, "outline") || !strcmp(word, "takes-off") || file_of_dancer(word) >= 0 || looked_up(word) < _countof(OF_DANCER); }

static void take_dancer(const char *said)
{
    if (text.dancer_count == MOST_DANCERS) wrong("there are too many dancers; 8 are the most.");
    take_words(text.dancers[text.dancer_count++].name, said);
}

static void take_of_dancer(const char *word, const char *said)
{
    if (!text.dancer_count) wrong("a line \"dancer\" with a name has to come before this one.");
    struct dancer_text *d = &text.dancers[text.dancer_count - 1];
    int which = file_of_dancer(word), other = looked_up(word);
    if (other < _countof(OF_DANCER)) { OF_DANCER[other].take(said); return; }
    if (which >= 0) {
        const wchar_t **file = (const wchar_t **)((char *)d + HER_FILES[which].place);
        if (*file) wrong(HER_FILES[which].twice);
        *file = take_file(said);
        return;
    }
    int clips = clips_of(word);
    if (clips >= 0) {
        if (d->clips[clips][0]) wrong(clips ? "this dancer has clips for her outfit already." : "this dancer has clips already.");
        take_name_of_file(d->clips[clips], said);
        return;
    }
    if (!strcmp(word, "takes-off")) {
        if (d->takes_off[0]) wrong("this dancer takes something off already.");
        take_words(d->takes_off, said);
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
    { "section", take_section }, { "dancer", take_dancer }, { "reading", take_reading }, { "hold-hands", take_hold }, { "better-than-read", take_better }, { "open-again", take_open_again },
    { "crowd-jumps", take_jumps },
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
    const char *amiss;
    if (dance_moves_take(&text, word, said, &amiss) || dance_hangs_take(&text, word, said, &amiss) || dance_changes_take(&text, word, said, number, &amiss) || written_take(&text, word, said, &amiss)) {
        if (amiss) wrong(amiss);
        return;
    }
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
                          : !d->outfit && d->outfit_dance ? "outfit"
                          : d->outfit && d->clips[OUTFIT_DEFAULT][0] && !d->clips[OUTFIT_MOONLIT][0] ? "outfit-clips" : d->clips[OUTFIT_MOONLIT][0] && !d->clips[OUTFIT_DEFAULT][0] ? "clips" : NULL;
        if (lacks) return refuse(reason, "%s has no line \"%s\".", d->name, lacks);
    }
    return find_whose() && dance_moves_find_like(&text, reason) && dance_changes_settle(&text, reason);
}

/* The text is read in one place, over and over. What was read moves out of it, so that a program can hold two dances against each other. */
static const wchar_t *same_file(const struct dance_text *t, const wchar_t *file) { return file ? t->files[0] + (file - text.files[0]) : NULL; }
static const struct dance_text *moved_out(void)
{
    struct dance_text *t = room_for(1, sizeof *t);
    *t = text;
    t->song = same_file(t, text.song);
    t->video = same_file(t, text.video);
    for (int i = 0; i < t->dancer_count; i++) for (int k = 0; k < _countof(HER_FILES); k++) {
        const wchar_t **file = (const wchar_t **)((char *)&t->dancers[i] + HER_FILES[k].place);
        *file = same_file(t, *file);
    }
    return t;
}

const struct dance_text *dance_text_open(const wchar_t *path, char why[REASON_ROOM])
{
    bool said_once[ONCE] = { 0 };
    memset(&text, 0, sizeof text);
    memset(marked, 0, sizeof marked);
    reason = why;
    FILE *in = _wfopen(path, L"r");
    if (!in) { refuse(why, "it cannot be opened."); return NULL; }
    bool read = read_lines(in, said_once);
    fclose(in);
    return read && says_enough(said_once) ? moved_out() : NULL;
}

int dance_text_section(const struct dance_text *t, const char *asked)
{
    char *end;
    long nth = strtol(asked, &end, 10);
    if (end != asked && !*end) return nth >= 1 && nth <= t->section_count ? (int)nth - 1 : -1;
    for (int i = 0; i < t->section_count; i++) if (!_stricmp(asked, t->sections[i].name)) return i;
    return -1;
}
