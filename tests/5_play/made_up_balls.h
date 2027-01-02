/* made_up_balls.h: a character of balls, each there for one thing of the drawn look, for the tests of it on both stages.
 * In:     the name of a data folder, and whether each ball has what it is there for
 * Out:    that folder with her in it; the color at a spot of a ball in a picture */
#pragma once
#include "made_up_look.h"

/* What the balls are there for. The four that are looked at from close by lie round the middle. */
enum ball { STEPS, MATCAP_MIXED, MATCAP_ADDED, MATCAP_OVER, MATCAP_NOT_PAINTED, SPOT_SHINE,
            STREAK_SHINE, METAL, EDGE, EDGE_BEFORE_WALL, OWN_SHINE, BUMPY,
            SEEN_FROM_BEHIND, HAIR, LINE, LINE_MARKED_AWAY, STUFF_BY_STUFF, FURTHER_ROUND,
            NO_MATCAP, WITHOUT_SIZE, AS_PAINTED, METAL_SHINE, NO_GLOSS, BEHIND_WALL, BALLS };
enum { COLUMNS = 6, AROUND = 40, UPWARDS = 20 };
static const double APART = 0.55, RADIUS = 0.2;    /* m */

enum texture { GREY, RED_AND_GREEN, FLAT, BUMPED, FIRST_STUFF, FIRST_STUFF_METAL, UPPER_HALF_SHINES, FIVE_STUFFS, NOTHING_FINISHED, SHINES_BY_ITSELF, GLOSSY, FOUR_COLORS, TEXTURES };
enum { TEXTURE_SIDE = 20 };

static void put_texture(enum texture which)
{
    int is_color = which == GREY || which == RED_AND_GREEN || which == FOUR_COLORS;
    put_words("made up", 64);
    put_number(is_color ? 29 : 28); put_number(TEXTURE_SIDE); put_number(TEXTURE_SIDE); put_number(1); put_number(TEXTURE_SIDE * TEXTURE_SIDE * 4);
    for (int y = 0; y < TEXTURE_SIDE; y++) for (int x = 0; x < TEXTURE_SIDE; x++) {
        static const uint8_t STUFF[5] = { 230, 180, 128, 77, 20 };
        int up = y >= TEXTURE_SIDE / 2, right = x >= TEXTURE_SIDE / 2;    /* v grows upwards on a ball and in a matcap */
        uint8_t c[4] = { 0, 0, 0, 255 };
        switch (which) {
        case GREY: c[0] = c[1] = c[2] = 170; break;
        case RED_AND_GREEN: c[right] = 200; break;
        case FLAT: c[0] = c[1] = c[2] = 128; break;
        case BUMPED: c[0] = c[1] = 210; c[2] = 128; break;    /* to the left and up: neither way may be turned round */
        case FIRST_STUFF: c[0] = 230; c[2] = 255; break;
        case FIRST_STUFF_METAL: c[0] = 230; c[1] = c[2] = 255; break;
        case UPPER_HALF_SHINES: c[0] = 230; c[2] = up ? 255 : 0; break;
        case FIVE_STUFFS: c[0] = STUFF[y / 4]; break;
        case SHINES_BY_ITSELF: c[2] = 255; break;
        case GLOSSY: c[1] = 150; break;
        case FOUR_COLORS: c[0] = up && !right ? 255 : 0; c[1] = up && right ? 255 : 0; c[2] = up ? 0 : 255; break;
        default: break;
        }
        put(c, 4);
    }
}

/* What glows lights its neighbours too: so it does that in pictures of its own. */
enum looks { WITHOUT, WITH, GLOWING };

/* Grey, in one step of light, without shine or outline; and what the ball is there for, if these are its pictures. */
static void put_material(enum ball ball, enum looks looks)
{
    int with = looks == ((ball == OWN_SHINE || ball == STUFF_BY_STUFF) ? GLOWING : WITH);
    plain_material(GREY);
    set_number(LOOK, 1);
    set_number(NORMALS, FLAT); set_number(MADE_OF, FIRST_STUFF); set_number(FINISH, NOTHING_FINISHED);
    for (size_t i = 0; i < 5; i++) set_number(MATCAPS + i * 4, FOUR_COLORS);
    double on = with ? 1 : 0;
    switch (ball) {
    case STEPS: set_three(stuff(0, HALF_SHADOW), 0.6, 0.4, 0.4); set_three(stuff(0, SHADOW), 0.1, 0.1, 0.3); break;
    case MATCAP_MIXED: set_float(stuff(0, MATCAP_OPACITY), on); break;
    case MATCAP_ADDED: set_float(stuff(0, MATCAP_OPACITY), 0.5 * on); set_number(stuff(0, MATCAP_BLEND), 1); break;
    case MATCAP_OVER: set_float(stuff(0, MATCAP_OPACITY), on); set_number(stuff(0, MATCAP_BLEND), 2); break;
    case MATCAP_NOT_PAINTED: set_float(stuff(0, MATCAP_OPACITY), on); set_number(MATCAPS_PAINTED, 1); break;
    case NO_MATCAP: set_float(stuff(0, MATCAP_OPACITY), on); set_number(MATCAPS, UINT32_MAX); break;
    case SPOT_SHINE: set_three(stuff(0, HIGHLIGHT), on, on, on); set_number(FINISH, GLOSSY); break;
    case NO_GLOSS: set_three(stuff(0, HIGHLIGHT), 1, 1, 1); set_number(FINISH, with ? NOTHING_FINISHED : GLOSSY); break;
    case STREAK_SHINE: set_three(stuff(0, HIGHLIGHT), on, on, on); set_number(stuff(0, STREAKS), 1); set_number(MADE_OF, UPPER_HALF_SHINES); break;
    case METAL: set_number(MADE_OF, with ? FIRST_STUFF_METAL : FIRST_STUFF); break;
    case METAL_SHINE:
        set_three(COLOR, 1, 0.1, 0.1);
        set_three(stuff(0, HIGHLIGHT), 0.3, 0.3, 0.3); set_number(FINISH, GLOSSY); set_number(MADE_OF, with ? FIRST_STUFF_METAL : FIRST_STUFF);
        break;
    case EDGE: case EDGE_BEFORE_WALL: set_three(stuff(0, RIM), on, on, on); break;
    case OWN_SHINE: set_number(GLOWS, 1); set_number(FINISH, SHINES_BY_ITSELF); set_three(stuff(0, GLOW), 0.3 * on, 0, 0); break;
    case STUFF_BY_STUFF:
        set_number(GLOWS, 1); set_number(FINISH, SHINES_BY_ITSELF); set_number(MADE_OF, FIVE_STUFFS);
        for (int i = 0; i < 5; i++) set_three(stuff(i, GLOW), i == 0 || i == 3 ? 0.3 * on : 0, i == 1 || i == 3 || i == 4 ? 0.3 * on : 0, i == 2 || i == 4 ? 0.3 * on : 0);
        break;
    case BUMPY: set_number(NORMALS, BUMPED); set_float(BUMPS, on); set_three(stuff(0, SHADOW), 0, 0, 0); set_three(stuff(0, HALF_SHADOW), 0, 0, 0); break;
    case FURTHER_ROUND: set_three(stuff(0, SHADOW), 0, 0, 0); break;
    case SEEN_FROM_BEHIND: set_number(TEXTURE, RED_AND_GREEN); set_number(BOTH_SIDES, with ? 1 : 0); set_three(stuff(0, SHADOW), 0, 0, 0); break;
    case HAIR: set_number(SKIN, 5); break;
    case LINE: case LINE_MARKED_AWAY: case WITHOUT_SIZE: set_float(LINE_WIDTH, on); break;
    case AS_PAINTED: set_number(LOOK, 0); break;
    case BEHIND_WALL: set_three(stuff(0, HALF_SHADOW), 0.2, 0.2, 0.2); set_three(stuff(0, SHADOW), 0.2, 0.2, 0.2); break;    /* so that the ball's shadow is seen on it */
    default: break;
    }
    put(material, sizeof material);
}

static void ball_middle(int ball, double middle[3])
{
    middle[0] = ((COLUMNS - 1) / 2.0 - ball % COLUMNS) * APART;    /* +x is at the audience's left */
    middle[1] = 1 + (1.5 - ball / COLUMNS) * APART;
    middle[2] = 0;
}

static void put_ball(enum ball ball, int with, uint32_t bone)
{
    double middle[3];
    ball_middle(ball, middle);
    const uint8_t marks[4] = { ball == LINE_MARKED_AWAY ? 0 : 255, 128, ball == HAIR && with ? 32 : 0, ball == FURTHER_ROUND && with ? 255 : 0 };
    put_part_head("Ball", ball == WITHOUT_SIZE && !with ? 0 : 1, (AROUND + 1) * (UPWARDS + 1), AROUND * UPWARDS * 6, NO_HEAD);
    for (int j = 0; j <= UPWARDS; j++) for (int i = 0; i <= AROUND; i++) {
        double round = 6.283185307 * i / AROUND, up = 3.141592654 * ((double)j / UPWARDS - 0.5);
        double n[3] = { cos(up) * sin(round), sin(up), cos(up) * cos(round) };
        double at[3] = { middle[0] - 1 + RADIUS * n[0], middle[1] - 1 + RADIUS * n[1], middle[2] + 0.85 + RADIUS * n[2] };    /* from her hips on her mark */
        put_vertex(at, (double[]){ (double)i / AROUND, (double)j / UPWARDS, 0, (double)j / UPWARDS }, n, (double[]){ cos(round), 0, -sin(round), 1 }, marks);
    }
    put_joint(bone);
    for (int j = 0; j < UPWARDS; j++) for (int i = 0; i < AROUND; i++) {
        uint32_t a = (uint32_t)(j * (AROUND + 1) + i), b = a + 1, c = a + AROUND + 1, d = c + 1;
        put_number(a); put_number(b); put_number(c); put_number(b); put_number(d); put_number(c);
    }
    put_number(0); put_number(AROUND * UPWARDS * 6); put_number(ball);
}

/* A square that a ball sticks out of, or that stands for one, and looks to the audience or away from it. */
static void put_wall(enum ball behind, int looks_away, enum ball material_of)
{
    static const uint8_t MARKS[4] = { 255, 128, 0, 0 };
    double middle[3];
    ball_middle(behind, middle);
    put_part_head("Wall", 1, 4, 6, NO_HEAD);
    for (int i = 0; i < 4; i++) {
        double at[3] = { middle[0] - 1 + (i & 1 ? 0.26 : -0.26), middle[1] - 1 + (i & 2 ? 0.26 : -0.26), middle[2] + 0.85 + 0.06 };
        put_vertex(at, (double[]){ 0.25, 0.5, 0.75, 0.5 }, (double[]){ 0, 0, looks_away ? -1 : 1 }, (double[]){ looks_away ? -1 : 1, 0, 0, 1 }, MARKS);
    }
    put_joint(1);
    static const uint32_t TO_AUDIENCE[6] = { 0, 1, 2, 1, 3, 2 }, AWAY[6] = { 0, 2, 1, 1, 2, 3 };
    put(looks_away ? AWAY : TO_AUDIENCE, sizeof AWAY);
    put_number(0); put_number(6); put_number(material_of);
}

enum fault { FAULTLESS, NO_NORMALS, NO_SUCH_MATCAP };

static const wchar_t *balls(const char *name, enum looks with, enum fault fault)
{
    const wchar_t *folder = made_up_data(name);
    begin_character();
    put_number(3); put_number(TEXTURES); put_number(BALLS); put_number(BALLS); put_number(0); put_number(1); put_number(0);
    put_bone("Bone_Root", -1, 0);
    put_bone(MADE_UP[ELDREDA].hips, 0, 1);
    put_words("Sizeless", 64); put_number(1); put_floats(10, (double[]){ 0, 0, 0, 0, 0, 0, 1, 0, 0, 0 });
    for (int i = 0; i < TEXTURES; i++) put_texture(i);
    size_t materials = file_size;
    for (int i = 0; i < BALLS; i++) put_material(i, with);
    if (fault == NO_NORMALS) memcpy(file_bytes + materials + NORMALS, &(uint32_t){ UINT32_MAX }, 4);
    if (fault == NO_SUCH_MATCAP) memcpy(file_bytes + materials + MATCAPS, &(uint32_t){ TEXTURES }, 4);
    for (int i = 0; i < BALLS; i++) {
        if (i == SEEN_FROM_BEHIND) put_wall(i, 1, i);
        else if (i == BEHIND_WALL) put_wall(EDGE_BEFORE_WALL, 0, i);
        else put_ball(i, with, i == WITHOUT_SIZE ? 2 : 1);
    }
    write_still(folder);
    return folder;
}

/* ---- Looking at the pictures ---- */

/* On a ball: left, up and towards the camera, but level. The light comes from (0.47, 0.47, 0.75). */
struct spot { double left, up, near_to; };
static const struct spot LIT = { 0.47, 0.47, 0.747 }, LIT_TOO = { 0.62, 0.3, 0.72 }, HALF = { -0.5, -0.4, 0.77 }, HALF_TOO = { -0.6, -0.5, 0.62 }, SHADOWED = { -0.72, -0.62, 0.31 };

static struct color_seen seen_at(const struct picture *p, const struct seen_camera *c, enum ball ball, struct spot s)
{
    double at[3], x = c->eye[0] - c->target[0], z = c->eye[2] - c->target[2], level = sqrt(x * x + z * z), right, down;
    ball_middle(ball, at);
    x /= level; z /= level;
    double size = RADIUS / sqrt(s.left * s.left + s.up * s.up + s.near_to * s.near_to);
    at[0] += size * (s.left * z + s.near_to * x);
    at[1] += size * s.up;
    at[2] += size * (-s.left * x + s.near_to * z);
    project(p, c, at, &right, &down);
    const unsigned char *found = pixel_at(p, right, down);
    return (struct color_seen){ found[2], found[1], found[0] };
}
