/* made_up_dance.h: the three made up of a few boxes each, with a made-up dance and song, in the format of the private files.
 * In:     where to write them, and who is to be seen
 * Out:    the three characters' files, those of their Moonlit outfits, song.wav and dance.txt
 *
 * Their hips go straight on and evenly while they dance, so that where they are tells which frame is shown.
 * Each goes a way of her own; Eldreda and Dracaene change places, and pass each other in the middle of the dance.
 * From the middle on, their hair is turned, their skirts are aside and their faces are out.
 * In Moonlit the colors of their bodies are the other way round, a ribbon near the floor goes aside in the middle by a movement of its own,
 * and a loop on the hair has none. */
#pragma once
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { DANCE_FRAMES = 241, CHARACTER_ROOM = 4 << 20, SONG_RATE = 8000 };
static const double DANCED_FROM = 0.5, DANCE_SECONDS = 4, SONG_SECONDS = 4.6;    /* s; the first and the last in the song */

enum { ELDREDA, LINDVERNE, DRACAENE, THREE };
static const struct made_up {
    const char *name, *in_the_game, *hips;
    const wchar_t *file, *moonlit;
    double mark[2];                  /* m; x and z of where she stands */
    double from[2], goes[2];         /* m beside her mark where she begins, and m/s */
    double half_width;               /* m, of her body */
    int color_change;                /* which of the four colors lie elsewhere in her texture */
} MADE_UP[THREE] = {
    { "Eldreda", "Sunbringer", "Bip001", L"5_characters\\Eldreda.character", L"5_characters\\Eldreda.Moonlit.outfit", { 1, -0.85 }, { -1, 0 }, { 0.5, 0 }, 0.2, 0 },
    { "Lindverne", "Lindverne", "Bip002", L"5_characters\\Lindverne.form", L"5_characters\\Lindverne.Moonlit.outfit", { -1, -0.85 }, { 0, -0.5 }, { 0, 0.25 }, 0.3, 2 },
    { "Dracaene", "Campus Lead", "Bip003", L"5_characters\\Dracaene.form", L"5_characters\\Dracaene.Moonlit.outfit", { 0, 0 }, { 2.5, 0 }, { -0.75, 0 }, 0.25, 1 },
};

static uint8_t file_bytes[CHARACTER_ROOM];
static size_t file_size;

static void put(const void *bytes, size_t size)
{
    if (file_size + size > sizeof file_bytes) { printf("the made-up character is too large\n"); exit(1); }
    memcpy(file_bytes + file_size, bytes, size);
    file_size += size;
}
static void put_number(uint32_t n) { put(&n, sizeof n); }
static void put_float(double f) { float value = (float)f; put(&value, sizeof value); }
static void put_floats(int count, const double *f) { for (int i = 0; i < count; i++) put_float(f[i]); }
static void put_words(const char *text, size_t room)
{
    char words[128] = { 0 };
    strcpy_s(words, sizeof words, text);
    put(words, room);
}

static void put_bone(const char *name, int parent, double y)
{
    put_words(name, 64);
    put_number((uint32_t)parent);
    put_floats(10, (double[]){ 0, y, 0, 0, 0, 0, 1, 1, 1, 1 });
}

/* A box that hangs on one bone. Its colors go from one of the texture's four at its -x side to another at its +x side. */
static void put_box(const char *name, uint32_t shown, uint32_t bone, const double middle[3], const double half[3], double u_left, double u_right, double v,
                    uint32_t material)
{
    static const uint32_t SIDES[36] = { 0,2,1, 1,2,3, 4,5,6, 5,7,6, 0,1,4, 1,5,4, 2,6,3, 3,6,7, 0,4,2, 2,4,6, 1,3,5, 3,7,5 };
    put_words(name, 64);
    put_number(shown);
    put_number(8); put_number(1); put_number(36); put_number(1);
    put_number(UINT32_MAX);
    put_floats(6, (double[]){ 0, 0, 1, 0, 1, 0 });
    for (int i = 0; i < 8; i++) {
        double u = i & 1 ? u_right : u_left;
        put_floats(3, (double[]){ middle[0] + (i & 1 ? half[0] : -half[0]), middle[1] + (i & 2 ? half[1] : -half[1]), middle[2] + (i & 4 ? half[2] : -half[2]) });
        put_floats(4, (double[]){ u, v, u, v });
        put_number(0); put_number(0);
        put_floats(4, (double[]){ 1, 0, 0, 0 });
        put_floats(7, (double[]){ 0, 0, 1, 1, 0, 0, 1 });
        put_number(0);
        put_floats(2, (double[]){ 0, 0 });
    }
    put_number(bone);
    put_floats(12, (double[]){ 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0 });
    put(SIDES, sizeof SIDES);
    put_number(0); put_number(36); put_number(material);
}

static void put_clip(const char *name, uint32_t use, uint32_t goes_round, uint32_t frames, uint32_t tracks)
{
    put_words(name, 128);
    put_words(name, 64); put_words("made up", 64); put_words("", 64); put_words("", 128);
    put_number(use); put_number(goes_round); put_number(UINT32_MAX); put_number(frames); put_number(tracks);
    put_float(60); put_float((frames - 1) / 60.0);
    put_number(0);
    put_words("", 64);
    put_float(0); put_number(0); put_number(0);
}
static void put_track(uint32_t moves, uint32_t target, uint32_t keys) { put_number(moves); put_number(target); put_number(keys); }

static uint32_t made_up_checksum(const uint8_t *bytes, size_t size)    /* CRC-32, bit by bit */
{
    uint32_t sum = UINT32_MAX;
    for (size_t i = 0; i < size; i++) {
        sum ^= bytes[i];
        for (int bit = 0; bit < 8; bit++) sum = sum >> 1 ^ (sum & 1 ? 0xEDB88320u : 0);
    }
    return ~sum;
}

/* 8 by 8 pixels: Eldreda has red and cyan in the upper half, green and yellow in the lower. 29: RGBA, sRGB. */
static void put_colors(const char *name, int change)
{
    static const uint8_t COLORS[4][4] = { { 255, 0, 0, 255 }, { 0, 255, 255, 255 }, { 0, 255, 0, 255 }, { 255, 255, 0, 255 } };
    put_words(name, 64);
    put_number(29); put_number(8); put_number(8); put_number(1); put_number(8 * 8 * 4);
    for (int y = 0; y < 8; y++) for (int x = 0; x < 8; x++) put(COLORS[((y >= 4) * 2 + (x >= 4)) ^ change], 4);
}

static void put_paint(uint32_t texture)
{
    put_words("paint", 64);
    put_number(texture); put_number(0); put_number(0);
    put_floats(8, (double[]){ 1, 1, 1, 1, 1, 1, 0, 0 });
    for (size_t i = 0; i < (876 - 108) / 4; i++) put_number(0);
}

/* The face lies within the body, and comes out of it by its shape. */
static void put_shape(const char *name, uint32_t part, double out)
{
    put_words(name, 64);
    put_number(part); put_number(8);
    for (uint32_t i = 0; i < 8; i++) { put_number(i); put_floats(3, (double[]){ 0, 0, out }); }
}

static void close_character(void)
{
    uint32_t head[3] = { 26, (uint32_t)file_size, made_up_checksum(file_bytes + 20, file_size - 20) };
    memcpy(file_bytes, "CHARACTR", 8);
    memcpy(file_bytes + 8, head, sizeof head);
}

enum { RED_CYAN_V = 0, GREEN_YELLOW_V = 1 };
enum made_up_fault { NO_FAULT, BONE_THAT_IS_NOT_THERE, NO_DANCE };

static void build_character(int who, int seen, enum made_up_fault fault)
{
    const struct made_up *her = &MADE_UP[who];
    uint32_t shown = seen ? 1 : 0;
    file_size = 20;    /* the file's head is written last */
    put_words(her->in_the_game, 64); put_words("Default", 64);
    put_number(0);
    put_number(4); put_number(1); put_number(1); put_number(6); put_number(1); put_number(3); put_number(0);

    put_bone("Bone_Root", -1, 0);
    put_bone(her->hips, 0, 1);
    put_bone("Hair", 1, 0.6);
    put_bone("Skirt", 1, -0.6);

    put_colors("colors", her->color_change);
    put_paint(0);

    /* Pure colors lie at a quarter and three quarters of the texture. */
    put_box("Body", shown, 1, (double[]){ 0, 0, 0 }, (double[]){ her->half_width, 0.4, 0.1 }, 0.25, 0.75, 0.25, 0);
    put_box("Hair", shown, fault == BONE_THAT_IS_NOT_THERE ? 99 : 2, (double[]){ 0, 0.2, 0 }, (double[]){ 0.05, 0.2, 0.05 }, 0.25, 0.25, 0.75, 0);
    put_box("Skirt", shown, 3, (double[]){ 0, 0, 0 }, (double[]){ 0.1, 0.1, 0.1 }, 0.75, 0.75, 0.75, 0);
    put_box("Face", shown, 1, (double[]){ 0, 0.2, 0 }, (double[]){ 0.05, 0.05, 0.05 }, 0.75, 0.75, 0.75, 0);
    put_box("Behind", shown, 1, (double[]){ 0, -0.2, -0.3 }, (double[]){ 0.1, 0.05, 0.05 }, 0.25, 0.25, 0.75, 0);
    put_box("Weapon", 2, 1, (double[]){ 0, 0, 0.5 }, (double[]){ 1, 1, 0.1 }, 0.25, 0.25, 0.75, 0);

    put_shape("Out", 3, 0.2);

    put_clip("Attack", 5, 0, 2, 2);
    put_track(8, 0, 2);
    for (int i = 0; i < 2; i++) put_floats(9, (double[]){ 0, 0, 0, 0, 0, 0, 1, 1, 0 });
    put_track(7, 5, 1); put_float(1);

    put_clip(fault == NO_DANCE ? "Someone_Alone" : "Someone_Together_ReDreamingAngel", 5, 0, DANCE_FRAMES, 4);
    put_track(0, 1, DANCE_FRAMES);
    for (int i = 0; i < DANCE_FRAMES; i++) put_floats(3, (double[]){ her->from[0] + her->goes[0] * i / 60, 1, her->from[1] + her->goes[1] * i / 60 });
    put_track(1, 2, DANCE_FRAMES);    /* a quarter round z: up becomes -x */
    for (int i = 0; i < DANCE_FRAMES; i++) put_floats(4, (double[]){ 0, 0, i < 120 ? 0 : 0.70710678, i < 120 ? 1 : 0.70710678 });
    put_track(0, 3, DANCE_FRAMES);
    for (int i = 0; i < DANCE_FRAMES; i++) put_floats(3, (double[]){ i < 120 ? 0 : 0.4, -0.6, 0 });
    put_track(3, 0, DANCE_FRAMES);
    for (int i = 0; i < DANCE_FRAMES; i++) put_float(i < 120 ? 0 : 1);

    put_clip("Stand", 1, 1, 61, 1);
    put_track(0, 1, 1); put_floats(3, (double[]){ 0, 1, 0 });
    put_words("what swings, which nobody reads yet", 64);

    close_character();
}

/* Her Moonlit outfit, which goes with the file of hers that has this checksum. What it shares with that is in another order here. */
static void build_outfit(int who, int seen, uint32_t goes_with)
{
    const struct made_up *her = &MADE_UP[who];
    static const int32_t IN_DEFAULT[] = { 0, 1, -1, 3, 2, -1,    -1, 0,    -1, 0,    1, 0, 2 };    /* bones, textures, shapes, clips */
    uint32_t shown = seen ? 1 : 0;
    file_size = 20;
    put_words(her->in_the_game, 64); put_words("Moonlit", 64);
    put_number(goes_with);
    put_number(6); put_number(2); put_number(2); put_number(6); put_number(2); put_number(3); put_number(0);
    put(IN_DEFAULT, sizeof IN_DEFAULT);

    put_bone("Bone_Root", -1, 0);
    put_bone(her->hips, 0, 1);
    put_bone("Ribbon", 1, -0.8);
    put_bone("Skirt", 1, -0.6);
    put_bone("Hair", 1, 0.6);
    put_bone("Loop", 4, 0.3);

    put_colors("moonlit colors", her->color_change ^ 1);    /* left is right; the other texture is in the default outfit's file */
    put_paint(1);
    put_paint(0);
    put_box("Body", shown, 1, (double[]){ 0, 0, 0 }, (double[]){ her->half_width, 0.4, 0.1 }, 0.25, 0.75, 0.25, 1);
    put_box("Hair", shown, 4, (double[]){ 0, 0.1, 0 }, (double[]){ 0.05, 0.1, 0.05 }, 0.25, 0.25, 0.75, 0);
    put_box("Skirt", shown, 3, (double[]){ 0, 0, 0 }, (double[]){ 0.1, 0.1, 0.1 }, 0.75, 0.75, 0.75, 0);
    put_box("Ribbon", shown, 2, (double[]){ 0, 0, 0 }, (double[]){ 0.05, 0.05, 0.05 }, 0.25, 0.25, 0.75, 0);
    put_box("Loop", shown, 5, (double[]){ 0, 0, 0 }, (double[]){ 0.05, 0.05, 0.05 }, 0.75, 0.75, 0.75, 0);
    put_box("Face", shown, 1, (double[]){ 0, 0.2, 0 }, (double[]){ 0.05, 0.05, 0.05 }, 0.75, 0.75, 0.75, 0);
    put_shape("Nothing", 5, 0);
    put_shape("Out", 5, 0.2);

    put_clip("Someone_Together_ReDreamingAngel", 5, 0, DANCE_FRAMES, 1);
    put_track(0, 2, DANCE_FRAMES);
    for (int i = 0; i < DANCE_FRAMES; i++) put_floats(3, (double[]){ i < 120 ? 0 : 0.4, -0.8, 0 });
    put_clip("Attack", 5, 0, 2, 0);
    put_clip("Stand", 1, 1, 61, 0);
    put_words("what swings, which nobody reads yet", 64);
    close_character();
}

static void write_file(const wchar_t *folder, const wchar_t *name, const void *bytes, size_t size)
{
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%s", folder, name);
    FILE *file = _wfopen(path, L"wb");
    if (!file || fwrite(bytes, 1, size, file) != size) { printf("cannot write %ls\n", path); exit(1); }
    fclose(file);
}

/* Her file, and that of her Moonlit outfit, which goes with it. */
static void write_character(const wchar_t *folder, int who, int seen, enum made_up_fault fault)
{
    build_character(who, seen, fault);
    write_file(folder, MADE_UP[who].file, file_bytes, file_size);
    uint32_t checksum;
    memcpy(&checksum, file_bytes + 16, sizeof checksum);
    build_outfit(who, seen, checksum);
    write_file(folder, MADE_UP[who].moonlit, file_bytes, file_size);
}

/* All of it silent, so that no test is heard; or numbered: a sample then says which it is, which only the made-up sound card may play. */
static int numbered_sample(int which) { return which - 20000; }
static void write_a_song(const wchar_t *folder, size_t left_out, int numbered)
{
    uint32_t size = (uint32_t)(SONG_SECONDS * SONG_RATE) * 2;
    uint8_t *file = calloc(1, 44 + size);
    if (!file) exit(1);
    uint32_t numbers[] = { 36 + size, 16, 1 | 1 << 16, SONG_RATE, SONG_RATE * 2, 2 | 16 << 16, size };
    memcpy(file, "RIFF", 4); memcpy(file + 4, &numbers[0], 4); memcpy(file + 8, "WAVEfmt ", 8);
    memcpy(file + 16, &numbers[1], 20); memcpy(file + 36, "data", 4); memcpy(file + 40, &numbers[6], 4);
    for (uint32_t i = 0; numbered && i < size / 2; i++) {
        int16_t sample = (int16_t)numbered_sample((int)i);
        memcpy(file + 44 + 2 * i, &sample, 2);
    }
    write_file(folder, L"1_source\\song.wav", file, 44 + size - left_out);
    free(file);
}
static void write_song(const wchar_t *folder, size_t left_out) { write_a_song(folder, left_out, 0); }

/* The dance's own text file. Two sections of a bar each, from 0.5 to 4.5 s. */
static const char DANCE_TEXT[] =
    "name Made up\nsong 1_source/song.wav\nvideo 1_source/rehearsal.mp4\ntempo 120\nbeats 4\nfirst-bar 0.5\n"
    "clip _Together_ReDreamingAngel\nbegins 0.5\nsection 1-1 open One\nsection 2-2 okayish Two\n"
    "dancer Eldreda\nmark 1 -0.85\nfile 5_characters/Eldreda.character\noutfit 5_characters/Eldreda.Moonlit.outfit\n"
    "dancer Lindverne\nmark -1 -0.85\nfile 5_characters/Lindverne.form\noutfit 5_characters/Lindverne.Moonlit.outfit\n"
    "dancer Dracaene\nmark 0 0\nfile 5_characters/Dracaene.form\noutfit 5_characters/Dracaene.Moonlit.outfit\n";

static void write_dance(const wchar_t *folder) { write_file(folder, L"dance.txt", DANCE_TEXT, sizeof DANCE_TEXT - 1); }
