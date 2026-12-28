/* made_up_further.h: a further outfit for one of the made-up three, that has no dance of its own: all but the colors is that of her default outfit.
 * In:     her file
 * Out:    the outfit's file beside it, and a dance's text that names it
 *
 * Its colors are those of the other half of the texture: green for red and yellow for cyan, and the other way round. */
#pragma once
#include "made_up_dance.h"

#define FURTHER_NAME "Dusk"
static const wchar_t FURTHER_FILE[] = L"6_characters_and_dance\\Eldreda." FURTHER_NAME ".outfit";

static uint32_t number_in(const uint8_t *bytes, size_t at) { uint32_t n; memcpy(&n, bytes + at, sizeof n); return n; }

/* How long a clip of the file is with its tracks. */
static size_t clip_size(const uint8_t *clip)
{
    static const uint32_t NUMBERS[] = { 3, 4, 3, 1, 3, 4, 1, 1, 9 };
    size_t size = 288;
    for (uint32_t tracks = number_in(clip, 272); tracks; tracks--) size += 12 + 4 * (size_t)NUMBERS[number_in(clip, size)] * number_in(clip, size + 8);
    return size;
}

/* From file_bytes, which hold her character's file, as made_up_dance.h or made_up_driving.h builds it: with one texture, that all use. */
static void build_further(int who)
{
    static uint8_t hers[CHARACTER_ROOM];
    const size_t size = file_size;
    enum { BONES, TEXTURES, MATERIALS, PARTS, SHAPES, HER_CLIPS_COUNT, COUNTS_OF_HER = 7 };
    uint32_t n[COUNTS_OF_HER];
    memcpy(hers, file_bytes, size);
    memcpy(n, hers + 148, sizeof n);
    size_t bones = 176, texture = bones + 108 * n[BONES], materials = texture + 84 + number_in(hers, texture + 80), parts = materials + 876 * n[MATERIALS], at = parts;
    for (uint32_t i = 0; i < n[PARTS]; i++)
        at += 112 + 92 * (size_t)number_in(hers, at + 68) + 52 * (size_t)number_in(hers, at + 72) + 4 * (size_t)number_in(hers, at + 76) + 12 * (size_t)number_in(hers, at + 80);
    for (uint32_t i = 0; i < n[SHAPES]; i++) at += 72 + 16 * (size_t)number_in(hers, at + 68);

    file_size = 20;
    put(hers + 20, 64);
    put_words(FURTHER_NAME, 64);
    put(hers + 16, 4);    /* the checksum of her file */
    n[TEXTURES] = 2;
    put(n, sizeof n);
    for (uint32_t i = 0; i < n[BONES]; i++) put_number(i);
    put_number(0); put_number(UINT32_MAX);
    for (uint32_t i = 0; i < n[SHAPES]; i++) put_number(i);
    for (uint32_t i = 0; i < n[HER_CLIPS_COUNT]; i++) put_number(i);
    put(hers + bones, texture - bones);
    put_colors("further colors", MADE_UP[who].color_change ^ 2);
    const size_t material = file_size;
    put(hers + materials, at - materials);
    number_at(material + 64, 1);
    for (uint32_t i = 0; i < n[HER_CLIPS_COUNT]; i++) {
        put(hers + at, 272); put_number(0); put(hers + at + 276, 12);
        at += clip_size(hers + at);
    }
    put(hers + at, size - at);
    close_file(OUTFIT_MARK, MADE_UP_VERSION);
}

/* Eldreda's, for the file of hers that lies in the folder. */
static void write_further(const wchar_t *folder)
{
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%s", folder, MADE_UP[ELDREDA].file);
    FILE *file = _wfopen(path, L"rb");
    file_size = file ? fread(file_bytes, 1, sizeof file_bytes, file) : 0;
    if (!file_size) { printf("cannot read %ls\n", path); exit(1); }
    fclose(file);
    build_further(ELDREDA);
    write_file(folder, FURTHER_FILE, file_bytes, file_size);
}

/* The dance's text, in which she has it; without_moonlit: and no Moonlit outfit. Gives back where it lies. */
static const wchar_t *text_with_further(const wchar_t *folder, int without_moonlit)
{
    static const char HERS[] = HER_LINES("Eldreda"), LINES[] = "further-outfit " IN_HER_FOLDER "Eldreda." FURTHER_NAME ".outfit\n";
    static char text[4096];
    static wchar_t path[MAX_PATH];
    const char *at = strstr(DANCE_TEXT, HERS);
    sprintf_s(text, sizeof text, "%.*s%s%s%s", (int)(at - DANCE_TEXT), DANCE_TEXT, without_moonlit ? HER_FILE_LINES("Eldreda") : HERS, LINES, at + strlen(HERS));
    write_file(folder, L"further.txt", text, strlen(text));
    swprintf_s(path, MAX_PATH, L"%s\\further.txt", folder);
    return path;
}
