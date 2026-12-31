/* dress.c: makes another outfit for a character out of clothes that somebody made for her as a mod of the game.
 * In:     a clothes.c that says what is taken and what goes; in the data folder her own file and the files of the clothes
 * Out:    the outfit's file, opened once more before it gets its name; what was done. Ends with 3 if anything was wrong: then no file has changed
 * Test:   tests/0_dress/test_dress.c */
#include "memory.h"
#include "place.h"
#include "put_on.h"
#include "result.h"
#include "whole_file.h"
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <string.h>

enum { DONE = 0, CANNOT = NO_MEMORY };

static bool take_words(int count, wchar_t **word, const wchar_t **data, const wchar_t **text)
{
    for (int i = 1; i < count; i++) {
        if (!wcscmp(word[i], L"--data") && i + 1 < count) *data = word[++i];
        else if (wcsncmp(word[i], L"--", 2) && !*text) *text = word[i];
        else { *text = NULL; break; }
    }
    if (*text) return true;
    printf("build\\tools\\dress.exe [--data <folder>] <folder of the outfit, as in outfits\\>\n");
    return false;
}

static bool read_pictures(const struct character *her, const struct clothes_text *text, const wchar_t *folder, struct picture pictures[CLOTHES_PICTURES], char *why)
{
    for (int i = 0; i < CLOTHES_PICTURES; i++) {
        char name[NAME_ROOM];
        if (_snprintf_s(name, sizeof name, _TRUNCATE, "%s_%s_%s", her->name, text->outfit, clothes_file_word(FILE_COLORS + i)) < 0) return refuse(why, "the outfit's name is too long.");
        if (!picture_read(text, folder, FILE_COLORS + i, name, &pictures[i], why)) return false;
    }
    return true;
}

/* A slip of the pen must not write over another outfit, nor over one of another character that is called the same. */
static bool may_write_over(const wchar_t *path, const struct character *her, const char *outfit, char *why)
{
    struct { struct file_head head; char names[2][NAME_ROOM]; } is;
    if (GetFileAttributesW(path) == INVALID_FILE_ATTRIBUTES) return true;
    const bool is_outfit = file_begins(path, &is, sizeof is) && !memcmp(is.head.mark, OUTFIT_FILE.mark, sizeof is.head.mark) && ends(is.names[0], NAME_ROOM) && ends(is.names[1], NAME_ROOM);
    if (is_outfit && !strcmp(is.names[0], her->name) && !strcmp(is.names[1], outfit)) return true;
    return refuse(why, "%ls is there already, and is not her outfit \"%s\". Name another file by \"into\", or take it away.", path, outfit);
}

/* It gets its name only when it could be opened as the viewer opens it. */
static bool keep(struct bytes *b, const wchar_t *path, const struct character *her, char *why)
{
    wchar_t tried[PATH_ROOM + 8];
    char because[REASON_ROOM];
    struct character outfit;
    swprintf_s(tried, _countof(tried), L"%s.tried", path);
    if (!bytes_keep(b, tried, &OUTFIT_FILE, why)) return false;
    bool right = character_open_outfit(tried, her, &outfit, because) || refuse(why, "What came out cannot be used: %s", because);
    if (right) character_close(&outfit);
    right = right && file_name_it(tried, path, why);
    if (!right) DeleteFileW(tried);
    return right;
}

static bool dress(const struct clothes_text *text, const wchar_t *data, const struct character *her, char *why)
{
    static struct place_of_clothes place;
    wchar_t folder[PATH_ROOM], into[PATH_ROOM];
    struct mesh mesh = { 0 };
    struct picture pictures[CLOTHES_PICTURES] = { 0 };
    struct bytes b = { 0 };
    bool right = path_in(data, text->folder, folder, why) && path_in(data, text->into, into, why) && may_write_over(into, her, text->outfit, why) && put_on_find(her, text, &place, why)
              && mesh_read(text, folder, her->parts[place.part].head->joints, &mesh, why) && read_pictures(her, text, folder, pictures, why);
    if (right) {
        if (!bytes_begin(&b)) stop_for_memory();
        put_on(her, text->outfit, &place, &mesh, pictures, &b);
        right = keep(&b, into, her, why);
    }
    if (right) {
        printf("%s: %d pieces with %u triangles and %u of the %u corners in the files, instead of %s\n", text->outfit, text->piece_count, mesh.index_count / 3, mesh.vertex_count, mesh.in_file, text->instead_of);
        for (int i = 0; i < text->left_off_count; i++) printf("  without %s\n", text->leaves_off[i]);
        for (int i = 0; i < CLOTHES_PICTURES; i++) printf("  %s: %u by %u pixels in %u sizes\n", pictures[i].head.name, pictures[i].head.width, pictures[i].head.height, pictures[i].head.mips);
        printf("  opened again as the viewer opens it: it goes with her file\n%ls, %zu bytes\n", into, b.size);
    }
    bytes_free(&b);
    mesh_free(&mesh);
    for (int i = 0; i < CLOTHES_PICTURES; i++) picture_free(&pictures[i]);
    return right;
}

int wmain(int count, wchar_t **word)
{
    static struct clothes_text text;
    const wchar_t *data = NULL, *named = NULL;
    wchar_t own[MAX_PATH], path[PATH_ROOM], says[PATH_ROOM];
    char why[REASON_ROOM], because[REASON_ROOM];
    struct character her = { 0 };
    setlocale(LC_CTYPE, ".UTF8");
    if (!take_words(count, word, &data, &named)) return CANNOT;
    bool right = data || place_beside(L"data", own, why);
    if (right && !data) data = own;
    const DWORD is = GetFileAttributesW(named);
    if (right) right = _snwprintf_s(says, _countof(says), _TRUNCATE, is != INVALID_FILE_ATTRIBUTES && is & FILE_ATTRIBUTE_DIRECTORY ? L"%s\\clothes.c" : L"%s", named) >= 0 || refuse(why, "the path of %ls is too long.", named);
    if (right && !clothes_text_open(says, &text, because)) right = refuse(why, "%ls: %s", says, because);
    right = right && path_in(data, text.character, path, why);
    if (right && !character_open(path, &her, because)) right = refuse(why, "%ls: %s", text.character, because);
    right = right && dress(&text, data, &her, why);
    if (her.file) character_close(&her);
    if (!right) printf("%s\nNothing was written.\n", why);
    return right ? DONE : CANNOT;
}
