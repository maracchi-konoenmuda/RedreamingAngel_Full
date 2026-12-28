/* changed_lines.c: the lines of a dance's text that say which changes are in it, and where the dance before them lies.
 * In:     a dance's text that was just written; the frames that were made anew; the lines that hold now
 * Out:    the text with these lines. A line about frames that were made anew holds no more: it goes, or is cut to the frames that are left
 * Test:   tests/2_change/test_change_lines.c */
#include "changed_lines.h"
#include "bytes.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

static bool put_words(struct bytes *b, const char *words) { return bytes_put(b, words, strlen(words)); }

/* What is left of a stretch before and behind the frames that were made anew. */
static bool put_rest(struct bytes *b, struct frames of, struct frames anew, const char *behind)
{
    const struct frames rest[] = { { of.first, min(of.last, anew.first - 1) }, { max(of.first, anew.last + 1), of.last } };
    bool right = true;
    for (int i = 0; i < _countof(rest) && right; i++) {
        char begins[64];
        sprintf_s(begins, sizeof begins, "changed    %d-%d ", rest[i].first, rest[i].last);
        if (rest[i].first <= rest[i].last) right = put_words(b, begins) && put_words(b, behind);
    }
    return right;
}

bool changed_lines_put(const wchar_t *path, struct frames anew, const char *lines, char why[REASON_ROOM])
{
    FILE *file = _wfopen(path, L"rb");
    if (!file) return refuse(why, "%ls cannot be read again.", path);
    struct bytes b = { 0 };
    char line[4096], word[TEXT_ROOM];
    bool right = true, put = false;
    while (right && fgets(line, sizeof line, file)) {
        struct frames of = { 0 };
        int behind = 0;
        if (sscanf(line, "%63s", word) < 1) word[0] = 0;
        if (!put && !strcmp(word, "dancer")) { right = put_words(&b, lines); put = true; }
        bool is_in = !strcmp(word, "changed"), by = !strcmp(word, "changed-by");
        bool meets = (is_in || by) && sscanf(line, "%*s %d-%d %n", &of.first, &of.last, &behind) == 2 && behind && of.first <= anew.last && of.last >= anew.first;
        if (!meets) right = right && put_words(&b, line);
        else if (is_in) right = right && put_rest(&b, of, anew, line + behind);
    }
    fclose(file);
    right = right || refuse(why, "there is no memory for it.");
    right = right && bytes_keep_text(&b, path, why);
    bytes_free(&b);
    return right;
}
