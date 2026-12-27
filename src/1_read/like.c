/* like.c: an earlier reading, read again by its own outlines: does the same come out?
 * In:     the folder of the earlier reading, when it begins, and whose outline comes first; the readings that were made again
 * Out:    <dancer> earlier.reading, compared.txt, and yes or no
 * Test:   tests/1_read/test_like.c */
#include "like.h"
#include "compare.h"
#include <stdio.h>
#include <string.h>

/* names: the dancers in the order of the earlier outlines, with commas between them. */
static bool take_order(struct earlier *e, const wchar_t *names, const struct dance_text *text, char *why)
{
    char all[MOST_DANCERS * TEXT_ROOM], *rest = NULL;
    bool named[MOST_DANCERS] = { 0 };
    if (!WideCharToMultiByte(CP_UTF8, 0, names, -1, all, sizeof all, NULL, NULL)) return refuse(why, "--order is too long.");
    for (char *name = strtok_s(all, ",", &rest); name; name = strtok_s(NULL, ",", &rest)) {
        int i = 0;
        while (i < text->dancer_count && _stricmp(text->dancers[i].name, name)) i++;
        if (i == text->dancer_count || named[i]) return refuse(why, "--order has to name each dancer of the dance once, and has \"%.60s\".", name);
        named[i] = true;
        e->order[e->count++] = i;
    }
    return e->count == text->dancer_count || refuse(why, "--order has to name each dancer of the dance once.");
}

bool like_plan(struct earlier *e, const wchar_t *folder, double from, const wchar_t *order, const struct dance_text *text, struct stretch *s, char name[TEXT_ROOM], char why[REASON_ROOM])
{
    struct bytes made = { 0 };
    wchar_t *last = NULL, temporary[MAX_PATH];
    DWORD length = GetFullPathNameW(folder, MAX_PATH, e->folder, &last);
    if (!length || length >= MAX_PATH || !last || !WideCharToMultiByte(CP_UTF8, 0, last, -1, name, TEXT_ROOM, NULL, NULL)) return refuse(why, "the path of %ls is not valid.", folder);
    if (!take_order(e, order, text, why)) return false;
    /* How many frames it has stands in its outlines, and has to be known before there is a folder for the new reading. */
    GetTempPathW(MAX_PATH, temporary);
    swprintf_s(e->room, PATH_ROOM, L"%sreading-%lu", temporary, GetCurrentProcessId());
    swprintf_s(e->log, PATH_ROOM, L"%s.txt", e->room);
    e->first = dance_text_frame(from);
    bool right = earlier_outlines(e, text, &made, why);
    if (right) *s = (struct stretch){ e->first, ((const struct file_outlines *)(made.all + sizeof(struct file_head)))->frames };
    bytes_free(&made);
    work_empty(e->room);
    if (right) DeleteFileW(e->log);    /* otherwise why names it */
    return right;
}

static bool join_earlier(const struct earlier *e, const struct outlines *o, int dancer, const struct lens *lens, const wchar_t *into, char *why)
{
    struct body ways[WAYS] = { 0 };
    struct bytes made = { 0 };
    bool right = true;
    for (int w = 0; right && w < WAYS; w++) right = earlier_body(e, o->names[dancer], (enum way)w, &ways[w], why);
    right = right && reading_make(ways, o, dancer, lens, &made, why) && bytes_keep(&made, into, &READING_FILE, why);
    for (int w = 0; w < WAYS; w++) body_free(&ways[w]);
    bytes_free(&made);
    return right;
}

bool like_compare(const struct earlier *e, const struct outlines *o, const struct lens *lens, const struct work *work, wchar_t readings[][PATH_ROOM], char why[REASON_ROOM])
{
    struct bytes words = { 0 };
    wchar_t path[PATH_ROOM];
    enum sameness all = SAME;
    for (int i = 0; all != NOT_COMPARED && i < o->head.dancers; i++) {
        struct reading before = { 0 }, again = { 0 };
        enum sameness one = NOT_COMPARED;
        work_path(work, false, path, L"%hs earlier.reading", o->names[i]);
        if (join_earlier(e, o, i, lens, path, why) && reading_open(path, &before, why) && reading_open(readings[i], &again, why)) one = compare_readings(&before, &again, &words, why);
        if (one > all) all = one;
        reading_close(&before);
        reading_close(&again);
    }
    work_path(work, false, path, L"compared.txt");
    bool right = all != NOT_COMPARED && bytes_keep_text(&words, path, why);
    if (right) printf("%.*s%s\n", (int)words.size, (const char *)words.all, all == SAME ? "It is the same as the earlier reading, within the limit." : "It is NOT the same as the earlier reading.");
    bytes_free(&words);
    return right && (all == SAME || refuse(why, "compared.txt says where they differ."));
}
