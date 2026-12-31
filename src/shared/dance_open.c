/* dance_open.c: opens a dance, whichever way it was named.
 * In:     the folder with its code, or the_dance.c in it; the record beside a made dance; or a text file that says the same
 * Out:    all that it says, in the one structure that every program goes by; or in plain words what is wrong, and where
 * Test:   tests/shared/test_whole_dance.c */
#include "dance_code.h"
#include "dance_folder.h"
#include "dance_read.h"
#include "dance_record.h"
#include <string.h>

/* Some more wishes, one to a line, behind all that the dance has. */
static bool take_more(struct filling *f, const char *more, char *why)
{
    char line[LINE_LONG], *word, *said;
    const char *fault;
    for (int number = 1; *more; number++) {
        const size_t length = strcspn(more, "\n");
        const int before = f->text.change_count;
        if (length >= sizeof line) return refuse(why, "one of the lines that are tried is too long.");
        strncpy_s(line, sizeof line, more, length);
        more += length + (more[length] == '\n');
        if (!dance_read_line(line, &word, &said)) continue;
        const bool is_line = dance_changes_take(&f->text, word, said, number, &fault);
        if (!is_line && !dance_code_take(&f->text, word, said, &fault)) return refuse(why, "only lines \"change\", \"shape\" and \"code\" can be tried, and none that begins with \"%.60s\".", word);
        if (fault) return refuse(why, "line %d of those that are tried: %s", number, fault);
        if (is_line && f->text.change_count > before) strcpy_s(f->text.changes[before].file, sizeof f->text.changes->file, "those that are tried");
    }
    return true;
}

const struct dance_text *dance_text_open_with(const wchar_t *path, const char *more, char why[REASON_ROOM])
{
    struct filling *f = fill_begins();
    enum dance_named named;
    wchar_t folder[MAX_PATH];
    const bool right = dance_folder_of(path, &named, folder, why) && (named == NAMED_BY_A_TEXT ? dance_read(f, path, false, why) : dance_read_code(f, folder, why))
                    && (named != NAMED_BY_A_RECORD || dance_record_read(f, path, why)) && take_more(f, more, why);
    const struct dance_text *text = right ? fill_ends(f, why) : NULL;
    dance_code_leave();                               /* what the wishes point to lies in the libraries until they are settled */
    return text;
}

const struct dance_text *dance_text_open(const wchar_t *path, char why[REASON_ROOM]) { return dance_text_open_with(path, "", why); }
