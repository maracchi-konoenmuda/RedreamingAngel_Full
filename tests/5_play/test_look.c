/* test_look.c: gives the viewer a character of balls, and changes one thing of the drawn look on each.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was
 *
 * All balls are in one file, and the file is shown twice, without and with what each ball is there for. So the two pictures say
 * what each thing does, and that it does nothing elsewhere. */
#include "hidden_viewer.h"

/* Where a material's values lie in the file, written out again here on purpose. */
enum { MATERIAL_SIZE = 876, LAID_OVER = 68, BOTH_SIDES = 72, COLOR = 76, PIECE = 92, LOOK = 108, NORMALS = 112, MADE_OF = 116, FINISH = 120, MATCAPS = 124,
       SKIN = 144, GLOWS = 148, MATCAPS_PAINTED = 152, BUMPS = 156, METALLIC = 160, GLOSSINESS = 164, HIGHLIGHTS = 168, LINE_WIDTH = 172,
       STUFFS_FROM = 180, STUFF_SIZE = 128 };
enum { HALF_SHADOW = 0, SOFTNESS = 12, SHADOW = 16, STREAKS = 28, HIGHLIGHT = 32, REACH = 44, GLOW = 48, STREAK_SOFTNESS = 60, LINE_COLOR = 64, SPOT = 76,
       RIM = 80, MATCAP_OPACITY = 92, SUN = 96, MATCAP_STRENGTH = 108, MATCAP_TINT = 112, MATCAP_BLEND = 124 };

/* What the balls are there for. The four that are looked at from close by lie round the middle. */
enum ball { STEPS, MATCAP_MIXED, MATCAP_ADDED, MATCAP_OVER, MATCAP_NOT_PAINTED, SPOT_SHINE,
            STREAK_SHINE, METAL, EDGE, EDGE_BEFORE_WALL, OWN_SHINE, BUMPY,
            SEEN_FROM_BEHIND, HAIR, LINE, LINE_MARKED_AWAY, STUFF_BY_STUFF, FURTHER_ROUND,
            NO_MATCAP, WITHOUT_SIZE, AS_PAINTED, METAL_SHINE, NO_GLOSS, BEHIND_WALL, BALLS };
enum { COLUMNS = 6, AROUND = 40, UPWARDS = 20 };
static const double APART = 0.55, RADIUS = 0.2;    /* m */

enum texture { GREY, RED_AND_GREEN, FLAT, BUMPED, FIRST_STUFF, FIRST_STUFF_METAL, UPPER_HALF_SHINES, FIVE_STUFFS, NOTHING_FINISHED, SHINES_BY_ITSELF, GLOSSY, FOUR_COLORS, TEXTURES };
enum { TEXTURE_SIDE = 20 };

static uint8_t material[MATERIAL_SIZE];
static void set_number(size_t at, uint32_t n) { memcpy(material + at, &n, sizeof n); }
static void set_float(size_t at, double f) { float value = (float)f; memcpy(material + at, &value, sizeof value); }
static void set_three(size_t at, double r, double g, double b) { set_float(at, r); set_float(at + 4, g); set_float(at + 8, b); }
static size_t stuff(int number, size_t at) { return STUFFS_FROM + (size_t)number * STUFF_SIZE + at; }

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
        case BUMPED: c[0] = 210; c[1] = c[2] = 128; break;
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

/* Grey, in one step of light, without shine or outline; and what the ball is there for, if with. */
static void put_material(enum ball ball, int with)
{
    memset(material, 0, sizeof material);
    memcpy(material, "made up", 8);
    set_number(64, GREY);
    set_three(COLOR, 1, 1, 1); set_float(COLOR + 12, 1);
    set_float(PIECE, 1); set_float(PIECE + 4, 1);
    set_number(LOOK, 1);
    set_number(NORMALS, FLAT); set_number(MADE_OF, FIRST_STUFF); set_number(FINISH, NOTHING_FINISHED);
    set_number(SKIN, 0);
    set_float(BUMPS, 1); set_float(METALLIC, 1); set_float(GLOSSINESS, 1); set_float(HIGHLIGHTS, 0.1);
    for (int i = 0; i < 5; i++) {
        set_number(MATCAPS + (size_t)i * 4, FOUR_COLORS);
        set_three(stuff(i, HALF_SHADOW), 1, 1, 1); set_three(stuff(i, SHADOW), 1, 1, 1); set_three(stuff(i, LINE_COLOR), 1, 1, 1);
        set_three(stuff(i, SUN), 1, 1, 1); set_three(stuff(i, MATCAP_TINT), 1, 1, 1);
        set_float(stuff(i, SOFTNESS), 0.1); set_float(stuff(i, REACH), 1); set_float(stuff(i, STREAK_SOFTNESS), 0.1);
        set_float(stuff(i, SPOT), 1); set_float(stuff(i, MATCAP_STRENGTH), 1);
    }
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
    case OWN_SHINE: set_number(GLOWS, 1); set_number(FINISH, SHINES_BY_ITSELF); set_three(stuff(0, GLOW), 0.5 * on, 0, 0); break;
    case STUFF_BY_STUFF:
        set_number(GLOWS, 1); set_number(FINISH, SHINES_BY_ITSELF); set_number(MADE_OF, FIVE_STUFFS);
        for (int i = 0; i < 5; i++) set_three(stuff(i, GLOW), i == 0 || i == 3 ? on : 0, i == 1 || i == 3 || i == 4 ? on : 0, i == 2 || i == 4 ? on : 0);
        break;
    case BUMPY: set_number(NORMALS, BUMPED); set_float(BUMPS, on); set_three(stuff(0, SHADOW), 0, 0, 0); set_three(stuff(0, HALF_SHADOW), 0, 0, 0); break;
    case FURTHER_ROUND: set_three(stuff(0, SHADOW), 0, 0, 0); break;
    case SEEN_FROM_BEHIND: set_number(64, RED_AND_GREEN); set_number(BOTH_SIDES, with ? 1 : 0); set_three(stuff(0, SHADOW), 0, 0, 0); break;
    case HAIR: set_number(SKIN, 5); break;
    case LINE: case LINE_MARKED_AWAY: case WITHOUT_SIZE: set_float(LINE_WIDTH, on); break;
    case AS_PAINTED: set_number(LOOK, 0); break;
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

static void put_part_head(const char *name, uint32_t shown_as, uint32_t vertices, uint32_t indices)
{
    put_words(name, 64);
    put_number(shown_as);
    put_number(vertices); put_number(1); put_number(indices); put_number(1);
    put_number(UINT32_MAX);
    put_floats(6, (double[]){ 0, 0, 0, 1, 1, 1 });
}

static void put_vertex(const double place_at[3], double u, double v, double back_u, const double normal[3], const double tangent[4], const uint8_t marks[4])
{
    put_floats(3, place_at);
    put_floats(4, (double[]){ u, v, back_u, v });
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

static void put_ball(enum ball ball, int with, uint32_t bone)
{
    double middle[3];
    ball_middle(ball, middle);
    const uint8_t marks[4] = { ball == LINE_MARKED_AWAY ? 0 : 255, 128, ball == HAIR && with ? 32 : 0, ball == FURTHER_ROUND && with ? 255 : 0 };
    put_part_head("Ball", ball == WITHOUT_SIZE && !with ? 0 : 1, (AROUND + 1) * (UPWARDS + 1), AROUND * UPWARDS * 6);
    for (int j = 0; j <= UPWARDS; j++) for (int i = 0; i <= AROUND; i++) {
        double round = 6.283185307 * i / AROUND, up = 3.141592654 * ((double)j / UPWARDS - 0.5);
        double n[3] = { cos(up) * sin(round), sin(up), cos(up) * cos(round) };
        double at[3] = { middle[0] - 1 + RADIUS * n[0], middle[1] - 1 + RADIUS * n[1], middle[2] + 0.85 + RADIUS * n[2] };    /* from her hips on her mark */
        put_vertex(at, (double)i / AROUND, (double)j / UPWARDS, 0, n, (double[]){ cos(round), 0, -sin(round), 1 }, marks);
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
    put_part_head("Wall", 1, 4, 6);
    for (int i = 0; i < 4; i++) {
        double at[3] = { middle[0] - 1 + (i & 1 ? 0.26 : -0.26), middle[1] - 1 + (i & 2 ? 0.26 : -0.26), middle[2] + 0.85 + 0.06 };
        put_vertex(at, 0.25, 0.5, 0.75, (double[]){ 0, 0, looks_away ? -1 : 1 }, (double[]){ looks_away ? -1 : 1, 0, 0, 1 }, MARKS);
    }
    put_joint(1);
    static const uint32_t TO_AUDIENCE[6] = { 0, 1, 2, 1, 3, 2 }, AWAY[6] = { 0, 2, 1, 1, 2, 3 };
    put(looks_away ? AWAY : TO_AUDIENCE, sizeof AWAY);
    put_number(0); put_number(6); put_number(material_of);
}

enum fault { FAULTLESS, NO_NORMALS, NO_SUCH_MATCAP };

static const wchar_t *balls(const char *name, int with, enum fault fault)
{
    const wchar_t *folder = made_up_data(name);
    file_size = 20;
    put_words(MADE_UP[ELDREDA].in_the_game, 64); put_words("Default", 64);
    put_number(0);
    put_number(3); put_number(TEXTURES); put_number(BALLS); put_number(BALLS); put_number(0); put_number(2); put_number(0);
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
    put_clip("Someone_Together_ReDreamingAngel", 5, 0, 2, 1);
    put_track(0, 1, 1); put_floats(3, (double[]){ 0, 1, 0 });
    put_clip("Stand", 1, 1, 61, 1);
    put_track(0, 1, 1); put_floats(3, (double[]){ 0, 1, 0 });
    uint32_t head[3] = { 26, (uint32_t)file_size, made_up_checksum(file_bytes + 20, file_size - 20) };
    memcpy(file_bytes, "CHARACTR", 8);
    memcpy(file_bytes + 8, head, sizeof head);
    write_file(folder, MADE_UP[ELDREDA].file, file_bytes, file_size);
    return folder;
}

/* ---- Looking at the pictures ---- */

/* On a ball: left, up and towards the camera, but level. The light comes from (0.47, 0.47, 0.75). */
struct spot { double left, up, near_to; };
static const struct spot LIT = { 0.47, 0.47, 0.747 }, LIT_TOO = { 0.62, 0.3, 0.72 }, HALF = { -0.5, -0.4, 0.77 }, HALF_TOO = { -0.6, -0.5, 0.62 }, SHADOWED = { -0.72, -0.62, 0.31 };

struct color_seen { double red, green, blue; };

static void project(const struct picture *p, const struct seen_camera *c, const double at[3], double *right, double *down)
{
    double f[3], length = 0;
    for (int i = 0; i < 3; i++) { f[i] = c->target[i] - c->eye[i]; length += f[i] * f[i]; }
    for (int i = 0; i < 3; i++) f[i] /= sqrt(length);
    double level = sqrt(f[0] * f[0] + f[2] * f[2]), r[3] = { f[2] / level, 0, -f[0] / level };
    double u[3] = { f[1] * r[2] - f[2] * r[1], f[2] * r[0] - f[0] * r[2], f[0] * r[1] - f[1] * r[0] };
    double away = 0, across = 0, up = 0;
    for (int i = 0; i < 3; i++) { double d = at[i] - c->eye[i]; away += d * f[i]; across += d * r[i]; up += d * u[i]; }
    double pixels = p->height / (2 * tan(c->view * 3.14159265358979 / 360) * away);
    *right = p->width / 2.0 + across * pixels;
    *down = p->height / 2.0 - up * pixels;
}

static const unsigned char *pixel_at(const struct picture *p, double right, double down)
{
    static const unsigned char NOTHING[3] = { 0 };
    int x = (int)floor(right), y = (int)floor(down);
    if (x >= 0 && y >= 0 && x < p->width && y < p->height) return pixel(p, x, y);
    check(0, "what is looked at is in the picture");
    return NOTHING;
}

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
static double sum(struct color_seen c) { return c.red + c.green + c.blue; }
static int alike(struct color_seen a, struct color_seen b, double by) { return fabs(a.red - b.red) <= by && fabs(a.green - b.green) <= by && fabs(a.blue - b.blue) <= by; }

static double differs(const struct picture *a, const struct picture *b, double right, double down)
{
    const unsigned char *one = pixel_at(a, right, down), *other = pixel_at(b, right, down);
    return fmax(fmax(abs(one[0] - other[0]), abs(one[1] - other[1])), abs(one[2] - other[2]));
}

/* How the pictures differ in a ring round a ball's middle, from and to in its radii: how wide that is on average, in pixels, and how much at most.
 * Looked at is the quarter to the upper left, or to the upper right. */
static double differing(const struct picture *a, const struct picture *b, const struct seen_camera *c, enum ball ball, double from, double to, int to_the_right, double *most)
{
    enum { WAYS = 45, IN_A_PIXEL = 4 };
    double middle[3], side[3], x, y, side_x, side_y, count = 0, greatest = 0;
    ball_middle(ball, middle);
    memcpy(side, middle, sizeof side);
    side[0] += RADIUS;
    project(a, c, middle, &x, &y);
    project(a, c, side, &side_x, &side_y);
    double radius = hypot(side_x - x, side_y - y);
    for (int i = 0; i < WAYS; i++) {
        double round = (i + 0.5) / WAYS * 1.570796327, across = to_the_right ? cos(round) : -cos(round);
        for (double r = from * radius; r <= to * radius; r += 1.0 / IN_A_PIXEL) {
            double by = differs(a, b, x + across * r, y - sin(round) * r);
            greatest = fmax(greatest, by);
            count += by > 12;
        }
    }
    if (most) *most = greatest;
    return count / WAYS / IN_A_PIXEL;
}

/* Whether the pictures are the same all round a ball, itself included. */
static int same_round(const struct picture *a, const struct picture *b, const struct seen_camera *c, enum ball ball)
{
    double middle[3], x, y;
    ball_middle(ball, middle);
    project(a, c, middle, &x, &y);
    for (int down = -58; down <= 58; down++) for (int right = -58; right <= 58; right++) if (differs(a, b, x + right, y + down) > 0) return 0;
    return 1;
}

static const char SCRIPT[] = "0 size 1600 1200\n0 write\n0 picture far\n0 drag left 628 0\n0 write\n0 picture round\n0 drag left -628 0\n"
                             "0 wheel 6.5788\n0 write\n0 picture near\n0 wheel 13.1576\n0 write\n0 picture close\n";
enum when { FAR_OFF, OTHER_SIDE, NEARER, CLOSEST, PICTURES };
static struct picture without[PICTURES], with[PICTURES];
static struct seen_camera from[PICTURES];

static void show_both(void)
{
    static const char *const NAMES[PICTURES] = { "far", "round", "near", "close" };
    show("look-without", balls("look", 0, FAULTLESS), SCRIPT);
    for (int i = 0; i < PICTURES; i++) without[i] = open_picture(NAMES[i]);
    show("look-with", balls("look", 1, FAULTLESS), SCRIPT);
    for (int i = 0; i < PICTURES; i++) { with[i] = open_picture(NAMES[i]); from[i] = camera_written(i); }
}

static struct color_seen off(enum ball ball, struct spot s) { return seen_at(&without[FAR_OFF], &from[FAR_OFF], ball, s); }
static struct color_seen on(enum ball ball, struct spot s) { return seen_at(&with[FAR_OFF], &from[FAR_OFF], ball, s); }

static void light_in_steps(void)
{
    struct color_seen lit = on(STEPS, LIT), half = on(STEPS, HALF), shadow = on(STEPS, SHADOWED);
    check(alike(lit, on(STEPS, LIT_TOO), 4), "where the light falls it is all alike");
    check(alike(half, on(STEPS, HALF_TOO), 4), "and so it is in the half shadow");
    check(sum(half) < sum(lit) - 60 && sum(shadow) < sum(half) - 60, "from the light to the half shadow to the shadow there is a step each");
    check(half.red > half.blue + 10 && shadow.blue > shadow.red + 30, "each shadow has the hue that the material gives it");
    check(alike(lit, seen_at(&with[OTHER_SIDE], &from[OTHER_SIDE], STEPS, LIT), 4) && alike(half, seen_at(&with[OTHER_SIDE], &from[OTHER_SIDE], STEPS, HALF), 4)
          && alike(shadow, seen_at(&with[OTHER_SIDE], &from[OTHER_SIDE], STEPS, SHADOWED), 4), "she is lit alike from the other side");
    check(alike(off(FURTHER_ROUND, LIT), on(FURTHER_ROUND, LIT), 2) && sum(off(FURTHER_ROUND, HALF_TOO)) > 400 && sum(on(FURTHER_ROUND, HALF_TOO)) < 120,
          "where she is marked so, the light goes round less far below");
    check(sum(off(BUMPY, HALF)) < 120 && sum(on(BUMPY, HALF)) > 400,
          "bumps turn her to the light where she herself is turned away");
    struct color_seen painted = on(AS_PAINTED, LIT);
    check(alike(painted, (struct color_seen){ 170, 170, 170 }, 1) && alike(painted, on(AS_PAINTED, SHADOWED), 1), "what has no drawn look is as painted, without light");
}

static void matcaps(void)
{
    const struct spot upper_left = { 0.5, 0.5, 0.7 }, upper_right = { -0.5, 0.5, 0.7 }, lower = { 0.4, -0.5, 0.77 };
    struct color_seen a = on(MATCAP_MIXED, upper_left), b = on(MATCAP_MIXED, upper_right), c = on(MATCAP_MIXED, lower);
    check(a.red > a.green + 100 && a.red > a.blue + 100 && b.green > b.red + 100 && b.green > b.blue + 100 && c.blue > c.red + 100 && c.blue > c.green + 100,
          "a matcap is a picture of a ball: each side of hers has the color of that side");
    c = seen_at(&with[OTHER_SIDE], &from[OTHER_SIDE], MATCAP_MIXED, upper_left);
    check(alike(a, c, 12), "it goes round with the camera");
    struct color_seen before = off(MATCAP_ADDED, upper_left), after = on(MATCAP_ADDED, upper_left);
    check(after.red > before.red + 20 && fabs(after.blue - before.blue) < 12, "a matcap may be added");
    before = off(MATCAP_OVER, upper_left); after = on(MATCAP_OVER, upper_left);
    check(after.red > before.red + 10 && after.blue < 90 && after.red > on(MATCAP_MIXED, upper_left).blue, "or laid over, which makes what is bright in it brighter and the rest darker");
    check(same_round(&without[FAR_OFF], &with[FAR_OFF], &from[FAR_OFF], MATCAP_NOT_PAINTED), "where the finish says so, it is not seen");
    check(same_round(&without[FAR_OFF], &with[FAR_OFF], &from[FAR_OFF], NO_MATCAP), "a stuff without a matcap has none");
}

static void shines(void)
{
    const struct spot bright = { 0.25, 0.25, 0.93 }, upper = { 0.1, 0.35, 0.93 }, below = { 0.1, -0.35, 0.93 };
    check(sum(on(SPOT_SHINE, bright)) > sum(off(SPOT_SHINE, bright)) + 45, "a round spot shines between the light and the eye");
    check(alike(on(SPOT_SHINE, HALF_TOO), off(SPOT_SHINE, HALF_TOO), 2), "and nowhere else");
    check(sum(on(NO_GLOSS, HALF)) > sum(off(NO_GLOSS, HALF)) + 60, "without gloss it is spread all over");
    check(sum(on(STREAK_SHINE, upper)) > sum(off(STREAK_SHINE, upper)) + 30 && alike(on(STREAK_SHINE, below), off(STREAK_SHINE, below), 2),
          "a streak shines where it is painted, and only there");
    check(sum(on(METAL, bright)) < sum(off(METAL, bright)) / 2, "metal has little color but where it shines");
    struct color_seen metal = on(METAL_SHINE, bright), other = off(METAL_SHINE, bright), dull = off(METAL_SHINE, HALF);
    check(metal.red > 80 && metal.green < 0.5 * metal.red && other.green > dull.green + 30, "it shines in its own color, and everything else in the light's");
    struct color_seen dark = off(OWN_SHINE, SHADOWED), glows = on(OWN_SHINE, SHADOWED);
    check(glows.red > dark.red + 25 && fabs(glows.green - dark.green) < 3 && fabs(glows.blue - dark.blue) < 3, "what shines by itself does so in the shadow too");
}

static void stuffs(void)
{
    /* The five lie one above the other, the first below. */
    int right = 0;
    for (int i = 0; i < 5; i++) {
        double up = 3.141592654 * ((i + 0.5) / 5 - 0.5);
        struct spot s = { 0, sin(up), cos(up) };
        struct color_seen before = off(STUFF_BY_STUFF, s), after = on(STUFF_BY_STUFF, s);
        right += (after.red > before.red + 15) == (i == 0 || i == 3) && (after.green > before.green + 15) == (i == 1 || i == 3 || i == 4)
              && (after.blue > before.blue + 15) == (i == 2 || i == 4);
    }
    check(right == 5, "each of the five stuffs has values of its own");
    struct color_seen hair = on(HAIR, HALF), cloth = off(HAIR, HALF);
    check(hair.green > cloth.green + 3 && fabs(hair.red - cloth.red) < 3, "hair has light of its own hue");
    struct color_seen from_behind = on(SEEN_FROM_BEHIND, (struct spot){ 0, 0, 1 });
    check(sum(off(SEEN_FROM_BEHIND, (struct spot){ 0, 0, 1 })) < 120, "a cloth of one side is not seen from behind");
    check(from_behind.green > 170 && from_behind.red < 60, "one of both sides is, with the place that is painted for it, and lit from there");
}

static void edges(void)
{
    double most, inside, before_wall;
    double wide = differing(&without[NEARER], &with[NEARER], &from[NEARER], EDGE, 0.85, 1.1, 0, &most);
    differing(&without[NEARER], &with[NEARER], &from[NEARER], EDGE, 0, 0.85, 0, &inside);
    differing(&without[NEARER], &with[NEARER], &from[NEARER], EDGE_BEFORE_WALL, 0, 1.1, 0, &before_wall);
    check(most > 30 && wide > 0.7 && wide < 4, "a narrow light runs along her edge");
    check(inside <= 1, "and does not reach further in");
    check(before_wall <= 1, "where she touches something, there is no edge");
}

static void outlines(void)
{
    double none, at_4 = differing(&without[NEARER], &with[NEARER], &from[NEARER], LINE, 0.9, 1.15, 1, NULL);
    double at_1 = differing(&without[CLOSEST], &with[CLOSEST], &from[CLOSEST], LINE, 0.9, 1.15, 1, NULL), inside;
    printf("outline: %.2f pixels wide from %.2f m, %.2f from %.2f m\n", at_4, hypot(from[NEARER].eye[1] - 1, from[NEARER].eye[2]), at_1, hypot(from[CLOSEST].eye[1] - 1, from[CLOSEST].eye[2]));
    check(at_4 > 1.5 && at_4 < 3.5, "a line goes round her");
    check(at_1 > at_4 / 1.5 && at_1 < at_4 * 2, "from four times as close it is still less than twice as wide");
    differing(&without[NEARER], &with[NEARER], &from[NEARER], LINE, 0, 0.9, 1, &inside);
    check(inside <= 1, "it is not drawn on her");
    differing(&without[NEARER], &with[NEARER], &from[NEARER], LINE_MARKED_AWAY, 0, 1.1, 0, &none);
    check(none <= 1, "where she is marked so, there is none");
    check(same_round(&without[FAR_OFF], &with[FAR_OFF], &from[FAR_OFF], WITHOUT_SIZE), "of what hangs on a bone without any size nothing is seen");
}

static void damaged(void)
{
    static const enum fault FAULTS[] = { NO_NORMALS, NO_SUCH_MATCAP };
    for (int i = 0; i < 2; i++) {
        show("look-damaged", balls("look-damaged", 1, FAULTS[i]), "0 write\n");
        check(strstr(shown, "damaged 5_characters/Eldreda.character: material 0 has a texture that is not there") != NULL, "a drawn look without one of its textures is refused");
    }
}

int main(void)
{
    show_both();
    check(same_round(&without[FAR_OFF], &with[FAR_OFF], &from[FAR_OFF], STEPS) && same_round(&without[FAR_OFF], &with[FAR_OFF], &from[FAR_OFF], AS_PAINTED), "what one ball has does nothing to another");
    light_in_steps();
    matcaps();
    shines();
    stuffs();
    edges();
    outlines();
    damaged();
    return finish();
}
