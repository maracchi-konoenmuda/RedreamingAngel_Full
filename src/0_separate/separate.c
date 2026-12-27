/* separate.c: parts the earlier project's characters: each outfit and each dance becomes a file of its own, and the clips of combat go.
 * In:     the files of characters and their outfits, what the name of the dance's clip ends in, and a folder for the new files
 * Out:    <name>.character or <name>.outfit, and <name>.dance, of each; clips-that-are-gone.txt; what was done. Ends with 1 if anything was wrong;
 *         then no file has been written, unless one could not be given its name at the end: those before it have theirs, and are whole
 * Test:   tests/0_separate/test_separate.c */
#include "compare.h"
#include "list.h"
#include "output.h"
#include "write.h"
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

static const wchar_t LIST[] = L"clips-that-are-gone.txt";
enum { NAME_OF_FILE = 260, DANCE_ROOM = CLIP_NAME_ROOM };

struct outfit {                      /* a character in one outfit: before, and as it is read back from the new files */
    struct earlier before;
    struct character after;
    struct dance dance;
};
static struct list gone;
static char why[REASON_ROOM];

static void close_outfit(struct outfit *o)
{
    dance_file_close(&o->dance);
    character_close(&o->after);
    earlier_close(&o->before);
}

/* The name of the file without its folder and its ending. */
static bool name_of(const wchar_t *path, wchar_t name[NAME_OF_FILE])
{
    const wchar_t *from = path + wcslen(path);
    while (from > path && !wcschr(L"\\/:", from[-1])) from--;
    const wchar_t *end = wcsrchr(from, L'.');
    size_t length = end ? (size_t)(end - from) : wcslen(from);
    if (!length || length + 16 > NAME_OF_FILE) return refuse(why, "it has no name that can be used.");
    wcsncpy_s(name, NAME_OF_FILE, from, length);
    return true;
}

static void told(const wchar_t *name, size_t size, bool was_there)
{
    printf("%ls: %zu bytes, %s\n", name, size, was_there ? "there already and the same" : "new");
}

/* defaults: NULL, or the character it belongs to if this is another outfit. */
static bool separate(const wchar_t *path, const char *dance, const struct outfit *defaults, struct outfit *o)
{
    wchar_t name[NAME_OF_FILE], file[NAME_OF_FILE], dance_file[NAME_OF_FILE];
    const struct earlier *earlier_defaults = defaults ? &defaults->before : NULL;
    struct bytes made = { 0 };
    bool was_there;
    if (!name_of(path, name) || !earlier_open(path, dance, earlier_defaults, &o->before, why)) return false;
    const struct earlier *before = &o->before;
    swprintf_s(file, NAME_OF_FILE, L"%s.%s", name, defaults ? L"outfit" : L"character");
    swprintf_s(dance_file, NAME_OF_FILE, L"%s.dance", name);

    if (!write_character(before, earlier_defaults, defaults ? ((const struct file_head *)defaults->after.file)->checksum : 0, &made)) return refuse(why, "there is no memory for it.");
    uint32_t checksum = bytes_checksum(&made);
    const wchar_t *written = output_put(file, made.all, made.size, &was_there, why);
    if (written) told(file, made.size, was_there);
    bytes_free(&made);
    if (!written) return false;
    bool opened = defaults ? character_open_outfit(written, &defaults->after, &o->after, why) : character_open(written, &o->after, why);
    if (!opened || !compare_character(before, earlier_defaults, &o->after, why)) return false;
    printf("  %u clips stay; gone are %u that fight and %u that hold no movement\n", before->count[STAYS], before->count[FIGHTS], before->count[HOLDS_NOTHING]);
    printf("  read back and compared: bones, textures, materials, parts, face shapes, clips, swing and driving are the same\n");

    if (!write_dance(before, checksum, &made)) return refuse(why, "there is no memory for it.");
    written = output_put(dance_file, made.all, made.size, &was_there, why);
    if (written) told(dance_file, made.size, was_there);
    bytes_free(&made);
    if (!written || !dance_file_open(written, &o->after, defaults ? &defaults->dance : NULL, &o->dance, why) || !compare_dance(before, &o->after, &o->dance, why)) return false;
    printf("  read back and compared: in all %u frames every bone and every face shape is the same\n", o->dance.clip.frames);
    return list_add(&gone, before, file, dance_file) || refuse(why, "there is no memory for the list.");
}

/* An outfit belongs to the character before it. */
static bool separate_all(int count, wchar_t **paths, const char *dance)
{
    static struct outfit defaults, other;
    bool right = true, has_defaults = false;
    for (int i = 0; right && i < count; i++) {
        bool is_outfit = has_defaults && earlier_is_outfit(paths[i]);
        if (!is_outfit) close_outfit(&defaults);
        right = separate(paths[i], dance, is_outfit ? &defaults : NULL, is_outfit ? &other : &defaults);
        if (!right) printf("%ls: %s\n", paths[i], why);
        close_outfit(&other);
        has_defaults = true;
    }
    close_outfit(&defaults);
    return right;
}

static bool put_list(void)
{
    bool was_there;
    if (!output_put(LIST, gone.text, gone.used, &was_there, why)) { printf("%s\n", why); return false; }
    printf("%ls: %s\n", LIST, was_there ? "there already and the same" : "new");
    return true;
}

int wmain(int count, wchar_t **words)
{
    const wchar_t *dance = NULL, *into = NULL;
    char dance_in_file[DANCE_ROOM];
    int next = 1;
    setlocale(LC_CTYPE, ".UTF8");    /* names of files, as they are printed */
    for (; next + 1 < count && !wcsncmp(words[next], L"--", 2); next += 2) {
        if (!wcscmp(words[next], L"--dance")) dance = words[next + 1];
        else if (!wcscmp(words[next], L"--into")) into = words[next + 1];
        else break;
    }
    size_t length = dance ? wcstombs(dance_in_file, dance, DANCE_ROOM) : 0;
    if (!into || !length || length >= DANCE_ROOM || next >= count || !wcsncmp(words[next], L"--", 2)) {
        printf("separate --dance <what the name of the dance's clip ends in> --into <folder> <character's file> [<file of her other outfit>] ...\n");
        return 1;
    }
    if (!output_begin(into, why)) { printf("%s\n", why); return 1; }
    bool right = separate_all(count - next, words + next, dance_in_file) && put_list(), named = right && output_finish(why);
    output_drop();
    if (!right) printf("Nothing was written.\n");
    else if (!named) printf("%s\nThe new files before it are whole and have their names; run it again for the others.\n", why);
    list_free(&gone);
    return !named;
}
