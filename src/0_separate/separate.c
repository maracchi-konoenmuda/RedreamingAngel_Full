/* separate.c: parts the earlier project's characters: each outfit and each dance becomes a file of its own, and the clips of combat go.
 * In:     the files of characters and their outfits, what the name of the dance's clip ends in, what stands in the names of fighting clips that stay
 *         all the same, and a folder for the new files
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
static const wchar_t CHARACTER[] = L".character", OUTFIT[] = L".outfit", DANCE[] = L".dance";
enum { LONGEST_ENDING = _countof(CHARACTER) - 1 };    /* letters: of these three */
enum { NAME_OF_FILE = _MAX_PATH };    /* letters, with the closing 0: Windows takes no longer name */

struct outfit {                      /* a character in one outfit: before, and as it is read back from the new files */
    struct earlier before;
    struct character after;
    struct dance dance;
};
static struct list gone;
static uint32_t asked_for;           /* clips that fight and stay, in all files */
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
    if (!length || length + LONGEST_ENDING >= NAME_OF_FILE) return refuse(why, "it has no name that can be used.");
    wcsncpy_s(name, NAME_OF_FILE, from, length);
    return true;
}

/* Puts it on the disk and says so. Gives back where it can be read, or NULL. */
static const wchar_t *put(const wchar_t *name, const void *bytes, size_t size)
{
    bool was_there;
    const wchar_t *path = output_put(name, bytes, size, &was_there, why);
    if (path) printf("%ls: %zu bytes, %s\n", name, size, was_there ? "there already and the same" : "new");
    return path;
}

/* The same with what write.c made, which is not needed any more then. is_made: false if there was no memory for it. */
static const wchar_t *put_made(const wchar_t *name, bool is_made, struct bytes *made)
{
    const wchar_t *path = is_made ? put(name, made->all, made->size) : NULL;
    if (!is_made) refuse(why, "there is no memory for it.");
    bytes_free(made);
    return path;
}

/* defaults: NULL, or the character it belongs to if this is another outfit. */
static bool separate(const wchar_t *path, const struct clip_names *wanted, const struct outfit *defaults, struct outfit *o)
{
    wchar_t name[NAME_OF_FILE], file[NAME_OF_FILE], dance_file[NAME_OF_FILE];
    const struct earlier *earlier_defaults = defaults ? &defaults->before : NULL;
    struct bytes made = { 0 };
    if (!name_of(path, name) || !earlier_open(path, wanted, earlier_defaults, &o->before, why)) return false;
    const struct earlier *before = &o->before;
    swprintf_s(file, NAME_OF_FILE, L"%s%s", name, defaults ? OUTFIT : CHARACTER);
    swprintf_s(dance_file, NAME_OF_FILE, L"%s%s", name, DANCE);

    bool is_made = write_character(before, earlier_defaults, defaults ? checksum_in_head(defaults->after.file) : 0, &made);
    const wchar_t *written = put_made(file, is_made, &made);
    if (!written) return false;
    bool opened = defaults ? character_open_outfit(written, &defaults->after, &o->after, why) : character_open(written, &o->after, why);
    if (!opened || !compare_character(before, earlier_defaults, &o->after, why)) return false;
    asked_for += before->asked_for;
    printf("  %u clips stay", before->count[STAYS]);
    if (before->asked_for) printf(", %u of them though marked as fighting", before->asked_for);
    printf("; gone are %u that fight and %u that hold no movement\n", before->count[FIGHTS], before->count[HOLDS_NOTHING]);
    printf("  read back and compared: bones, textures, materials, parts, face shapes, clips, swing and driving are the same\n");

    is_made = write_dance(before, checksum_in_head(o->after.file), &made);
    written = put_made(dance_file, is_made, &made);
    if (!written || !dance_file_open(written, &o->after, defaults ? &defaults->dance : NULL, &o->dance, why) || !compare_dance(before, &o->after, &o->dance, why)) return false;
    printf("  read back and compared: in all %u frames every bone and every face shape is the same\n", o->dance.clip.frames);
    return list_add(&gone, before, file, dance_file) || refuse(why, "there is no memory for the list.");
}

/* An outfit belongs to the character before it. */
static bool separate_all(int count, wchar_t **paths, const struct clip_names *wanted)
{
    static struct outfit defaults, other;
    bool right = true, has_defaults = false;
    for (int i = 0; right && i < count; i++) {
        bool is_outfit = has_defaults && earlier_is_outfit(paths[i]);
        if (!is_outfit) close_outfit(&defaults);
        right = separate(paths[i], wanted, is_outfit ? &defaults : NULL, is_outfit ? &other : &defaults);
        if (!right) printf("%ls: %s\n", paths[i], why);
        close_outfit(&other);
        has_defaults = true;
    }
    close_outfit(&defaults);
    if (!right || !wanted->keep || asked_for) return right;
    printf("no clip that fights and holds movement has %s in its name.\n", wanted->keep);    /* a word written wrongly would lose clips without a sound */
    return false;
}

static bool put_list(void)
{
    if (put(LIST, gone.text, gone.used)) return true;
    printf("%s\n", why);
    return false;
}

/* As names of clips stand in the files. NULL if there are no words, or too many. */
static const char *in_file(const wchar_t *words, char room[CLIP_NAME_ROOM])
{
    size_t length = words ? wcstombs(room, words, CLIP_NAME_ROOM) : 0;
    return length && length < CLIP_NAME_ROOM ? room : NULL;
}

int wmain(int count, wchar_t **words)
{
    const wchar_t *dance = NULL, *keep = NULL, *into = NULL;
    char dance_in_file[CLIP_NAME_ROOM], keep_in_file[CLIP_NAME_ROOM];
    int next = 1;
    setlocale(LC_CTYPE, ".UTF8");    /* names of files, as they are printed */
    for (; next + 1 < count && !wcsncmp(words[next], L"--", 2); next += 2) {
        if (!wcscmp(words[next], L"--dance")) dance = words[next + 1];
        else if (!wcscmp(words[next], L"--keep")) keep = words[next + 1];
        else if (!wcscmp(words[next], L"--into")) into = words[next + 1];
        else break;
    }
    const struct clip_names wanted = { in_file(dance, dance_in_file), in_file(keep, keep_in_file) };
    if (!into || !wanted.dance || (keep && !wanted.keep) || next >= count || !wcsncmp(words[next], L"--", 2)) {
        printf("separate --dance <what the name of the dance's clip ends in> [--keep <what stands in the names of fighting clips that stay>] --into <folder> "
               "<character's file> [<file of her other outfit>] ...\n");
        return 1;
    }
    if (!output_begin(into, why)) { printf("%s\n", why); return 1; }
    bool right = separate_all(count - next, words + next, &wanted) && put_list(), named = right && output_finish(why);
    output_drop();
    if (!right) printf("Nothing was written.\n");
    else if (!named) printf("%s\nThe new files before it are whole and have their names; run it again for the others.\n", why);
    list_free(&gone);
    return !named;
}
