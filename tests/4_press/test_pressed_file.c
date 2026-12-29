/* test_pressed_file.c: writes how a made-up dancer's flesh gives way, reads it again, and gives the reader files that are cut off, damaged or say what cannot be.
 * In:     src/shared/pressed_file.c and what it needs
 * Out:    what was wrong; ends with 1 if anything was */
#include "../../src/shared/pressed_file.c"
#include "../../src/shared/bytes.c"
#include "../../src/shared/reader.c"
#include "../../src/shared/in_memory.c"
#include "../../src/shared/memory.c"
#include "../../src/shared/reason.c"
#include <stdio.h>

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }

#define PLACE L"build\\tests\\pressed file"
#define WHOLE PLACE L"\\whole.pressed"
#define CHANGED PLACE L"\\changed.pressed"

/* ---- A dancer of two parts, and a cage of 4 by 3 by 3 nodes that is pressed in frames 10 to 12 and in frame 20 ---- */

enum { WIDE = 4, HIGH = 3, DEEP = 3, NODES = WIDE * HIGH * DEEP, LAID = 3, FRAMES = 30, TRUNK = 1, MADE_FOR = 0x1234567 };
static const float RATE = 60, NEAR_ENOUGH = 0.0000026f;      /* a second; m: half of a step of the file, and what floats leave out */
static const struct cage_size CAGE = { WIDE, HIGH, DEEP };
static struct file_head her_file = { .version = 1, .checksum = MADE_FOR };
static struct file_part heads[2] = { { .name = "body", .vertices = 50 }, { .name = "dress", .vertices = 20 } };
static struct part parts[2] = { { .head = &heads[0] }, { .head = &heads[1] } };
static const struct character HER = { .file = (const uint8_t *)&her_file, .bone_count = 2, .part_count = 2, .parts = parts };
static const struct danced DANCE = { 0x7654321, 0xABCDEF };
static const struct pressed_point THOSE[LAID] = { { 0, 3, 0, { 0, 0.5f, 1 }, 1 }, { 0, 49, WIDE * HIGH + WIDE + 2, { 0.25f, 0, 0 }, 0.5f }, { 1, 0, 1, { 0, 0, 0 }, 0 } };
static float built[NODES][3], goes[NODES][3];
static char why[REASON_ROOM];

/* How far a node goes in a frame: more nodes from frame to frame, and in frame 20 others. */
static float gone(int frame, int node, int k)
{
    if (frame >= 10 && frame <= 12) return node % 5 <= frame - 10 ? 0.0123456f * (float)(k - 1) + 0.0001f * (float)(node + frame) : 0;
    return frame == 20 && node == NODES - 1 ? -0.1f + 0.05f * (float)k : 0;
}
static const float (*frame_of(int frame))[3]
{
    for (int n = 0; n < NODES; n++) for (int k = 0; k < 3; k++) goes[n][k] = gone(frame, n, k);
    return (const float (*)[3])goes;
}

static struct pressed_writer *begin(void) { return pressed_write(WHOLE, &HER, DANCE, RATE, FRAMES, TRUNK, CAGE, (const float (*)[3])built, THOSE, LAID, why); }
static bool write_whole(void)
{
    struct pressed_writer *w = begin();
    bool right = w != NULL;
    for (int f = 8; f < 22 && right; f++) if (f != 15) right = pressed_write_frame(w, (uint32_t)f, frame_of(f));    /* some of them still, and one left out */
    return w && pressed_write_end(w, why) && right;
}

static bool is_at(const struct pressed_file *f, double frame, float share_of_next)    /* between a frame and the next */
{
    static float is[NODES][3];
    const int before = (int)frame;
    memset(is, 77, sizeof is);                               /* what was there must not shine through */
    if (!pressed_at(f, frame / RATE, 1, is)) return false;
    for (int n = 0; n < NODES; n++) for (int k = 0; k < 3; k++) if (!(fabsf(is[n][k] - mix(gone(before, n, k), gone(before + 1, n, k), share_of_next)) < NEAR_ENOUGH)) return false;
    return true;
}
static bool is_still(const struct pressed_file *f, double seconds)
{
    static float is[NODES][3];
    is[3][1] = 5;
    return !pressed_at(f, seconds, 1, is) && is[3][1] == 5;
}

static void reads_again(void)
{
    int count = 0;
    struct pressed_file *f = pressed_open(WHOLE, &HER, DANCE, why);
    check(f != NULL, "what was written can be read");
    if (!f) { printf("%s\n", why); return; }
    const struct cage_size size = pressed_size(f);
    check(size.wide == WIDE && size.high == HIGH && size.deep == DEEP && pressed_trunk(f) == TRUNK, "the cage and its bone are the same");
    check(!memcmp(pressed_built(f), built, sizeof built), "so is where its nodes are as she was built");
    check(!memcmp(pressed_points(f, &count), THOSE, sizeof THOSE) && count == LAID, "so are the points");
    check(is_at(f, 10, 0) && is_at(f, 11, 0) && is_at(f, 12, 0) && is_at(f, 20, 0), "in each frame the nodes go as far as was said");
    check(is_at(f, 10.25, 0.25f) && is_at(f, 11.5, 0.5f), "between two frames they are in between");
    check(is_at(f, 9.75, 0.75f) && is_at(f, 12.5, 0.5f) && is_at(f, 19.5, 0.5f), "they come from nothing and go back to it within a frame");
    check(is_still(f, 0) && is_still(f, 8.5 / RATE) && is_still(f, 13 / RATE) && is_still(f, 15.0 / RATE) && is_still(f, 21.0 / RATE) && is_still(f, 25 / RATE), "in frames without a touch nothing is said, and nothing written");
    check(is_still(f, -3) && is_still(f, 1000), "nor before the beginning and after the end");
    pressed_close(f);
}

static void fades(void)
{
    static float whole_way[NODES][3], is[NODES][3];
    struct pressed_file *f = pressed_open(WHOLE, &HER, DANCE, why);
    bool right = f && pressed_at(f, 11.5 / RATE, 1, whole_way) && pressed_at(f, 11.5 / RATE, 0.25f, is);
    for (int n = 0; n < NODES && right; n++) for (int k = 0; k < 3; k++) right = right && fabsf(is[n][k] - 0.25f * whole_way[n][k]) < 1e-8f;
    check(right, "if she is in her dance by a quarter only, each node goes a quarter of the way");
    is[3][1] = 5;
    check(f && !pressed_at(f, 11.5 / RATE, 0, is) && is[3][1] == 5, "and if she is not in it any more, nothing is said");
    pressed_close(f);
}
/* A dance is another one if either of its files is: another outfit takes most of its movement from the default one's. */
static void counts_for_one_dance(void)
{
    static const uint8_t OWN[sizeof(struct file_head)] = { [16] = 7 }, DEFAULT[sizeof(struct file_head)] = { [16] = 9 };    /* files of which only the checksum is looked at */
    const struct dance own = { .file = OWN }, in_default = { .file = DEFAULT }, borrowed = { 0 };
    const struct danced first = pressed_danced(&own, NULL), other_outfit = pressed_danced(&own, &in_default), further = pressed_danced(&borrowed, &in_default);
    check(first.own == 7 && first.in_default == 0 && other_outfit.own == 7 && other_outfit.in_default == 9 && further.own == 0 && further.in_default == 9, "a dance is known by its file, and by that of the default outfit if it takes from it");
    static const struct danced OTHERS[] = { { 0x7654321, 0 }, { 0x7654321, 0xABCDEE }, { 0x7654320, 0xABCDEF }, { 0, 0xABCDEF } };
    for (int i = 0; i < _countof(OTHERS); i++) check(!pressed_open(WHOLE, &HER, OTHERS[i], why) && strstr(why, "another dance"), "a file that was worked out for another dance is refused");
}

static void ends_stay(void)
{
    struct pressed_writer *w = begin();
    static float is[NODES][3];
    if (!w) { check(false, "a second file can be written"); return; }
    pressed_write_frame(w, 0, frame_of(20)), pressed_write_frame(w, FRAMES - 1, frame_of(10));
    check(pressed_write_end(w, why), "the first and the last frame can be pressed");
    struct pressed_file *f = pressed_open(WHOLE, &HER, DANCE, why);
    check(f && pressed_at(f, -1, 1, is) && fabsf(is[NODES - 1][0] + 0.1f) < NEAR_ENOUGH && pressed_at(f, 99, 1, is) && fabsf(is[5][0] - gone(10, 5, 0)) < NEAR_ENOUGH, "she waits in the first frame and stays in the last as she is there");
    pressed_close(f);
    w = begin();
    check(w && pressed_write_end(w, why) && (f = pressed_open(WHOLE, &HER, DANCE, why)) != NULL && is_still(f, 0.1), "a dance in which nothing presses is a file too");
    pressed_close(f);
}

/* ---- What must not be written ---- */

static bool writes(const float (*what)[3], uint32_t frame, uint32_t then)
{
    struct pressed_writer *w = begin();
    if (!w) return false;
    const bool right = pressed_write_frame(w, frame, what) && pressed_write_frame(w, then, what);
    return pressed_write_end(w, why) && right;
}
static void refuses_to_write(void)
{
    struct pressed_point wrong[LAID];
    DeleteFileW(WHOLE);
    check(!writes(frame_of(10), 5, 5) && !writes(frame_of(10), 5, FRAMES), "frames that do not come one after another, or after the last, are refused");
    frame_of(10), goes[7][1] = 0.2f;
    check(!writes((const float (*)[3])goes, 5, 6), "so is a node that goes further than the file can say");
    goes[7][1] = NAN;
    check(!writes((const float (*)[3])goes, 5, 6), "and one that goes nowhere");
    memcpy(wrong, THOSE, sizeof wrong);
    wrong[0].vertex = 49;
    check(!pressed_write(WHOLE, &HER, DANCE, RATE, FRAMES, TRUNK, CAGE, (const float (*)[3])built, wrong, LAID, why), "and a point that is there twice");
    check(GetFileAttributesW(WHOLE) == INVALID_FILE_ATTRIBUTES, "and none of them leaves a file");
}

/* ---- What must not be read ---- */

static uint8_t *whole;
static size_t whole_size;

static void read_bytes(void)
{
    FILE *file = _wfopen(WHOLE, L"rb");
    whole = room_for(1 << 20, 1);
    whole_size = file ? fread(whole, 1, 1 << 20, file) : 0;
    if (file) fclose(file);
}
static void put_changed(const uint8_t *bytes, size_t size)
{
    FILE *file = _wfopen(CHANGED, L"wb");
    bool put = file && fwrite(bytes, 1, size, file) == size;
    if (file) fclose(file);
    if (!put) { printf("cannot write %ls\n", CHANGED); exit(1); }
}
static bool opens(const uint8_t *bytes, size_t size)
{
    put_changed(bytes, size);
    why[0] = 0;
    struct pressed_file *f = pressed_open(CHANGED, &HER, DANCE, why);
    pressed_close(f);
    return f != NULL;
}
/* Its head says what is right of it, so that all else has to be looked at. */
static void make_right(uint8_t *bytes, size_t size)
{
    const uint32_t numbers[2] = { (uint32_t)size, file_checksum(bytes + sizeof(struct file_head), size - sizeof(struct file_head)) };
    memcpy(bytes + 12, numbers, sizeof numbers);
}

enum { AT_HEAD = 20, AT_RATE = AT_HEAD + 12, AT_FRAMES = AT_HEAD + 16, AT_TRUNK = AT_HEAD + 20, AT_WIDE = AT_HEAD + 24, AT_LAID_COUNT = AT_HEAD + 36, AT_MOVER_COUNT = AT_HEAD + 40, AT_PRESSED = AT_HEAD + 44,
       AT_BUILT = AT_HEAD + 48, AT_LAID = AT_BUILT + 12 * NODES, AT_MOVERS = AT_LAID + 28 * LAID };

static void refused(size_t at, uint32_t number, const char *says, const char *what)
{
    uint8_t *changed = room_for(whole_size, 1);
    memcpy(changed, whole, whole_size);
    memcpy(changed + at, &number, sizeof number);
    make_right(changed, whole_size);
    const bool right = !opens(changed, whole_size) && strstr(why, says);
    if (!right) printf("it says: %s\n", why);
    check(right, what);
    free(changed);
}
static uint32_t as_number(float value) { uint32_t n; memcpy(&n, &value, sizeof n); return n; }

static void refuses_wrong_numbers(void)
{
    uint32_t movers;
    memcpy(&movers, whole + AT_MOVER_COUNT, sizeof movers);
    const size_t at_frames = AT_MOVERS + 4 * movers;
    refused(AT_HEAD, MADE_FOR + 1, "made for another version of her character's file", "a file for another version of her is refused");
    refused(AT_HEAD + 4, DANCE.own + 1, "another dance", "so is one for another dance");
    refused(AT_RATE, 0, "frames a second", "one without a rate");
    refused(AT_RATE, as_number(-60), "frames a second", "one that goes backwards");
    refused(AT_RATE, as_number(1e6f), "frames a second", "one that is faster than any dance");
    refused(AT_RATE, as_number(NAN), "frames a second", "one whose rate is no number");
    refused(AT_FRAMES, 20, "out of order", "one with a frame after its last");
    refused(AT_TRUNK, 2, "bone 2", "one that goes by a bone that is not there");
    refused(AT_WIDE, 1, "nodes", "a cage without cells");
    refused(AT_WIDE, 0x80000000u, "nodes", "a cage as large as no memory");
    refused(AT_WIDE, 200, "ends in the middle", "a cage that is larger than the file");
    refused(AT_LAID_COUNT, UINT32_MAX, "ends in the middle", "more points than the file has");
    refused(AT_MOVER_COUNT, UINT32_MAX, "ends in the middle", "more nodes that move than the file has");
    refused(AT_PRESSED, UINT32_MAX, "ends in the middle", "more frames than the file has");
    refused(AT_BUILT + 5 * 4, as_number(INFINITY), "nowhere near", "a node at no place");
    refused(AT_LAID, 2, "does not have", "a point of a part that is not there");
    refused(AT_LAID + 28 + 4, 50, "does not have", "a point that its part does not have");
    refused(AT_LAID + 28 + 4, 3, "out of order", "a point that is there twice");
    refused(AT_LAID + 28 + 4, 2, "out of order", "points that are out of order");
    refused(AT_LAID + 8, WIDE - 1, "a cell that is not there", "a cell beyond the last node across");
    refused(AT_LAID + 8, WIDE * (HIGH - 1), "a cell that is not there", "one beyond the last node up");
    refused(AT_LAID + 8, WIDE * HIGH * (DEEP - 1), "a cell that is not there", "one beyond the last node outwards");
    refused(AT_LAID + 12, as_number(1.5f), "not in its cell", "a point beside its cell");
    refused(AT_LAID + 24, as_number(NAN), "not in its cell", "a point whose share is no number");
    refused(AT_MOVERS, NODES, "not there", "a node that is not there");
    refused(AT_MOVERS + 4, 0, "moves twice", "a node that is there twice");
    refused(at_frames, FRAMES, "out of order", "a frame that is not in the dance");
    refused(at_frames + 8, 10, "out of order", "a frame that is there twice");
    refused(at_frames + 4, movers + 1, "more nodes move", "a frame of more nodes than move");
    refused(at_frames + 4, movers, "ends in the middle", "a frame of more nodes than the file has steps for");
    refused(at_frames + 4, 1, "goes on after", "a file that goes on after its last frame");
}

static void refuses_damaged(void)
{
    uint8_t *changed = room_for(whole_size, 1);
    int cut = 0, seen = 0, looked = 0;
    memcpy(changed, whole, whole_size);
    check(opens(changed, whole_size), "unchanged, it can be read");
    for (size_t size = 0; size < whole_size; size += 1 + whole_size / 97) cut += opens(whole, size);
    check(!cut && strstr(why, "cut off"), "cut off anywhere, it is refused");
    for (size_t size = AT_HEAD; size < whole_size; size += 1 + whole_size / 97) {    /* and if its head has been made to agree */
        memcpy(changed, whole, whole_size);
        make_right(changed, size);
        cut += opens(changed, size);
    }
    check(!cut, "even if its head says that it is whole");
    for (size_t at = 0; at < whole_size; at += 1 + whole_size / 97, looked++) {
        memcpy(changed, whole, whole_size);
        changed[at] ^= 0x10;
        seen += !opens(changed, whole_size);
    }
    check(seen == looked, "with any byte another one it is refused");
    memcpy(changed, whole, whole_size), memcpy(changed, "SUN DANC", 8);
    check(!opens(changed, whole_size) && strstr(why, "a dance's file, not"), "a dance is not taken for one");
    free(changed);
}

/* Whatever stands in it: the reader and whoever asks it for a moment keep within what is there. Without a check this would break off. */
static void stands_anything(void)
{
    static const uint32_t ODD[] = { 0, 1, 7, 255, 65536, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, 0x7FC00000, 0xBF800000 };
    enum { PLAIN_FROM = AT_BUILT + 12, UP_TO = AT_MOVERS + 200 };    /* most of the nodes' places and of their steps are passed over: there any number is like any other */
    static float is[MOST_A_SIDE * NODES][3];
    uint8_t *changed = room_for(whole_size, 1);
    int read = 0, refused_ones = 0;
    for (size_t at = AT_HEAD; at < UP_TO; at += 4) for (int i = 0; i < _countof(ODD) && (at < PLAIN_FROM || at >= AT_LAID); i++) {
        memcpy(changed, whole, whole_size), memcpy(changed + at, &ODD[i], 4), make_right(changed, whole_size);
        put_changed(changed, whole_size);
        struct pressed_file *f = pressed_open(CHANGED, &HER, DANCE, why);
        for (int frame = -1; f && frame <= FRAMES; frame++) pressed_at(f, (frame + 0.5) / RATE, 1, is);
        if (f) read++; else refused_ones++;
        pressed_close(f);
    }
    printf("%d files with one odd number: %d can be read, %d are refused\n", read + refused_ones, read, refused_ones);
    check(read && refused_ones, "whatever a number is changed to, the file is read or refused, and nothing breaks");
    free(changed);
}

static void is_named(void)
{
    wchar_t name[64], little[8];
    check(pressed_name(L"12_new/Her.dance", NULL, name, _countof(name)) && !wcscmp(name, L"12_new/Her.dance.pressed"), "it is called as her dance and lies beside it");
    check(pressed_name(L"12_new/Her.dance", L"13_black/more\\Her.Black.outfit", name, _countof(name)) && !wcscmp(name, L"12_new/Her.Black.outfit.pressed"), "of an outfit without a dance it is called as the outfit, and lies beside the dance too");
    check(pressed_name(L"Her.dance", L"Her.Black.outfit", name, _countof(name)) && !wcscmp(name, L"Her.Black.outfit.pressed"), "also without any folder");
    check(!pressed_name(L"Her.dance", NULL, little, _countof(little)), "a name that is too long is refused");
}

int main(void)
{
    CreateDirectoryW(L"build", NULL), CreateDirectoryW(L"build\\tests", NULL), CreateDirectoryW(PLACE, NULL);
    for (int n = 0; n < NODES; n++) built[n][0] = 0.01f * (float)(n % WIDE), built[n][1] = 0.01f * (float)(n / WIDE % HIGH), built[n][2] = 0.01f * (float)(n / WIDE / HIGH);
    check(write_whole(), "a file is written");
    read_bytes();
    reads_again();
    fades();
    counts_for_one_dance();
    refuses_wrong_numbers();
    refuses_damaged();
    stands_anything();
    ends_stay();
    refuses_to_write();
    is_named();
    free(whole);
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
