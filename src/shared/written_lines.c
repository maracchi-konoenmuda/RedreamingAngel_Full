/* written_lines.c: the lines of a dance's text that the programs write themselves: what was made in which frames, and where the dance lies as it was before.
 * In:     such a line; or a dance's text that was just written, the frames that were made anew, and the lines that hold for them now
 * Out:    what the line says; the text with these lines. A line about frames that were made anew holds no more: it goes, or is cut to the frames that are left
 * Test:   tests/2_change/test_change_lines.c */
#include "written_lines.h"
#include "bytes.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

enum { WORDS = 4 };
static const char *const WRITTEN[WORDS] = { "changed", "changed-by", "made", "chest-done" };    /* in the order of written_word */
static const char BESIDE = '|';                      /* between two folders: no name of a file can have it */
enum { SUM_ROOM = 8 };                               /* digits of a checksum */

static int which_word(const char *word)              /* WORDS if it is none of them */
{
    int i = 0;
    while (i < WORDS && strcmp(word, WRITTEN[i])) i++;
    return i;
}

/* ---- Read ---- */

/* A checksum, and a folder up to so many letters. */
static bool take_place(const char *said, size_t length, struct lies_at *to)
{
    char sum[SUM_ROOM + 1], folder[4 * FILE_ROOM];
    while (length && said[length - 1] == ' ') length--;
    if (length < SUM_ROOM + 2 || strspn(said, "0123456789abcdef") != SUM_ROOM || said[SUM_ROOM] != ' ' || length - SUM_ROOM - 1 >= sizeof folder) return false;
    strncpy_s(sum, sizeof sum, said, SUM_ROOM);
    strncpy_s(folder, sizeof folder, said + SUM_ROOM + 1, length - SUM_ROOM - 1);
    return sscanf(sum, "%x", &to->checksum) == 1 && MultiByteToWideChar(CP_UTF8, 0, folder, -1, to->folder, FILE_ROOM);
}

bool written_take(struct dance_text *t, const char *word, const char *said, const char **fault)
{
    static const char *const WRONG[WORDS] = {
        "changed is written by change.exe alone: its frames, a checksum, and the folder with the dance before these changes.",
        "changed-by is written by change.exe alone: its frames, and what was changed.",
        "made is written by make.exe alone: its frames, and two checksums, each with a folder: of the dance and of the movement before these frames were made anew.",
        "chest-done is written by clear.exe alone: the frames in which the chest goes along already.",
    };
    static const char *const TOO_MANY = "there are too many such lines; 256 are the most.";
    int which = which_word(word), behind = 0;
    struct frames f;
    *fault = NULL;
    if (which == WORDS) return false;
    if (sscanf(said, "%d-%d%n", &f.first, &f.last, &behind) != 2 || f.first < 0 || f.last < f.first) { *fault = WRONG[which]; return true; }
    said += behind + strspn(said + behind, " ");
    size_t length = strlen(said);
    const char *beside = strchr(said, BESIDE);
    switch (1 << which) {
    case WRITES_CHANGED:
        if (t->changed_count == MOST_CHANGES) *fault = TOO_MANY;
        else if (!take_place(said, length, &t->changed[t->changed_count].dance)) *fault = WRONG[which];
        else t->changed[t->changed_count++].frames = f;
        break;
    case WRITES_MADE:
        if (t->made_count == MOST_CHANGES) *fault = TOO_MANY;
        else if (!beside || !take_place(said, beside - said, &t->made[t->made_count].dance) || !take_place(beside + 2, length - (beside + 2 - said), &t->made[t->made_count].movement)) *fault = WRONG[which];
        else t->made[t->made_count++].frames = f;
        break;
    case WRITES_CHEST_DONE:
        if (t->chest_done_count == MOST_CHANGES) *fault = TOO_MANY;
        else if (length) *fault = WRONG[which];
        else t->chest_done[t->chest_done_count++] = f;
        break;
    default:
        if (!length) *fault = WRONG[which];
    }
    return true;
}

/* ---- Written ---- */

static bool put_words(struct bytes *b, const char *words) { return bytes_put(b, words, strlen(words)); }

/* What is left of a stretch before and behind the frames that were made anew. */
static bool put_rest(struct bytes *b, const char *word, struct frames of, struct frames anew, const char *behind)
{
    const struct frames rest[] = { { of.first, min(of.last, anew.first - 1) }, { anew.last < of.last ? max(of.first, anew.last + 1) : of.last + 1, of.last } };
    bool right = true;
    for (int i = 0; i < _countof(rest) && right; i++) {
        char begins[64];
        sprintf_s(begins, sizeof begins, "%-10s %d-%d", word, rest[i].first, rest[i].last);
        if (rest[i].first <= rest[i].last) right = put_words(b, begins) && put_words(b, behind);
    }
    return right;
}

/* The word of a line, and its frames if it is one of ours; behind them stands the rest of it. */
static int take_line(const char *line, struct frames *of, const char **behind)
{
    char word[TEXT_ROOM];
    int end = 0;
    if (sscanf(line, "%63s", word) < 1) return WORDS;
    int which = which_word(word);
    if (which == WORDS || sscanf(line, "%*s %d-%d%n", &of->first, &of->last, &end) != 2 || !end) return WORDS;
    *behind = line + end;
    return which;
}

bool written_put(const wchar_t *path, struct frames anew, unsigned words, const char *lines, char why[REASON_ROOM])
{
    FILE *file = _wfopen(path, L"rb");
    if (!file) return refuse(why, "%ls cannot be read again.", path);
    struct bytes b = { 0 };
    char line[WRITTEN_LONG], word[TEXT_ROOM];
    bool right = true, put = false;
    while (right && fgets(line, sizeof line, file)) {
        struct frames of;
        const char *behind;
        int which = take_line(line, &of, &behind);
        if (!put && sscanf(line, "%63s", word) == 1 && !strcmp(word, "dancer")) { right = put_words(&b, lines); put = true; }
        if (which < WORDS && (words >> which & 1) && of.first <= anew.last && of.last >= anew.first) right = right && put_rest(&b, WRITTEN[which], of, anew, behind);
        else right = right && put_words(&b, line);
    }
    fclose(file);
    if (!put) right = right && put_words(&b, lines);         /* a record names no dancer */
    right = right || refuse(why, "there is no memory for it.");
    right = right && bytes_keep_text(&b, path, why);
    bytes_free(&b);
    return right;
}

static bool add(char *lines, size_t room, const char *word, struct frames of, const char *behind)
{
    size_t has = strlen(lines);
    return _snprintf_s(lines + has, room - has, _TRUNCATE, "%-10s %d-%d%s%s\n", word, of.first, of.last, *behind ? " " : "", behind) > 0;
}
static void say_place(char to[WRITTEN_LONG], const struct lies_at *s)
{
    char folder[4 * FILE_ROOM];
    WideCharToMultiByte(CP_UTF8, 0, s->folder, -1, folder, sizeof folder, NULL, NULL);
    sprintf_s(to, WRITTEN_LONG, "%08x %s", s->checksum, folder);
}

bool written_changed(char *lines, size_t room, struct frames of, const struct lies_at *dance)
{
    char said[WRITTEN_LONG];
    say_place(said, dance);
    return add(lines, room, WRITTEN[0], of, said);
}
bool written_changed_by(char *lines, size_t room, struct frames of, const char *said) { return add(lines, room, WRITTEN[1], of, said); }
bool written_made(char *lines, size_t room, struct frames of, const struct lies_at *dance, const struct lies_at *movement)
{
    char said[WRITTEN_LONG], other[WRITTEN_LONG];
    say_place(said, dance);
    say_place(other, movement);
    size_t has = strlen(said);
    return _snprintf_s(said + has, sizeof said - has, _TRUNCATE, " %c %s", BESIDE, other) > 0 && add(lines, room, WRITTEN[2], of, said);
}
bool written_chest_done(char *lines, size_t room, struct frames of) { return add(lines, room, WRITTEN[3], of, ""); }

void written_chests_in(const wchar_t *path, int first, int count, bool *done)
{
    FILE *file = _wfopen(path, L"rb");
    char line[WRITTEN_LONG];
    if (file) memset(done, 0, count * sizeof *done);
    while (file && fgets(line, sizeof line, file)) {
        struct frames of;
        const char *behind;
        int which = take_line(line, &of, &behind);
        if (which < WORDS && 1 << which == WRITES_CHEST_DONE) for (int f = max(of.first - first, 0); f < count && f <= of.last - first; f++) done[f] = true;
    }
    if (file) fclose(file);
}
