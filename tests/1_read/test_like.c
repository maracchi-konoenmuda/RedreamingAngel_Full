/* test_like.c: has an earlier reading of a made-up dance read again by its outlines, and compared.
 * In:     build/tools/read.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "made_up_dance.h"

enum { BEGINS = 130 };                 /* 2.167 s, as the made-up section begins */
static const char *const WAY_NAMES[3] = { "", "-mirror", "-wide" };

static void list(const char *name, const char *kind, const char *shape, const void *all, size_t size)    /* a list as numpy writes it */
{
    char head[256];
    int length = sprintf_s(head, sizeof head, "{'descr': '%s', 'fortran_order': False, 'shape': (%s), }", kind, shape);
    while ((10 + length + 1) % 64) head[length++] = ' ';
    head[length++] = '\n';
    uint16_t written = (uint16_t)length;
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%hs.npy", at(L"lists"), name);
    FILE *file = _wfopen(path, L"wb");
    if (!file) exit(9);
    fwrite("\x93NUMPY\x01\0", 1, 8, file);
    fwrite(&written, 2, 1, file);
    fwrite(head, 1, length, file);
    fwrite(all, 1, size, file);
    fclose(file);
}
static void pack(const char *name, const char *lists)
{
    char command[1024];
    sprintf_s(command, sizeof command, "cd /d %ls\\lists && %%SystemRoot%%\\System32\\tar.exe -a -c -f \"..\\earlier\\Part\\%s.zip\" %s", HERE, name, lists);
    wchar_t zip[MAX_PATH], npz[MAX_PATH];
    if (system(command)) exit(9);
    swprintf_s(zip, MAX_PATH, L"%s\\%hs.zip", at(L"earlier\\Part"), name);
    swprintf_s(npz, MAX_PATH, L"%s\\%hs.npz", at(L"earlier\\Part"), name);
    if (!MoveFileExW(zip, npz, MOVEFILE_REPLACE_EXISTING)) exit(9);
    empty(L"lists");
    make(L"lists");
}

/* arm: how much further, in radians, the left arm was raised in the earlier reading, in the frames of the video from .. to. late: by how many frames it is late. */
struct change { double arm; int from, to, late; };
static void write_body(int who, int way, struct change change)
{
    static float places[FRAMES][JOINT_COUNT][3], points[FRAMES][JOINT_COUNT][3], still[JOINT_COUNT][3];
    static double turns[FRAMES][JOINT_COUNT][4];
    static uint32_t names[JOINT_COUNT][18];
    char name[64], shape[64];
    memset(names, 0, sizeof names);
    for (int f = 0; f < FRAMES; f++) {
        double place[JOINT_COUNT][3], turned[JOINT_COUNT][4];
        int frame = BEGINS + f;
        arm_off = frame >= change.from && frame <= change.to ? change.arm : 0;
        pose_of(who, frame + change.late, way, place, turned);
        arm_off = 0;
        for (int j = 0; j < JOINT_COUNT; j++) {
            int to = way == MIRROR ? other_side(j) : j;
            for (int i = 0; i < 3; i++) places[f][to][i] = (float)(way == MIRROR && !i ? -place[j][i] : place[j][i]);
            for (int i = 0; i < 4; i++) turns[f][to][i] = way == MIRROR && (i == 1 || i == 2) ? -turned[j][i] : turned[j][i];
        }
    }
    for (int j = 0; j < JOINT_COUNT; j++) {
        for (int i = 0; JOINTS[j][i]; i++) names[j][i] = JOINTS[j][i];
        for (int i = 0; i < 3; i++) still[j][i] = BONES[j][i] + (j ? still[PARENTS[j]][i] : 0);
    }
    sprintf_s(shape, sizeof shape, "%d,", JOINT_COUNT);
    list("names", "<U18", shape, names, sizeof names);
    sprintf_s(shape, sizeof shape, "%d, 3", JOINT_COUNT);
    list("still", "<f4", shape, still, sizeof still);
    sprintf_s(shape, sizeof shape, "%d, %d, 3", FRAMES, JOINT_COUNT);
    list("camera", "<f4", shape, places, sizeof places);
    list("points", "<f4", shape, points, sizeof points);
    sprintf_s(shape, sizeof shape, "%d, %d, 4", FRAMES, JOINT_COUNT);
    list("turned", "<f8", shape, turns, sizeof turns);
    sprintf_s(name, sizeof name, "%s%s-joints", who == ADA ? "Ada" : "Bea Two", WAY_NAMES[way]);
    pack(name, "names.npy still.npy camera.npy points.npy turned.npy");
}
static void write_outlines(void)    /* Bea first */
{
    static uint8_t bits[FRAMES][2][HIGH][WIDE / 8];
    char shape[64];
    for (int f = 0; f < FRAMES; f++)
        for (int place = 0; place < 2; place++) {
            struct rectangle r = outline_at(place ? ADA : BEA, BEGINS + f);
            for (int y = r.top; y < r.bottom; y++) for (int x = r.left; x < r.right; x++) bits[f][place][y][x / 8] |= 0x80 >> x % 8;
        }
    sprintf_s(shape, sizeof shape, "%d, 2, %d, %d", FRAMES, HIGH, WIDE / 8);
    list("masks", "|u1", shape, bits, sizeof bits);
    pack("outlines-sam2", "masks.npy");
}

static int like(const char *order, const char *from)
{
    char options[512];
    sprintf_s(options, sizeof options, "--like %ls --from %s --order \"%s\"", at(L"earlier\\Part"), from, order);
    return run_with("", options);
}
static void change_ada(struct change change) { for (int way = 0; way < 3; way++) write_body(ADA, way, change); }

int wmain(int count, wchar_t **words)
{
    int code = play(count, words);
    if (code >= 0) return code;
    const struct change NONE = { 0 };
    set_up();
    make(L"earlier");
    make(L"earlier\\Part");
    empty(L"lists");
    make(L"lists");
    empty(L"data\\7_read_again\\Part");
    write_text(L"data\\7_read_again\\who-is-who.txt", "");    /* not needed: the outlines have their names already */
    write_outlines();
    change_ada(NONE);
    for (int way = 0; way < 3; way++) write_body(BEA, way, NONE);

    check(like("Bea Two,Ada", "2.1667") == 0 && says("It is the same as the earlier reading, within the limit."), "what comes out the same is told to be the same");
    check(!calls("people ") && calls("body ") == 6 && calls("pictures into files 100") == 1, "the outlines are the earlier ones, and only the bodies are read");
    check(says("Ada, as filmed:") && says("Ada, mirrored:") && says("Ada, wider:") && says("Bea Two, made one:") && is_there(L"data\\7_read_again\\Part\\compared.txt"), "each way is compared, and what was made of them");
    check(!says("NOT THE SAME") && !says("up to"), "and nothing is off");

    change_ada((struct change){ 0.012, 0, 999, 0 });    /* 0.69 degrees: joints up to 7 mm off, and none far */
    check(like("Bea Two,Ada", "2.1667") == 1 && says("It is NOT the same") && says("degrees (limit 0.5), all within 0.688 (limit 5): NOT THE SAME") && says("compared.txt says where"), "a small difference everywhere is not the same");
    check(!calls("body "), "and to compare again nothing is read again");
    change_ada((struct change){ 0.004, 0, 999, 0 });    /* 0.23 degrees */
    check(like("Bea Two,Ada", "2.1667") == 0, "a quarter of a degree is within the limit");
    change_ada((struct change){ 0, 0, 0, 1 });
    check(like("Bea Two,Ada", "2.1667") == 1, "a reading that is one frame late is not the same");
    change_ada((struct change){ 0.2, 150, 151, 0 });
    check(like("Bea Two,Ada", "2.1667") == 1 && says("2.500 to 2.517 s: up to 11.5 degrees, WHERE THE EARLIER READING IS NOT IN DOUBT"), "a large difference for a moment is not the same, and the moment is told");
    change_ada((struct change){ 0.2, 202, 203, 0 });
    check(like("Bea Two,Ada", "2.1667") == 0 && says("3.367 to 3.383 s: up to 11.5 degrees, where the earlier reading is in doubt"), "where the reading is in doubt it may be, and is told");
    change_ada(NONE);
    write_body(ADA, CROP, (struct change){ -2.0, APART_FROM, APART_TO, 0 });    /* so the earlier three ways agree, and only the new ones do not */
    check(like("Bea Two,Ada", "2.1667") == 1 && says("3.333 to 3.417 s") && says("WHERE THE EARLIER READING IS NOT IN DOUBT"), "a new reading does not excuse itself by its own doubts");
    change_ada(NONE);

    check(like("Ada,Bea Two", "2.1667") == 1 && says("holds a reading of other frames"), "outlines that were named otherwise are not taken again");
    check(like("Bea Two", "2.1667") == 1 && says("--order has to name each dancer"), "each dancer has to be named");
    check(like("Ada,Ada", "2.1667") == 1 && says("--order has to name each dancer"), "and only once");
    check(like("Bea Two,Ada", "2.5") == 1 && says("holds a reading of other frames"), "one that begins elsewhere is not the same reading");
    check(like("Bea Two,Ada", "6") == 1 && says("holds a reading of other frames"), "nor one beyond the end of the video");
    empty(L"data\\7_read_again\\Part");
    check(like("Bea Two,Ada", "6") == 1 && says("the video has only 40 of the 100 frames of the earlier reading."), "the video has to reach as far");
    DeleteFileW(at(L"earlier\\Part\\Ada-wide-joints.npz"));
    empty(L"data\\7_read_again\\Part");
    check(like("Bea Two,Ada", "2.1667") == 1 && says("Ada-wide-joints.npz is not there"), "an earlier reading that is missing is told");
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
