/* words.c: writes the text in which somebody writes down what each pose shows, and reads it when it is filled in.
 * In:     the poses; or that text, filled in
 * Out:    the text, with empty lines to be filled in; or the poses with their words, or which line of it is wrong
 * Test:   tests/1_poses/test_poses.c */
#include "words.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

static const char HELD[] = "held", MOVES[] = "moving";

void words_when(const struct dance_text *text, int frame, char *to, size_t room)
{
    const double at = (double)frame / FRAMES_A_SECOND;
    const long long hundredths = llround(at * 100);
    const struct count c = dance_text_count(text, at);
    const int length = sprintf_s(to, room, "%lld:%02lld.%02lld", hundredths / 6000, hundredths / 100 % 60, hundredths % 100);
    if (c.bar) sprintf_s(to + length, room - length, ", bar %d, beat %d", c.bar, c.beat);
}

/* Whoever looks at a small face takes its own left for its own right all too easily, and the reading does not. */
static const double TO_THE_CAMERA = 0.5, FROM_BEHIND = 90;    /* degrees to either side: less would be written as 0, and even a few tell the side; more than that, and there is no face to be seen */
static void write_face(FILE *file, const struct followed *f, const struct pose *p)
{
    const struct sighted *at = &f->at[p->shown - f->of.first];
    const double aside = fabs(at->faces);
    if (!at->is_read || !at->has_face) return;
    if (aside > FROM_BEHIND) fprintf(file, "# by the reading she is seen from behind\n");
    else if (aside < TO_THE_CAMERA) fprintf(file, "# by the reading her face is turned to the camera\n");
    else fprintf(file, "# by the reading her face is turned %.0f degrees to her own %s of the camera\n", aside, at->faces > 0 ? "left" : "right");
}

bool words_write(const wchar_t *path, const struct dance_text *text, const char *section, const struct followed *followed, const struct pose *poses, int count, char *why)
{
    FILE *file = _wfopen(path, L"wb");
    if (!file) return refuse(why, "%ls cannot be written.", path);
    fprintf(file, "# The poses of \"%s\", in the order in which they are danced. The pictures of each are in \"cut <number>.png\".\n"
                  "# Left and right are the dancer's own. Write behind each colon what the pictures show, in one line of at most %d letters:\n"
                  "#   the hands: which way the palm looks, where fingers and thumb point, whether the fingers are spread; gaze: where she looks; means: what the gesture says.\n"
                  "# Where it cannot be told, write that. A line that begins with \"" HIDDEN_WORD "\" has no picture on the page; the program has written it where it takes something for hidden: see whether that is right.\n"
                  "# \"%s\": she holds the pose in these frames; \"%s\": a move goes on for longer than a second, and one frame is shown for each second of it.\n"
                  "# A pose may be taken out, put in, or shown in another frame; its pictures are cut anew.\n", section, WORD_ROOM - 1, HELD, MOVES);
    for (int k = 0; k < count; k++) {
        const struct pose *p = &poses[k];
        const struct followed *f = &followed[p->dancer];
        char when[64];
        words_when(text, p->shown, when, sizeof when);
        fprintf(file, "\npose %d %s %s %d-%d shown %d    # %s\n", p->number, text->dancers[p->dancer].name, p->held ? HELD : MOVES, p->frames.first, p->frames.last, p->shown, when);
        write_face(file, f, p);
        for (int i = 0; i < TOLD; i++) {
            const bool hidden = i == TELLS_LEFT || i == TELLS_RIGHT ? is_hand_hidden(f, p->shown, i == TELLS_LEFT ? LEFT : RIGHT) : is_out_of_sight(f, p->shown);
            fprintf(file, "%s:%s\n", TOLD_WORDS[i], hidden ? " " HIDDEN_WORD : "");
        }
    }
    const bool right = !ferror(file);
    return (!fclose(file) && right) || refuse(why, "%ls cannot be written.", path);
}

/* What stands behind the word "pose". */
static bool take_pose(const struct dance_text *text, const char *said, struct frames of, struct pose *p)
{
    char how[16];
    int length = 0;
    *p = (struct pose){ .dancer = -1 };
    if (sscanf_s(said, "%d %n", &p->number, &length) != 1) return false;
    said += length;
    for (int i = 0; i < text->dancer_count; i++) {           /* a name may have several words */
        const size_t letters = strlen(text->dancers[i].name);
        if (!strncmp(said, text->dancers[i].name, letters) && said[letters] == ' ') { p->dancer = i; said += letters; break; }
    }
    if (p->dancer < 0 || sscanf_s(said, " %15s %d-%d shown %d", how, (unsigned)sizeof how, &p->frames.first, &p->frames.last, &p->shown) != 4) return false;
    p->held = !strcmp(how, HELD);
    return (p->held || !strcmp(how, MOVES)) && p->frames.first >= of.first && p->frames.last <= of.last && p->shown >= p->frames.first && p->shown <= p->frames.last;
}

/* A line such as "left hand: ...". */
static bool take_told(const char *line, struct pose *p)
{
    for (int i = 0; i < TOLD; i++) {
        const size_t letters = strlen(TOLD_WORDS[i]);
        if (strncmp(line, TOLD_WORDS[i], letters) || line[letters] != ':') continue;
        line += letters + 1;
        return !strcpy_s(p->told[i], WORD_ROOM, line + strspn(line, " \t"));
    }
    return false;
}

bool words_read(const wchar_t *path, const struct dance_text *text, struct frames of, struct pose *poses, int *count, char *why)
{
    char line[4 * WORD_ROOM];
    FILE *file = _wfopen(path, L"rb");
    if (!file) return refuse(why, "%ls cannot be opened.", path);
    bool right = true;
    *count = 0;
    for (int number = 1; right && fgets(line, sizeof line, file); number++) {
        const char *from = number == 1 && !strncmp(line, "\xEF\xBB\xBF", 3) ? line + 3 : line;    /* as some editors begin a text */
        size_t length = strlen(line);
        while (length && strchr(" \t\r\n", line[length - 1])) line[--length] = 0;
        if (!*from || *from == '#') continue;
        if (!strncmp(from, "pose ", 5)) {
            if (*count == MOST_POSES) right = refuse(why, "%ls has more than %d poses.", path, MOST_POSES);
            else if (!take_pose(text, from + 5, of, &poses[*count]))
                right = refuse(why, "%ls, line %d: it has to be as in \"pose 3 <dancer> %s 1200-1260 shown 1230\", with frames from %d to %d.", path, number, HELD, of.first, of.last);
            else ++*count;
        } else if (strlen(from) >= WORD_ROOM) right = refuse(why, "%ls, line %d: it is longer than %d letters.", path, number, WORD_ROOM - 1);
        else if (!*count || !take_told(from, &poses[*count - 1])) right = refuse(why, "%ls, line %d: \"%s\" is not understood; what is written of a pose stands in one line behind \"%s:\" and so on.", path, number, from, TOLD_WORDS[0]);
    }
    fclose(file);
    return right && (*count || refuse(why, "%ls has no poses.", path));
}
