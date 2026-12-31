/* cleaned.c: the colors of the clothes that build\tools\clean.exe has cleaned, and whether they are seen or the game's own.
 * In:     the folder that the dance's text names, and the texture that is asked for
 * Out:    its cleaned colors, if there are any; a word that changes between the two
 * Test:   tests/9_clean/test_clean.c */
#include "cleaned.h"
#include "private_files.h"
#include "report.h"
#include <windows.h>
#include <stdio.h>

static const wchar_t *folder, *from;       /* the folder of the cleaned colors, and that of the private files; no folder: nothing is cleaned */
static bool shown, any;                    /* any: at least one texture was cleaned */

void cleaned_start(const struct dance_text *text, const wchar_t *data)
{
    folder = text->clean_colors[0] ? text->clean_colors : NULL;
    from = data;
    shown = folder != NULL;
}

bool cleaned_open(const struct texture *of, struct clean_colors *to)
{
    wchar_t name[NAME_ROOM + 16], file[FILE_ROOM + _countof(name)], path[2 * MAX_PATH];
    char why[REASON_ROOM];
    if (!folder) return false;
    colors_name(name, of->head);
    swprintf_s(file, _countof(file), L"%s/%s", folder, name);
    if (!private_files_find(from, file, path)) return false;
    if (!colors_open(path, of, to, why)) { private_files_cannot_use(file, why); return false; }
    any = true;
    return true;
}

bool cleaned_shown(void) { return shown; }
void cleaned_show_or_not(void) { shown = any && !shown; }
void cleaned_write_down(void) { report_line("colors %s", any && shown ? "cleaned" : "of the game"); }
