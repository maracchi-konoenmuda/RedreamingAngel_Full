/* plan.c: what is read: which frames of the video, which dancers, and who is who in them.
 * In:     the dance's text file, the name of a section, and who-is-who.txt
 * Out:    the frames, and where to look for each dancer
 * Test:   tests/1_read/test_read.c */
#include "plan.h"
#include "mask.h"
#include <stdio.h>
#include <string.h>

static const char WORD_FOR_NOBODY[] = "nobody";

const struct section *plan_section(const struct dance_text *text, const char *name, int around, struct stretch *s, char why[REASON_ROOM])
{
    for (int i = 0; i < text->section_count; i++) {
        if (_stricmp(text->sections[i].name, name)) continue;
        int first = dance_text_frame(dance_text_bar(text, text->sections[i].first)) - around;
        int last = dance_text_last_frame(dance_text_bar(text, text->sections[i].last + 1), FRAMES_A_SECOND) + around;
        s->first = first > 0 ? first : 0;
        s->frames = last - s->first + 1;
        return &text->sections[i];
    }
    refuse(why, "the dance has no section \"%.60s\".", name);
    return NULL;
}

static int dancer_called(const struct dance_text *text, const char *name)    /* dancer_count if there is none */
{
    int i = 0;
    while (i < text->dancer_count && _stricmp(text->dancers[i].name, name)) i++;
    return i;
}

static bool take_line(const char *line, int number, const struct dance_text *text, struct stretch s, struct who_is_who *who, char *why)
{
    double at;
    char name[TEXT_ROOM];
    int end = 0;
    struct named n;
    const char *said = line + strspn(line, " \t\r\n");
    if (!*said || *said == '#') return true;
    if (sscanf(said, "%lf %63[^0-9\t] %f %f %f %f %n", &at, name, &n.at[0][0], &n.at[0][1], &n.at[1][0], &n.at[1][1], &end) != 6 || said[end])
        return refuse(why, "line %d needs a second of the song, a name, and two places in the picture, as in: 36.5 Name 684 588 690 760", number);
    for (size_t last = strlen(name); last && name[last - 1] == ' '; last--) name[last - 1] = 0;
    n.dancer = _stricmp(name, WORD_FOR_NOBODY) ? dancer_called(text, name) : NOBODY;
    if (n.dancer == text->dancer_count) return refuse(why, "line %d: the dance has no dancer \"%s\".", number, name);
    for (int i = 0; i < PLACES_ON_HER; i++)
        if (!(n.at[i][0] >= 0 && n.at[i][0] < PICTURE_WIDE && n.at[i][1] >= 0 && n.at[i][1] < PICTURE_HIGH)) return refuse(why, "line %d: a place lies outside of the picture.", number);
    n.frame = dance_text_frame(at) - s.first;
    if (n.frame < 0 || n.frame >= s.frames) return true;
    if (who->count == MOST_NAMED) return refuse(why, "it names more than %d places.", MOST_NAMED);
    who->lines[who->count++] = n;
    return true;
}

bool plan_who(const wchar_t *path, const struct dance_text *text, struct stretch s, struct who_is_who *who, char why[REASON_ROOM])
{
    char line[512];
    bool right = true, named[MOST_DANCERS] = { 0 };
    FILE *in = _wfopen(path, L"r");
    who->count = 0;
    if (!in) return refuse(why, "it cannot be opened.");
    for (int number = 1; right && fgets(line, sizeof line, in); number++) right = take_line(line, number, text, s, who, why);
    fclose(in);
    if (!right) return false;
    for (int i = 0; i < who->count; i++) if (who->lines[i].dancer != NOBODY) named[who->lines[i].dancer] = true;
    for (int i = 0; i < text->dancer_count; i++)
        if (!named[i])
            return refuse(why, "nobody says who %s is between %.2f and %.2f s. Add a line there: a second, her name, and two places on her in the video's picture.",
                          text->dancers[i].name, (double)s.first / FRAMES_A_SECOND, (double)(s.first + s.frames - 1) / FRAMES_A_SECOND);
    return true;
}
