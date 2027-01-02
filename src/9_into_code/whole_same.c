/* whole_same.c: whether two dances say the same, in each field of all that a dance says.
 * In:     two dances that are open, such as one from its text and one from its code
 * Out:    each thing in which they differ, by its name in dance_text.h, with both values
 * Test:   tests/shared/test_whole_dance.c
 *
 * Numbers are held against each other bit by bit: -0 is not 0. What a change says of the file and line that it stands in is left out, as that has to differ; and what a change is told goes word by word,
 * numbers by what they are worth, as 0.10 may be 0.1 in a call. A field that somebody adds to dance_text.h and not here is said too. */
#include "whole.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { TOLD_AT_MOST = 20 };                                  /* differences that are told one by one */
enum kind { WHOLE_NUMBER, NUMBER, SMALL_NUMBER, YES_OR_NO, LETTERS_OF, WIDE_LETTERS_OF, A_FILE, LEFT_OUT, WORDED, LINE_ITSELF };    /* A_FILE: one of dance_text.files; WORDED: words and numbers with blanks between; LINE_ITSELF: as it stands there, which counts only between two texts */
static const size_t ALIGNED[] = { 4, 8, 4, 1, 1, 2, 8, 4, 1, 1 };
struct field { const char *name; size_t at, size; enum kind kind; };

#define F(of, field, kind) { #field, offsetof(struct of, field), sizeof ((struct of *)0)->field, kind }
#define FRAMES_OF(of) F(of, frames.first, WHOLE_NUMBER), F(of, frames.last, WHOLE_NUMBER)
#define TEXT_FIELD(field, kind) F(dance_text, field, kind)

static const struct field SECTION[] = { F(section, name, LETTERS_OF), F(section, first, WHOLE_NUMBER), F(section, last, WHOLE_NUMBER), F(section, accepted, WHOLE_NUMBER) },
DANCER[] = { F(dancer_text, name, LETTERS_OF), F(dancer_text, mark_x, SMALL_NUMBER), F(dancer_text, mark_z, SMALL_NUMBER), F(dancer_text, file, A_FILE), F(dancer_text, dance, A_FILE), F(dancer_text, takes_off, LETTERS_OF), F(dancer_text, outfit, A_FILE), F(dancer_text, outfit_dance, A_FILE),
    F(dancer_text, further_outfit, A_FILE), F(dancer_text, outline, WHOLE_NUMBER), F(dancer_text, shoulders, SMALL_NUMBER), F(dancer_text, chest_gives, SMALL_NUMBER), F(dancer_text, clips[0], WIDE_LETTERS_OF), F(dancer_text, clips[1], WIDE_LETTERS_OF) },
READING[] = { FRAMES_OF(reading_text), F(reading_text, begins, NUMBER), F(reading_text, folder, WIDE_LETTERS_OF), F(reading_text, outlines, WIDE_LETTERS_OF) },
FRAMES[] = { F(frames, first, WHOLE_NUMBER), F(frames, last, WHOLE_NUMBER) },
BARS[] = { F(bars, first, WHOLE_NUMBER), F(bars, last, WHOLE_NUMBER) },
LOST[] = { FRAMES_OF(lost_text), F(lost_text, dancer, WHOLE_NUMBER) },
FOOT[] = { FRAMES_OF(foot_text), F(foot_text, dancer, WHOLE_NUMBER), F(foot_text, side, WHOLE_NUMBER), F(foot_text, is, WHOLE_NUMBER), F(foot_text, high, NUMBER) },
REACH[] = { FRAMES_OF(reach_text), F(reach_text, dancer, WHOLE_NUMBER), F(reach_text, side, WHOLE_NUMBER), F(reach_text, what, WHOLE_NUMBER), F(reach_text, other_side, WHOLE_NUMBER), F(reach_text, other, WHOLE_NUMBER), F(reach_text, whose, LETTERS_OF) },
ELSEWHERE[] = { FRAMES_OF(elsewhere_text), F(elsewhere_text, dancer, WHOLE_NUMBER), F(elsewhere_text, x, NUMBER), F(elsewhere_text, z, NUMBER) },
HANGS[] = { F(hangs_text, dancer, WHOLE_NUMBER), F(hangs_text, settings, LETTERS_OF), F(hangs_text, lies, WHOLE_NUMBER), F(hangs_text, back, NUMBER), F(hangs_text, calmed, NUMBER), F(hangs_text, air, NUMBER), F(hangs_text, down, NUMBER), F(hangs_text, off, NUMBER) },
HANGS_TOO[] = { F(hangs_too_text, dancer, WHOLE_NUMBER), F(hangs_too_text, bones, LETTERS_OF), F(hangs_too_text, like, LETTERS_OF), F(hangs_too_text, bodies, LETTERS_OF) },
TURNS_WITH[] = { F(turns_with_text, dancer, WHOLE_NUMBER), F(turns_with_text, bone, LETTERS_OF), F(turns_with_text, with, LETTERS_OF) },
LIES_ON[] = { F(lies_on_text, dancer, WHOLE_NUMBER), F(lies_on_text, only_behind, YES_OR_NO), F(lies_on_text, bones, LETTERS_OF) },
SWAYS[] = { F(sways_text, dancer, WHOLE_NUMBER), F(sways_text, clip, LETTERS_OF), F(sways_text, begins, WHOLE_NUMBER), FRAMES_OF(sways_text), F(sways_text, by, NUMBER), F(sways_text, comes, WHOLE_NUMBER), F(sways_text, goes, WHOLE_NUMBER) },
KEPT_OFF[] = { F(kept_off_text, dancer, WHOLE_NUMBER), F(kept_off_text, settings, LETTERS_OF), F(kept_off_text, bone, LETTERS_OF), F(kept_off_text, from[0], NUMBER), F(kept_off_text, from[1], NUMBER), F(kept_off_text, from[2], NUMBER), F(kept_off_text, to[0], NUMBER), F(kept_off_text, to[1], NUMBER),
    F(kept_off_text, to[2], NUMBER), F(kept_off_text, from_thick, NUMBER), F(kept_off_text, to_thick, NUMBER) },
GOES_TOGETHER[] = { F(goes_together_text, dancer, WHOLE_NUMBER), F(goes_together_text, settings, LETTERS_OF), F(goes_together_text, shares, NUMBER) },
TURNS_AT_MOST[] = { F(turns_at_most_text, dancer, WHOLE_NUMBER), F(turns_at_most_text, bones, LETTERS_OF), F(turns_at_most_text, most, NUMBER) },
MOVE[] = { FRAMES_OF(move_text), F(move_text, lead, WHOLE_NUMBER), F(move_text, held, WHOLE_NUMBER), F(move_text, name, LETTERS_OF), F(move_text, tells, LETTERS_OF), F(move_text, like_what, LETTERS_OF), F(move_text, like, WHOLE_NUMBER) },
CHANGE[] = { F(change_text, line, LEFT_OUT), F(change_text, file, LEFT_OUT), F(change_text, call, LEFT_OUT), FRAMES_OF(change_text), F(change_text, move, WHOLE_NUMBER), F(change_text, who, WHOLE_NUMBER), F(change_text, parts, WHOLE_NUMBER), F(change_text, kind, LETTERS_OF), F(change_text, words, WORDED),
    F(change_text, by, NUMBER), F(change_text, comes, WHOLE_NUMBER), F(change_text, goes, WHOLE_NUMBER), F(change_text, about, WHOLE_NUMBER), F(change_text, said, LINE_ITSELF) },
SHAPE[] = { F(shape_text, name, LETTERS_OF), F(shape_text, words, WORDED) },
ASKED[] = { F(asked_text, line, LEFT_OUT), F(asked_text, file, LEFT_OUT), FRAMES_OF(asked_text), F(asked_text, who, WHOLE_NUMBER), F(asked_text, parts, WHOLE_NUMBER), F(asked_text, what, LETTERS_OF), F(asked_text, said, LEFT_OUT) },
CHANGED[] = { FRAMES_OF(changed_text), F(changed_text, dance.checksum, WHOLE_NUMBER), F(changed_text, dance.folder, WIDE_LETTERS_OF) },
MADE[] = { FRAMES_OF(made_anew_text), F(made_anew_text, dance.checksum, WHOLE_NUMBER), F(made_anew_text, dance.folder, WIDE_LETTERS_OF), F(made_anew_text, movement.checksum, WHOLE_NUMBER), F(made_anew_text, movement.folder, WIDE_LETTERS_OF) },
FILE_NAME[] = { { "", 0, FILE_ROOM * sizeof(wchar_t), WIDE_LETTERS_OF } };

/* All members of struct dance_text in their order: single ones, and rows with how many of them count. */
struct member { const char *name; size_t at, size, count_at, each; const struct field *fields; int field_count; struct field single; };
#define ONE(field, kind) { #field, offsetof(struct dance_text, field), sizeof ((struct dance_text *)0)->field, 0, 0, NULL, 0, TEXT_FIELD(field, kind) }
#define ROW(field, count, fields_) { #field, offsetof(struct dance_text, field), sizeof ((struct dance_text *)0)->field, offsetof(struct dance_text, count), sizeof ((struct dance_text *)0)->field[0], fields_, sizeof fields_ / sizeof *fields_, { 0 } }
static const struct member MEMBERS[] = {
    ONE(name, LETTERS_OF), ONE(tempo, NUMBER), ONE(first_bar, NUMBER), ONE(begins, NUMBER), ONE(beats, WHOLE_NUMBER), ONE(section_count, WHOLE_NUMBER), ONE(dancer_count, WHOLE_NUMBER), ONE(file_count, WHOLE_NUMBER), ONE(reading_count, WHOLE_NUMBER), ONE(hold_count, WHOLE_NUMBER),
    ROW(sections, section_count, SECTION), ROW(dancers, dancer_count, DANCER), ONE(song, A_FILE), ONE(video, A_FILE), ROW(files, file_count, FILE_NAME), ONE(studio, WIDE_LETTERS_OF), ROW(readings, reading_count, READING), ROW(holds, hold_count, FRAMES),
    ONE(stored_on, WIDE_LETTERS_OF), ONE(movement, WIDE_LETTERS_OF), ONE(stretches, WIDE_LETTERS_OF), ONE(hands_read, WIDE_LETTERS_OF), ONE(maps, WIDE_LETTERS_OF), ONE(clean_colors, WIDE_LETTERS_OF), ONE(big_screen, WIDE_LETTERS_OF), ONE(jump_count, WHOLE_NUMBER), ROW(jumps, jump_count, BARS), ONE(studio_larger, NUMBER), ONE(studio_x, NUMBER), ONE(studio_z, NUMBER),
    ONE(lost_count, WHOLE_NUMBER), ONE(foot_count, WHOLE_NUMBER), ONE(reach_count, WHOLE_NUMBER), ONE(elsewhere_count, WHOLE_NUMBER), ROW(lost, lost_count, LOST), ROW(feet, foot_count, FOOT), ROW(reaches, reach_count, REACH), ROW(elsewheres, elsewhere_count, ELSEWHERE),
    ONE(hangs_count, WHOLE_NUMBER), ONE(hangs_too_count, WHOLE_NUMBER), ONE(turns_with_count, WHOLE_NUMBER), ONE(lies_on_count, WHOLE_NUMBER), ONE(sways_count, WHOLE_NUMBER), ONE(kept_off_count, WHOLE_NUMBER), ONE(goes_together_count, WHOLE_NUMBER), ONE(turns_at_most_count, WHOLE_NUMBER),
    ROW(hangs, hangs_count, HANGS), ROW(hangs_too, hangs_too_count, HANGS_TOO), ROW(turns_with, turns_with_count, TURNS_WITH), ROW(lies_on, lies_on_count, LIES_ON), ROW(sways, sways_count, SWAYS), ROW(kept_off, kept_off_count, KEPT_OFF), ROW(goes_together, goes_together_count, GOES_TOGETHER),
    ROW(turns_at_most, turns_at_most_count, TURNS_AT_MOST), ONE(move_count, WHOLE_NUMBER), ROW(moves, move_count, MOVE), ONE(change_count, WHOLE_NUMBER), ROW(changes, change_count, CHANGE), ONE(shape_count, WHOLE_NUMBER), ROW(shapes, shape_count, SHAPE), ONE(asked_count, WHOLE_NUMBER), ROW(asked, asked_count, ASKED),
    ONE(open_again_count, WHOLE_NUMBER), ROW(open_again, open_again_count, FRAMES), ONE(better_count, WHOLE_NUMBER), ROW(better, better_count, FRAMES), ONE(changed_count, WHOLE_NUMBER), ONE(made_count, WHOLE_NUMBER), ONE(chest_done_count, WHOLE_NUMBER),
    ROW(changed, changed_count, CHANGED), ROW(made, made_count, MADE), ROW(chest_done, chest_done_count, FRAMES),
};

/* ---- One value ---- */

static int file_of(const struct dance_text *t, const wchar_t *file) { return file ? (int)((file - t->files[0]) / FILE_ROOM) : -1; }

static void say_value(const struct dance_text *t, const void *is, enum kind kind)
{
    switch (kind) {
    case WHOLE_NUMBER: printf("%d", *(const int *)is); break;
    case NUMBER: printf("%.17g", *(const double *)is); break;
    case SMALL_NUMBER: printf("%.9g", *(const float *)is); break;
    case YES_OR_NO: printf("%s", *(const bool *)is ? "yes" : "no"); break;
    case WIDE_LETTERS_OF: printf("\"%ls\"", (const wchar_t *)is); break;
    case A_FILE: { const int nth = file_of(t, *(const wchar_t *const *)is); if (nth < 0) printf("none"); else printf("file %d", nth); break; }
    default: printf("\"%s\"", (const char *)is);
    }
}

static const char *next_word(const char *at, char word[CHANGE_ROOM])    /* empty behind the last */
{
    size_t length = strcspn(at += strspn(at, " "), " ");
    strncpy_s(word, CHANGE_ROOM, at, length);
    return at + length;
}
/* A turn without an axis goes about up, whether that is said or not. */
static bool worded_same(const char *p, const char *q)
{
    for (int nth = 0;; nth++) {
        char one[CHANGE_ROOM], other[CHANGE_ROOM], *one_end, *other_end;
        p = next_word(p, one);
        q = next_word(q, other);
        if (!*one && !*other) return true;
        if (nth == 1 && ((!*one && !strcmp(other, "up")) || (!*other && !strcmp(one, "up")))) continue;
        const double is = strtod(one, &one_end), other_is = strtod(other, &other_end);
        if (*one && *other && !*one_end && !*other_end ? is != other_is : strcmp(one, other) != 0) return false;
    }
}

static bool are_same(const struct dance_text *a, const struct dance_text *b, const void *one, const void *other, const struct field *f, bool worded_otherwise)
{
    switch (f->kind) {
    case LEFT_OUT: return true;
    case WORDED: return worded_same(one, other);
    case LINE_ITSELF: return worded_otherwise || !strcmp(one, other);
    case LETTERS_OF: return !strcmp(one, other);
    case WIDE_LETTERS_OF: return !wcscmp(one, other);
    case A_FILE: return file_of(a, *(const wchar_t *const *)one) == file_of(b, *(const wchar_t *const *)other);    /* what it is called is seen among the files */
    default: return !memcmp(one, other, f->size);
    }
}

static int told;
static void tell(const struct dance_text *a, const struct dance_text *b, const char *member, int nth, const struct field *f, const void *one, const void *other)
{
    if (told++ >= TOLD_AT_MOST) return;
    printf("%s", member);
    if (nth >= 0) printf("[%d]%s%s", nth, f->name[0] ? "." : "", f->name);
    printf(": ");
    say_value(a, one, f->kind);
    printf(" and ");
    say_value(b, other, f->kind);
    printf("\n");
}

/* ---- Whether nothing was forgotten here ---- */

/* The first place that no field covers, though more is free there than the next one needs to lie as it has to; 0 if there is none. */
static size_t uncovered(const struct field *fields, int count, size_t size)
{
    size_t covered = 0, widest = 1;
    for (int i = 0; i < count; i++) {
        const size_t to = ALIGNED[fields[i].kind == LEFT_OUT && fields[i].size != sizeof(int) ? LETTERS_OF : fields[i].kind], needs = (covered + to - 1) / to * to;
        if (fields[i].at != needs) return covered + 1;
        covered = fields[i].at + fields[i].size;
        widest = widest > to ? widest : to;
    }
    return (covered + widest - 1) / widest * widest == size ? 0 : covered + 1;
}
static void tell_uncovered(void)
{
    size_t covered = 0;
    for (int i = 0; i < _countof(MEMBERS); i++) {
        const struct member *m = &MEMBERS[i];
        const size_t least = 8;                              /* bytes; nothing in it has to lie wider */
        if (m->at < covered || m->at - covered >= least || (m->single.kind == WHOLE_NUMBER && !m->fields && m->at != (covered + 3) / 4 * 4)) { printf("before %s there is something in struct dance_text that whole_same.c does not know\n", m->name); told++; }
        if (m->fields && uncovered(m->fields, m->field_count, m->each)) { printf("%s has something that whole_same.c does not know, from byte %zu on\n", m->name, uncovered(m->fields, m->field_count, m->each) - 1); told++; }
        covered = m->at + m->size;
    }
    if (sizeof(struct dance_text) - covered >= 8) { printf("at its end struct dance_text has something that whole_same.c does not know\n"); told++; }
}

static bool stands_as_call(const struct change_text *c)
{
    const size_t length = strlen(c->file);
    return length > 2 && !strcmp(c->file + length - 2, ".c");
}

int whole_differs(const struct dance_text *a, const struct dance_text *b)
{
    told = 0;
    tell_uncovered();
    for (int i = 0; i < _countof(MEMBERS); i++) {
        const struct member *m = &MEMBERS[i];
        const char *one = (const char *)a + m->at, *other = (const char *)b + m->at;
        if (!m->fields) {
            if (!are_same(a, b, one, other, &m->single, false)) tell(a, b, m->name, -1, &m->single, one, other);
            continue;
        }
        const int in_a = *(const int *)((const char *)a + m->count_at), in_b = *(const int *)((const char *)b + m->count_at);
        for (int nth = 0; nth < in_a && nth < in_b; nth++, one += m->each, other += m->each) {
            const bool otherwise = m->fields == CHANGE && (stands_as_call((const struct change_text *)one) || stands_as_call((const struct change_text *)other));
            for (int k = 0; k < m->field_count; k++) {
                const struct field *f = &m->fields[k];
                if (!are_same(a, b, one + f->at, other + f->at, f, otherwise)) tell(a, b, m->name, nth, f, one + f->at, other + f->at);
            }
        }
    }
    return told;
}
