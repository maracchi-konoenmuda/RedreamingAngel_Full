/* dance_fill.c: puts what a dance says of itself and of its dancers into the structure that all programs go by, and refuses what cannot be.
 * In:     one thing that is said, already taken apart
 * Out:    struct dance_text; or in plain words what is wrong with what was said
 * Test:   tests/shared/test_whole_dance.c
 *         What a text may say of it is tested by tests/5_play/test_timeline.c, tests/6_check/test_check.c and tests/2_carry/test_carry.c. */
#include "dance_fill.h"
#include "memory.h"
#include <windows.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

static const double SLOWEST = 20, FASTEST = 400;      /* beats a minute; no music is beyond */
static const double LATEST_BEGIN = 600;               /* s; no song and no dance waits so long, so it is wrong */
static const double LATEST_READING = 3600;            /* s; no song is so long */
static const double FARTHEST_MARK = 100;              /* m; far beyond the floor, so it is wrong */
enum { MOST_BEATS = 32, MOST_BARS = 1000 };           /* in a bar, and in a song of an hour */
enum { MOST_OUTLINES = 64 };                          /* in a picture of a video; far more than dancers */
static const double LARGEST = 10;                     /* times that a studio may be laid out on the stage */
static const double HIGHEST_FOOT = 2, MOST_SHOULDERS = 45, FARTHEST_ELSEWHERE = 1, MOST_CHEST_GIVES = 0.06;    /* m, degrees, m, m; nobody lifts a foot or a shoulder so far, who goes further off dances another dance, and deeper than half of what is soft of a chest an arm would lie on her ribs */

const char *const OUTFIT_NAMES[OUTFITS] = { "default outfit", "Moonlit" };
const char *const ONCE_WORDS[ONCE] = { "name", "song", "video", "tempo", "beats", "first-bar", "begins", "studio", "stored-on", "movement", "stretches", "studio-floor", "clean-colors", "big-screen", "hands-read", "maps" };

static const char TOO_LONG[] = "this is too long; 63 letters are the most.", FILE_TOO_LONG[] = "the name of this file is too long.", TOO_MANY_LINES[] = "there are too many such lines; 256 are the most.";

static bool within(double is, double least, double most) { return is >= least && is <= most; }    /* false for what is no number, too */
static bool goes_on(struct frames f) { return f.first >= 0 && f.last > f.first; }

static const char *take_words(char to[TEXT_ROOM], const char *said)
{
    if (strlen(said) >= TEXT_ROOM) return TOO_LONG;   /* looked at first, as strcpy_s ends the program without a word when there is no room */
    strcpy_s(to, TEXT_ROOM, said);
    return NULL;
}
static const char *take_name_of_file(wchar_t to[FILE_ROOM], const char *said) { return MultiByteToWideChar(CP_UTF8, 0, said, -1, to, FILE_ROOM) ? NULL : FILE_TOO_LONG; }
static const char *take_file(struct dance_text *t, const wchar_t **to, const char *said)
{
    const char *fault = take_name_of_file(t->files[t->file_count], said);
    if (!fault) *to = t->files[t->file_count++];
    return fault;
}

/* ---- What is said once ---- */

const char *fill_once(struct filling *f, enum once which)
{
    static char says[96];                             /* letters: the longest of the words, and what stands round it */
    sprintf_s(says, sizeof says, "\"%s\" stands here a second time.", ONCE_WORDS[which]);
    if (f->said_once[which]) return says;
    f->said_once[which] = true;
    return NULL;
}

const char *fill_once_words(struct filling *f, enum once which, const char *said)
{
    struct dance_text *t = &f->text;
    switch (which) {
    case ONCE_NAME: return take_words(t->name, said);
    case ONCE_SONG: return take_file(t, &t->song, said);
    case ONCE_VIDEO: return take_file(t, &t->video, said);
    case ONCE_STUDIO: return take_name_of_file(t->studio, said);
    case ONCE_STORED_ON: return take_name_of_file(t->stored_on, said);
    case ONCE_MOVEMENT: return take_name_of_file(t->movement, said);
    case ONCE_STRETCHES: return take_name_of_file(t->stretches, said);
    case ONCE_CLEAN_COLORS: return take_name_of_file(t->clean_colors, said);
    case ONCE_BIG_SCREEN: return take_name_of_file(t->big_screen, said);
    case ONCE_HANDS_READ: return take_name_of_file(t->hands_read, said);
    case ONCE_MAPS: return take_name_of_file(t->maps, said);
    default: return "this is said by numbers.";
    }
}

const char *fill_once_number(struct filling *f, enum once which, double is)
{
    struct dance_text *t = &f->text;
    switch (which) {
    case ONCE_TEMPO: t->tempo = is; return within(is, SLOWEST, FASTEST) ? NULL : "tempo needs the beats a minute, from 20 to 400.";
    case ONCE_FIRST_BAR: t->first_bar = is; return within(is, 0, LATEST_BEGIN) ? NULL : "first-bar needs the seconds at which bar 1 begins, from 0 to 600.";
    case ONCE_BEGINS: t->begins = is; return within(is, 0, LATEST_BEGIN) ? NULL : "begins needs the seconds at which the dance begins, from 0 to 600.";
    case ONCE_BEATS:
        if (!within(is, 1, MOST_BEATS)) return "beats needs how many a bar has, from 1 to 32.";
        t->beats = (int)is;
        return t->beats == is ? NULL : "beats needs a whole number.";
    default: return "this is said by words.";
    }
}

const char *fill_studio_floor(struct filling *f, double larger, double x, double z)
{
    f->text.studio_larger = larger;
    f->text.studio_x = x;
    f->text.studio_z = z;
    return larger > 0 && larger <= LARGEST && fabs(x) <= FARTHEST_MARK && fabs(z) <= FARTHEST_MARK ? NULL
         : "studio-floor needs how many times as large it lies on our stage, and where its middle is there, x and z in metres, as in: studio-floor 1.1 0.5 2";
}

/* ---- Stretches of it ---- */

const char *fill_section(struct filling *f, int first, int last, enum accepted accepted, const char *name)
{
    static char needed[128];
    struct dance_text *t = &f->text;
    if (t->section_count == MOST_SECTIONS) return "there are too many sections; 64 are the most.";
    struct section *s = &t->sections[t->section_count];
    const int due = t->section_count ? s[-1].last + 1 : 1;
    sprintf_s(needed, sizeof needed, "this section has to begin at bar %d, as sections leave no gap.", due);
    if (first != due) return needed;
    if (last < first) return "this section ends before it begins.";
    if (last > MOST_BARS) return "this section ends beyond bar 1000.";
    if (accepted < 0 || accepted >= ACCEPTED_STATES) return "what is accepted has to be open, okayish, accepted or way-out-open.";
    s->first = first;
    s->last = last;
    s->accepted = accepted;
    const char *fault = take_words(s->name, name);
    if (!fault) t->section_count++;
    return fault;
}

/* One reading after another, so that no frame goes by two of them. */
const char *fill_reading(struct filling *f, struct frames frames, double begins, const char *folder, const char *outlines)
{
    struct dance_text *t = &f->text;
    if (t->reading_count == MOST_READINGS) return "there are too many readings; 64 are the most.";
    struct reading_text *r = &t->readings[t->reading_count];
    if (!within(begins, 0, LATEST_READING) || !*folder || !*outlines)
        return "reading needs its frames, the second of its first picture, its folder and the file with the outlines, as in: reading 600-1199 10 readings/part-2 outlines.npz";
    if (frames.first < 0 || frames.last < frames.first) return "this reading ends before it begins.";
    if (t->reading_count && frames.first <= r[-1].frames.last) return "this reading begins before the one above it ends.";
    r->frames = frames;
    r->begins = begins;
    const char *fault = take_name_of_file(r->outlines, outlines);
    if (!fault) fault = take_name_of_file(r->folder, folder);
    if (!fault) t->reading_count++;
    return fault;
}

const char *fill_frames(struct filling *f, enum fill_frames which, struct frames frames)
{
    struct dance_text *t = &f->text;
    static const char *const NEEDED[] = {
        "hold-hands needs its first and its last frame, as in: hold-hands 1200-1290", "better-than-read needs its first and its last frame, as in: better-than-read 1200-1290",
        "open-again needs its first and its last frame, as in: open-again 1200-1290",
    };
    int *const count = which == FILL_HOLDS ? &t->hold_count : which == FILL_BETTER ? &t->better_count : &t->open_again_count;
    struct frames *const these = which == FILL_HOLDS ? t->holds : which == FILL_BETTER ? t->better : t->open_again;
    if (which == FILL_HOLDS && *count == MOST_HOLDS) return "they hold hands too often; 16 times are the most.";
    if (*count == MOST_READINGS) return "there are too many such lines; 64 are the most.";
    if (frames.first < 0 || frames.last < frames.first) return NEEDED[which];
    these[(*count)++] = frames;
    return NULL;
}

const char *fill_crowd_jumps(struct filling *f, struct bars bars)
{
    struct dance_text *t = &f->text;
    if (t->jump_count == MOST_JUMPS) return "the crowd jumps too often; 64 times are the most.";
    if (bars.first < 1 || bars.last < bars.first) return "crowd-jumps needs its first and its last bar, as in: crowd-jumps 29-64";
    t->jumps[t->jump_count++] = bars;
    return NULL;
}

/* ---- A dancer ---- */

/* Her files, and what is said if one is named twice. */
static const struct { const char *twice; size_t place; } FILES_OF_HER[HER_FILES] = {
    { "this dancer has a file already.", offsetof(struct dancer_text, file) },
    { "this dancer has a dance already.", offsetof(struct dancer_text, dance) },
    { "this dancer has an outfit already.", offsetof(struct dancer_text, outfit) },
    { "this dancer has a dance for her outfit already.", offsetof(struct dancer_text, outfit_dance) },
    { "this dancer has a further outfit already.", offsetof(struct dancer_text, further_outfit) },
};
static const wchar_t **file_of_her(struct dancer_text *d, int which) { return (const wchar_t **)((char *)d + FILES_OF_HER[which].place); }

const char *fill_dancer(struct filling *f, const char *name)
{
    if (f->text.dancer_count == MOST_DANCERS) return "there are too many dancers; 8 are the most.";
    const char *fault = take_words(f->text.dancers[f->text.dancer_count].name, name);
    if (!fault) f->text.dancer_count++;
    return fault;
}

const char *fill_her_file(struct filling *f, int her, enum her_file which, const char *file)
{
    const wchar_t **to = file_of_her(&f->text.dancers[her], which);
    return *to ? FILES_OF_HER[which].twice : take_file(&f->text, to, file);
}

const char *fill_her_clips(struct filling *f, int her, enum outfit outfit, const char *file)
{
    wchar_t *to = f->text.dancers[her].clips[outfit];
    return !to[0] ? take_name_of_file(to, file) : outfit ? "this dancer has clips for her outfit already." : "this dancer has clips already.";
}

const char *fill_takes_off(struct filling *f, int her, const char *parts)
{
    struct dancer_text *d = &f->text.dancers[her];
    return d->takes_off[0] ? "this dancer takes something off already." : take_words(d->takes_off, parts);
}

const char *fill_mark(struct filling *f, int her, double x, double z)
{
    if (!within(x, -FARTHEST_MARK, FARTHEST_MARK) || !within(z, -FARTHEST_MARK, FARTHEST_MARK)) return "mark needs two numbers of metres, none beyond 100.";
    if (f->marked[her]) return "this dancer has a mark already.";
    f->marked[her] = true;
    f->text.dancers[her].mark_x = (float)x;
    f->text.dancers[her].mark_z = (float)z;
    return NULL;
}

const char *fill_outline(struct filling *f, int her, int nth)
{
    if (f->text.dancers[her].outline) return "this dancer has an outline already.";
    if (nth < 1 || nth > MOST_OUTLINES) return "outline needs which of the outlines in a reading is hers, from 1 on.";
    f->text.dancers[her].outline = nth;
    return NULL;
}

const char *fill_shoulders(struct filling *f, int her, double degrees)
{
    f->text.dancers[her].shoulders = (float)degrees;
    return within(degrees, -MOST_SHOULDERS, MOST_SHOULDERS) ? NULL : "shoulders needs by how many degrees they are to go higher, up to 45.";
}

const char *fill_chest_gives(struct filling *f, int her, double metres)
{
    if (f->text.dancers[her].chest_gives > 0) return "this dancer has a line \"chest-gives\" already.";
    f->text.dancers[her].chest_gives = (float)metres;
    return within(metres, 0, MOST_CHEST_GIVES) ? NULL : "chest-gives needs how many metres deep an arm of hers may press into her chest, up to 0.06.";
}

/* ---- What was looked up for her ---- */

const char *fill_lost(struct filling *f, const struct lost_text *is)
{
    if (f->text.lost_count == MOST_LOOKED_UP) return TOO_MANY_LINES;
    if (!goes_on(is->frames)) return "lost needs the first and the last frame in which she cannot be seen, as in: lost 1200-1290";
    f->text.lost[f->text.lost_count++] = *is;
    return NULL;
}

const char *fill_elsewhere(struct filling *f, const struct elsewhere_text *is)
{
    if (f->text.elsewhere_count == MOST_LOOKED_UP) return TOO_MANY_LINES;
    if (!goes_on(is->frames) || !within(is->x, -FARTHEST_ELSEWHERE, FARTHEST_ELSEWHERE) || !within(is->z, -FARTHEST_ELSEWHERE, FARTHEST_ELSEWHERE) || (!is->x && !is->z))
        return "elsewhere needs its frames, and left, right, front or back with up to 1 m each, as in: elsewhere 2600-2650 right 0.2 back 0.1";
    struct elsewhere_text *e = &f->text.elsewheres[f->text.elsewhere_count++];    /* one by one: what lies unused between them stays 0, as src/2_wish holds two dances against each other byte by byte */
    e->frames = is->frames;
    e->dancer = is->dancer;
    e->x = is->x;
    e->z = is->z;
    return NULL;
}

const char *fill_foot(struct filling *f, const struct foot_text *is)
{
    if (f->text.foot_count == MOST_LOOKED_UP) return TOO_MANY_LINES;
    if (!goes_on(is->frames) || is->side < 0 || is->side > 1 || is->is < 0 || is->is >= FOOT_WORDS || !within(is->high, 0, HIGHEST_FOOT))
        return "foot needs its frames, which foot, and stands, air, drags, or lifted and how many metres high, as in: foot 2600-2650 left lifted 0.06";
    struct foot_text *foot = &f->text.feet[f->text.foot_count++];    /* one by one, as above */
    foot->frames = is->frames;
    foot->dancer = is->dancer;
    foot->side = is->side;
    foot->is = is->is;
    foot->high = is->high;
    return NULL;
}

const char *fill_reach(struct filling *f, const struct reach_text *is)
{
    if (f->text.reach_count == MOST_LOOKED_UP) return TOO_MANY_LINES;
    if (!goes_on(is->frames) || is->side < 0 || is->side > 1 || is->what < 0 || is->what >= REACHES_WORDS || is->other_side < 0 || is->other_side > 1 || (is->what == REACHES_HAND) != (is->whose[0] != 0))
        return "reach needs its frames, which hand, and cheek, hip, or hand with the side and the name of another dancer, as in: reach 2600-2650 left hand right <her name>";
    f->text.reaches[f->text.reach_count++] = *is;
    return NULL;
}

/* ---- Once all is said ---- */

static bool find_whose(struct dance_text *t, char *why)
{
    for (int i = 0; i < t->reach_count; i++) {
        struct reach_text *r = &t->reaches[i];
        if (r->what != REACHES_HAND) continue;
        for (r->other = 0; r->other < t->dancer_count && strcmp(t->dancers[r->other].name, r->whose);) r->other++;
        if (r->other == t->dancer_count || r->other == r->dancer) return refuse(why, "a hand of %s is to reach one of %s, who is no other dancer.", t->dancers[r->dancer].name, r->whose);
    }
    return true;
}

static bool says_enough(struct filling *f, char *why)
{
    struct dance_text *t = &f->text;
    for (int i = 0; i < ONCE_NEEDED; i++) if (!f->said_once[i]) return refuse(why, "a line \"%s\" is missing.", ONCE_WORDS[i]);
    if (!t->section_count) return refuse(why, "it names no section.");
    if (!t->dancer_count) return refuse(why, "it names no dancer.");
    for (int i = 0; i < t->dancer_count; i++) {
        const struct dancer_text *d = &t->dancers[i];
        const char *lacks = !f->marked[i] ? "mark" : !d->file ? "file" : !d->dance ? "dance" : d->outfit && !d->outfit_dance ? "outfit-dance"
                          : !d->outfit && d->outfit_dance ? "outfit"
                          : d->outfit && d->clips[OUTFIT_DEFAULT][0] && !d->clips[OUTFIT_MOONLIT][0] ? "outfit-clips" : d->clips[OUTFIT_MOONLIT][0] && !d->clips[OUTFIT_DEFAULT][0] ? "clips" : NULL;
        if (lacks) return refuse(why, "%s has no line \"%s\".", d->name, lacks);
    }
    return find_whose(t, why) && dance_moves_find_like(t, why) && dance_changes_settle(t, why);
}

/* It is filled in one place, over and over. What was said moves out of it, so that a program can hold two dances against each other. */
static struct filling filling;
static const wchar_t *same_file(const struct dance_text *t, const wchar_t *file) { return file ? t->files[0] + (file - filling.text.files[0]) : NULL; }

struct filling *fill_begins(void)
{
    memset(&filling, 0, sizeof filling);
    return &filling;
}

const struct dance_text *fill_ends(struct filling *f, char why[REASON_ROOM])
{
    if (!says_enough(f, why)) return NULL;
    struct dance_text *t = room_for(1, sizeof *t);
    *t = f->text;
    t->song = same_file(t, f->text.song);
    t->video = same_file(t, f->text.video);
    for (int i = 0; i < t->dancer_count; i++) for (int k = 0; k < HER_FILES; k++) {
        const wchar_t **file = file_of_her(&t->dancers[i], k);
        *file = same_file(t, *file);
    }
    return t;
}
