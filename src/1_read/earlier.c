/* earlier.c: the readings of the earlier project, as they lie in data/2_readings.
 * In:     the folder of one of them: <dancer>-joints.npz, -mirror-joints.npz and -wide-joints.npz of each dancer, and outlines-sam2.npz
 * Out:    the same as this step has it: outlines, and a dancer's body in each of the three ways
 * Test:   tests/1_read/test_like.c */
#include "earlier.h"
#include "mask.h"
#include "run.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MOST_SIDES = 4 };
enum { LENGTH_AT = 8, HEAD_AT = 10 };         /* bytes: after the mark and a version, the head's length in two bytes, and the head */
static const wchar_t OUTLINES[] = L"outlines-sam2.npz";    /* the bodies were read by these; those of SAM 3.1 came later */
static const wchar_t *const ENDINGS[WAYS] = { L"", L"-mirror", L"-wide" };

/* A list of numbers, or of names, as Python's numpy writes them: .npy. */
struct list { uint8_t *file; const void *all; char kind[8]; size_t sides[MOST_SIDES]; int side_count; };

static void list_free(struct list *l)
{
    free(l->file);
    *l = (struct list){ 0 };
}

/* The head is a line of text: {'descr': '<f4', 'fortran_order': False, 'shape': (840, 77, 3), } */
static bool take_head(struct list *l, const char *head)
{
    const char *kind = strstr(head, "'descr': '"), *shape = strstr(head, "'shape': (");
    if (!kind || !shape || !strstr(head, "'fortran_order': False") || sscanf(kind, "'descr': '%7[^']'", l->kind) != 1) return false;
    for (shape += strlen("'shape': ("); *shape && *shape != ')' && l->side_count < MOST_SIDES; shape += strspn(shape, " ,")) {
        char *end;
        l->sides[l->side_count++] = strtoul(shape, &end, 10);
        if (end == shape) return false;
        shape = end;
    }
    return *shape == ')';
}

/* kind: how numpy calls the numbers, such as <f4; of names only its beginning, <U. */
static bool list_open(const struct earlier *e, const wchar_t *name, const char *kind, int side_count, struct list *l, char *why)
{
    static const char MARK[] = "\x93NUMPY\x01";
    wchar_t path[PATH_ROOM];
    char head[4096];
    uint16_t length = 0;
    *l = (struct list){ 0 };
    swprintf_s(path, PATH_ROOM, L"%s\\%s.npy", e->room, name);
    FILE *file = _wfopen(path, L"rb");
    if (!file) return refuse(why, "it holds no %ls.", name);
    _fseeki64(file, 0, SEEK_END);
    size_t size = (size_t)_ftelli64(file);
    rewind(file);
    l->file = malloc(size + 1);
    bool right = l->file && fread(l->file, 1, size, file) == size && size > HEAD_AT && !memcmp(l->file, MARK, sizeof MARK - 1);
    fclose(file);
    if (right) {
        memcpy(&length, l->file + LENGTH_AT, sizeof length);
        right = length < sizeof head && (size_t)HEAD_AT + length <= size;
    }
    if (right) {
        memcpy(head, l->file + HEAD_AT, length);
        head[length] = 0;
        right = take_head(l, head) && !strncmp(l->kind, kind, strlen(kind)) && l->side_count == side_count;
    }
    if (right) {
        size_t each = strchr("fi", kind[1]) ? strtoul(kind + 2, NULL, 10) : kind[1] == 'U' ? 4 * strtoul(l->kind + 2, NULL, 10) : 1, count = 1;    /* a letter has 4 bytes */
        for (int i = 0; i < side_count; i++) count *= l->sides[i];
        l->all = l->file + HEAD_AT + length;
        right = each * count == size - HEAD_AT - length;
    }
    if (!right) list_free(l);
    return right || refuse(why, "its %ls is not laid out as it was in the earlier project.", name);
}

/* .npz is a .zip of such lists; Windows' own tar unpacks it. */
static bool unpack(const struct earlier *e, const wchar_t *name, char *why)
{
    wchar_t tar[MAX_PATH], command[4 * MAX_PATH], path[PATH_ROOM];
    swprintf_s(path, PATH_ROOM, L"%s\\%s", e->folder, name);
    if (!work_is_there(path)) return refuse(why, "%ls is not there.", path);
    work_empty(e->room);
    CreateDirectoryW(e->room, NULL);
    GetSystemDirectoryW(tar, MAX_PATH);
    swprintf_s(command, _countof(command), L"\"%s\\tar.exe\" -xf \"%s\" -C \"%s\"", tar, path, e->room);
    return program_run(command, e->log, why);
}

bool earlier_outlines(const struct earlier *e, const struct dance_text *text, struct bytes *outlines, char why[REASON_ROOM])
{
    static uint8_t pixels[MASK_PIXELS];
    struct list masks;
    if (!unpack(e, OUTLINES, why) || !list_open(e, L"masks", "|u1", 4, &masks, why)) return false;
    bool right = (masks.sides[1] == (size_t)e->count && masks.sides[2] == MASK_HIGH && masks.sides[3] == MASK_WIDE / 8)
              || refuse(why, "its outlines are of %zu dancers, and %d are named.", masks.sides[1], e->count);
    const struct file_outlines head = { e->first, (int32_t)masks.sides[0], text->dancer_count };
    right = right && ((bytes_begin(outlines) && bytes_put(outlines, &head, sizeof head)) || refuse(why, "there is no memory for the outlines."));
    for (int i = 0; right && i < text->dancer_count; i++) {
        char name[NAME_ROOM] = { 0 };
        strcpy_s(name, NAME_ROOM, text->dancers[i].name);
        right = bytes_put(outlines, name, sizeof name);
    }
    for (size_t f = 0; right && f < masks.sides[0]; f++)
        for (int i = 0; right && i < text->dancer_count; i++) {
            int place = 0;
            while (e->order[place] != i) place++;    /* each is named once */
            const uint8_t *bits = (const uint8_t *)masks.all + (f * masks.sides[1] + place) * MASK_PIXELS / 8;
            for (int k = 0; k < MASK_PIXELS; k++) pixels[k] = bits[k / 8] >> (7 - k % 8) & 1;
            right = mask_put(outlines, pixels) || refuse(why, "there is no memory for the outlines.");
        }
    list_free(&masks);
    return right;
}

static bool take_names(const struct list *l, struct bones *bones, char *why)
{
    static char names[MOST_JOINTS][NAME_ROOM];
    size_t letters = strtoul(l->kind + 2, NULL, 10);
    if (l->sides[0] > MOST_JOINTS || letters >= NAME_ROOM) return refuse(why, "it has %zu joints.", l->sides[0]);
    memset(names, 0, sizeof names);
    for (size_t j = 0; j < l->sides[0]; j++)
        for (size_t k = 0; k < letters; k++) names[j][k] = (char)((const uint32_t *)l->all)[j * letters + k];
    return bones_know(bones, names, (int)l->sides[0], why);
}

bool earlier_body(const struct earlier *e, const char *dancer, enum way way, struct body *b, char why[REASON_ROOM])
{
    wchar_t name[MAX_PATH];
    struct list names = { 0 }, places = { 0 }, turned = { 0 }, points = { 0 }, still = { 0 };
    char because[REASON_ROOM];
    swprintf_s(name, MAX_PATH, L"%hs%s-joints.npz", dancer, ENDINGS[way]);
    bool right = unpack(e, name, because) && list_open(e, L"names", "<U", 1, &names, because) && list_open(e, L"camera", "<f4", 3, &places, because)
              && list_open(e, L"turned", "<f8", 3, &turned, because) && list_open(e, L"points", "<f4", 3, &points, because) && list_open(e, L"still", "<f4", 2, &still, because)
              && take_names(&names, &b->bones, because);
    size_t joints = names.sides[0], frames = places.sides[0];
    right = right && ((places.sides[1] == joints && places.sides[2] == 3 && turned.sides[0] == frames && turned.sides[1] == joints && turned.sides[2] == 4
                       && points.sides[0] == frames && points.sides[1] == joints && points.sides[2] == 3 && still.sides[0] == joints && still.sides[1] == 3)
                      || refuse(because, "its lists do not belong together."))
         && (body_room(b, (int)frames) || refuse(because, "there is no memory for it."));
    if (right) {
        memcpy(b->still, still.all, joints * sizeof *b->still);
        memcpy(b->points, points.all, frames * joints * sizeof *b->points);
        memcpy(b->turned, turned.all, frames * joints * sizeof *b->turned);
        for (size_t i = 0; i < frames * joints; i++) for (int k = 0; k < 3; k++) b->places[i][k] = ((const float *)places.all)[i * 3 + k];
        right = way != MIRRORED || body_turn_back(b) || refuse(because, "there is no memory for it.");
    }
    struct list *all[] = { &names, &places, &turned, &points, &still };
    for (int i = 0; i < _countof(all); i++) list_free(all[i]);
    return right || refuse(why, "%ls: %s", name, because);
}
