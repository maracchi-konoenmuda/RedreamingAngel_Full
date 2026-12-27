/* made_up_reading.h: what the AI models would have read of the made-up dancers in the rehearsal video, and the camera it was filmed with.
 * In:     where to write it, and where their joints are, picture by picture
 * Out:    camera.json; for each dancer a file of joints; the outlines of all three */
#pragma once
#include "made_up_steps.h"

/* Made by Python's zlib: a .npy of 520 pictures with 3 outlines each, 8 rows of 2 bytes, in a stored block, a block of fixed codes and one of its own codes.
 * All outlines are full, but the second one is nearly gone in pictures 120 to 159. */
enum { OUTLINES_SIZE = 25088, OUTLINES_CHECKSUM_LOW = 0xFC26, OUTLINES_CHECKSUM_HIGH = 0x5E5B };
static const uint8_t PACKED_OUTLINES[] = {
    0,44,1,211,254,147,78,85,77,80,89,1,0,118,0,123,39,100,101,115,99,114,39,58,32,39,124,117,49,39,44,32,39,102,111,114,116,114,97,110,
    95,111,114,100,101,114,39,58,32,70,97,108,115,101,44,32,39,115,104,97,112,101,39,58,32,40,53,50,48,44,32,51,44,32,56,44,32,50,41,44,
    32,125,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,32,
    32,32,32,32,32,32,32,32,32,32,32,32,10,223,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,253,255,255,255,255,255,255,255,255,255,255,
    255,255,255,255,255,247,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,253,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,223,255,
    255,255,255,255,255,255,255,255,255,255,255,255,255,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,247,255,255,255,255,255,255,255,255,255,
    255,255,255,255,255,255,254,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,127,255,255,255,255,255,255,255,255,255,255,255,255,255,255,239,255,255,
    255,255,255,255,255,255,255,255,255,255,255,255,255,223,255,255,255,255,255,255,255,255,255,255,255,0,0,0,255,255,250,255,255,255,255,127,255,81,193,111,
    52,254,251,255,4,4,254,18,144,223,79,154,60,186,253,255,191,227,119,32,186,245,247,255,227,87,95,79,192,63,247,9,132,7,122,128,221,39,224,92,
    116,7,18,146,175,39,100,222,63,2,241,67,200,128,253,248,213,19,114,223,63,2,225,139,33,79,32,254,255,17,72,78,223,9,197,199,125,210,210,207,
    63,18,227,151,96,252,253,195,239,221,127,4,162,7,195,195,251,241,75,255,35,53,125,255,195,31,254,239,9,184,239,61,129,240,70,119,239,63,66,229,
    5,161,244,248,23,191,255,127,19,138,63,2,5,2,161,242,225,47,105,193,135,25,222,132,28,88,143,159,255,143,64,120,255,37,177,252,32,232,222,122,
    146,162,23,195,63,251,255,147,86,190,212,19,138,191,253,164,229,183,251,4,194,131,80,121,129,238,160,223,132,202,223,251,164,229,215,251,36,38,127,130,
    14,248,71,192,128,251,248,165,9,241,209,19,76,61,33,245,255,72,44,175,238,147,86,126,254,38,49,189,16,172,175,8,133,231,63,252,234,235,9,20,
    55,24,238,249,78,154,127,49,44,32,84,223,127,39,45,63,16,170,111,72,12,14,12,254,125,66,245,199,63,2,241,249,155,202,245,193,119,2,242,239,
    73,43,175,254,18,202,15,4,218,27,132,10,192,251,36,166,47,130,237,69,18,219,227,127,255,147,230,190,253,164,246,23,222,147,214,126,171,255,79,89,
    123,31,195,128,251,164,197,63,161,254,0,161,242,243,239,127,210,210,215,63,10,235,67,66,233,189,158,196,248,69,151,39,216,223,184,79,90,251,138,144,
    60,161,240,254,77,98,122,251,71,98,247,245,55,137,253,69,146,243,255,126,210,226,155,80,242,253,71,98,248,190,255,79,98,127,252,31,105,245,203,119,
    18,251,23,247,73,180,110,255,127,18,219,251,251,41,11,127,66,237,219,247,20,182,151,191,83,218,30,251,77,89,249,70,40,127,191,39,177,127,241,251,
    63,105,237,109,66,233,17,221,193,132,250,187,245,36,182,151,8,169,39,213,126,130,253,255,247,164,249,247,31,169,227,113,223,73,204,63,127,41,235,31,
    255,37,181,124,250,75,90,127,130,80,251,144,212,241,164,122,82,219,239,127,73,107,15,215,147,88,127,17,108,207,213,147,86,255,51,54,64,32,3,20,
    16,42,95,208,213,19,234,111,160,171,39,20,63,148,154,191,159,68,247,163,7,56,186,126,12,245,4,210,19,134,122,18,195,31,35,66,9,184,159,208,
    120,13,186,122,66,221,61,66,234,127,147,232,223,251,255,73,75,15,239,73,52,159,96,124,125,39,205,253,132,218,147,132,210,67,61,137,254,221,79,98,
    248,19,76,63,4,26,168,132,252,75,40,63,18,170,143,8,185,159,212,244,64,200,191,239,73,116,127,61,137,238,33,212,222,196,112,127,61,137,233,249,
    61,105,249,247,247,127,202,212,215,147,152,254,9,197,47,161,1,75,130,229,51,137,234,9,197,215,119,82,211,219,95,10,253,91,79,90,121,245,143,196,
    249,51,146,199,207,254,146,54,126,249,155,196,249,179,239,36,182,223,255,145,58,190,252,157,196,6,226,123,210,198,91,246,255,39,113,124,247,62,105,253,
    155,247,164,246,247,247,147,56,96,246,143,178,241,14,82,231,119,72,157,94,32,56,223,117,159,180,6,49,33,247,254,37,49,188,255,145,56,126,244,143,
    196,241,234,253,164,206,111,236,167,110,255,130,144,122,66,227,9,176,240,0,0,0,0,255,255,165,155,59,174,195,48,12,4,143,174,163,233,40,58,130,
    74,22,132,168,215,188,38,54,224,193,128,233,20,39,250,241,183,92,210,247,254,127,198,253,253,204,199,120,193,184,126,135,207,233,238,233,77,159,176,189,
    231,252,207,253,188,38,200,239,5,159,211,109,90,111,127,63,126,206,159,242,249,115,252,186,223,241,125,63,7,238,151,4,178,96,62,90,239,249,197,235,
    252,27,158,131,124,95,235,197,247,5,6,253,126,202,255,175,111,249,140,235,206,63,73,222,240,131,151,124,11,38,132,243,46,208,183,1,203,89,123,152,
    82,63,10,198,207,63,208,126,39,217,127,57,123,201,43,23,60,223,251,37,125,15,88,46,104,62,90,112,72,255,79,250,116,190,239,59,96,127,101,245,
    15,252,9,221,23,218,211,118,241,42,175,244,55,224,128,41,28,190,54,84,223,235,45,208,55,186,255,125,157,129,161,188,150,140,63,33,1,6,5,56,
    240,191,33,205,135,240,202,34,255,184,190,207,155,78,93,95,251,193,245,167,116,56,229,224,26,2,198,9,231,9,105,15,19,126,191,193,62,73,159,211,
    197,167,211,196,203,8,40,134,243,31,91,198,119,146,79,74,255,78,241,51,101,188,155,240,251,13,227,146,231,127,110,160,156,57,191,229,183,100,190,112,
    220,124,232,255,226,123,140,250,121,164,131,218,14,239,144,190,96,188,75,233,175,210,201,19,229,59,93,254,64,226,124,221,247,113,120,22,255,159,42,221,
    126,125,17,87,202,247,184,248,53,174,227,51,200,63,161,67,131,4,122,201,252,222,226,71,76,120,44,128,75,23,111,48,255,129,124,231,181,254,250,126,
    78,246,139,247,55,220,249,202,230,235,211,241,55,228,255,150,12,247,132,143,158,227,13,246,82,22,127,31,137,239,202,249,15,210,15,235,111,158,251,61,
    22,15,28,167,47,136,167,134,211,111,130,227,67,94,39,18,130,195,225,143,97,253,123,74,190,118,201,252,50,100,190,147,74,125,209,31,134,148,23,241,
    161,203,226,247,112,246,78,249,196,150,252,39,242,193,41,227,209,114,243,107,190,92,230,159,148,111,15,153,94,239,235,226,231,150,240,59,165,63,196,3,
    28,103,63,203,133,7,140,207,251,74,254,220,242,237,187,199,103,160,191,1,255,25,210,255,29,201,31,76,201,207,109,91,47,218,14,143,13,107,175,213,
    228,55,202,201,159,236,35,100,124,41,123,159,83,198,119,89,95,203,43,19,54,226,199,211,225,99,203,183,210,152,234,135,136,127,210,241,249,200,175,166,
    195,155,83,150,199,75,222,71,52,249,73,196,67,33,227,141,212,175,217,229,187,75,226,243,225,234,151,33,235,173,75,182,59,104,124,92,61,254,162,164,
    190,18,126,236,242,111,84,112,78,137,103,74,186,7,2,244,91,230,75,164,64,91,230,27,83,242,99,84,63,176,124,220,146,231,71,254,44,37,94,29,
    189,120,31,178,252,184,108,189,250,56,255,164,207,27,77,62,49,122,242,123,206,183,165,251,181,120,23,227,55,224,49,91,95,158,178,94,180,100,61,202,
    242,173,228,207,9,191,156,219,171,39,13,138,79,233,248,85,253,127,89,95,34,123,169,166,61,15,89,143,34,125,79,219,223,180,28,158,159,242,126,72,
    161,167,172,7,163,60,137,31,26,110,253,211,44,167,90,62,201,246,31,109,233,174,117,127,96,56,252,176,109,63,194,114,238,119,73,125,94,182,31,174,
    156,127,33,190,52,100,61,113,220,38,222,156,178,159,81,214,155,116,128,146,120,54,110,47,255,180,245,1,2,28,71,226,229,33,221,235,150,245,75,106,
    152,44,169,175,150,127,8,89,207,183,253,226,33,251,123,67,246,235,135,12,95,72,40,44,137,199,86,175,127,43,110,175,62,31,242,254,45,31,187,155,
    124,29,10,164,28,63,95,146,239,67,126,106,187,248,94,178,159,215,246,55,213,237,53,176,33,255,49,36,31,33,249,134,101,251,239,179,89,143,202,230,
    251,23,231,182,26,240,79,143,110,209,124,4,17,132,219,158,191,92,252,35,251,138,219,124,159,69,226,49,20,64,54,227,103,244,242,29,251,190,71,72,
    184,48,228,251,72,200,47,157,166,253,100,171,157,71,251,219,101,243,223,33,251,37,183,171,143,234,247,177,166,179,23,93,127,45,201,223,47,153,95,68,
    239,125,35,253,194,221,145,253,128,18,111,83,188,163,253,78,219,255,56,93,191,149,229,235,102,179,126,170,241,93,201,251,73,135,71,102,179,222,127,100,
    255,117,246,202,133,186,222,62,111,239,125,59,138,127,105,231,147,124,0,229,143,20,191,254,0,
};

enum { PICTURES = 520 };
#define READING_BEGINS "0.3"                                 /* s of the song: picture 0 is 12.4 frames before the dance begins */
static double picture_of_frame_0(void) { return (atof(BEGINS) - atof(READING_BEGINS)) * 60; }
enum { HIPS_SEEN, HEAD_SEEN, L_FOOT_SEEN, R_FOOT_SEEN, L_BALL_SEEN, L_TIP_SEEN, R_BALL_SEEN, R_TIP_SEEN, SEEN };
static const char *const SEEN_NAMES[SEEN] = { "Hips", "Head", "LeftFoot", "RightFoot", "LeftToeBase", "LeftToeEnd", "RightToeBase", "RightToeEnd" };
static const enum bone SEEN_BONES[SEEN] = { PELVIS, HEAD, L_FOOT, R_FOOT, L_TOE, L_TOE, R_TOE, R_TOE };
static float theirs[THREE][SEEN][FRAMES][3];                  /* m; of the dancers in the video, as seen from each one's mark */
static const double FAR_AWAY = 5, HIGH = 1.1, FOCAL = 1500, PITCH = 6, ROLL = 1.5, MIDDLE[2] = { 970, 530 };    /* m, m, pixels, degrees, degrees, pixels */

static void they_dance_the_same(void)
{
    for (int who = 0; who < THREE; who++) for (int i = 0; i < SEEN; i++) for (int f = 0; f < FRAMES; f++) for (int k = 0; k < 3; k++) theirs[who][i][f][k] = way[who][SEEN_BONES[i]][f][k];
}

/* As a camera sees it that stands FAR_AWAY before the stage: x to the right of the picture, y down, z away. */
static void seen_by_camera(const double at[3], double seen[3])
{
    double pitch = PITCH * 3.14159265358979 / 180, roll = ROLL * 3.14159265358979 / 180;
    double x = -at[0], y = -(at[1] - HIGH), z = FAR_AWAY - at[2];
    double y2 = y * cos(pitch) - z * sin(pitch), z2 = y * sin(pitch) + z * cos(pitch);
    seen[0] = x * cos(roll) + y2 * sin(roll);
    seen[1] = -x * sin(roll) + y2 * cos(roll);
    seen[2] = z2;
}

/* ---- A .npz: a .zip of .npy files ---- */

static struct { char name[32]; uint32_t at, packed, size, checksum; uint16_t method; } entries[8];
static int entry_count;
static void put_short(unsigned n) { uint16_t s = (uint16_t)n; put(&s, sizeof s); }
static void put_entry(const char *name, const void *bytes, uint32_t packed, uint32_t size, uint32_t checksum, uint16_t method)
{
    int i = entry_count++;
    strcpy_s(entries[i].name, sizeof entries[i].name, name);
    entries[i].at = (uint32_t)file_size;
    entries[i].packed = packed;
    entries[i].size = size;
    entries[i].checksum = checksum;
    entries[i].method = method;
    put_number(0x04034B50); put_short(45); put_short(0); put_short(method); put_number(0);
    put_number(checksum); put_number(UINT32_MAX); put_number(UINT32_MAX);    /* as numpy has it: the sizes stand in the extra field behind the name */
    put_short((unsigned)strlen(name)); put_short(20);
    put(name, strlen(name));
    put_short(1); put_short(16); put_number(size); put_number(0); put_number(packed); put_number(0);
    put(bytes, packed);
}
static void put_array(const char *name, const char *type, const char *shape, const void *bytes, size_t size)
{
    static uint8_t npy[2 << 20];
    char head[128];
    int length = sprintf_s(head, sizeof head, "{'descr': '%s', 'fortran_order': False, 'shape': %s, }\n", type, shape);
    memcpy(npy, "\x93NUMPY\1", 8);
    npy[7] = 0; npy[8] = (uint8_t)length; npy[9] = 0;
    memcpy(npy + 10, head, (size_t)length);
    memcpy(npy + 10 + length, bytes, size);
    uint32_t all = (uint32_t)(10 + length + size);
    put_entry(name, npy, all, all, made_up_checksum(npy, all), 0);
}
static void close_npz(const wchar_t *name)
{
    uint32_t from = (uint32_t)file_size;
    for (int i = 0; i < entry_count; i++) {
        put_number(0x02014B50); put_short(45); put_short(45); put_short(0); put_short(entries[i].method); put_number(0);
        put_number(entries[i].checksum); put_number(entries[i].packed); put_number(entries[i].size);
        put_short((unsigned)strlen(entries[i].name)); put_short(0); put_short(0); put_short(0); put_short(0); put_number(0); put_number(entries[i].at);
        put(entries[i].name, strlen(entries[i].name));
    }
    uint32_t size = (uint32_t)file_size - from;
    put_number(0x06054B50); put_short(0); put_short(0); put_short((unsigned)entry_count); put_short((unsigned)entry_count); put_number(size); put_number(from); put_short(0);
    write_file(HERE, name, file_bytes, file_size);
    file_size = 0;
    entry_count = 0;
}

/* mirrored: read from the picture turned left to right, so that her left is right. */
static void write_joints(int who, const wchar_t *name, int mirrored)
{
    static float camera[PICTURES][SEEN][3], points[PICTURES][SEEN][3];
    static uint32_t names[SEEN][18];
    memset(names, 0, sizeof names);
    for (int i = 0; i < SEEN; i++) for (int k = 0; SEEN_NAMES[i][k]; k++) names[i][k] = (uint32_t)SEEN_NAMES[i][k];
    for (int p = 0; p < PICTURES; p++) for (int i = 0; i < SEEN; i++) {
        double f = min(max(p - picture_of_frame_0(), 0), FRAMES - 1), share = f - (int)f, at[3], seen[3];
        int before = (int)f, after = min(before + 1, FRAMES - 1), own = mirrored && i >= L_FOOT_SEEN ? (i < L_BALL_SEEN ? L_FOOT_SEEN + R_FOOT_SEEN - i : (i + 2 - L_BALL_SEEN) % 4 + L_BALL_SEEN) : i;
        for (int k = 0; k < 3; k++) at[k] = theirs[who][own][before][k] * (1 - share) + theirs[who][own][after][k] * share;
        at[0] += MADE_UP[who].mark[0];
        at[2] += MADE_UP[who].mark[1];
        seen_by_camera(at, seen);
        if (mirrored) seen[0] = -seen[0];
        for (int k = 0; k < 3; k++) camera[p][i][k] = (float)seen[k];
        points[p][i][0] = (float)(seen[0] / seen[2] * FOCAL + (mirrored ? 1919 - MIDDLE[0] : MIDDLE[0]));
        points[p][i][1] = (float)(seen[1] / seen[2] * FOCAL + MIDDLE[1]);
        points[p][i][2] = 1;
    }
    file_size = 0;
    put_array("names.npy", "<U18", "(8,)", names, sizeof names);
    put_array("points.npy", "<f4", "(520, 8, 3)", points, sizeof points);
    put_array("camera.npy", "<f4", "(520, 8, 3)", camera, sizeof camera);
    close_npz(name);
}
static void write_outlines(int damaged)                      /* damaged: how many of its bytes are wrong */
{
    static uint8_t packed[sizeof PACKED_OUTLINES];
    memcpy(packed, PACKED_OUTLINES, sizeof packed);
    for (int i = 0; i < damaged; i++) packed[150 + i] ^= 1;
    file_size = 0;
    put_entry("masks.npy", packed, sizeof packed, OUTLINES_SIZE, OUTLINES_CHECKSUM_LOW | (uint32_t)OUTLINES_CHECKSUM_HIGH << 16, 8);
    close_npz(L"reading\\outlines.npz");
}
static void write_camera(void)
{
    char text[256];
    int length = sprintf_s(text, sizeof text, "{\"size\": [1920, 1080], \"focal\": %g, \"middle\": [%g, %g],\n \"height\": %g, \"pitch\": %g, \"roll\": %g, \"mirror\": {\"left\": 3, \"along\": 80}}\n",
                           FOCAL, MIDDLE[0], MIDDLE[1], HIGH, PITCH, ROLL);
    write_file(HERE, L"camera.json", text, (size_t)length);
}
static const wchar_t *const JOINTS_OF[THREE] = { L"reading\\Eldreda-joints.npz", L"reading\\Lindverne-joints.npz", L"reading\\Dracaene-joints.npz" };
static void write_reading(void)
{
    for (int who = 0; who < THREE; who++) write_joints(who, JOINTS_OF[who], 0);
    write_joints(ELDREDA, L"reading\\Eldreda-mirror-joints.npz", 1);    /* she was read three ways, Dracaene two, Lindverne once */
    write_joints(ELDREDA, L"reading\\Eldreda-wide-joints.npz", 0);
    write_joints(DRACAENE, L"reading\\Dracaene-mirror-joints.npz", 1);
}

/* What the dance's text says of it all. The outlines are in another order than the dancers. */
#define STUDIO_LINE "studio camera.json\n"
#define READING_LINE "reading 30-510 " READING_BEGINS " reading outlines.npz\n"
