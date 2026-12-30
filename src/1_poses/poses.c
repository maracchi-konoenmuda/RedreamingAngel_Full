/* poses.c: shows every pose of a section as the dancers in the rehearsal video hold it, with both hands large, so that what the hands mean is settled before the section is made.
 * In:     a section's name; the dance's text, the readings and the video; the second time the text poses.txt, filled in
 * Out:    into a folder "cut 1.png" and so on and poses.txt with empty lines; the second time "poses 1.png" and so on, pages with pictures and words
 * Test:   tests/1_poses/test_poses.c */
#include "anew.h"
#include "memory.h"
#include "page.h"
#include "place.h"
#include "words.h"
#include <windows.h>
#include <shlobj.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>

static struct pose poses[MOST_POSES];
static struct followed followed[MOST_DANCERS];

/* The frames that are shown, the earliest first and none twice. */
static int in_order(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }
static int frames_shown(int count, int frames[MOST_POSES])
{
    int left = 0;
    for (int k = 0; k < count; k++) frames[k] = poses[k].shown;
    qsort(frames, count, sizeof *frames, in_order);
    for (int k = 0; k < count; k++) if (!left || frames[k] != frames[left - 1]) frames[left++] = frames[k];
    return left;
}

static const struct filmed *film_them(const struct dance_text *text, const wchar_t *data, const int size[2], const int *frames, int count, char *why)
{
    wchar_t video[PATH_ROOM], log[PATH_ROOM], folder[MAX_PATH];
    if (count > MOST_FILMED) { refuse(why, "they are shown in %d frames, and %d are the most; take a shorter stretch by --frames.", count, MOST_FILMED); return NULL; }
    GetTempPathW(MAX_PATH, folder);
    swprintf_s(log, _countof(log), L"%sposes-ffmpeg-%lu.log", folder, GetCurrentProcessId());
    swprintf_s(video, _countof(video), L"%s\\%s", data, text->video);
    filmed_begin_these(video, log, frames, count, size[0], size[1]);
    return filmed_wait(why);
}

static bool write_cuts(const struct shown *s, const wchar_t *folder, const wchar_t *text_path, int count, char *why)
{
    wchar_t path[PATH_ROOM];
    int of_each[MOST_DANCERS][2] = { 0 };
    for (int k = 0; k < count; k++) {
        swprintf_s(path, _countof(path), L"%s\\cut %d.png", folder, poses[k].number);
        if (!page_cut(s, &poses[k], path, why)) return false;
        of_each[poses[k].dancer][poses[k].held]++;
    }
    if (!words_write(text_path, s->text, s->section, s->followed, poses, count, why)) return false;    /* last, as it says that all is there */
    for (int i = 0; i < s->text->dancer_count; i++) printf("%s: %d poses held, %d from longer moves between\n", s->text->dancers[i].name, of_each[i][true], of_each[i][false]);
    printf("%ls has a block for each: look at \"cut 1.png\" to \"cut %d.png\" beside it, fill it in, and call the same again with --words and this text.\n", text_path, count);
    return true;
}
static bool write_pages(const struct shown *s, const wchar_t *folder, int count, char *why)
{
    int pages, empty = 0;
    if (!pages_lay(s, poses, count, folder, &pages, why)) return false;
    for (int k = 0; k < count; k++) for (int i = 0; i < TOLD; i++) empty += !poses[k].told[i][0];
    printf("%d poses on %d pages, \"poses 1.png\" and so on in %ls\n", count, pages, folder);
    if (empty) printf("%d lines are NOT FILLED IN\n", empty);
    return true;
}

static bool run(const struct anew_words *asked, const wchar_t *words, char *why)
{
    wchar_t data[MAX_PATH], dance[MAX_PATH], folder[MAX_PATH], text_path[PATH_ROOM];
    char section[TEXT_ROOM];
    const struct dance_text *text;
    struct frames of;
    int size[2], count = 0, *frames = room_for(MOST_POSES, sizeof *frames);
    if (!(asked->data ? result_path(asked->data, data, why) : place_beside(L"data", data, why)) || !(asked->dance ? result_path(asked->dance, dance, why) : place_of_dance(dance, why))
        || !result_path(asked->into, folder, why) || !(text = dance_text_open(dance, why))) return false;
    if (!WideCharToMultiByte(CP_UTF8, 0, asked->section, -1, section, sizeof section, NULL, NULL)) return refuse(why, "the name of the section is too long.");
    if (!result_frames(text, section, asked->frames, &of, why)) return false;
    const int nth = dance_text_section(text, section);
    swprintf_s(text_path, _countof(text_path), L"%s\\poses.txt", folder);
    if (!words && result_is_there(text_path)) return refuse(why, "%ls is there already, and what is written in it would be lost. Lay out its pages by --words, or choose another folder.", text_path);
    if (!follow(text, data, of, followed, size, why)) return false;
    of = followed[0].of;
    if (!(words ? words_read(words, text, of, poses, &count, why) : poses_find(followed, text->dancer_count, poses, &count, why))) return false;
    if (!count) return refuse(why, "no pose is held in these frames, and they are less than a second.");
    if (SHCreateDirectoryExW(NULL, folder, NULL) && !result_is_there(folder)) return refuse(why, "%ls cannot be made.", folder);
    const int film_count = frames_shown(count, frames);
    const struct filmed *film = film_them(text, data, size, frames, film_count, why);
    if (!film) return false;
    const struct shown shown = { text, nth < 0 ? section : text->sections[nth].name, followed, film, frames };
    printf("%s: frames %d to %d\n", shown.section, of.first, of.last);
    return words ? write_pages(&shown, folder, count, why) : write_cuts(&shown, folder, text_path, count, why);
}

int wmain(int count, wchar_t **word)
{
    struct anew_words asked = { 0 };
    const wchar_t *words = NULL;
    char why[REASON_ROOM];
    bool right = true;
    setlocale(LC_CTYPE, ".UTF8");
    for (int i = 1; right && i < count; i++) {
        if (!wcscmp(word[i], L"--words") && i + 1 < count) words = word[++i];
        else right = anew_take_word(&asked, count, word, &i);
    }
    if (!right || !asked.section || !asked.into) {
        printf("poses <section> --into <folder> [--data <folder>] [--dance <file>] [--frames <first>-<last>]\n  finds where each dancer in the video holds a pose, and writes pictures of it and poses.txt, to be filled in\n"
               "poses <section> --into <folder> --words <folder>\\poses.txt\n  lays out pages with the pictures and what was written\n");
        return 1;
    }
    if (run(&asked, words, why)) return 0;
    printf("%s\n", why);
    return 1;
}
