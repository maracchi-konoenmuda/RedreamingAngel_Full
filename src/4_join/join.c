/* join.c: the last step of a section that was made anew: joins it with what is before and after it, so that hair, clothes and small bones go on in place and
 *         speed, and gives the dancers their faces.
 * In:     the name of a section; a dance's text and its faces.c, and in data/ what they name: characters, dances, and the words that are sung
 * Out:    in a folder of its own: the dance of each in each outfit, the movement as it is stored, and a dance's text that names them
 * Test:   tests/4_join/test_join.c
 *         What only the faces need is tested by tests/4_join/test_faces.c. */
#include "anew.h"
#include "borders.h"
#include "faces_put.h"
#include "free_frames.h"
#include "said_words.h"
#include "text_code.h"
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>

static const wchar_t JOINED[] = L", joined";                 /* what its folder has behind the name of the section */

static struct anew all;
static struct tracks tracks[MOST_DANCERS][OUTFITS];

static void join_at(const bool *is_free, int count, int border)
{
    struct border_told told = { 0 };
    enum side side = border_side(is_free, count, border);
    if (side == NO_SIDE_GIVES) {
        printf("  at frame %d " SAYS_NOTHING " is joined: on both sides there are accepted frames, or too few\n", border + all.begins);
        return;
    }
    for (int i = 0; i < all.text->dancer_count; i++) for (int o = 0; o < all.dancers[i].outfits; o++) border_join(&tracks[i][o], &all.dancers[i].characters[o], border, side, &told);
    int first = side == LATER_GIVES ? border : border - GIVES;
    printf("  at frame %d", border + all.begins);
    if (!told.bones) printf(" everything goes on already\n");
    else printf(" %d bones were off, by up to %.1f degrees and %.1f mm; frames %d to %d give way\n", told.bones, told.degrees, told.metres * 1000, first + all.begins, first + GIVES - 1 + all.begins);
}

static struct put_faces put[MOST_DANCERS];

/* What the dance itself says of its faces counts, if nothing else is named. A dance that says nothing keeps the faces that it has. */
static bool give_faces(const wchar_t *named, const bool *is_free, char *why)
{
    wchar_t path[PATH_ROOM];
    char because[REASON_ROOM];
    if (named) wcscpy_s(path, PATH_ROOM, named); else if (!text_beside(all.dance, L"faces", path, why)) return false;
    if (!named && !result_is_there(path)) { printf("  their faces stay" SAYS_STAYS ": there is no %ls\n", path); return true; }
    const struct faces_text *text = faces_text_open(path, all.text, because);
    struct faces *faces = text ? faces_open(&all, text, because) : NULL;
    if (!faces) return refuse(why, "%ls: %s", path, because);
    for (int i = 0; i < all.text->dancer_count; i++) {
        struct dancer *d = &all.dancers[i];
        enum aside aside = eyes_put_aside(faces, text, i, &d->characters[0], &tracks[i][0], all.of, is_free, all.begins);
        if (aside == CHANGED_BY_ANOTHER) printf("  the eyes of %s stay" SAYS_STAYS ", though the text turns them aside: somebody changed them since\n", d->text->name);
        tracks_settle(&tracks[i][0]);                        /* what comes now has another list of tracks */
        faces_put(&put[i], faces, i, &d->characters[0], &d->dances[0], all.of, is_free);
        for (int end = 0; end < 2; end++) if (put[i].goes_over[end])
            printf("  the face of %s " SAYS_WAS_ANOTHER " %s these frames, and goes over into it; the section there needs its faces anew too\n", d->text->name, end ? "after" : "before");
    }
    printf("  their faces go by %ls\n", path);
    faces_close(faces);
    return true;
}

static bool run(const struct anew_words *words, const wchar_t *faces, bool joins, bool gives_faces, bool inside, char *why)
{
    if (!anew_open(&all, words, JOINED, why)) return false;
    int count = (int)all.dancers[0].dances[0].clip.frames;
    for (int i = 0; i < all.text->dancer_count; i++) for (int o = 0; o < all.dancers[i].outfits; o++)
        tracks_begin(&tracks[i][o], &all.dancers[i].dances[o], o + 1 < all.dancers[i].outfits ? &all.dancers[i].dances[o + 1] : NULL);
    bool *is_free = free_frames(all.text, count);
    for (int f = 0; inside && f < count; f++) is_free[f] = is_free[f] && f >= all.of.first && f <= all.of.last;
    printf(SAYS_WHICH_FRAMES "\n", all.section, all.of.first + all.begins, all.of.last + all.begins);
    if (joins && all.of.first) join_at(is_free, count, all.of.first);
    if (joins && all.of.last + 1 < count) join_at(is_free, count, all.of.last + 1);
    bool right = !gives_faces || give_faces(faces, is_free, why);
    free(is_free);
    return right && anew_keep(&all, why);
}

int wmain(int count, wchar_t **word)
{
    struct anew_words w = { 0 };
    char why[REASON_ROOM];
    const wchar_t *faces = NULL, *only = NULL;
    bool right = true, inside = false;
    setlocale(LC_CTYPE, ".UTF8");
    for (int i = 1; i < count && right; i++) {
        const wchar_t **option = !wcscmp(word[i], L"--faces") ? &faces : !wcscmp(word[i], L"--only") ? &only : NULL;
        if (!wcscmp(word[i], L"--inside")) inside = true;
        else if (option) { if (i + 1 < count) *option = word[++i]; else right = false; }
        else right = anew_take_word(&w, count, word, &i);
    }
    right = right && (!only || !wcscmp(only, L"borders") || !wcscmp(only, L"faces"));
    if (!right || !w.section) {
        printf("join [--inside] [--only borders|faces] [--faces <file>] [--frames <first>-<last>] [--into <folder>] [--data <folder>] [--dance <file>] <section>\n--inside: where the section ends it gives way itself, and not what comes after it. The faces go by faces.c in the dance's folder, or for a dance that was made before by the text beside it that ends in .faces. What is not said is put into data\\8_carried_over\\<section>, joined\n");
        return 1;
    }
    right = run(&w, faces, !only || !wcscmp(only, L"borders"), !only || !wcscmp(only, L"faces"), inside, why);
    for (int i = 0; i < MOST_DANCERS; i++) for (int o = all.dancers[i].outfits - 1; o >= 0; o--) tracks_end(&tracks[i][o]);
    for (int i = 0; i < MOST_DANCERS; i++) if (put[i].keys) faces_put_end(&put[i]);
    anew_close(&all);
    printf("%s\n", right ? "The section is joined." : why);
    return !right;
}
