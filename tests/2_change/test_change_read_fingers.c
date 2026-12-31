/* test_change_read_fingers.c: has fingers go as those of a made-up dancer in the video do, and looks from outside whether they do so softly, in time, and not where the reading is unsure.
 * In:     build/tools/change.exe, made-up dancers, and a made-up reading of their hands
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_read_fingers"
#include "made_up_moves.h"

enum { HAND_BONES = 21, SIZES = 3, READ_FIRST = 200, READ_FRAMES = 400, NAME_LONG = 64 };
enum { FLIPS_EVERY = 11, CLOSES = 380, CLOSED = 392, UNSURE = 420, SURE_AGAIN = 450 };    /* frames of the timeline */
static const double A = 3.14159265358979 / 180;
static const double OPEN = 10, SHUT = 80;                /* degrees at the root of the middle finger; and half as much further out */

static double truly(int right, int f) { return (right ? 0.5 : 1) * (OPEN + (SHUT - OPEN) * from_to(f, CLOSES, CLOSED)); }    /* the right hand closes half as far */

/* The model does not shut a fist all the way, so what it says beyond 45 degrees counts 1.3 times. */
static double hers(int right, int f) { const double seen = truly(right, f); return seen > 45 ? 45 + 1.3 * (seen - 45) : seen; }

/* A hand somewhere in the room, whose palm turns as the frames go by. All fingers are bent alike; off: how far its palm is turned about its length. */
static void made_up_hand(float to[HAND_BONES][3], int right, int f, double bent, double off)
{
    static const double FLAT = -4.9;                     /* degrees; how the model has the root of a middle finger that is straight */
    const struct turn held = then(round_about((struct place){ 1, 0, 0 }, 0.5 * f), round_about((struct place){ 0, 1, 0 }, off));
    memset(to, 0, HAND_BONES * sizeof *to);
    for (int finger = 0; finger < 5; finger++) {
        struct place at = { (finger - 2) * 0.02, finger ? 0.09 : 0.03, 0 };    /* fingers along y, the little one to x */
        const double angles[3] = { (bent + FLAT) * A, (1.5 * bent + FLAT) * A, (1.5 * bent + FLAT) * A };
        for (int k = 0; k < 4; k++) {
            const struct place there = turned_by(held, (struct place){ right ? -at.x : at.x, at.y, at.z });
            float *p = to[1 + 4 * finger + k];
            p[0] = (float)there.x, p[1] = (float)there.y, p[2] = (float)there.z;
            if (k < 3) at = sum(at, by((struct place){ 0, cos(angles[k]), sin(angles[k]) }, 0.03));    /* the palm looks along z, of a left hand whose little finger is at x and whose fingers are at y: x across y */
        }
    }
}

static void write_hands(const char *whose)
{
    static float hands[THREE][2][READ_FRAMES][SIZES][HAND_BONES][3];
    static uint8_t file[sizeof hands + 512];
    static const float WIDE[SIZES] = { 2, 2.5f, 3.1f };
    const int numbers[3] = { READ_FIRST, READ_FRAMES, THREE };
    char names[THREE][NAME_LONG] = { 0 };
    for (int who = 0; who < THREE; who++) {
        strcpy_s(names[who], NAME_LONG, *whose ? whose : MADE_UP[who].name);
        for (int right = 0; right < 2; right++) for (int i = 0; i < READ_FRAMES; i++) for (int size = 0; size < SIZES; size++) {
            const int f = READ_FIRST + i, unsure = !right && f >= UNSURE && f < SURE_AGAIN;
            const double bent = f % FLIPS_EVERY ? truly(right, f) : 90 - truly(right, f);
            made_up_hand(hands[who][right][i][size], right, f, unsure ? 90 : bent, unsure ? 60 * size : 0);
            if (size != 1 && f % 4) for (int k = 0; k < HAND_BONES * 3; k++) (&hands[who][right][i][size][0][0])[k] = NAN;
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

static double bent_to_palm(struct turn t) { struct place x = turned_by(t, (struct place){ -1, 0, 0 }); return atan2(x.y, -x.x) / A; }
static double root_bends(const struct result *r, int outfit, int right, int f) { struct posed p = at_frame(r, ELDREDA, outfit, f); return bent_to_palm(p.own[FINGER + right * RIGHT]); }
static double further_bends(const struct result *r, int right, int f) { struct posed p = at_frame(r, ELDREDA, 0, f); return bent_to_palm(p.own[KNUCKLE + right * RIGHT]); }

#define READ "hands-read made-up.hands\n"

static void fingers_go_as_the_dancers(void)
{
    struct result r = changed(READ "change 290-500 Eldreda hands read-fingers comes 10 goes 10\n", "read");
    double calm = 0, further = 0, quickest = 0, before = 0;
    int half = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int right = 0; right < 2; right++) for (int f = 302; f <= 488; f++) {
        const int near_it = f > CLOSES - 10 && f < CLOSED + 10, near_unsure = !right && f > UNSURE - 20 && f < SURE_AGAIN + 20;
        if (near_it || near_unsure) continue;
        calm = fmax(calm, fabs(root_bends(&r, outfit, right, f) - hers(right, f)));
        if (!outfit) further = fmax(further, fabs(further_bends(&r, right, f) - 0.5 * truly(right, f)));
    }
    for (int f = CLOSES - 12; f <= CLOSED + 12; f++) {
        const double is = root_bends(&r, 0, 1, f);
        if (f > CLOSES - 12) quickest = fmax(quickest, is - before);
        if (!half && is >= 0.5 * (OPEN + SHUT) / 2) half = f;
        before = is;
    }
    if (calm > 1.5 || further > 2) printf("  %.2f degrees from the dancer's at the root, %.2f further out\n", calm, further);
    check(calm <= 1.5 && further <= 2, "each finger is bent as the dancer's, left and right and in both outfits, however the hand is held, single frames in which the reading flips are not seen, and a fist is shut to 90");
    if (abs(half - (CLOSES + CLOSED) / 2) > 1 || quickest < 3) printf("  half shut in frame %d, at most %.1f degrees a frame\n", half, quickest);
    check(abs(half - (CLOSES + CLOSED) / 2) <= 1 && quickest >= 3, "a hand that closes does so when the dancer's does, and nearly as quickly: 35 degrees in 12 frames");
    double off = 0, jumps = 0;
    for (int f = UNSURE + 2; f < SURE_AGAIN - 2; f++) off = fmax(off, fabs(root_bends(&r, 0, 0, f) - root_bends(&as_it_was, 0, 0, f)));
    for (int f = CLOSED + 10; f < 500; f++) jumps = fmax(jumps, fabs(root_bends(&r, 0, 0, f) - root_bends(&r, 0, 0, f - 1)));
    if (off > 0.01 || jumps > 16) printf("  where it is unsure %.2f degrees from before; at most %.1f from one frame to the next\n", off, jumps);
    check(off <= 0.01 && jumps <= 16, "where the sizes do not agree which way the palm looks her fingers are as before, and go there and back without a jump");
    check(strstr(said, "left hand is unsure in") != NULL && strstr(said, "right hand is unsure") == NULL, "and it says so");
    nothing_else_of(&r, ELDREDA, 290, 500, "and nothing else is touched");
    free_result(&r);
}

static void so_much_of_it(void)
{
    struct result r = changed(READ "change 290-370 Eldreda right-hand read-fingers by 0.5\n", "half");
    const double was = root_bends(&as_it_was, 0, 1, 330), is = root_bends(&r, 0, 1, 330);
    check(fabs(is - (was + truly(1, 330)) / 2) < 1, "by 0.5 goes half of the way to the dancer's");
    check(fabs(root_bends(&r, 0, 0, 330) - root_bends(&as_it_was, 0, 0, 330)) < 0.001, "and the other hand is let be");
    free_result(&r);
}

static void what_cannot_be(void)
{
    check(refused("change 290-480 Eldreda hands read-fingers\n", "no line \"hands-read\""), "it needs a reading of the hands");
    check(refused("hands-read gone.hands\nchange 290-480 Eldreda hands read-fingers\n", "gone.hands"), "that is there");
    check(refused(READ "change 290-480 Eldreda head read-fingers\n", "read-fingers needs") && refused(READ "change 290-480 Eldreda hands read-fingers 0.8\n", "read-fingers needs") && refused(READ "change 290-480 Eldreda hands read-fingers by 1.5\n", "read-fingers needs"), "a hand, no number behind it, and no more than all of it");
    check(change_with("hands-read gone.hands\nchange 290-480 Eldreda head turn 5\n", "Two", "without") == 0, "who does not ask for it does not need it");
    write_hands("Somebody");
    check(refused(READ "change 290-480 Eldreda hands read-fingers\n", "has no dancer"), "and it has to know her");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    write_hands("");
    fingers_go_as_the_dancers();
    so_much_of_it();
    what_cannot_be();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
