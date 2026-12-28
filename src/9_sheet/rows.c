/* rows.c: has the review room draw the figures of the sheet, hidden: each alone on black and on white, and all together on grey.
 * In:     who stands where, in which outfit; the dance's text and the private files
 * Out:    the pictures, all by one camera
 * Test:   tests/9_sheet/test_sheet.c */
#include "rows.h"
#include "memory.h"
#include "place.h"
#include "run.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* A picture that the review room saved: three bytes a pixel, blue first, the lowest row first, each row filled up to four bytes. */
static bool open_row(const wchar_t *folder, const char *name, const struct row *b, rgba **to, char *why)
{
    wchar_t path[PATH_ROOM];
    BITMAPFILEHEADER start;
    BITMAPINFOHEADER info;
    const int wide = ROW_WIDE(b->scale), high = ROW_HIGH(b->scale);
    const size_t row = ((size_t)wide * 3 + 3) & ~(size_t)3;
    swprintf_s(path, _countof(path), L"%s\\%hs.bmp", folder, name);
    FILE *file = _wfopen(path, L"rb");
    if (!file) return refuse(why, "The review room did not save %ls.", path);
    uint8_t *line = room_for(row, 1);
    bool right = fread(&start, sizeof start, 1, file) && fread(&info, sizeof info, 1, file) && info.biBitCount == 24 && info.biWidth == wide && info.biHeight == high && !fseek(file, (long)start.bfOffBits, SEEK_SET);
    if (right) *to = room_for((size_t)wide * high, sizeof **to);
    for (int y = high - 1; right && y >= 0; y--) {
        right = fread(line, 1, row, file) == row;
        for (int x = 0; x < wide; x++) { uint8_t *p = (*to)[(size_t)y * wide + x]; p[0] = line[3 * x + 2]; p[1] = line[3 * x + 1]; p[2] = line[3 * x]; p[3] = 255; }
    }
    fclose(file);
    free(line);
    DeleteFileW(path);
    return right || refuse(why, "%ls is not the picture that was asked for.", path);
}

static void who_stands(const struct outfit_text *who, int only, char to[SHEET_PLACES + 1])    /* only: this place alone; -1 for all */
{
    for (int i = 0; i < SHEET_PLACES; i++) to[i] = i < who->figure_count && (only < 0 || only == i) ? (char)('1' + who->figures[i].dancer) : '-';
    to[SHEET_PLACES] = 0;
}

static void name_picture(char name[32], int place, int row, int ground)
{
    if (place < 0) sprintf_s(name, 32, "together-%d", row); else sprintf_s(name, 32, "alone-%d-%d-%d", place, row, ground);
}

static bool write_script(const struct rows_from *from, const wchar_t *path, char *why)
{
    FILE *out = _wfopen(path, L"w");
    char name[32], who[SHEET_PLACES + 1];
    if (!out) return refuse(why, "%ls cannot be written.", path);
    if (from->outfit == OUTFIT_MOONLIT) for (int i = 0; i < from->who->figure_count; i++) fprintf(out, "0 key F%d\n", 2 + from->who->figures[i].dancer);
    for (int b = 0; b < ROWS; b++) {
        fprintf(out, "0 size %d %d\n", ROW_WIDE(SHEET_ROWS[b].scale), ROW_HIGH(SHEET_ROWS[b].scale));
        for (int place = -1; place < from->who->figure_count; place++) for (int ground = 0; ground < (place < 0 ? 1 : GROUNDS); ground++) {
            who_stands(from->who, place, who);
            name_picture(name, place, b, ground);
            fprintf(out, "0 sheet %d %s %s\n0 picture %s\n", place < 0 ? GREY : ground == ON_WHITE ? 255 : 0, who, SHEET_ROWS[b].side, name);
        }
    }
    return !fclose(out) || refuse(why, "%ls cannot be written.", path);
}

/* The review room says why it stopped in a line of its own. */
static bool say_why_not(const wchar_t *shown, char *why)
{
    static const char STOPPED[] = "stopped: ";
    char line[REASON_ROOM], found[REASON_ROOM] = "it does not say why";
    FILE *in = _wfopen(shown, L"r");
    while (in && fgets(line, sizeof line, in)) if (!strncmp(line, STOPPED, sizeof STOPPED - 1)) { line[strcspn(line, "\r\n")] = 0; strcpy_s(found, sizeof found, line + sizeof STOPPED - 1); }
    if (in) fclose(in);
    return refuse(why, "The review room could not draw the figures: %s", found);
}

/* The review room draws whatever it can: who has no Moonlit is shown in her default outfit. On a sheet that would be a lie, so any file that is not there or cannot be used ends it. Song and video are not on it. */
static bool has_all_files(const wchar_t *shown, const struct dance_text *text, char *why)
{
    static const char MISSING[] = "missing ", DAMAGED[] = "damaged ";
    char line[REASON_ROOM], song[PATH_ROOM], video[PATH_ROOM];
    bool all = true;
    sprintf_s(song, sizeof song, "%ls", text->song);
    sprintf_s(video, sizeof video, "%ls", text->video);
    FILE *in = _wfopen(shown, L"r");
    if (!in) return refuse(why, "%ls is not there, so nobody knows what the review room drew.", shown);
    while (all && fgets(line, sizeof line, in)) {
        line[strcspn(line, "\r\n")] = 0;
        const char *name = line + sizeof MISSING - 1;
        if (!strncmp(line, MISSING, sizeof MISSING - 1) && strcmp(name, song) && strcmp(name, video)) all = refuse(why, "The review room misses %s, so it does not show all as they are.", name);
        else if (!strncmp(line, DAMAGED, sizeof DAMAGED - 1)) all = refuse(why, "The review room cannot use a file, so it does not show all as they are: %s", line + sizeof DAMAGED - 1);
    }
    fclose(in);
    return all;
}

bool rows_draw(const struct rows_from *from, const wchar_t *folder, struct row_pictures *to, char why[REASON_ROOM])
{
    wchar_t viewer[MAX_PATH], script[PATH_ROOM], shown[PATH_ROOM], said[PATH_ROOM], command[5 * PATH_ROOM];
    char because[REASON_ROOM], name[32];
    *to = (struct row_pictures){ 0 };
    if (!place_beside(L"build\\RedreamingAngel.exe", viewer, why)) return false;
    if (!CreateDirectoryW(folder, NULL)) return refuse(why, "%ls cannot be made (error %lu).", folder, GetLastError());
    swprintf_s(script, _countof(script), L"%s\\script.txt", folder);
    swprintf_s(shown, _countof(shown), L"%s\\shown.txt", folder);
    swprintf_s(said, _countof(said), L"%s\\said.txt", folder);
    if (!write_script(from, script, why)) return false;
    swprintf_s(command, _countof(command), L"\"%s\" --hidden \"%s\" --out \"%s\" --dance \"%s\" --data \"%s\"", viewer, script, folder, from->dance, from->data);
    if (!program_run(command, said, because)) return say_why_not(shown, why);
    bool right = has_all_files(shown, from->text, why);
    for (int b = 0; right && b < ROWS; b++) for (int place = -1; right && place < from->who->figure_count; place++) for (int ground = 0; right && ground < (place < 0 ? 1 : GROUNDS); ground++) {
        name_picture(name, place, b, ground);
        right = open_row(folder, name, &SHEET_ROWS[b], place < 0 ? &to->together[b] : &to->alone[place][b][ground], why);
    }
    result_forget(folder);
    return right;
}

void rows_free(struct row_pictures *r)
{
    for (int b = 0; b < ROWS; b++) {
        free(r->together[b]);
        for (int i = 0; i < SHEET_PLACES; i++) for (int g = 0; g < GROUNDS; g++) free(r->alone[i][b][g]);
    }
    *r = (struct row_pictures){ 0 };
}
