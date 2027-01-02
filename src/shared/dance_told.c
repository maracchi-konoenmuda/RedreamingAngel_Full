/* dance_told.c: takes what a dance in code says of itself into the structure that all programs go by, one thing after another.
 * In:     the library of the dance's folder, which gives them out (dance_told.h)
 * Out:    all that the_dance.c says, and the wishes of its stretches in their order; or in plain words what is wrong, and in which line of which file
 * Test:   tests/shared/test_whole_dance.c
 *
 * What may be said is the same as in a text, and stands in dance_fill.c and those beside it. Here it is only seen that nothing is missing. */
#include "dance_code.h"
#include "dance_folder.h"
#include "dance_read.h"
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

struct reading_code { struct filling *f; const wchar_t *folder; char *why; bool is_wrong; };

static const char NEEDS_A_WORD[] = "words are missing: \"\" or 0 says nothing.", TOO_LONG[] = "this is too long; 63 letters are the most.";

static bool put(char *to, size_t room, const char *said)    /* nothing at all stays empty */
{
    if (said && strlen(said) >= room) return false;
    strcpy_s(to, room, said ? said : "");
    return true;
}
#define PUT(to_, said_) put((to_), sizeof (to_), (said_))

/* A number that has to be whole and to fit; if it does not, one that is refused everywhere. */
static int whole(double is) { return is == floor(is) && fabs(is) < INT_MAX ? (int)is : -1; }

static const char *take_hanging(struct dance_text *t, int her, const struct told *is)
{
    static const char ALL_FIVE[] = "hangs needs back, calmed, air, down and off, each once.", ALL_THREE[] = "sways needs by, comes and goes, each once.";
    enum { FIVE = 31, THREE = 7 };                    /* bits */
    const struct frames of = { is->first, is->last };
    const double *n = is->number;
    if (!is->said || !*is->said) return NEEDS_A_WORD;
    switch (is->word) {
    case TOLD_HANGS: {
        struct hangs_text h = { .dancer = her, .lies = is->which, .back = n[0], .calmed = n[1], .air = n[2], .down = n[3], .off = n[4] };
        return is->given != FIVE ? ALL_FIVE : !PUT(h.settings, is->said) ? TOO_LONG : fill_hangs(t, &h);
    }
    case TOLD_HANGS_TOO: {
        struct hangs_too_text h = { .dancer = her };
        return !PUT(h.bones, is->said) || !PUT(h.like, is->more) || !PUT(h.bodies, is->third) ? TOO_LONG : fill_hangs_too(t, &h);
    }
    case TOLD_TURNS_WITH: {
        struct turns_with_text w = { .dancer = her };
        return !PUT(w.bone, is->said) || !PUT(w.with, is->more) ? TOO_LONG : fill_turns_with(t, &w);
    }
    case TOLD_LIES_ON: return fill_lies_on(t, her, false, is->said);
    case TOLD_LIES_ON_BACK_OF: return fill_lies_on(t, her, true, is->said);
    case TOLD_SWAYS: {
        struct sways_text w = { .dancer = her, .begins = whole(n[0]), .frames = of, .by = n[1], .comes = whole(n[2]), .goes = whole(n[3]) };
        return is->given != THREE ? ALL_THREE : !PUT(w.clip, is->said) ? TOO_LONG : fill_sways(t, &w);
    }
    case TOLD_KEPT_OFF: {
        struct kept_off_text k = { .dancer = her, .from = { n[0], n[1], n[2] }, .to = { n[3], n[4], n[5] }, .from_thick = n[6], .to_thick = n[7] };
        return !PUT(k.settings, is->said) || !PUT(k.bone, is->more) ? TOO_LONG : fill_kept_off(t, &k);
    }
    case TOLD_GOES_TOGETHER: {
        struct goes_together_text g = { .dancer = her, .shares = n[0] };
        return !PUT(g.settings, is->said) ? TOO_LONG : fill_goes_together(t, &g);
    }
    default: return fill_turns_at_most(t, her, is->said, n[0]);
    }
}

static const char *take_of_her(struct filling *f, int her, const struct told *is)
{
    static const struct { enum told_word word; enum her_file file; } FILES[] = {
        { TOLD_FILE, HER_FILE }, { TOLD_DANCE, HER_DANCE }, { TOLD_OUTFIT, HER_OUTFIT }, { TOLD_OUTFIT_DANCE, HER_OUTFIT_DANCE }, { TOLD_FURTHER_OUTFIT, HER_FURTHER_OUTFIT },
    };
    const struct frames of = { is->first, is->last };
    const double *n = is->number;
    switch (is->word) {
    case TOLD_MARK: return fill_mark(f, her, n[0], n[1]);
    case TOLD_OUTLINE: return fill_outline(f, her, whole(n[0]));
    case TOLD_SHOULDERS: return fill_shoulders(f, her, n[0]);
    case TOLD_CHEST_GIVES: return fill_chest_gives(f, her, n[0]);
    case TOLD_LOST: return fill_lost(f, &(struct lost_text){ of, her });
    case TOLD_ELSEWHERE: return fill_elsewhere(f, &(struct elsewhere_text){ of, her, n[0], n[1] });
    case TOLD_FOOT: return fill_foot(f, &(struct foot_text){ of, her, is->side, is->which, n[0] });
    case TOLD_REACH: {
        struct reach_text r = { .frames = of, .dancer = her, .side = is->side, .what = is->which, .other_side = is->other_side };
        return !PUT(r.whose, is->said) ? TOO_LONG : fill_reach(f, &r);
    }
    default: break;
    }
    if (is->word >= TOLD_HANGS && is->word <= TOLD_TURNS_AT_MOST) return take_hanging(&f->text, her, is);
    if (!is->said || !*is->said) return NEEDS_A_WORD;
    if (is->word == TOLD_CLIPS || is->word == TOLD_OUTFIT_CLIPS) return fill_her_clips(f, her, is->word == TOLD_CLIPS ? OUTFIT_DEFAULT : OUTFIT_MOONLIT, is->said);
    if (is->word == TOLD_TAKES_OFF) return fill_takes_off(f, her, is->said);
    for (int i = 0; i < _countof(FILES); i++) if (FILES[i].word == is->word) return fill_her_file(f, her, FILES[i].file, is->said);
    return "this program does not know that word: compile the dance's code anew.";
}

static const char *take_move(struct dance_text *t, const struct told *is)
{
    const char *fault = fill_move(t, (struct frames){ is->first, is->last }, is->which, is->said);
    if (!fault && is->more) fault = *is->more ? fill_move_tells(t, is->more) : NEEDS_A_WORD;
    if (!fault && is->third) fault = fill_move_like(t, is->third);
    if (!fault && is->given) fault = fill_move_held(t, whole(is->number[0]));
    return fault;
}

/* A file beside the code whose lines are no code yet. */
static const char *take_text(const struct reading_code *r, const char *name)
{
    static char says[REASON_ROOM];
    char because[REASON_ROOM];
    wchar_t called[FILE_ROOM], path[MAX_PATH];
    if (!MultiByteToWideChar(CP_UTF8, 0, name, -1, called, FILE_ROOM) || _snwprintf_s(path, MAX_PATH, _TRUNCATE, L"%s\\%s", r->folder, called) < 0) return "the name of this file is too long.";
    if (dance_read(r->f, path, true, because)) return NULL;
    strcpy_s(says, sizeof says, because);
    return says;
}

static const char *name_of_file(const char *path)
{
    const char *name = path + strlen(path);
    while (name > path && !strchr("/\\", name[-1])) name--;
    return name;
}

/* Goes on as a line "owner-asked" does, so that what it may say stands once: who is meant can only be seen when all dancers are said. */
static const char *take_asked(struct dance_text *t, const struct told *is)
{
    char line[CHANGE_ROOM];
    if (!is->who || !*is->who || !is->said || !*is->said || !is->more || !*is->more) return NEEDS_A_WORD;
    if (is->first < 0 || is->last < is->first) return "owner_asked needs the first and the last frame, as in: owner_asked(ALL, BODY, frames(5120, 5175), \"the way into the next section\")";
    if (strlen(is->more) >= sizeof t->asked->what || _snprintf_s(line, sizeof line, _TRUNCATE, "%d-%d \"%s\" %s %s", is->first, is->last, is->who, is->said, is->more) < 0) return "this is too long; 127 letters for what was asked are the most.";
    return dance_changes_asked(t, line, is->line, name_of_file(is->file));
}

static const char *take(const struct reading_code *r, const struct told *is)
{
    static const struct { enum told_word word; enum once once; bool is_number; } SAID_ONCE[] = {
        { TOLD_NAME, ONCE_NAME }, { TOLD_SONG, ONCE_SONG }, { TOLD_VIDEO, ONCE_VIDEO }, { TOLD_STUDIO, ONCE_STUDIO }, { TOLD_STORED_ON, ONCE_STORED_ON }, { TOLD_MOVEMENT, ONCE_MOVEMENT }, { TOLD_STRETCHES, ONCE_STRETCHES },
        { TOLD_CLEAN_COLORS, ONCE_CLEAN_COLORS }, { TOLD_BIG_SCREEN, ONCE_BIG_SCREEN }, { TOLD_HANDS_READ, ONCE_HANDS_READ }, { TOLD_MAPS, ONCE_MAPS }, { TOLD_TEMPO, ONCE_TEMPO, true }, { TOLD_BEATS, ONCE_BEATS, true }, { TOLD_FIRST_BAR, ONCE_FIRST_BAR, true }, { TOLD_BEGINS, ONCE_BEGINS, true },
        { TOLD_STUDIO_FLOOR, ONCE_STUDIO_FLOOR, true },
    };
    struct filling *f = r->f;
    const struct frames of = { is->first, is->last };
    const bool has_words = is->said && *is->said;
    for (int i = 0; i < _countof(SAID_ONCE); i++) {
        if (SAID_ONCE[i].word != is->word) continue;
        const char *fault = !SAID_ONCE[i].is_number && !has_words ? NEEDS_A_WORD : fill_once(f, SAID_ONCE[i].once);
        return fault ? fault : is->word == TOLD_STUDIO_FLOOR ? fill_studio_floor(f, is->number[0], is->number[1], is->number[2]) : SAID_ONCE[i].is_number ? fill_once_number(f, SAID_ONCE[i].once, is->number[0]) : fill_once_words(f, SAID_ONCE[i].once, is->said);
    }
    switch (is->word) {
    case TOLD_HOLD_HANDS: return fill_frames(f, FILL_HOLDS, of);
    case TOLD_BETTER: return fill_frames(f, FILL_BETTER, of);
    case TOLD_OPEN_AGAIN: return fill_frames(f, FILL_OPEN_AGAIN, of);
    case TOLD_CROWD_JUMPS: return fill_crowd_jumps(f, (struct bars){ is->first, is->last });
    case TOLD_READING: return !has_words || !is->more ? NEEDS_A_WORD : fill_reading(f, of, is->number[0], is->said, is->more);
    case TOLD_SECTION: return !has_words ? NEEDS_A_WORD : fill_section(f, is->first, is->last, is->which, is->said);
    case TOLD_MOVE: return !has_words ? NEEDS_A_WORD : take_move(&f->text, is);
    case TOLD_STILL_AS_TEXT: return !has_words ? NEEDS_A_WORD : take_text(r, is->said);
    case TOLD_OWNER_ASKED: return take_asked(&f->text, is);
    default: break;
    }
    if (!is->who || !*is->who) return NEEDS_A_WORD;
    const int her = dance_changes_dancer(&f->text, is->who);
    if (is->word == TOLD_DANCER) return her >= 0 ? "she is one of the dancers already." : strpbrk(is->who, ",") || !strcmp(is->who, "all") ? "one dancer is needed here, and not some." : fill_dancer(f, is->who);
    return her < 0 ? "one dancer is needed here, and dancer(...) with her name has to stand above it." : take_of_her(f, her, is);
}

static void take_told(void *to, const struct told *is)
{
    struct reading_code *r = to;
    if (r->is_wrong) return;                          /* the first fault is told; the rest of the code goes by unheard */
    const char *fault = take(r, is);
    if (!fault) return;
    r->is_wrong = true;
    refuse(r->why, "line %d of %s: %s: %s", is->line, name_of_file(is->file), is->called, fault);
}

bool dance_read_code(struct filling *f, const wchar_t *folder, char why[REASON_ROOM])
{
    struct reading_code r = { .f = f, .folder = folder, .why = why };
    wchar_t master[MAX_PATH], library[MAX_PATH];
    if (_snwprintf_s(master, MAX_PATH, _TRUNCATE, L"%s\\%s", folder, THE_DANCE_FILE) < 0) return refuse(why, "its path is too long.");
    return dance_code_find(master, library, why) && dance_code_whole(&f->text, library, take_told, &r, why) && !r.is_wrong;
}
