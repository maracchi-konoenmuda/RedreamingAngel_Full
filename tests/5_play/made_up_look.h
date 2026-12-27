/* made_up_look.h: what the tests of the drawn look share: a character made up of materials and parts, and colors read from a picture.
 * In:     what a test makes up: textures, materials and the places of corners
 * Out:    Eldreda's file, in which she stands still; the colors at places in a picture */
#pragma once
#include "hidden_viewer.h"

/* Where a material's values lie in the file, written out again here on purpose. */
enum { MATERIAL_SIZE = 876, TEXTURE = 64, LAID_OVER = 68, BOTH_SIDES = 72, COLOR = 76, PIECE = 92, LOOK = 108, NORMALS = 112, MADE_OF = 116, FINISH = 120, MATCAPS = 124,
       SKIN = 144, GLOWS = 148, MATCAPS_PAINTED = 152, BUMPS = 156, METALLIC = 160, GLOSSINESS = 164, HIGHLIGHTS = 168, LINE_WIDTH = 172,
       STUFFS_FROM = 180, STUFF_SIZE = 128, FACE_MAP = 820, EYE_COLORS = 824, NOSE_LINE = 828, FADES = 836, SHOWS_THROUGH = 840 };
enum { HALF_SHADOW = 0, SOFTNESS = 12, SHADOW = 16, STREAKS = 28, HIGHLIGHT = 32, REACH = 44, GLOW = 48, STREAK_SOFTNESS = 60, LINE_COLOR = 64, SPOT = 76,
       RIM = 80, MATCAP_OPACITY = 92, SUN = 96, MATCAP_STRENGTH = 108, MATCAP_TINT = 112, MATCAP_BLEND = 124 };

static uint8_t material[MATERIAL_SIZE];
static void set_number(size_t at, uint32_t n) { memcpy(material + at, &n, sizeof n); }
static void set_float(size_t at, double f) { float value = (float)f; memcpy(material + at, &value, sizeof value); }
static void set_three(size_t at, double r, double g, double b) { set_float(at, r); set_float(at + 4, g); set_float(at + 8, b); }
static size_t stuff(int number, size_t at) { return STUFFS_FROM + (size_t)number * STUFF_SIZE + at; }

/* Without a drawn look, in one step of light, without shine or outline. */
static void plain_material(uint32_t texture)
{
    memset(material, 0, sizeof material);
    memcpy(material, "made up", 8);
    set_number(TEXTURE, texture);
    set_three(COLOR, 1, 1, 1); set_float(COLOR + 12, 1);
    set_float(PIECE, 1); set_float(PIECE + 4, 1);
    set_number(SKIN, 0);
    set_float(BUMPS, 1); set_float(METALLIC, 1); set_float(GLOSSINESS, 1); set_float(HIGHLIGHTS, 0.1);
    for (int i = 0; i < 5; i++) {
        set_three(stuff(i, HALF_SHADOW), 1, 1, 1); set_three(stuff(i, SHADOW), 1, 1, 1); set_three(stuff(i, LINE_COLOR), 1, 1, 1);
        set_three(stuff(i, SUN), 1, 1, 1); set_three(stuff(i, MATCAP_TINT), 1, 1, 1);
        set_float(stuff(i, SOFTNESS), 0.1); set_float(stuff(i, REACH), 1); set_float(stuff(i, STREAK_SOFTNESS), 0.1);
        set_float(stuff(i, SPOT), 1); set_float(stuff(i, MATCAP_STRENGTH), 1);
    }
}

static int who_is_made = ELDREDA;    /* whose file the next is */

static void begin_character(void)
{
    file_size = 20;
    put_words(MADE_UP[who_is_made].in_the_game, 64); put_words("Default", 64);
    put_number(0);
}

/* What follows the parts: she stands still, also when she dances. */
static void write_still(const wchar_t *folder)
{
    put_clip("Someone_Together_ReDreamingAngel", 5, 0, 2, 1);
    put_track(0, 1, 1); put_floats(3, (double[]){ 0, 1, 0 });
    put_clip("Stand", 1, 1, 61, 1);
    put_track(0, 1, 1); put_floats(3, (double[]){ 0, 1, 0 });
    uint32_t head[3] = { 26, (uint32_t)file_size, made_up_checksum(file_bytes + 20, file_size - 20) };
    memcpy(file_bytes, "CHARACTR", 8);
    memcpy(file_bytes + 8, head, sizeof head);
    write_file(folder, MADE_UP[who_is_made].file, file_bytes, file_size);
}

static const uint32_t NO_HEAD = UINT32_MAX;
static void put_part_head(const char *name, uint32_t shown_as, uint32_t vertices, uint32_t indices, uint32_t head)
{
    put_words(name, 64);
    put_number(shown_as);
    put_number(vertices); put_number(1); put_number(indices); put_number(1);
    put_number(head);
    put_floats(6, (double[]){ 0, 0, 1, 0, 1, 0 });
}

/* uv: into the textures from the front, and from behind. */
static void put_vertex(const double place_at[3], const double uv[4], const double normal[3], const double tangent[4], const uint8_t marks[4])
{
    put_floats(3, place_at);
    put_floats(4, uv);
    put_number(0); put_number(0);
    put_floats(4, (double[]){ 1, 0, 0, 0 });
    put_floats(3, normal);
    put_floats(4, tangent);
    put(marks, 4);
    put_floats(2, (double[]){ 0, 0 });
}

static void put_joint(uint32_t bone)
{
    put_number(bone);
    put_floats(12, (double[]){ 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0 });
}

/* ---- Looking at the pictures ---- */

struct color_seen { double red, green, blue; };

static const unsigned char *pixel_at(const struct picture *p, double right, double down)
{
    static const unsigned char NOTHING[3] = { 0 };
    int x = (int)floor(right), y = (int)floor(down);
    if (x >= 0 && y >= 0 && x < p->width && y < p->height) return pixel(p, x, y);
    check(0, "what is looked at is in the picture");
    return NOTHING;
}

static double sum(struct color_seen c) { return c.red + c.green + c.blue; }
static int alike(struct color_seen a, struct color_seen b, double by) { return fabs(a.red - b.red) <= by && fabs(a.green - b.green) <= by && fabs(a.blue - b.blue) <= by; }
