/* test_change_fingers.c: has fingers and a thumb bend by so many degrees, by numbers and by the name of a shape, and looks from outside whether they do, and nothing else.
 * In:     build/tools/change.exe, and made-up dancers who have a thumb on the left hand too
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_fingers"
#define MORE_BONES THUMB, THUMB1,
#define MORE_BUILT { "Bip001 L Finger0", HAND, { -0.584, 1.062, 0.02 }, AS_AN_ARM }, { "Bip001 L Finger01", THUMB, { -0.608, 1.044, 0.02 }, AS_AN_ARM }
#include "made_up_moves.h"

static struct turn in_hand(const struct posed *p, int right, int bone) { return bone == KNUCKLE ? then(p->own[FINGER + right * RIGHT], p->own[KNUCKLE + right * RIGHT]) : p->own[bone + right * RIGHT]; }
static double bent_to_palm(struct turn t) { struct place x = turned_by(t, (struct place){ -1, 0, 0 }); return atan2(x.y, -x.x) * 180 / PI; }    /* degrees; fingers point along -x of a hand, and its palm looks along y */
static double round_apart(struct turn a, struct turn b) { return turned_apart((float[4]){ (float)a.x, (float)a.y, (float)a.z, (float)a.w }, (float[4]){ (float)b.x, (float)b.y, (float)b.z, (float)b.w }); }

static void fingers_bend(void)
{
    struct result r = changed("change 290-480 Eldreda hands fingers middle 40 60\n", "numbers");
    double most = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int right = 0; right < 2; right++) for (int f = 310; f <= 460; f += 10) {
        struct posed p = at_frame(&r, ELDREDA, outfit, f);
        most = fmax(most, fmax(fabs(bent_to_palm(in_hand(&p, right, FINGER)) - 40), fabs(bent_to_palm(in_hand(&p, right, KNUCKLE)) - 100)));
        most = fmax(most, 1000 * length_of(moved_by(&r, ELDREDA, outfit, f, HAND + right * RIGHT)));
    }
    if (most > 0.05) printf("  %.2f degrees or mm from it\n", most);
    check(most <= 0.05, "a finger is bent to the palm by 40 degrees at its root and by 60 more further out, on both hands, which stay where they were");
    nothing_else_of(&r, ELDREDA, 290, 480, "fingers bend, and nothing else is touched");
    free_result(&r);
}

static void a_thumb_lies_as_it_is_told(void)
{
    struct result r = changed("change 290-480 Eldreda left-hand fingers thumb 30 50 25 0\n", "thumb");
    const double a = PI / 180;
    const struct place to = { -cos(50 * a) * cos(30 * a), sin(50 * a), -cos(50 * a) * sin(30 * a) };    /* the thumb of a left hand is on the side of -z */
    double most = 0;
    int others = 1;
    for (int f = 310; f <= 460; f += 10) {
        struct posed p = at_frame(&r, ELDREDA, 0, f), was = at_frame(&as_it_was, ELDREDA, 0, f);
        most = fmax(most, fmax(degrees_between(turned_by(p.own[THUMB], (struct place){ -1, 0, 0 }), to), fabs(bent_to_palm(p.own[THUMB1]) - 25)));
        others &= round_apart(p.own[FINGER], was.own[FINGER]) < 0.01;
    }
    if (most > 0.05) printf("  %.2f degrees from it\n", most);
    check(most <= 0.05, "a thumb stands 30 degrees aside and 50 over the palm, and its next joint is bent by 25");
    check(others, "and fingers that are not said go on as they did");
    free_result(&r);
}

static void a_shape_has_a_name(void)
{
    struct result named = changed("shape claw middle 40 60 thumb 30 50 25 0\nchange 290-480 Dracaene hands fingers claw\n", "named"), numbers = changed("change 290-480 Dracaene hands fingers middle 40 60 thumb 30 50 25 0\n", "by-numbers");
    check(same_dances(&named, &numbers) && !same_dances(&named, &as_it_was), "a shape that stands once in the text does what its numbers do");
    free_result(&named);
    free_result(&numbers);
}

static void what_cannot_be(void)
{
    check(refused("change 290-480 Eldreda hands fingers claw\n", "no line \"shape\""), "a shape needs a line of its own");
    check(refused("shape claw middle 40 60\nshape claw middle 50 60\nchange 290-480 Eldreda hands fingers claw\n", "of that name already"), "and is said once");
    check(refused("shape claw\nchange 290-480 Eldreda hands fingers claw\n", "shape needs") && refused("shape claw middle soon\nchange 290-480 Eldreda hands fingers claw\n", "the shape claw needs"), "with numbers");
    check(refused("change 290-480 Eldreda hands fingers middle 200 10\n", "fingers: needs") && refused("change 290-480 Eldreda hands fingers thumb 20 30\n", "fingers: needs") && refused("change 290-480 Eldreda head fingers middle 40 60\n", "fingers: needs"), "that a finger can do, on a hand");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    fingers_bend();
    a_thumb_lies_as_it_is_told();
    a_shape_has_a_name();
    what_cannot_be();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
