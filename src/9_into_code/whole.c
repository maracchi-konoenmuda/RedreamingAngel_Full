/* whole.c: the commands for a whole dance as code: writes the folder with it from a text, holds two dances against each other, and compiles a folder, or a single file with wishes.
 * In:     the words of the command
 * Out:    what whole_write.c, whole_same.c and dance_compile.c make of it
 * Test:   tests/shared/test_whole_dance.c */
#include "whole.h"
#include "dance_code.h"
#include "dance_compile.h"
#include "dance_folder.h"
#include "place.h"
#include "result.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const wchar_t WHOLE[] = L"--whole", SAME[] = L"--same-dance", COMPILE[] = L"--compile";

bool whole_is_asked(const wchar_t *option) { return !wcscmp(option, WHOLE) || !wcscmp(option, SAME) || !wcscmp(option, COMPILE); }

static bool are_the_same(const wchar_t *dance, const wchar_t *other, char *why)
{
    char because[REASON_ROOM];
    const struct dance_text *a = dance_text_open(dance, because), *b = a ? dance_text_open(other, because) : NULL;
    if (!b) return refuse(why, "%ls: %s", a ? other : dance, because);
    const int differ = whole_differs(a, b);
    if (differ) return refuse(why, "%d things differ; the first of them are named above.", differ);
    printf("The same dance, in all that it says: %d sections, %d dancers, %d moves, %d readings, %d lines on what was looked up, %d on what hangs, %d changes, %d shapes, %d places that the owner asked for\n", a->section_count, a->dancer_count, a->move_count, a->reading_count,
           a->lost_count + a->foot_count + a->reach_count + a->elsewhere_count, a->hangs_count + a->hangs_too_count + a->turns_with_count + a->lies_on_count + a->sways_count + a->kept_off_count + a->goes_together_count + a->turns_at_most_count, a->change_count, a->shape_count, a->asked_count);
    return true;
}

static bool compile(const wchar_t *asked, char *why)
{
    wchar_t folder[MOST_PATH], library[MAX_PATH];
    if (!result_path(asked, folder, why)) return false;
    const size_t length = wcslen(folder);
    const bool is_file = length > 2 && !_wcsicmp(folder + length - 2, L".c");    /* one that a line "code" of a text names */
    if (!(is_file ? dance_code_library(folder, library, why) : dance_folder_library(folder, library, why))) return false;
    if (!(is_file ? compile_file(folder, library, why) : compile_folder(folder, library, why))) return false;
    printf("%ls\n", library);
    return true;
}

int whole_command(int count, wchar_t **word)
{
    const wchar_t *dance = NULL, *into = NULL, *other = NULL;
    wchar_t own[MAX_PATH];
    char why[REASON_ROOM];
    const bool writes = !wcscmp(word[1], WHOLE), compiles = !wcscmp(word[1], COMPILE);
    bool right = true;
    int i = 2;
    if (!writes) { if (i < count) other = word[i++]; else right = false; }
    for (; right && i < count; i += 2) {
        const wchar_t **option = !wcscmp(word[i], L"--dance") && !compiles ? &dance : !wcscmp(word[i], L"--into") && writes ? &into : NULL;
        if (!option || i + 1 == count) right = false; else *option = word[i + 1];
    }
    if (!right || (writes && !into)) {
        printf("into_code --whole --into <folder> [--dance <text>]: writes the whole dance as code into this folder; files that are there stay\n"
               "into_code --same-dance <another> [--dance <one>]: says whether the two say the same in everything\n"
               "into_code --compile <folder or file>: makes the library of a dance's code anew: in the folder itself, as beside a made dance, or where build.cmd puts it for one in dances; that of a single file with wishes lies in build\\dances\n");
        return 1;
    }
    if (!dance && !compiles && !place_of_dance(own, why)) { printf("%s\n", why); return 1; }
    if (!dance) dance = own;
    right = compiles ? compile(other, why) : writes ? whole_write(dance, into, why) : are_the_same(dance, other, why);
    if (!right) printf("%s\n", why);
    return !right;
}
