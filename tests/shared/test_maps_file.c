/* test_maps_file.c: asks made-up depth and facing maps how far away a spot is and which way it looks, and where they cannot say it.
 * In:     src/shared/maps_file.c and what it needs
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#include "../1_maps/made_up_maps.h"
void in_memory_name_it(const wchar_t *part, const wchar_t *path) { (void)part; (void)path; }    /* in place of the memory of make.exe */
#include "../../src/shared/inflate.c"
#include "../../src/shared/maps_file.c"
#include "../../src/shared/memory.c"
#include "../../src/shared/npz.c"
#include "../../src/shared/reason.c"
#undef near
#include "../../src/shared/png.c"

uint32_t file_checksum(const uint8_t *bytes, size_t size) { return made_up_checksum(bytes, size); }

#define HERE L"build\\tests\\maps of a room"
enum { WIDE = 64, TALL = 48 };
static int passed, wrong;
static void check(bool right, const char *what) { if (right) passed++; else { wrong++; printf("FAILED: %s\n", what); } }
static bool about(double is, double should, double by) { return fabs(is - should) <= by; }

static void write_words(const wchar_t *name, const char *words) { write_file(HERE, name, words, strlen(words)); }

static void set_up(void)
{
    static uint16_t depth[TALL][WIDE];
    static uint8_t facing[TALL][WIDE][3];
    static const int64_t FRAMES[] = { 8, 10, 12 };
    static const double A[] = { 0.5, 0.25, 0.5 }, B[] = { 1, 1.5, 1 }, OFF[] = { 0.01, 0.02, 0.2 };
    CreateDirectoryW(L"build\\tests", NULL);
    CreateDirectoryW(HERE, NULL);
    for (int y = 0; y < TALL; y++) for (int x = 8; x < 56; x++) {
        depth[y][x] = x < 16 ? 10923 : x < 24 ? 54613 : x < 32 ? 32768 : x < 40 ? 43691 : 11142;    /* v by hand: -1 and 1, 0, 0.5, and -0.98997 */
        facing[y][x][2] = 255, facing[y][x][1] = 128, facing[y][x][0] = 128;                        /* to the right */
        if (x >= 32) facing[y][x][2] = 128, facing[y][x][1] = 204, facing[y][x][0] = 230;           /* up by 0.6 and to the camera by 0.8 */
    }
    write_depth(HERE L"\\far 00010 m.png", &depth[0][0], WIDE, TALL);
    write_facing(HERE L"\\way 00010.png", &facing[0][0][0], WIDE, TALL);
    write_facing(HERE L"\\far 00008 m.png", &facing[0][0][0], WIDE, TALL);    /* no depth map: it has eight bits and three colors */
    file_size = 0;
    put_array("frames.npy", "<i8", "(3,)", FRAMES, sizeof FRAMES);
    put_array("a.npy", "<f8", "(3,)", A, sizeof A);
    put_array("b.npy", "<f8", "(3,)", B, sizeof B);
    put_array("off.npy", "<f8", "(3,)", OFF, sizeof OFF);
    close_npz(HERE, L"level.npz");
    write_words(L"maps.txt", "Some words about them.\r\n\r\ndepth maps:     build\\tests\\maps of a room\\far <frame, five digits> m.png\r\n"
                             "facing maps:    build\\tests\\maps of a room\\way <frame, five digits>.png\r\ncommon scale:   build\\tests\\maps of a room\\level.npz  \r\n");
    write_words(L"lacks.txt", "depth maps: build\\far.png\n");
}

int main(void)
{
    struct maps maps;
    struct map map;
    char why[REASON_ROOM] = "";
    double far_is = 0, way[3] = { 0 };
    if (FAILED(CoInitializeEx(NULL, COINIT_MULTITHREADED))) return 1;
    set_up();
    check(maps_open(HERE L"\\maps.txt", &maps, why), "the text says where the maps are");
    check(maps_know(&maps, 10) && !maps_know(&maps, 9) && !maps_know(&maps, 14), "there is a map of every second frame only");
    check(!maps_know(&maps, 12) && !map_take(&maps, 12, DEPTH_MAP, &map, why), "a frame in which the room was not found has none");
    check(!map_take(&maps, 9, DEPTH_MAP | FACING_MAP, &map, why) && strstr(why, "frame 9"), "and it says which frame has no map");

    check(map_take(&maps, 10, DEPTH_MAP | FACING_MAP, &map, why), "the maps of a frame are read");
    check(map_distance(&map, 28.7, 3.2, &far_is) == MAP_KNOWS && about(far_is, 4.4817, 0.0005), "a spot in the middle of the range is as far away as the scale of its own frame has it");    /* e to the 1.5 */
    check(map_distance(&map, 32, 47.9, &far_is) == MAP_KNOWS && about(far_is, 5.0784, 0.0005), "and one farther back farther");                                                             /* e to the 0.25 x 0.5 + 1.5 */
    check(map_distance(&map, 7.9, 3, &far_is) == OUTSIDE_THE_CUT && map_distance(&map, 56, 3, &far_is) == OUTSIDE_THE_CUT, "outside the cut it says so");
    check(map_distance(&map, -0.1, 3, &far_is) == OUTSIDE_THE_CUT && map_distance(&map, 30, 48, &far_is) == OUTSIDE_THE_CUT && map_distance(&map, NAN, 3, &far_is) == OUTSIDE_THE_CUT, "and beyond the picture too");
    check(map_distance(&map, 8, 3, &far_is) == END_OF_RANGE && map_distance(&map, 23.9, 3, &far_is) == END_OF_RANGE, "at either end of the range it says so, and gives no distance");
    check(map_distance(&map, 41, 3, &far_is) == MAP_KNOWS, "just inside the end it is known");
    check(map_facing(&map, 9, 9, way) == MAP_KNOWS && about(way[0], 1, 0.01) && about(way[1], 0, 0.01) && about(way[2], 0, 0.01), "what looks to the right does so, at the end of the range as well");
    check(map_facing(&map, 33, 9, way) == MAP_KNOWS && about(way[0], 0, 0.01) && about(way[1], 0.6, 0.01) && about(way[2], 0.8, 0.01) && about(way[0] * way[0] + way[1] * way[1] + way[2] * way[2], 1, 1e-9), "what looks up and to the camera too, 1 long");
    check(map_facing(&map, 3, 9, way) == OUTSIDE_THE_CUT, "outside the cut nothing looks anywhere");
    map_free(&map);

    check(map_take(&maps, 10, FACING_MAP, &map, why) && !map.depth && map_facing(&map, 9, 9, way) == MAP_KNOWS && map_distance(&map, 30, 3, &far_is) == OUTSIDE_THE_CUT, "one of both can be taken alone");
    map_free(&map);
    check(!map_take(&maps, 8, DEPTH_MAP, &map, why) && strstr(why, "far 00008 m.png"), "a picture that is no depth map is refused by its name");
    maps_close(&maps);
    check(!maps_open(HERE L"\\lacks.txt", &maps, why) && strstr(why, "depth maps:"), "a text without the place of the number is refused");
    printf("%d passed, %d failed\n", passed, wrong);
    return wrong != 0;
}
