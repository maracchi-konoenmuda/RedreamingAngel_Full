/* lists.c: what is not sure in a reading, told and written down: who was hidden or read three ways that do not agree, and who has no name.
 * In:     the readings of all dancers; the people whom SAM 3.1 followed and nobody named
 * Out:    doubts.txt and without-a-name.txt in the folder of the reading, and the same on the screen
 * Test:   tests/1_read/test_read.c */
#include "lists.h"
#include "bytes.h"
#include "doubts.h"
#include <stdio.h>
#include <string.h>

bool tell_strangers(const struct work *work, const struct stranger *strangers, int count, struct stretch stretch, char why[REASON_ROOM])
{
    wchar_t path[PATH_ROOM];
    char line[256];
    struct bytes b = { 0 };
    work_path(work, false, path, L"without-a-name.txt");
    DeleteFileW(path);
    if (!count) return true;
    bool right = true;
    for (int i = 0; right && i < count; i++) {
        const struct stranger *s = &strangers[i];
        sprintf_s(line, sizeof line, "%.3f to %.3f s: somebody without a name, first seen at %.0f, %.0f in the picture. A reflection, or a dancer who was lost?\n",
                  (double)(stretch.first + s->first) / FRAMES_A_SECOND, (double)(stretch.first + s->last) / FRAMES_A_SECOND, s->x, s->y);
        printf("%s", line);
        right = bytes_put(&b, line, strlen(line));
    }
    right = right ? bytes_keep_text(&b, path, why) : refuse(why, "there is no memory for %ls.", path);
    bytes_free(&b);
    return right;
}

static bool put_doubts(struct bytes *b, const struct reading *r, const struct dance_text *text)
{
    bool right = true;
    for (int kind = HIDDEN; right && kind <= APART; kind <<= 1)
        for (int f = 0; right && f < r->head->frames; f++) {
            if (!(r->doubts[f] & kind)) continue;
            int last = f;
            for (int g = f; g < r->head->frames && g <= last + DOUBTS_GAP; g++) if (r->doubts[g] & kind) last = g;
            char line[256];
            double from = (double)(r->head->first + f) / FRAMES_A_SECOND, to = (double)(r->head->first + last) / FRAMES_A_SECOND;
            struct count a = dance_text_count(text, from), z = dance_text_count(text, to);
            sprintf_s(line, sizeof line, "%s, %.3f to %.3f s, bar %d.%d to %d.%d: %s\n", r->head->dancer, from, to, a.bar, a.beat, z.bar, z.beat, doubt_in_words((enum doubt)kind));
            right = bytes_put(b, line, strlen(line));
            f = last;
        }
    return right;
}

bool tell_doubts(const struct work *work, const struct reading *readings, const struct dance_text *text, char why[REASON_ROOM])
{
    static const char NONE[] = "The three ways agree everywhere, and nobody is hidden.\n";
    struct bytes b = { 0 };
    wchar_t path[PATH_ROOM];
    bool right = true;
    for (int i = 0; right && i < text->dancer_count; i++) right = put_doubts(&b, &readings[i], text);
    if (right && !b.size) right = bytes_put(&b, NONE, sizeof NONE - 1);
    if (!right) { bytes_free(&b); return refuse(why, "there is no memory for the list of doubts."); }
    work_path(work, false, path, L"doubts.txt");
    printf("Doubts:\n%.*s", (int)b.size, (const char *)b.all);
    right = bytes_keep_text(&b, path, why);
    bytes_free(&b);
    return right;
}
