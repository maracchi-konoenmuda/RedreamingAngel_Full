/* made_up_dance.h: the three made up of a few boxes each, with a made-up dance and song, in the format of the private files.
 * In:     where to write them, and who is to be seen
 * Out:    the three characters' files, those of their Moonlit outfits, the dances of both, song.wav and dance.txt
 *
 * Their hips go straight on and evenly while they dance, so that where they are tells which frame is shown.
 * Each goes a way of her own; Eldreda and Dracaene change places, and pass each other in the middle of the dance.
 * From the middle on, their hair is turned, their skirts are aside and their faces are out.
 * In Moonlit the colors of their bodies are the other way round, a ribbon near the floor goes aside in the middle by a movement of its own,
 * and a loop on the hair has none. Dracaene's Moonlit dance moves nothing by itself, so her ribbon stays where it is.
 * What the game adds for swinging, looking and driving is there too, filled with numbers that count up: the viewer has to pass over it. */
#pragma once
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { DANCE_FRAMES = 241, CHARACTER_ROOM = 4 << 20, SONG_RATE = 8000 };
static const double DANCED_FROM = 0.5, DANCE_SECONDS = 4, SONG_SECONDS = 4.6;    /* s; the first and the last in the song */

enum { ELDREDA, LINDVERNE, DRACAENE, THREE };
#define IN_THEIR_FOLDER(file) L"6_characters_and_dance\\" file
#define MADE_UP_FILES(name) IN_THEIR_FOLDER(name L".character"), IN_THEIR_FOLDER(name L".dance"), IN_THEIR_FOLDER(name L".Moonlit.outfit"), IN_THEIR_FOLDER(name L".Moonlit.dance")
static const struct made_up {
    const char *name, *in_the_game, *hips;
    const wchar_t *file, *dance, *moonlit, *moonlit_dance;
    double mark[2];                  /* m; x and z of where she stands */
    double from[2], goes[2];         /* m beside her mark where she begins, and m/s */
    double half_width;               /* m, of her body */
    int color_change;                /* which of the four colors lie elsewhere in her texture */
} MADE_UP[THREE] = {
    { "Eldreda", "Sunbringer", "Bip001", MADE_UP_FILES(L"Eldreda"), { 1, -0.85 }, { -1, 0 }, { 0.5, 0 }, 0.2, 0 },
    { "Lindverne", "Lindverne", "Bip002", MADE_UP_FILES(L"Lindverne"), { -1, -0.85 }, { 0, -0.5 }, { 0, 0.25 }, 0.3, 2 },
    { "Dracaene", "Campus Lead", "Bip003", MADE_UP_FILES(L"Dracaene"), { 0, 0 }, { 2.5, 0 }, { -0.75, 0 }, 0.25, 1 },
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

/* What her clips are, in both outfits, but for the order. The numbers in a file say where each stands there.
 * In Moonlit she turns by another movement than in her default outfit, longer and whole, as in a clip of the menus of the real files. */
enum made_up_clip { WALK, STAND, STAND_OTHER, TURN, CLIPS };
static const struct { const char *name; uint32_t use, goes_round, frames, tracks, moonlit_frames, moonlit_tracks, leaves_outfit; } HER_CLIPS[CLIPS] = {
    { "Walk", 5, 1, 3, 4, 3, 0, 1 }, { "Stand", 1, 1, 61, 1, 61, 0, 0 }, { "Stand other", 1, 1, 2, 1, 2, 1, 0 }, { "Turn", 3, 0, 2, 1, 5, 2, 0 },
};
static const enum made_up_clip IN_DEFAULT[CLIPS] = { WALK, STAND, STAND_OTHER, TURN }, IN_MOONLIT[CLIPS] = { TURN, STAND_OTHER, STAND, WALK };
enum { NONE_FOLLOWS = -1 };
static int followed_by(enum made_up_clip clip) { return clip == WALK ? TURN : clip == TURN ? STAND : NONE_FOLLOWS; }
static uint32_t place_among(const enum made_up_clip *order, int clip) { uint32_t i = 0; while (order[i] != (enum made_up_clip)clip) i++; return i; }

static void put_clip(const char *name, uint32_t use, uint32_t goes_round, uint32_t then, uint32_t frames, uint32_t tracks, uint32_t leaves_outfit)
{
    put_words(name, 128);
    put_words(name, 64); put_words("made up", 64);
    put_number(use); put_number(goes_round); put_number(then); put_number(frames); put_number(tracks);
    put_float(60); put_float((frames - 1) / 60.0);
    put_number(leaves_outfit);
}
static void put_track(uint32_t moves, uint32_t target, uint32_t keys) { put_number(moves); put_number(target); put_number(keys); }

/* Some of them move what nothing reads yet: a way, whether a thing is seen, and a camera. The last goes to where no bone is. */
static void put_clip_tracks(enum made_up_clip clip, int moonlit)
{
    if (moonlit) {
        if (clip == TURN) { put_track(0, 1, 5); for (int i = 0; i < 5; i++) put_floats(3, (double[]){ 0, 1, 0.1 * i }); }
        if (clip == STAND_OTHER || clip == TURN) { put_track(0, 2, 1); put_floats(3, (double[]){ 0, -0.7, 0 }); }
        return;
    }
    switch (clip) {
    case WALK:
        put_track(0, 1, 3);
        for (int i = 0; i < 3; i++) put_floats(3, (double[]){ 0, 1 + 0.1 * i, 0 });
        put_track(8, 0, 2);
        for (int i = 0; i < 2; i++) put_floats(9, (double[]){ 0, 0, 0, 0, 0, 0, 1, 1, 0 });
        put_track(4, 0, 1); put_floats(3, (double[]){ 1, 2, 3 });
        put_track(7, 99, 1); put_float(1);
        break;
    case STAND: put_track(0, 1, 1); put_floats(3, (double[]){ 0, 1, 0 }); break;
    case STAND_OTHER: put_track(0, 1, 1); put_floats(3, (double[]){ 0, 1.5, 0 }); break;    /* it is not the one in which she stands: the first is */
    default: put_track(1, 1, 1); put_floats(4, (double[]){ 0, 1, 0, 0 });
    }
}

/* ---- For swinging, looking and driving: nobody knows yet what most of it says, so it is numbers that count up ---- */

static uint32_t counted;
static void put_counted(int count) { for (int i = 0; i < count; i++) put_number(counted++); }

static void put_cloth(const char *name, uint32_t nodes, uint32_t bumps, uint32_t links, uint32_t limits)
{
    put_words(name, 64);
    put_number(nodes); put_number(bumps); put_number(links); put_number(limits);
    put_counted(4);
    put_counted((int)(nodes * 19 + bumps * 9 + links * 4 + limits * 8));
}
static void put_cloths(void)    /* two; the first has all four lists */
{
    counted = 1000;
    put_counted(3);
    put_cloth("Skirt", 3, 2, 2, 1);
    put_cloth("Hair", 1, 0, 0, 0);
}
static void put_looking(void) { put_counted(10); }
static void put_steps(void) { put_counted(36); }

static void put_state(const char *name, uint32_t clip, uint32_t frames, uint32_t extras)
{
    put_words(name, 64);
    put_number(clip); put_number(2); put_number(1); put_number(frames); put_number(extras);
    for (uint32_t i = 0; i < frames + 4 * extras; i++) put_number(7 * i + frames);
}
static void put_move(uint32_t from, uint32_t to, uint32_t which)
{
    put_number(from); put_number(which); put_number(which + 1);
    put_number(0); put_number(100 + which); put_number(which % 3);
    put_number(to);
    for (uint32_t i = 0; i < 5; i++) put_float(which + 0.1 * i);
}

/* What is left of it in the new files: three states and what leads from one to another. */
static void put_rest(const enum made_up_clip *order)
{
    put_cloths();
    put_looking();
    put_number(3); put_number(4);
    put_steps();
    put_state("Idle", place_among(order, STAND), 61, 0);
    put_state("Walk_Loop", place_among(order, WALK), 3, 0);
    put_state("TurnAround", place_among(order, TURN), 2, 0);
    put_move(0, 1, 1);
    put_move(0, 2, 3);
    put_move(1, 2, 6);
    put_move(2, 0, 8);
}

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

/* Writes the file's head, and gives back the checksum in it. */
static uint32_t close_file(const char *mark, uint32_t version)
{
    uint32_t head[3] = { version, (uint32_t)file_size, made_up_checksum(file_bytes + 20, file_size - 20) };
    memcpy(file_bytes, mark, 8);
    memcpy(file_bytes + 8, head, sizeof head);
    return head[2];
}
static const char HER_MARK[] = "SUN BODY", OUTFIT_MARK[] = "SUN OUTF", DANCE_MARK[] = "SUN DANC";
enum { MADE_UP_VERSION = 1 };

enum { RED_CYAN_V = 0, GREEN_YELLOW_V = 1 };
enum made_up_fault { NO_FAULT, BONE_THAT_IS_NOT_THERE, NO_STANDING };

/* All that is seen of her, from the bones to the shapes. */
static void put_body(int who, int seen, enum made_up_fault fault)
{
    const struct made_up *her = &MADE_UP[who];
    uint32_t shown = seen ? 1 : 0;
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
}

static void put_names(int who, const char *outfit) { put_words(MADE_UP[who].in_the_game, 64); put_words(outfit, 64); }
static void put_counts(uint32_t clips) { put_number(4); put_number(1); put_number(1); put_number(6); put_number(1); put_number(clips); put_number(2); }

static uint32_t build_character(int who, int seen, enum made_up_fault fault)
{
    file_size = 20;    /* the file's head is written last */
    put_names(who, "Default");
    put_counts(CLIPS);
    put_body(who, seen, fault);
    for (int i = 0; i < CLIPS; i++) {
        enum made_up_clip c = IN_DEFAULT[i];
        int then = followed_by(c);
        put_clip(HER_CLIPS[c].name, fault == NO_STANDING ? 5 : HER_CLIPS[c].use, HER_CLIPS[c].goes_round, then < 0 ? UINT32_MAX : place_among(IN_DEFAULT, then),
                 HER_CLIPS[c].frames, HER_CLIPS[c].tracks, 0);
        put_clip_tracks(c, 0);
    }
    put_rest(IN_DEFAULT);
    return close_file(HER_MARK, MADE_UP_VERSION);
}

/* How far aside of MADE_UP a new try at the dance takes her, in m. */
static double new_try;

enum { DANCE_TRACKS = 5 };
static void put_dance_tracks(int who)
{
    const struct made_up *her = &MADE_UP[who];
    put_track(0, 1, DANCE_FRAMES);
    for (int i = 0; i < DANCE_FRAMES; i++) put_floats(3, (double[]){ her->from[0] + her->goes[0] * i / 60 + new_try, 1, her->from[1] + her->goes[1] * i / 60 });
    put_track(1, 2, DANCE_FRAMES);    /* a quarter round z: up becomes -x */
    for (int i = 0; i < DANCE_FRAMES; i++) put_floats(4, (double[]){ 0, 0, i < 120 ? 0 : 0.70710678, i < 120 ? 1 : 0.70710678 });
    put_track(0, 3, DANCE_FRAMES);
    for (int i = 0; i < DANCE_FRAMES; i++) put_floats(3, (double[]){ i < 120 ? 0 : 0.4, -0.6, 0 });
    put_track(3, 0, DANCE_FRAMES);
    for (int i = 0; i < DANCE_FRAMES; i++) put_float(i < 120 ? 0 : 1);
    put_track(7, 99, 2); put_float(1); put_float(0);    /* what is seen of a thing that is no bone; nothing reads it yet */
}

/* In Moonlit, only what the default outfit has not: the ribbon. Dracaene's lets it be. */
static uint32_t moonlit_dance_tracks(int who) { return who == DRACAENE ? 0 : 1; }
static void put_moonlit_dance_tracks(int who)
{
    if (!moonlit_dance_tracks(who)) return;
    put_track(0, 2, DANCE_FRAMES);
    for (int i = 0; i < DANCE_FRAMES; i++) put_floats(3, (double[]){ i < 120 ? 0 : 0.4, -0.8, 0 });
}

/* made_for: the checksum of her file, or of that of her outfit. */
static void begin_dance(uint32_t made_for, uint32_t frames, uint32_t tracks, uint32_t leaves_outfit)
{
    file_size = 20;
    put_number(made_for); put_number(frames); put_number(tracks);
    put_float(60); put_float((frames - 1) / 60.0);
    put_number(leaves_outfit);
}
static void build_dance(int who, uint32_t made_for)
{
    begin_dance(made_for, DANCE_FRAMES, DANCE_TRACKS, 0);
    put_dance_tracks(who);
    close_file(DANCE_MARK, MADE_UP_VERSION);
}
static void build_moonlit_dance(int who, uint32_t made_for)
{
    begin_dance(made_for, DANCE_FRAMES, moonlit_dance_tracks(who), 1);
    put_moonlit_dance_tracks(who);
    close_file(DANCE_MARK, MADE_UP_VERSION);
}

/* What is seen of her in Moonlit. What it shares with the default outfit is in another order here: first its counts, then of each bone, texture and
 * shape which of that file it is; the same of the clips has to follow, before the rest. */
static void put_moonlit_counts(uint32_t clips)
{
    static const int32_t SHARED[] = { 0, 1, -1, 3, 2, -1,    -1, 0,    -1, -1, 0 };    /* bones, textures, shapes */
    put_number(6); put_number(2); put_number(2); put_number(6); put_number(3); put_number(clips); put_number(2);
    put(SHARED, sizeof SHARED);
}
static void put_moonlit_body(int who, int seen)
{
    const struct made_up *her = &MADE_UP[who];
    uint32_t shown = seen ? 1 : 0;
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
    put_shape("Nothing either", 5, 0);
    put_shape("Out", 5, 0.2);
}

/* Her Moonlit outfit, which goes with the file of hers that has this checksum. */
static uint32_t build_outfit(int who, int seen, uint32_t goes_with)
{
    file_size = 20;
    put_names(who, "Moonlit");
    put_number(goes_with);
    put_moonlit_counts(CLIPS);
    for (int i = 0; i < CLIPS; i++) put_number(place_among(IN_DEFAULT, IN_MOONLIT[i]));
    put_moonlit_body(who, seen);
    for (int i = 0; i < CLIPS; i++) {
        enum made_up_clip c = IN_MOONLIT[i];
        int then = followed_by(c);
        put_clip(HER_CLIPS[c].name, HER_CLIPS[c].use, HER_CLIPS[c].goes_round, then < 0 ? UINT32_MAX : place_among(IN_MOONLIT, then),
                 HER_CLIPS[c].moonlit_frames, HER_CLIPS[c].moonlit_tracks, HER_CLIPS[c].leaves_outfit);
        put_clip_tracks(c, 1);
    }
    put_rest(IN_MOONLIT);
    return close_file(OUTFIT_MARK, MADE_UP_VERSION);
}

static void write_file(const wchar_t *folder, const wchar_t *name, const void *bytes, size_t size)
{
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%s", folder, name);
    FILE *file = _wfopen(path, L"wb");
    if (!file || fwrite(bytes, 1, size, file) != size) { printf("cannot write %ls\n", path); exit(1); }
    fclose(file);
}

/* Her file and that of her Moonlit outfit, which goes with it, and her dance in both. */
static void write_character(const wchar_t *folder, int who, int seen, enum made_up_fault fault)
{
    uint32_t hers = build_character(who, seen, fault);
    write_file(folder, MADE_UP[who].file, file_bytes, file_size);
    build_dance(who, hers);
    write_file(folder, MADE_UP[who].dance, file_bytes, file_size);
    uint32_t outfit = build_outfit(who, seen, hers);
    write_file(folder, MADE_UP[who].moonlit, file_bytes, file_size);
    build_moonlit_dance(who, outfit);
    write_file(folder, MADE_UP[who].moonlit_dance, file_bytes, file_size);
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
#define IN_HER_FOLDER "6_characters_and_dance/"
#define HER_FILE_LINES(name) "file " IN_HER_FOLDER name ".character\ndance " IN_HER_FOLDER name ".dance\n"
#define HER_LINES(name) HER_FILE_LINES(name) "outfit " IN_HER_FOLDER name ".Moonlit.outfit\noutfit-dance " IN_HER_FOLDER name ".Moonlit.dance\n"
static const char DANCE_TEXT[] =
    "name Made up\nsong 1_source/song.wav\nvideo 1_source/rehearsal.mp4\ntempo 120\nbeats 4\nfirst-bar 0.5\n"
    "begins 0.5\nsection 1-1 open One\nsection 2-2 okayish Two\n"
    "dancer Eldreda\nmark 1 -0.85\n" HER_LINES("Eldreda")
    "dancer Lindverne\nmark -1 -0.85\n" HER_LINES("Lindverne")
    "dancer Dracaene\nmark 0 0\n" HER_LINES("Dracaene");

static void write_dance(const wchar_t *folder) { write_file(folder, L"dance.txt", DANCE_TEXT, sizeof DANCE_TEXT - 1); }
