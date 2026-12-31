/* test_maps_told.c: paints depth and facing maps of three made-up dancers, has ours stand as they do or a little otherwise, and looks at what the check tells of it.
 * In:     build/tools/check.exe
 * Out:    what was wrong; ends with 1 if anything was
 *
 * The dancers of the video stand still, so one painted picture serves for all; ours are moved. */
#define FOLDER "build\\tests\\maps_told"
#include "run_check.h"
#include "../1_maps/made_up_maps.h"

enum { MAP_WIDE = 1920, MAP_HIGH = 1080, FIRST_MAP = 270, LAST_MAP = 510 };    /* frames of the timeline: the second section */
enum { FROM = 320, UNTIL = 380 };                       /* frames of the dance in which ours is otherwise */
static const char REACH[] = "too far to the back", ANY_PLACE[] = "by the maps", NOT_LOOKED[] = "    not looked at";
static const char MAPS_LINE[] = "maps maps.txt\nhands-read made-up.hands\n";

/* ---- What the maps show ---- */

static const double SCALE_A = 0.5, SCALE_B = 1.6094379124341003;    /* 5 m in the middle of the range, which goes from 3.03 to 8.24 m */
static double far_away[MAP_HIGH][MAP_WIDE];             /* m; 0: beyond the range */
static uint8_t faces[MAP_HIGH][MAP_WIDE][3];

static void seen_way(const double way_there[3], double to[3])    /* a direction on the stage, as the camera sees it */
{
    double from[3], end[3];
    seen_by_camera((double[]){ 0, 0, 0 }, from);
    seen_by_camera(way_there, end);
    for (int k = 0; k < 3; k++) to[k] = end[k] - from[k];
}
static void face(int x, int y, const double seen[3])    /* the file has right, up and to the camera as red, green and blue */
{
    const double to[3] = { -seen[2], -seen[1], seen[0] };
    for (int k = 0; k < 3; k++) faces[y][x][k] = (uint8_t)lround(127.5 + 127.5 * to[k]);
}
static void paint_floor(void)
{
    double up[3], at[3], mark[3] = { 0, 0, 0 };
    seen_way((double[]){ 0, 1, 0 }, up);
    seen_by_camera(mark, at);
    for (int y = 0; y < MAP_HIGH; y++) for (int x = 0; x < MAP_WIDE; x++) {
        const double ray[3] = { (x + 0.5 - MIDDLE[0]) / FOCAL, (y + 0.5 - MIDDLE[1]) / FOCAL, 1 };
        const double z = (at[0] * up[0] + at[1] * up[1] + at[2] * up[2]) / (ray[0] * up[0] + ray[1] * up[1] + ray[2] * up[2]);
        far_away[y][x] = z > 0 && z < 8 ? z : 0;
        face(x, y, z > 0 && z < 8 ? up : (double[]){ 0, 0, -1 });
    }
}
/* A stick with round ends, of a dancer who stands on that mark. looks: which way all of it faces; NULL for as a stick does, which is towards the camera here. */
static void paint(int who, const float a[3], const float b[3], double thick, const double *looks)
{
    double p[3], q[3], way_seen[3] = { 0, 0, -1 };
    seen_by_camera((double[]){ a[0] + MADE_UP[who].mark[0], a[1], a[2] + MADE_UP[who].mark[1] }, p);
    seen_by_camera((double[]){ b[0] + MADE_UP[who].mark[0], b[1], b[2] + MADE_UP[who].mark[1] }, q);
    if (looks) seen_way(looks, way_seen);
    const double px = p[0] / p[2] * FOCAL + MIDDLE[0], py = p[1] / p[2] * FOCAL + MIDDLE[1], dx = q[0] / q[2] * FOCAL + MIDDLE[0] - px, dy = q[1] / q[2] * FOCAL + MIDDLE[1] - py;
    const double round = thick * FOCAL / fmin(p[2], q[2]) + 1;
    for (int y = max(0, (int)(fmin(py, py + dy) - round)); y <= min(MAP_HIGH - 1, (int)(fmax(py, py + dy) + round)); y++)
        for (int x = max(0, (int)(fmin(px, px + dx) - round)); x <= min(MAP_WIDE - 1, (int)(fmax(px, px + dx) + round)); x++) {
            const double along = fmin(1, fmax(0, ((x + 0.5 - px) * dx + (y + 0.5 - py) * dy) / (dx * dx + dy * dy + 1e-9))), z = p[2] + (q[2] - p[2]) * along;
            const double off = hypot(x + 0.5 - px - dx * along, y + 0.5 - py - dy * along) * z / FOCAL;
            if (off >= thick) continue;
            const double skin = z - sqrt(thick * thick - off * off);
            if (far_away[y][x] && far_away[y][x] <= skin) continue;
            far_away[y][x] = skin;
            face(x, y, way_seen);
        }
}

static const float HAND_WIDE = 0.03f, HAND_LONG = 0.09f;    /* m; a hand hangs, and shows its palm to the camera with the thumb outwards */
static void hand_roots(const float wrist[3], int right, double turned_by, float index[3], float little[3])    /* turned_by: degrees, round its length */
{
    const double outwards = right ? 1 : -1, c = cos(turned_by * 3.14159265358979 / 180), s = sin(turned_by * 3.14159265358979 / 180);
    for (int k = 0; k < 3; k++) index[k] = little[k] = wrist[k];
    index[0] += (float)(outwards * HAND_WIDE * c); index[2] += (float)(HAND_WIDE * s);
    little[0] -= (float)(outwards * HAND_WIDE * c); little[2] -= (float)(HAND_WIDE * s);
    index[1] -= HAND_LONG; little[1] -= HAND_LONG;
}
static int only_two = 0;                                /* Dracaene is not painted: the wall is seen where she is read */
static void paint_all(void)
{
    static const int LIMBS[][2] = { { L_SHOULDER_SEEN, L_ELBOW_SEEN }, { L_ELBOW_SEEN, L_WRIST_SEEN }, { R_SHOULDER_SEEN, R_ELBOW_SEEN }, { R_ELBOW_SEEN, R_WRIST_SEEN },
        { L_HIP_SEEN, L_KNEE_SEEN }, { L_KNEE_SEEN, L_FOOT_SEEN }, { R_HIP_SEEN, R_KNEE_SEEN }, { R_KNEE_SEEN, R_FOOT_SEEN }, { L_HIP_SEEN, R_HIP_SEEN }, { L_SHOULDER_SEEN, R_SHOULDER_SEEN },
        { L_SHOULDER_SEEN, L_HIP_SEEN }, { R_SHOULDER_SEEN, R_HIP_SEEN }, { NECK_SEEN, HIPS_SEEN }, { NECK_SEEN, HEAD_SEEN } };
    static const double THICK[] = { 0.055, 0.035, 0.055, 0.035, 0.08, 0.055, 0.08, 0.055, 0.09, 0.07, 0.07, 0.07, 0.09, 0.09 };
    paint_floor();
    for (int who = 0; who < THREE; who++) {
        if (only_two && who == DRACAENE) continue;
        for (int i = 0; i < _countof(LIMBS); i++) paint(who, theirs[who][LIMBS[i][0]][0], theirs[who][LIMBS[i][1]][0], THICK[i], NULL);
        for (int right = 0; right < 2; right++) {
            const float *ankle = theirs[who][right ? R_FOOT_SEEN : L_FOOT_SEEN][0], *ball = theirs[who][right ? R_BALL_SEEN : L_BALL_SEEN][0], *wrist = theirs[who][right ? R_WRIST_SEEN : L_WRIST_SEEN][0];
            const float heel[3] = { ankle[0] - 0.3f * (ball[0] - ankle[0]), 0.04f, ankle[2] - 0.3f * (ball[2] - ankle[2]) }, tip[3] = { ankle[0] + 1.4f * (ball[0] - ankle[0]), 0.04f, ankle[2] + 1.4f * (ball[2] - ankle[2]) };
            float index[3], little[3];
            paint(who, heel, tip, 0.04, NULL);
            hand_roots(wrist, right, 0, index, little);
            const double to_camera[3] = { 0, 0, 1 };
            paint(who, wrist, index, 0.02, to_camera);
            paint(who, wrist, little, 0.02, to_camera);
            paint(who, index, little, 0.02, to_camera);
        }
    }
}
static void write_picture(void)    /* as all maps from FIRST_MAP to LAST_MAP */
{
    static uint16_t depth[MAP_HIGH][MAP_WIDE];
    for (int y = 0; y < MAP_HIGH; y++) for (int x = 0; x < MAP_WIDE; x++) {
        const double v = far_away[y][x] ? fmin(1, fmax(-1, (log(far_away[y][x]) - SCALE_B) / SCALE_A)) : 1;
        depth[y][x] = (uint16_t)lround(1 + 65534 * (v + 1.5) / 3);
    }
    DeleteFileW(L"" FOLDER "\\depth.png");
    DeleteFileW(L"" FOLDER "\\facing.png");
    write_depth(L"" FOLDER "\\depth.png", &depth[0][0], MAP_WIDE, MAP_HIGH);
    write_facing(L"" FOLDER "\\facing.png", &faces[0][0][0], MAP_WIDE, MAP_HIGH);
    for (int f = FIRST_MAP; f <= LAST_MAP; f += 2) for (int which = 0; which < 2; which++) {
        wchar_t name[MAX_PATH];
        swprintf_s(name, MAX_PATH, L"%ls\\%ls-%05d.png", HERE, which ? L"facing" : L"depth", f);
        DeleteFileW(name);
        if (!CreateHardLinkW(name, which ? L"" FOLDER "\\facing.png" : L"" FOLDER "\\depth.png", NULL)) { printf("cannot link %ls\n", name); exit(1); }
    }
}
static void write_scale(void)
{
    enum { MAPS = (LAST_MAP - FIRST_MAP) / 2 + 1 };
    static int64_t frames[MAPS];
    static double a[MAPS], b[MAPS], off[MAPS];
    _Static_assert(MAPS == 121, "as the shapes below say");
    for (int i = 0; i < MAPS; i++) { frames[i] = FIRST_MAP + 2 * i; a[i] = SCALE_A; b[i] = SCALE_B; }
    file_size = 0;
    put_array("frames.npy", "<i8", "(121,)", frames, sizeof frames);
    put_array("a.npy", "<f8", "(121,)", a, sizeof a);
    put_array("b.npy", "<f8", "(121,)", b, sizeof b);
    put_array("off.npy", "<f8", "(121,)", off, sizeof off);
    close_npz(HERE, L"level.npz");
    static const char SAYS[] = "depth maps: " FOLDER "\\depth-<frame, five digits>.png\nfacing maps: " FOLDER "\\facing-<frame, five digits>.png\ncommon scale: " FOLDER "\\level.npz\n";
    write_file(HERE, L"maps.txt", SAYS, strlen(SAYS));
}

/* ---- What the hand model read ---- */

enum { HAND_BONES = 21, SIZES = 3, READ_FRAMES = LAST_MAP - FIRST_MAP + 2, FIRST_READ = 268, NAME_LONG = 64 };
static double hand_turned = 0;                          /* degrees; so far all hands were read turned from the camera */
static int hand_shut = 0;
static void write_hands(void)
{
    static float hands[THREE][2][READ_FRAMES][SIZES][HAND_BONES][3];
    static uint8_t file[sizeof hands + 512];
    static const float WIDE[SIZES] = { 2, 2.5f, 3.1f };
    const int numbers[3] = { FIRST_READ, READ_FRAMES, THREE };
    char names[THREE][NAME_LONG] = { 0 };
    for (int who = 0; who < THREE; who++) {
        strcpy_s(names[who], NAME_LONG, MADE_UP[who].name);
        for (int right = 0; right < 2; right++) for (int i = 0; i < READ_FRAMES; i++) for (int size = 0; size < SIZES; size++) for (int k = 0; k < HAND_BONES; k++) {
            const float wrist[3] = { 0 };
            float index[3], little[3];
            double at[3], seen[3];
            const int finger = (k - 1) / 4, along = (k - 1) % 4;
            hand_roots(wrist, right, hand_turned, index, little);
            for (int c = 0; c < 3; c++) at[c] = !k ? 0 : finger ? index[c] + (little[c] - index[c]) * (finger - 1) / 3 : 0.7 * index[c];
            if (k && finger) at[hand_shut && along > 1 ? 2 : 1] += (hand_shut && along > 1 ? 0.03 : -0.03) * along;
            seen_way(at, seen);
            for (int c = 0; c < 3; c++) hands[who][right][i][size][k][c] = (float)seen[c];
        }
    }
    size_t size = 20;
    memcpy(file + size, numbers, sizeof numbers), size += sizeof numbers;
    memcpy(file + size, WIDE, sizeof WIDE), size += sizeof WIDE;
    memcpy(file + size, names, sizeof names), size += sizeof names;
    memcpy(file + size, hands, sizeof hands), size += sizeof hands;
    const uint32_t head[3] = { 1, (uint32_t)size, made_up_checksum(file + 20, size - 20) };
    memcpy(file, "SUN HAND", 8);
    memcpy(file + 8, head, sizeof head);
    write_file(HERE, L"made-up.hands", file, size);
}

/* ---- Ours ---- */

static void turn_palm(int who, int right, int first, int last, double degrees)
{
    for (int f = first; f <= last; f++) hand_roots(way[who][right ? R_HAND : L_HAND][f], right, degrees, way[who][right ? R_FINGER1 : L_FINGER1][f], way[who][right ? R_FINGER4 : L_FINGER4][f]);
}
static void as_the_video(void)
{
    nothing_wrong();
    for (int who = 0; who < THREE; who++) for (int right = 0; right < 2; right++) turn_palm(who, right, 0, FRAMES - 1, 0);
}
/* How many of a use could be looked at: the first number of its line "7 of 9 could be looked at". */
static int looked_at(const char *use)
{
    const char *from = said, *line = line_with(&from, use, "could be looked at", "");
    const char *number = line ? strstr(line, "to look at; ") : NULL;
    return number ? atoi(number + strlen("to look at; ")) : 0;
}
static int not_looked(const char *why)
{
    const char *from = said, *line = line_with(&from, NOT_LOOKED, why, "");
    return line ? atoi(strrchr(line, ':') + 1) : 0;
}
static const char *const USES[] = { "Shoulders, elbows, wrists and ankles", "Feet that stand", "Open hands", "Chest and hips turned", "Chest tipped", "Shoulders and hips tilted" };

/* ---- The tests ---- */

static int calm_ends_with;
static void as_the_dancers(void)
{
    as_the_video();
    calm_ends_with = look("2");
    int all = 1;
    for (int k = 0; k < _countof(USES); k++) all &= looked_at(USES[k]) > 0;
    check(says("No faults, but places to see", "", "") && all, "each use is looked at");
    check(!says(ANY_PLACE, "", ""), "and where ours stand as the dancers do no place is told");
}

/* The right forearm is 22 cm long, and points so far to the back that the wrist is 20 cm behind where it was. */
static void hand_back(int who)
{
    aside(who, R_HAND, FROM, UNTIL, 0, 0, -0.45);
    turn_palm(who, 1, FROM, UNTIL, 0);
}

static void found(void)
{
    as_the_video();
    hand_back(ELDREDA);
    look("2");
    check(names("20 cm", "Eldreda's right wrist too far to the back", FROM, UNTIL, 6), "a hand 20 cm too far back is found");
    check(says("Eldreda's right wrist", "it was there before", "") == 0 && says("Eldreda's right wrist", "it is ours", ""), "and as the body estimate has it where the maps do, it is told as ours");
    check(!says("Eldreda's left", ANY_PLACE, "") && !says("Lindverne's", ANY_PLACE, "") && !says("Dracaene's", ANY_PLACE, ""), "and nothing of another part");

    as_the_video();
    turn_aside(LINDVERNE, L_FOOT_TURNS, FROM, UNTIL, -30);
    look("2");
    check(names("", "Lindverne's left foot points too far to the right of the picture: 30", FROM, UNTIL, 16), "a foot turned by 30 degrees is found");
    check(!says("Lindverne's right foot", ANY_PLACE, ""), "and not the other one");

    as_the_video();
    turn_palm(DRACAENE, 1, FROM, UNTIL, 40);
    look("2");
    check(names("", "Dracaene's right palm is turned off", FROM, UNTIL, 6) && !says("Dracaene's left palm", ANY_PLACE, ""), "a palm turned by 40 degrees is found, and not the other one");

    as_the_video();
    aside(ELDREDA, L_UPPER_ARM, FROM, UNTIL, 0, 0, 0.09);
    aside(ELDREDA, R_UPPER_ARM, FROM, UNTIL, 0, 0, -0.09);
    look("2");
    check(names("", "Eldreda's chest too far to the left of the picture: -27", FROM, UNTIL, 6) || names("", "Eldreda's chest too far to the right of the picture: 27", FROM, UNTIL, 6), "a chest turned by 27 degrees is found");
    check(!says("Eldreda's hips", ANY_PLACE, ""), "and not the hips");

    as_the_video();
    static const enum bone UPPER[] = { SPINE2, NECK, HEAD, L_UPPER_ARM, R_UPPER_ARM };
    for (int k = 0; k < _countof(UPPER); k++) aside(ELDREDA, UPPER[k], FROM, UNTIL, 0, 0, 0.16);
    look("2");
    check(names("", "Eldreda's chest too far to the front", FROM, UNTIL, 6), "a chest that leans to the front by 20 degrees is found");

    as_the_video();
    aside(DRACAENE, L_THIGH, FROM, UNTIL, 0, 0.05, 0);
    look("2");
    check(names("14 degrees", "Dracaene's hips, the left side too high", FROM, UNTIL, 6), "and so are hips with one side up");
}

static void no_faults(void)
{
    as_the_video();
    hand_back(ELDREDA);
    write_dances();
    more_text = STUDIO_LINE FLOOR_LINE READING_LINE;
    const int without = look_again("2");
    const char *told = strstr(said, "No faults, but places to see");
    static char before[1 << 20];
    strncpy_s(before, sizeof before, said, told ? (size_t)(told - said) : 0);
    check(says("the maps were NOT LOOKED AT", "no line \"maps\"", ""), "without the line it says that the maps were not looked at");
    more_text = STUDIO_LINE FLOOR_LINE READING_LINE "maps maps.txt\nhands-read made-up.hands\n";
    const int with = look_again("2");
    check(with == without && says("Eldreda's right wrist", REACH, "") && !strncmp(said, before, strlen(before)), "what the maps say changes neither what the check ends with nor what it says before");
    check(look_without(L"maps.txt", "2") == without && says("the maps were NOT LOOKED AT", "", ""), "nor does it that there are no maps on this computer");
    check(look_without(L"level.npz", "2") == without && says("the maps were NOT LOOKED AT", "level.npz", ""), "or no scale to them");
    check(look_without(L"depth-00300.png", "2") == without && says("the maps were NOT LOOKED AT", "300", ""), "or that one is gone, which is named");
    check(look_without(L"made-up.hands", "2") == without && says("Open hands", "NOT LOOKED AT", "made-up.hands") && says("Eldreda's right wrist", REACH, ""), "without the hands the palms are not looked at, and all else is");
    write_dances();
    CopyFileW(L"" FOLDER "\\dance.txt", L"" FOLDER "\\before.txt", FALSE);
    look_again("2 --against " FOLDER "\\before.txt");
    check(!says("No faults, but places to see", "", "") && !says("maps", "NOT LOOKED AT", ""), "held against another dance nothing is told of it");
}

static void owner_asked(void)
{
    as_the_video();
    hand_back(ELDREDA);
    more_text = STUDIO_LINE FLOOR_LINE READING_LINE "maps maps.txt\nhands-read made-up.hands\nowner-asked 340-420 Eldreda right-arm behind her back, please\n";
    look("2");
    const char *asked = strstr(said, "as the owner asked for it"), *place = strstr(said, "Eldreda's right wrist too far");
    check(asked && place > asked && says("Eldreda's right wrist", "behind her back, please", "line") && says("Shoulders, elbows", ": 0 places", ""), "what the owner asked for is told apart, with the line that says so, and does not count");
    more_text = STUDIO_LINE FLOOR_LINE READING_LINE "maps maps.txt\nhands-read made-up.hands\nowner-asked 340-420 Eldreda left-arm up\nowner-asked 100-200 Eldreda right-arm up\nowner-asked 340-420 Lindverne right-arm up\n";
    look_again("2");
    check(!says("as the owner asked for it", "", "") && says("Eldreda's right wrist", REACH, ""), "what was asked of another arm, another time or another dancer does not count for it");
    more_text = STUDIO_LINE FLOOR_LINE "owner-asked 340-420 Somebody left-arm up\n";
    check(look_again("2") == CANNOT && says("owner-asked needs when", "", ""), "a line that names nobody is refused");
    more_text = STUDIO_LINE FLOOR_LINE READING_LINE "maps maps.txt\nhands-read made-up.hands\n";
}

/* Eldreda's right wrist is 20 cm off all the while, and each time there is a reason why the maps cannot tell it. */
static void cannot_tell(void)
{
    as_the_video();
    hand_back(ELDREDA);
    look("2");
    const int seen = looked_at(USES[0]), covered = not_looked("may be before it");
    check(seen > 0 && says("Eldreda's right wrist", REACH, ""), "it is found if they can");

    /* An arm of Lindverne's, by the reading, right before it. */
    for (int f = 0; f < FRAMES; f++) for (int k = 0; k < 3; k++) {
        const float there = theirs[ELDREDA][R_WRIST_SEEN][f][k] + (k == 1 ? 0 : (float)(MADE_UP[ELDREDA].mark[k / 2] - MADE_UP[LINDVERNE].mark[k / 2]));
        theirs[LINDVERNE][L_WRIST_SEEN][f][k] = there + (k == 2 ? 0.4f : k == 0 ? -0.05f : 0.02f);
    }
    write_reading();
    look_again("2");
    check(!says("Eldreda's right wrist", ANY_PLACE, "") && not_looked("may be before it") > covered && looked_at(USES[0]) < seen, "a part with somebody's arm before it is told as not looked at");
    they_dance_the_same();

    for (int f = 0; f < FRAMES; f++) theirs[ELDREDA][R_WRIST_SEEN][f][0] += (float)(0.35 * sin(f * 0.2));    /* up to 7 cm a frame, which are 21 pixels */
    write_reading();
    look_again("2");
    check(!says("Eldreda's right wrist", ANY_PLACE, "") && not_looked("it is blurred") > 0, "nor one that goes too fast");
    they_dance_the_same();
    write_reading();

    paint_all();
    const float *wrist = theirs[ELDREDA][R_WRIST_SEEN][0];
    double at[3];
    seen_by_camera((double[]){ wrist[0] + MADE_UP[ELDREDA].mark[0], wrist[1], wrist[2] + MADE_UP[ELDREDA].mark[1] }, at);
    const int x = (int)(at[0] / at[2] * FOCAL + MIDDLE[0]), y = (int)(at[1] / at[2] * FOCAL + MIDDLE[1]);
    for (int v = y - 12; v <= y + 12; v++) for (int u = x - 12; u <= x + 12; u++) far_away[v][u] = 0;
    write_picture();
    look_again("2");
    check(!says("Eldreda's right wrist", ANY_PLACE, "") && not_looked("end of their range") > 0, "nor one at the end of the range");
    paint_all();
    for (int v = y - 12; v <= y + 12; v++) for (int u = x; u <= x + 12; u++) far_away[v][u] = 6;
    write_picture();
    look_again("2");
    check(!says("Eldreda's right wrist", ANY_PLACE, "") && not_looked("an edge goes through it") > 0, "nor one with an edge through it");

    only_two = 1;
    paint_all();
    write_picture();
    as_the_video();
    hand_back(DRACAENE);
    look("2");
    check(!says("Dracaene's", ANY_PLACE, ""), "nor anything of a dancer in whose place the map shows the wall");
    only_two = 0;
    paint_all();
    write_picture();

    as_the_video();
    turn_palm(DRACAENE, 1, FROM, UNTIL, 40);
    hand_turned = 80;
    write_hands();
    look("2");
    check(!says("Dracaene's right palm", ANY_PLACE, "") && not_looked("seen from its edge") > 0 && says("Open hands", "NOTHING could be looked at", ""), "nor a palm that is seen from its edge");
    hand_turned = 0;
    hand_shut = 1;
    write_hands();
    look_again("2");
    check(!says("Dracaene's right palm", ANY_PLACE, "") && not_looked("the hand is not open") > 0, "nor a fist");
    hand_shut = 0;
    write_hands();
}

int main(void)
{
    if (FAILED(CoInitializeEx(NULL, COINIT_MULTITHREADED))) return 1;
    make_folders();
    write_dancers();
    write_camera();
    nothing_wrong();
    they_dance_the_same();
    write_reading();
    write_outlines(0);
    paint_all();
    write_picture();
    write_scale();
    write_hands();
    char lines[512];
    sprintf_s(lines, sizeof lines, "%s%s", STUDIO_LINE FLOOR_LINE READING_LINE, MAPS_LINE);
    more_text = lines;
    as_the_dancers();
    found();
    no_faults();
    owner_asked();
    cannot_tell();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
