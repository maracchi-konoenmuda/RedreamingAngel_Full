/* test_carry.c: the tool that carries a section over is tested at its files: a made-up small dance, a reading and characters go in, and only what comes out is read.
 * In:     build/tools/carry.exe; made-up figures and what is read of made-up dancers
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#include "run_carry.h"

static struct result as_it_was;

static void goes_as_read(const struct result *r)
{
    double body = 0, arms = 0, feet = 0, knees = 1000, lengths = 0, least_elbow = 1000, most_elbow = -1000, aside = 0, lowest[2] = { 1, 1 }, of_first = 1, highest = -1;
    for (int who = 0; who < THREE; who++) {
        struct dancing d = they_dance(2.35);
        for (int outfit = 0; outfit <= STORED; outfit++) {
            struct posed p = pose(r, who, outfit, frame_at(2.35));
            static const int OF_BODY[][2] = { { PELVIS, J_HIPS }, { SPINE1, J_SPINE2 }, { SPINE2, J_CHEST }, { HEAD, J_HEAD } };
            for (int i = 0; i < _countof(OF_BODY); i++) body = max(body, turned_off(&p, OF_BODY[i][0], d.turned[OF_BODY[i][1]]));
            for (int right = 0; right < 2; right++) {
                int b = right * RIGHT, j = right * J_RIGHT;
                arms = max(arms, degrees_between(off(p.at[FOREARM + b], p.at[UPPER_ARM + b]), off(d.at[J_FOREARM + j], d.at[J_ARM + j])));
                arms = max(arms, degrees_between(off(p.at[HAND + b], p.at[FOREARM + b]), off(d.at[J_HAND + j], d.at[J_FOREARM + j])));
                struct place foot = off(p.at[FOOT + b], by(d.at[J_FOOT + j], p.larger));
                feet = max(feet, hypot(foot.x, foot.z));
                knees = min(knees, off(p.at[CALF + b], p.at[FOOT + b]).z);
            }
        }
    }
    printf("  body %.2f degrees off, arms %.2f, feet %.1f cm\n", body, arms, feet * 100);
    check(body < 1.5, "hips, back and head of all three are turned as it was read");
    check(arms < 3, "and so are their arms");
    check(feet < 0.04, "their feet stand where it was read, as much farther aside as they are larger");
    check(knees > 0.02, "and their knees are bent, forward");

    for (int who = 0; who < THREE; who++) for (int outfit = 0; outfit < 2; outfit++) for (int f = FIRST; f <= LAST; f++) {
        struct posed p = pose(r, who, outfit, f);
        for (int right = 0; right < 2; right++) {
            static const int LIMB[] = { CALF, FOOT, TOE, FOREARM, HAND, FINGER };
            for (int i = 0; i < _countof(LIMB); i++) {
                int b = LIMB[i] + right * RIGHT;
                lengths = max(lengths, fabs(length_of(off(p.at[b], p.at[built[b].parent])) - length_of(built[b].place) * LARGER[who]));
            }
            struct turn elbow = p.own[FOREARM + right * RIGHT];
            aside = max(aside, hypot(elbow.x, elbow.y));
            least_elbow = min(least_elbow, elbow_bends(&p, right));
            most_elbow = max(most_elbow, elbow_bends(&p, right));
            double low = lowest_of_sole(&p, right);
            if (f >= FIRST + 15 && f <= LAST - 27) {             /* it goes out 12 frames before the section ends */
                lowest[outfit] = min(lowest[outfit], low + (outfit ? LOWER_IN_MOONLIT * LARGER[who] : 0));
                if (!who) of_first = min(of_first, low);    /* she is as large as the stored figure */
            }
            if (f > FIRST + 20 && f < frame_at(0.8)) highest = max(highest, low);
            if (f >= frame_at(2.1) && f <= frame_at(2.6)) highest = max(highest, low);
        }
    }
    printf("  limbs %.4f mm, elbows from %.1f to %.1f degrees, soles from %.2f and %.2f mm to %.2f mm\n", lengths * 1000, least_elbow, most_elbow, lowest[0] * 1000, lowest[1] * 1000, highest * 1000);
    check(lengths < 0.00001, "their limbs stay as long as they are");
    check(least_elbow > -0.01 && most_elbow < 60 && aside < 0.0001, "their elbows bend about their hinge only, and one way");
    check(lowest[0] > -0.0001 && lowest[1] > -0.0001, "no sole is deeper in the floor than where she just stands, in neither outfit");
    check(of_first > -0.0025, "and one that was too deep there comes up");
    check(highest < 0.006, "and where they stand their soles are on it");

    double slides = 0, lifts = 0;
    for (int who = 0; who < THREE; who++) {
        struct place at = bone_at(r, who, 0, frame_at(2.1), TOE);
        for (int f = frame_at(2.1); f < frame_at(2.6); f++) { struct place by_now = off(bone_at(r, who, 0, f, TOE), at); slides = max(slides, hypot(by_now.x, by_now.z)); }
        lifts = max(lifts, 0.03 - (bone_at(r, who, 0, frame_at(1.75), TOE).y - at.y));
    }
    printf("  a planted foot slides %.2f mm\n", slides * 1000);
    check(slides < 0.001, "a foot that stands does not slide");
    check(lifts <= 0, "and one that steps is lifted");

    double beside_knee = 0;
    for (int who = 0; who < THREE; who++) {
        struct posed p = pose(r, who, STORED, frame_at(2.35));
        struct turn knee = p.own[CALF];
        struct place is = turned_by(undone(p.round[THIGH]), off(p.at[KNEE_FIX], p.at[THIGH]));
        beside_knee = max(beside_knee, fabs(is.y - built[KNEE_FIX].place.y - KNEE_GOES * 2 * atan2(fabs(knee.z), fabs(knee.w))));
    }
    check(beside_knee < 0.0015, "a small bone beside a knee goes as it does in the clips of the stored figure");
}

static void rest_stays(const struct result *r)
{
    int movement = 1, dance = 1, fingers = 1, differ = 0;
    for (int who = 0; who < THREE; who++) {
        const struct bytes *was = &as_it_was.movements[who], *is = &r->movements[who];
        movement = movement && was->size == is->size && !memcmp(was->at, is->at, 24);
        for (int b = ALL; movement && b < BONES; b++) for (int f = 0; f < FRAMES; f++) {
            int same = !memcmp(movement_at(was, b, f), movement_at(is, b, f), 28);
            if (f < FIRST || f > LAST) movement = movement && same;
            else if (goes_on(b)) fingers = fingers && same;
            else differ += !same;
        }
        movement = movement && !memcmp(was->at + was->size - 64 - 4 * FRAMES, is->at + is->size - 64 - 4 * FRAMES, 64 + 4 * FRAMES);    /* the face */
        for (int outfit = 0; outfit < 2; outfit++) for (uint32_t moves = 0; moves < 4; moves++) for (int b = 0; b < MOONLIT_BONES; b++) for (int f = 0; f < FRAMES; f++) {
            const float *before = track_at(&as_it_was.dances[who][outfit], moves, b, f), *after = track_at(&r->dances[who][outfit], moves, b, f);
            if (!before != !after) { dance = 0; break; }
            if (!before) break;
            int same = !memcmp(before, after, (moves == 0 ? 3 : moves == 1 ? 4 : 1) * sizeof(float));
            if (f < FIRST || f > LAST) dance = dance && same;
            else if (moves == 3 || goes_on(b)) fingers = fingers && same;
            else differ += !same;
        }
    }
    check(movement && differ > 10000, "outside the section the stored movement is the same bit by bit, and in it it is not");
    check(dance, "and so are the dances, in both outfits");
    check(fingers, "fingers, eyes, face, hair, skirt and ribbon stay in the section too");

    double apart = 0;
    for (int who = 0; who < THREE; who++) for (int side = 0; side < 2; side++) {
        int f = side ? LAST : FIRST - 1;
        struct posed a = pose(r, who, 1, f), b = pose(r, who, 1, f + 1);
        for (int k = ALL; k < BONES; k++) if (!is_finger(k)) apart = max(apart, length_of(off(a.at[k], b.at[k])));
    }
    printf("  at the edges a bone goes %.2f mm in a frame\n", apart * 1000);
    check(apart < 0.006, "at both ends the section goes over into what is around it");
}

/* What is there already may begin on one leg where the section begins. */
static void they_stood_on_one_leg(void)
{
    double highest = -1;
    check(carry_with("", "--movement " HERE_NARROW "\\on-one-leg Two", "on-one-leg") == 0, "a section can begin where they stand on one leg");
    struct result r = carried("on-one-leg");
    for (int who = 0; who < THREE && r.movements[who].at; who++) for (int f = frame_at(2.1); f <= frame_at(2.6); f++) {
        struct posed p = pose(&r, who, 0, f);
        highest = max(highest, max(lowest_of_sole(&p, 0), lowest_of_sole(&p, 1)));
    }
    printf("  their soles are at most %.2f mm over the floor\n", highest * 1000);
    check(r.movements[0].at && highest < 0.006, "and they stand on the floor in it all the same");
    free_result(&r);
}

static void a_section(void)
{
    check(carry("plain") == 0 && strstr(said, "The section is carried over."), "a section is carried over");
    struct result r = carried("plain");
    if (!r.movements[0].at || !r.dances[0][1].at) { check(0, "with a movement and a dance in both outfits for everybody"); exit(1); }
    build_body("Bip001");
    goes_as_read(&r);
    rest_stays(&r);

    struct bytes text = read_bytes("out\\plain", "dance.txt"), was = read_bytes("", "dance.txt");
    check(text.at && strstr((char *)text.at, "movement   out/plain\n") && strstr((char *)text.at, "\ndance out/plain/Dracaene.dance\n") && strstr((char *)text.at, "\noutfit-dance out/plain/Eldreda.Moonlit.dance\n")
          && strstr((char *)text.at, "# What is said here stays as it is.\n") && strstr((char *)text.at, "\noutfit 6_characters_and_dance/Eldreda.Moonlit.outfit\n"), "a dance's text names what came out, and says the rest as before");
    check(text.at && strstr((char *)text.at, MOVES_TEXT), "its moves are still in it, word by word");
    write_file(HERE, L"dance.txt", text.at, text.size);
    check(carry_with("", "Two", "once-more") == 0, "and the next section can be carried over from there");
    free(text.at);
    free(was.at);

    write_text();
    check(carry_with("set OMP_NUM_THREADS=1&& ", "Two", "one-core") == 0, "it can do with one core");
    struct result one = carried("one-core");
    int same = 1;
    for (int who = 0; who < THREE; who++) same = same && same_bytes(one.movements[who], r.movements[who]) && same_bytes(one.dances[who][0], r.dances[who][0]) && same_bytes(one.dances[who][1], r.dances[who][1]);
    check(same, "and comes to the same, bit by bit");
    free_result(&one);

    check(carry_with("", "--earlier Two", "earlier") == 0, "an earlier reading, named by the dance's text, can be carried over too");
    struct result earlier = carried("earlier");
    double apart = 0;
    for (int who = 0; who < THREE && earlier.movements[who].at; who++) for (int f = 0; f < FRAMES; f += 7) {
        struct posed a = pose(&r, who, 0, f), b = pose(&earlier, who, 0, f);
        for (int k = 0; k < BONES; k++) apart = max(apart, length_of(off(a.at[k], b.at[k])));
    }
    check(apart < 0.0002, "and comes to the same if the same was read");
    free_result(&earlier);
    free_result(&r);
}

static int same_moves(const struct bytes *a, const struct bytes *b, int first, int last)    /* of the timeline; of the movement as it is stored */
{
    int same = a->at && b->at;
    for (int k = ALL; same && k < BONES; k++) same = !memcmp(movement_at(a, k, first - 30), movement_at(b, k, first - 30), (size_t)(last - first + 1) * 28);
    return same;
}
/* What src/1_read made can stand in the dance's text too. */
static void by_a_line_that_names_it(void)
{
    static struct result r, asked_for;
    reading_frames = "1-2";
    more_text = "reading 210-569 " READING_BEGINS " 7_read_again/Two dancers.outlines\n";
    write_text();
    check(carry_with("", "--earlier Two", "by-its-line") == 0 && carry_with("", "Two", "by-its-folder") == 0, "a reading that a line names is carried over");
    r = carried("by-its-line");
    asked_for = carried("by-its-folder");
    int same = 1;
    for (int who = 0; who < THREE; who++) same &= same_bytes(r.movements[who], asked_for.movements[who]) && same_bytes(r.dances[who][0], asked_for.dances[who][0]) && !same_bytes(r.movements[who], as_it_was.movements[who]);
    check(same, "and gives just what it gives if its folder is named");
    system("xcopy /e /i /q /y " HERE_NARROW "\\7_read_again\\Two \"" HERE_NARROW "\\7_read_again\\Two, once more\" >nul <nul");
    more_text = "reading 210-569 " READING_BEGINS " 7_read_again/Two, once more   dancers.outlines\n";
    write_text();
    check(carry_with("", "--earlier Two", "by-its-line") == 0, "a reading's folder may have blanks in its name, as a section may");
    free_result(&r);
    r = carried("by-its-line");
    same = 1;
    for (int who = 0; who < THREE; who++) same &= same_bytes(r.movements[who], asked_for.movements[who]);
    check(same, "and it is the same reading");
    free_result(&r);
    free_result(&asked_for);
    more_text = "reading 210-569 1.5 7_read_again/Two dancers.outlines\n";
    write_text();
    check(carry_with("", "--earlier Two", "wrong-second") != 0 && strstr(said, "begins at "), "but not if the line has it begin at another moment");
    more_text = "";
    reading_frames = "260-600";
    write_text();
}
static void where_no_reading_is(void)
{
    static struct result r;
    reading_frames = "300-450";
    more_text = "reading 480-600 " READING_BEGINS " reading outlines.npz\n";
    write_text();
    check(carry_with("", "--earlier Two", "in-part") == 0 && strstr(said, "Two: frames ") && strstr(said, "frames 270 to 299 ") && strstr(said, "frames 451 to 479 ") && strstr(said, "frames 480 to 509 stay as they are: they do not follow on the others that were read, and are too few by themselves") && strstr(said, "stay as they are"),
          "of a section only that is carried over which the readings are of, and it says what is not");
    r = carried("in-part");
    int stays = 1, goes = 1;
    for (int who = 0; who < THREE; who++) {
        stays = stays && same_moves(&as_it_was.movements[who], &r.movements[who], 270, 299) && same_moves(&as_it_was.movements[who], &r.movements[who], 451, 509);
        goes = goes && !same_moves(&as_it_was.movements[who], &r.movements[who], 350, 351);
    }
    check(stays && goes, "and there it stays as it is, bit by bit");
    free_result(&r);
    reading_frames = "300-350";
    write_text();
    check(carry_with("", "--earlier Two", "too-little") != 0 && strstr(said, "300 to 350") && strstr(said, "100 are needed"), "but not if that is too little");
    more_text = "";
    reading_frames = "260-600";
    write_text();
}

/* ---- What was looked up ---- */

static void where_they_are_hidden(void)
{
    static struct result r;
    double sideways = 0, away = 0, unsaid = 0;
    they.jumps_when_hidden = 0.4;
    write_readings();
    check(carry("hidden") == 0, "one is hidden behind another for a while");
    r = carried("hidden");
    for (int f = frame_at(1.4); f < frame_at(2.05); f++) sideways = max(sideways, fabs(bone_at(&r, LINDVERNE, 0, f, PELVIS).x - ASIDE * LARGER[LINDVERNE] * (from_to(section_seconds(f), 0.9, 2))));
    printf("  hidden: %.1f cm off\n", sideways * 100);
    check(sideways < 0.08, "what is read of her there does not say where she is");
    free_result(&r);

    they = (struct changes){ .wrong_away = 0.15, .wrong_from = 2, .wrong_until = 2.5 };
    write_readings();
    carry("wrong-away");
    r = carried("wrong-away");
    for (int f = frame_at(2.1); f < frame_at(2.4); f++) unsaid = max(unsaid, fabs(bone_at(&r, ELDREDA, 0, f, PELVIS).z));
    free_result(&r);
    of_her[ELDREDA] = "lost 387-424\n";                      /* from 1.95 to 2.57 s of the section */
    check(carry("lost") == 0, "the dance's text can say where somebody cannot be seen at all");
    r = carried("lost");
    for (int f = frame_at(2.1); f < frame_at(2.4); f++) away = max(away, fabs(bone_at(&r, ELDREDA, 0, f, PELVIS).z));
    printf("  lost: %.1f cm off, and %.1f cm if it is not said\n", away * 100, unsaid * 100);
    check(away < 0.06 && unsaid > 0.15, "how far away she seems to be there does not count");
    free_result(&r);
    of_her[ELDREDA] = "";
    they = (struct changes){ 0 };
}

/* The reading goes from frame 234 to 753 of the timeline. */
static double farthest_ahead(const char *lost, const char *frames, int first, int last)
{
    double most = 0;
    of_her[ELDREDA] = lost;
    write_text();
    check(carry_with("", frames, "lost-at-an-edge") == 0, "somebody can be lost where the reading begins or ends");
    struct result r = carried("lost-at-an-edge");
    for (int f = first; f < last; f++) most = max(most, fabs(bone_at(&r, ELDREDA, 0, f - 30, PELVIS).z));
    free_result(&r);
    of_her[ELDREDA] = "";
    return most;
}
static void lost_at_an_edge(void)
{
    static const char FIRST_OF_IT[] = "--frames 235-460 Two", LAST_OF_IT[] = "--frames 520-752 --reading " HERE_NARROW "\\7_read_again\\Two Three";
    they = (struct changes){ .wrong_away = 0.15, .wrong_from = -0.5, .wrong_until = 0.9 };
    write_readings();
    double unsaid = farthest_ahead("", FIRST_OF_IT, 290, 345), before = farthest_ahead("lost 200-330\n", FIRST_OF_IT, 290, 345), near_by = farthest_ahead("lost 238-330\n", FIRST_OF_IT, 290, 345);
    printf("  lost at the beginning: %.1f and %.1f cm off, and %.1f cm if it is not said\n", before * 100, near_by * 100, unsaid * 100);
    check(unsaid > 0.15 && before < 0.06, "if it began before the reading does, it counts how far away she is after it");
    check(near_by < 0.06, "or if hardly anything of the reading is before it");
    they = (struct changes){ .wrong_away = 0.5, .wrong_from = 6, .wrong_until = 10 };
    write_readings();
    unsaid = farthest_ahead("", LAST_OF_IT, 650, 700);
    double after = farthest_ahead("lost 628-800\n", LAST_OF_IT, 650, 700);
    printf("  lost at the end: %.1f cm off, and %.1f cm if it is not said\n", after * 100, unsaid * 100);
    check(unsaid > 0.15 && after < 0.06, "and if it ends after the reading does, how far away she was before it");
    of_her[ELDREDA] = "lost 200-800\n";
    check(carry("lost-in-all") != 0 && strstr(said, "Eldreda") && strstr(said, "lost"), "if they are lost in all of the reading it is refused");
    of_her[ELDREDA] = "";
    they = (struct changes){ 0 };
    write_readings();
}

static double foot_goes(const struct result *r, int who, int bone, double from, double to)
{
    struct place way = off(bone_at(r, who, 0, frame_at(to), bone), bone_at(r, who, 0, frame_at(from), bone));
    return hypot(way.x, way.z);
}
static void which_foot_stands(void)
{
    static struct result r;
    they.creeps = 0.15;
    write_readings();
    carry("creeps");
    r = carried("creeps");
    double seems = foot_goes(&r, DRACAENE, TOE + RIGHT, 2.1, 2.9);
    free_result(&r);
    of_her[DRACAENE] = "foot 385-460 right air\n";
    carry("air");
    r = carried("air");
    double air = foot_goes(&r, DRACAENE, TOE + RIGHT, 2.1, 2.9), other = foot_goes(&r, LINDVERNE, TOE + RIGHT, 2.1, 2.9);
    printf("  a foot that creeps goes %.1f cm, and %.1f cm if it is said to be in the air\n", seems * 100, air * 100);
    check(seems < 0.002 && air > 0.08, "a foot that seems to stand goes on if the dance's text says that it is in the air");
    check(other < 0.002, "but only hers");
    free_result(&r);
    of_her[DRACAENE] = "foot 385-460 right drags\n";
    carry("drags");
    r = carried("drags");
    double drags = foot_goes(&r, DRACAENE, TOE + RIGHT, 2.1, 2.9), over_floor = 0;
    for (int f = frame_at(2); f < frame_at(2.9); f++) over_floor = max(over_floor, bone_at(&r, DRACAENE, 0, f, TOE + RIGHT).y - 0.04 * LARGER[DRACAENE]);
    printf("  and %.1f cm if it is said to drag, at most %.2f cm over the floor\n", drags * 100, over_floor * 100);
    check(drags > 0.08 && over_floor < 0.005, "and one that drags goes on along the floor");
    free_result(&r);
    they.creeps = 0;
    write_readings();

    of_her[DRACAENE] = "foot 340-420 left stands\n";         /* it steps from 1.5 to 2 s, frames 360 to 390 */
    carry("stands");
    r = carried("stands");
    double stood = foot_goes(&r, DRACAENE, TOE, 1.3, 2.3), high = 0;
    for (int f = frame_at(1.3); f < frame_at(2.3); f++) high = max(high, bone_at(&r, DRACAENE, 0, f, TOE).y - 0.04 * LARGER[DRACAENE]);
    printf("  a foot that is said to stand goes %.2f cm and up %.2f cm\n", stood * 100, high * 100);
    check(stood < 0.002 && high < 0.005, "a foot that steps stands still if the text says that it stands");
    free_result(&r);

    of_her[DRACAENE] = "foot 396-430 left lifted 0.1\n";     /* it stands from 2 to 2.7 s, frames 390 to 432 */
    carry("lifted");
    r = carried("lifted");
    double up = bone_at(&r, DRACAENE, STORED, frame_at(2.38), TOE).y - 0.04, still = bone_at(&r, DRACAENE, STORED, frame_at(2.38), TOE + RIGHT).y - 0.04;
    printf("  a foot that is said to be lifted 10 cm is %.1f cm up\n", up * 100);
    check(fabs(up - 0.1) < 0.012 && still < 0.005, "and one that stands is lifted as high as the text says");
    free_result(&r);
    of_her[DRACAENE] = "";
}

/* A foot that steps quickly leaves its spot and comes down on the next one in one frame each. The AI model has it creep off and glide in. */
static void lands_at_once(void)
{
    static const double HARDLY_OFF = 0.006;                  /* m */
    static struct result r;
    double latest = -1000, soonest = 1000;
    they.blunts = 1;
    write_readings();
    carry("lands");
    r = carried("lands");
    for (int who = 0; who < THREE; who++) {
        struct place from = bone_at(&r, who, STORED, frame_at(BLUNT_FROM) - 12, TOE), to = bone_at(&r, who, STORED, frame_at(BLUNT_UNTIL) + 12, TOE);
        int leaves = frame_at(BLUNT_FROM) - 12, lands = frame_at(BLUNT_UNTIL) + 12;
        while (length_of(off(bone_at(&r, who, STORED, leaves, TOE), from)) < HARDLY_OFF) leaves++;
        while (length_of(off(bone_at(&r, who, STORED, lands, TOE), to)) < HARDLY_OFF) lands--;
        latest = fmax(latest, lands + 1 - frame_at(BLUNT_UNTIL));
        soonest = fmin(soonest, leaves - frame_at(BLUNT_FROM));
    }
    printf("  a quick step leaves its spot %.0f frames after the dancer's, and is at the next one %.0f after\n", soonest, latest);
    check(latest <= 2, "a foot lands when the dancer's does, however softly it was read");
    check(soonest >= -1, "and does not creep off before it");
    free_result(&r);
    they.blunts = 0;
    write_readings();
}

/* The dancer stands tall with a foot far back, on the balls of flat shoes: the heel is high up, and the leg just long enough. In high heels the ankle cannot come up as far, so a leg of ours would be too short. */
static void stands_tall_in_a_long_stride(void)
{
    static struct result r;
    double lowest = 1000, over_floor = 0;
    they.sinks = -DOWN;                                      /* the hips stay as high as they are at first */
    they.right_back = 0.5;
    they.longer_feet = 0.05;
    they.on_tip = 50;
    they.on_both = 2;
    they.tips_sooner = 0.4;
    write_readings();
    carry("stride");
    r = carried("stride");
    for (int who = 0; who < THREE; who++) {
        lowest = fmin(lowest, (bone_at(&r, who, STORED, frame_at(2.2), PELVIS).y - bone_at(&r, who, STORED, frame_at(0.4), PELVIS).y) * 100);
        for (int f = frame_at(2.05); f < frame_at(2.3); f++) over_floor = fmax(over_floor, length_of(off(bone_at(&r, who, STORED, f, TOE + RIGHT), bone_at(&r, who, STORED, frame_at(2.2), TOE + RIGHT))) * 1000);
    }
    printf("  with a foot far back the hips are %.1f cm lower than in standing, and it slides %.1f mm\n", -lowest, over_floor);
    check(lowest > -1.8, "nobody is drawn down by a leg that the dancer's heel would have let be shorter");
    check(over_floor < 2, "and the foot that comes nearer for it stands still");
    free_result(&r);
    they.sinks = they.right_back = they.longer_feet = they.on_tip = they.tips_sooner = 0;
    they.on_both = 0;
    write_readings();
}

/* The dance has the whole section in it already, and a part of it is carried over once more from the same reading, in frames of the timeline. So wherever that part
 * begins or ends, the foot has to go as it went. most: m that it is elsewhere; jump: m that it goes more, or less, in the frame over the border than it went there. */
static void once_more(const struct result *was, const char *frames, int bone, int first, int last, int border, double *most, double *jump)
{
    char options[128];
    sprintf_s(options, sizeof options, "--frames %s --movement " HERE_NARROW "\\out\\whole Two", frames);
    check(carry_with("", options, "once-more") == 0, "a part of a section can be carried over onto it");
    struct result r = carried("once-more");
    *most = 0;
    for (int f = first; f <= last; f++) *most = max(*most, length_of(off(bone_at(&r, DRACAENE, STORED, f - 30, bone), bone_at(was, DRACAENE, STORED, f - 30, bone))));
    struct place goes = off(bone_at(&r, DRACAENE, STORED, border - 29, bone), bone_at(&r, DRACAENE, STORED, border - 30, bone));
    struct place went = off(bone_at(was, DRACAENE, STORED, border - 29, bone), bone_at(was, DRACAENE, STORED, border - 30, bone));
    *jump = length_of(off(goes, went));
    free_result(&r);
}
/* The left foot steps from frame 360 to 390, and back from 432 to 456; the right one from 324 to 354. */
static void a_step_over_a_border(void)
{
    static struct result whole, r;
    double most, jump;
    write_text();
    check(carry_with("", "Two", "whole") == 0, "a section is carried over whole");
    whole = carried("whole");
    once_more(&whole, "270-451", TOE, 395, 451, 451, &most, &jump);
    printf("  a foot whose step goes on over the end is at most %.1f cm elsewhere, and %.1f mm in the frame over it\n", most * 100, jump * 1000);
    check(most < 0.03 && jump < 0.005, "a foot that is in mid-step where the section ends stood where it stood, and steps on");
    once_more(&whole, "330-509", TOE + RIGHT, 330, 420, 329, &most, &jump);
    printf("  and one whose step came in over the beginning %.1f cm, and %.1f mm\n", most * 100, jump * 1000);
    check(most < 0.03 && jump < 0.005, "one that is in mid-step where it begins comes to stand where it stood");
    free_result(&whole);

    /* Beyond the border they stand on their marks, a step aside from where they were read to be. The foot has just been lifted there. */
    check(carry_with("", "--frames 250-436 Two", "stands-there") == 0, "a section can end just as a foot is lifted");
    r = carried("stands-there");
    double slides = 0;
    for (int f = 398; f < 436; f++) slides = max(slides, length_of(off(bone_at(&r, DRACAENE, STORED, f - 30, TOE), bone_at(&r, DRACAENE, STORED, 437 - 30, TOE))));
    printf("  a foot that has hardly left its spot at the end slides %.2f mm\n", slides * 1000);
    check(slides < 0.002, "a foot that is still at its spot at the end stands there until then, where the dance beyond has it");
    free_result(&r);
}

/* A dancer in flat shoes turns on the balls of both feet with the heels high up. In high heels, which slope already, there is less room: a foot that carries her stays short of upright, and points ahead. */
static void on_the_tip_of_a_foot(void)
{
    static struct result r;
    double most = 0, tipped = 0;
    they.on_tip = 100;
    they.on_both = 1;
    write_readings();
    carry("on-tip");
    r = carried("on-tip");
    for (int f = frame_at(1.9); f < frame_at(2.75); f++) {
        struct posed p = pose(&r, DRACAENE, STORED, f), q = pose(&r, DRACAENE, STORED, f + 1);
        struct turn by_now = then(q.round[TOE], undone(p.round[TOE]));
        most = max(most, 2 * atan2(sqrt(by_now.x * by_now.x + by_now.y * by_now.y + by_now.z * by_now.z), fabs(by_now.w)) * 180 / 3.14159265358979);
        tipped = max(tipped, turned_off(&p, FOOT, (struct turn){ 0, 0, 0, 1 }));
    }
    printf("  a foot is tipped by %.0f degrees, and its toes turn by at most %.0f from one frame to the next\n", tipped, most);
    check(most < 25, "toes do not turn round when a foot stands on its tip");
    double least_ahead = 1, highest = 0, other_foot = 0, other_toes = 0;
    for (int who = 0; who < THREE; who++) for (int f = frame_at(2); f < frame_at(2.65); f++) {
        struct posed there = pose(&r, who, STORED, f), here = pose(&r, who, 0, f);    /* all of them are built alike here, but for how large they are */
        const struct turn none = { 0, 0, 0, 1 };
        other_foot = fmax(other_foot, fabs(turned_off(&there, FOOT, none) - turned_off(&here, FOOT, none)));
        other_toes = fmax(other_toes, fabs(turned_off(&there, TOE, none) - turned_off(&here, TOE, none)));
    }
    if (other_foot >= 1 || other_toes >= 5) printf("  her own foot goes %.1f degrees otherwise than the stored one, and her toes %.1f\n", other_foot, other_toes);
    check(other_foot < 1 && other_toes < 5, "where her shoes leave as much room as the stored ones, her foot goes just as theirs, and her toes but for being laid flat");
    for (int outfit = 0; outfit < 3; outfit++) for (int f = frame_at(2.2); f < frame_at(2.45); f++) {
        struct posed p = pose(&r, DRACAENE, outfit, f);
        struct place way = one_long(off(p.at[TOE], p.at[FOOT]));
        least_ahead = fmin(least_ahead, way.z);
        highest = fmax(highest, turned_off(&p, FOOT, (struct turn){ 0, 0, 0, 1 }));
    }
    if (least_ahead <= 0.05 || highest <= 40) printf("  a foot goes %.3f of its length ahead, and its heel up by %.0f degrees\n", least_ahead, highest);
    check(least_ahead > 0.05, "a foot never folds over backwards on its toes, in no outfit");
    check(highest > 40, "but its heel goes up as far as there is room");
    free_result(&r);
    they.on_tip = 0;
    they.on_both = 0;
    write_readings();
}

static double off_shin(const struct posed *p)                /* degrees that the left foot is off the line of its shin */
{
    struct place toes = one_long(off(p->at[TOE], p->at[FOOT])), down = one_long(off(p->at[FOOT], p->at[CALF]));
    return acos(min(toes.x * down.x + toes.y * down.y + toes.z * down.z, 1)) * 180 / 3.14159265358979;
}

/* A foot that rests on its tip behind the other one, and one that trails low over the floor in a step, point as the dancer's: there it is the ankle that has no more room, not the floor. */
static void a_foot_that_carries_nothing(void)
{
    static struct result r;
    double tipped[3] = { 0 }, nearest = 180, lowest = 1, still = 0;
    for (int in_step = 0; in_step < 3; in_step++) {          /* the last time it points further than anybody can */
        they.on_tip = in_step ? 0 : 75;
        they.trails = in_step ? in_step > 1 ? 120 : 60 : 0;
        they.steps_lower = in_step ? 0.07 : 0;
        write_readings();
        carry("carries-nothing");
        r = carried("carries-nothing");
        for (int who = 0; who < THREE; who++) for (int outfit = 0; outfit < 3; outfit++) {
            double highest = 0;
            for (int f = in_step ? frame_at(1.6) : frame_at(2.2); f < (in_step ? frame_at(1.9) : frame_at(2.45)); f++) {
                struct posed p = pose(&r, who, outfit, f);
                highest = fmax(highest, turned_off(&p, FOOT, (struct turn){ 0, 0, 0, 1 }));
                nearest = fmin(nearest, off_shin(&p));
                if (outfit != STORED) lowest = fmin(lowest, lowest_of_sole(&p, 0));
                if (in_step) still = fmax(still, turned_off(&p, FOOT + RIGHT, (struct turn){ 0, 0, 0, 1 }));
            }
            tipped[in_step] = who + outfit ? fmin(tipped[in_step], highest) : highest;
        }
        free_result(&r);
    }
    printf("  a foot that rests on its tip has its heel up by %.0f degrees, of 75, and one in a low step by %.0f, of 60; it stays %.0f off the line of the shin, its sole %.1f mm over the floor, and the other foot turns by %.1f\n",
        tipped[0], tipped[1], nearest, lowest * 1000, still);
    check(tipped[0] > 62 && tipped[1] > 48, "a foot that carries nothing points down as the dancer's does, however near the floor it is");
    check(nearest > 7, "but no ankle stretches further than an ankle can");
    check(lowest > -0.005, "and the tip of its shoe stays out of the floor");
    they.on_tip = they.trails = they.steps_lower = 0;
    write_readings();
}

/* While somebody stands still, what shakes is the reading. */
static double hips_shake(const char *into)                   /* m a frame, how far at most their way changes from one frame to the next */
{
    double most = 0;
    write_readings();
    carry(into);
    struct result r = carried(into);
    for (int f = frame_at(2.12); f < frame_at(2.58); f++) {
        struct place a = bone_at(&r, ELDREDA, 0, f - 1, PELVIS), b = bone_at(&r, ELDREDA, 0, f, PELVIS), c = bone_at(&r, ELDREDA, 0, f + 1, PELVIS);
        most = fmax(most, length_of(off(off(c, b), off(b, a))));
    }
    free_result(&r);
    return most;
}
static double head_nods(const char *into)                    /* degrees a frame, how far at most the head turns from one frame to the next */
{
    double most = 0;
    write_readings();
    carry(into);
    struct result r = carried(into);
    for (int f = frame_at(2.12); f < frame_at(2.58); f++) {
        struct posed a = pose(&r, ELDREDA, 0, f), b = pose(&r, ELDREDA, 0, f + 1);
        struct turn by_now = then(b.round[HEAD], undone(a.round[HEAD]));
        most = fmax(most, 2 * atan2(sqrt(by_now.x * by_now.x + by_now.y * by_now.y + by_now.z * by_now.z), fabs(by_now.w)) * 180 / 3.14159265358979);
    }
    free_result(&r);
    return most;
}
static void who_stands_still_does_not_twitch(void)
{
    double still = hips_shake("still");
    they.flickers = 0.1;
    double flickers = hips_shake("flickers");
    they.flickers = 0;
    they.shakes = 0.004;
    double shakes = hips_shake("shakes");
    printf("  hips change their way by %.3f mm a frame, by %.3f if one way flickers, and by %.3f if all shake\n", still * 1000, flickers * 1000, shakes * 1000);
    check(flickers < still + 0.00005, "one way of reading that loses a dancer again and again does not make them twitch");
    check(shakes < still + 0.00005, "nor does a reading that shakes");
    they = (struct changes){ .jumps_away = 0.3 };
    double jumps = hips_shake("jumps-away");
    printf("  and by %.3f mm if one way has them further away again and again\n", jumps * 1000);
    check(jumps < still + 0.00005, "one way of reading that is wrong in how far away a dancer is does not count");
    they = (struct changes){ .only_stand = 1, .shifts = 0.01 };
    write_readings();
    carry("shifts");
    struct result r = carried("shifts");
    double shifts = 0;
    struct place at = bone_at(&r, ELDREDA, 0, frame_at(1.5), PELVIS);
    for (int f = frame_at(1.5); f < frame_at(2.6); f++) shifts = fmax(shifts, length_of(off(bone_at(&r, ELDREDA, 0, f, PELVIS), at)));
    free_result(&r);
    printf("  and go by %.1f mm if it has their legs shift by 10 mm in how far away they are\n", shifts * 1000);
    check(shifts < 0.002, "nor does a reading move them to and fro whose legs shift a little to the camera and back");
    they = (struct changes){ .only_stand = 1, .bounces = 0.06 };
    write_readings();
    carry("bounces");
    r = carried("bounces");
    double lowest = 10, highest = 0, ball = 0;
    for (int f = frame_at(1.5); f < frame_at(2.6); f++) {
        lowest = min(lowest, bone_at(&r, ELDREDA, 0, f, PELVIS).y);
        highest = max(highest, bone_at(&r, ELDREDA, 0, f, PELVIS).y);
        ball = max(ball, length_of(off(bone_at(&r, ELDREDA, 0, f, TOE), bone_at(&r, ELDREDA, 0, frame_at(1.5), TOE))));
    }
    free_result(&r);
    double bounces = (highest - lowest) / LARGER[ELDREDA] / they.bounces;
    printf("  of a bounce over standing feet that seem to go up with it %.0f %% arrive, and the ball of a foot goes %.1f mm\n", bounces * 100, ball * 1000);
    check(bounces > 0.8 && ball < 0.002, "a bounce arrives, even if the reading has the feet go up a little with it");
    they = (struct changes){ 0 };
    double calm = head_nods("no-nods");
    they.nods = 2.4;
    double nods = head_nods("nods");
    printf("  a head turns by %.3f degrees a frame, and by %.3f if its reading nods\n", calm, nods);
    check(nods < calm + 0.08, "a head whose reading nods by a little to and fro is as calm");
    they = (struct changes){ 0 };
    write_readings();
}

/* The neck of the reading is two bones, and ours is one: that has to point where both do together. */
static void leans_the_neck(void)
{
    double least = 1000, most = 0;
    they.neck = 30;
    write_readings();
    check(carry("neck") == 0, "a dancer can lean the head");
    struct result r = carried("neck");
    for (int who = 0; who < THREE && r.movements[who].at; who++) {
        struct place goes[2];
        for (int i = 0; i < 2; i++) {
            struct posed p = pose(&r, who, 0, frame_at(i ? 2.2 : 1.2));
            goes[i] = turned_by(undone(p.round[SPINE2]), one_long(off(p.at[HEAD], p.at[NECK])));
        }
        double leant = acos(min(goes[0].x * goes[1].x + goes[0].y * goes[1].y + goes[0].z * goes[1].z, 1)) * 180 / 3.14159265358979;
        least = min(least, leant);
        most = max(most, leant);
    }
    printf("  a neck that leans by %.0f degrees leans by %.1f to %.1f\n", they.neck, least, most);
    check(least > 0.95 * they.neck && most < 1.05 * they.neck, "a neck bends as far as the dancer's");
    free_result(&r);
    they.neck = 0;
    write_readings();
}

/* Whoever turns on the ball of a foot keeps that ball on its spot, and the ankle swings round it. A flat shoe is longer than one with a high heel, so the dancer's ankle swings wider than ours. */
static void turns_on_the_ball_of_a_foot(void)
{
    double aside = 0, slides = 0, turned = 0;
    they.longer_feet = 0.08;
    they.pivots = 60;
    write_readings();
    check(carry("pivots") == 0, "a dancer can turn on the ball of a foot");
    struct result r = carried("pivots");
    for (int who = 0; who < THREE && r.movements[who].at; who++) {
        struct place is = bone_at(&r, who, 0, frame_at(2.1), TOE);
        for (int f = frame_at(2.1); f <= frame_at(2.6); f++) {
            struct dancing d = they_dance(section_seconds(f));
            struct posed p = pose(&r, who, 0, f);
            struct place stance = off(p.at[TOE], p.at[TOE + RIGHT]), otherwise = off(stance, by(off(d.at[J_BALL], d.at[J_BALL + J_RIGHT]), p.larger)), goes = off(p.at[TOE], is);
            aside = max(aside, hypot(otherwise.x, otherwise.z));
            slides = max(slides, hypot(goes.x, goes.z));
            turned = max(turned, turned_off(&p, FOOT, (struct turn){ 0, 0, 0, 1 }));
        }
    }
    printf("  a foot that turns on its ball by %.0f degrees stands %.1f mm otherwise to the other one than the dancer's, and slides %.2f mm\n", turned, aside * 1000, slides * 1000);
    check(turned > 50 && aside < 0.01, "a foot that turns on its ball stands to the other one as the dancer's does");
    check(slides < 0.002, "and does not slide meanwhile");
    free_result(&r);
    they.longer_feet = they.pivots = 0;
    write_readings();
}

/* The section lies two metres beside the dance around it, and the feet cross. The way there and back must not go into one foot sooner than into the other.
 * frames: from when until when it is carried over. By itself it would look for a calm place to come in, and how far the feet are off hangs on which it takes: from the first of them on some
 * stands are so short that the feet are hardly at rest together. */
static void crosses_the_feet_far_away(const char *frames, const char *into)
{
    double off_most = 0, goes = 0;
    int wrong = 0, crossed = 0;
    they.paces = 1;
    studio_floor = STUDIO_LARGER " 2 5.5";
    write_readings();
    write_text();
    check(carry_with("", frames, into) == 0, "a section can lie two metres beside the dance around it");
    struct result r = carried(into);
    for (int who = 0; who < THREE && r.movements[who].at; who++) {
        double begins = bone_at(&r, who, 0, FIRST, PELVIS).x;
        for (int f = frame_at(0.75); f <= frame_at(2.3); f++) {
            struct dancing d = they_dance(section_seconds(f));
            struct posed p = pose(&r, who, 0, f);
            struct place stance = off(p.at[TOE], p.at[TOE + RIGHT]), theirs = by(off(d.at[J_BALL], d.at[J_BALL + J_RIGHT]), p.larger), otherwise = off(stance, theirs);
            goes = max(goes, p.at[PELVIS].x - by(d.at[J_HIPS], p.larger).x - begins);
            if (d.at[J_FOOT].y > 0.084 || d.at[J_FOOT + J_RIGHT].y > 0.084) continue;    /* one is lifted */
            off_most = max(off_most, hypot(otherwise.x, otherwise.z));
            crossed += theirs.x > 0.08;
            wrong += fabs(theirs.x) > 0.08 && (stance.x > 0) != (theirs.x > 0);
        }
    }
    printf("  two metres away feet stand up to %.1f cm otherwise to each other than the dancers', crossed for %d frames and %d times the wrong way, and all go up to %.0f cm there\n", off_most * 100, crossed, wrong, goes * 100);
    check(crossed > 20 && !wrong, "a leg is in front only where the dancer's is, though the dance around it is two metres away");
    check(off_most < 0.12, "and the feet stand to each other as the dancer's do");
    free_result(&r);
    they.paces = 0;
    studio_floor = STUDIO_LARGER " 0 5.5";
    write_readings();
}

/* Where the dance ends no stand follows on the last one, and where it begins none is before the first. */
static void lifted_at_its_ends(void)
{
    static struct result r;
    double up[2];
    they.later = 3.2;                                        /* so that the dance is over while they still stand there */
    write_readings();
    for (int is_said = 0; is_said < 2; is_said++) {
        of_her[DRACAENE] = is_said ? "foot 690-749 left air\nfoot 700-740 left lifted 0.1\n" : "foot 690-749 left air\n";
        write_text();
        check(carry_with("", "--frames 520-749 --reading " HERE_NARROW "\\7_read_again\\Two Three", "to-the-end") == 0, "a section can be the last of the dance");
        r = carried("to-the-end");
        up[is_said] = bone_at(&r, DRACAENE, STORED, 720 - 30, TOE).y - 0.04;
        free_result(&r);
    }
    printf("  after the last stand a foot that is said to be lifted 10 cm is %.1f cm up, and %.1f if it is not said\n", up[1] * 100, up[0] * 100);
    check(fabs(up[1] - 0.1) < 0.012 && up[0] < 0.05, "a foot is lifted as high as the text says after it stood for the last time, too");
    they.later = 0;
    write_readings();

    dance_begins = "4.2";                                    /* its first frame is 252 */
    of_her[DRACAENE] = "foot 252-300 left air\nfoot 257-293 left lifted 0.1\n";
    write_text();
    check(carry_with("", "--frames 252-460 Two", "from-the-beginning") == 0, "a section can be the first of the dance");
    r = carried("from-the-beginning");
    up[0] = bone_at(&r, DRACAENE, STORED, 275 - 252, TOE).y - 0.04;
    printf("  and before the first stand it is %.1f cm up\n", up[0] * 100);
    check(fabs(up[0] - 0.1) < 0.012, "and before it stands for the first time");
    free_result(&r);

    they.paces = 1;
    write_readings();
    for (int is_said = 0; is_said < 2; is_said++) {
        of_her[DRACAENE] = is_said ? "foot 252-345 left drags\n" : "foot 252-345 left air\n";
        write_text();
        carry_with("", "--frames 252-460 Two", "drags-from-the-beginning");
        r = carried("drags-from-the-beginning");
        up[is_said] = 0;
        for (int f = 0; f < 90; f++) up[is_said] = max(up[is_said], bone_at(&r, DRACAENE, STORED, f, TOE).y - 0.04);
        free_result(&r);
    }
    printf("  one that is said to drag there is at most %.1f cm up, and %.1f in the air\n", up[1] * 100, up[0] * 100);
    check(up[1] < 0.03 && up[0] > 0.06, "and one that drags before it stands for the first time stays low");    /* evening it out leaves a little of so high a step */
    they.paces = 0;
    write_readings();
    dance_begins = SONG_BEGINS;
    of_her[DRACAENE] = "";
}

/* ---- Evened out, and with its snap ---- */

static double turns_by(struct turn a, struct turn b)         /* degrees */
{
    struct turn t = then(b, undone(a));
    return 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / 3.14159265358979;
}
/* How many frames a bone takes from nine tenths of the speed at which it came to one tenth, round the moment when it stops. */
static double arrives_in(const struct result *r, int bone)
{
    enum { ROUND = 14 };
    double speed[2 * ROUND + 1], top = 0, at[2] = { 0 };
    for (int i = 0; i <= 2 * ROUND; i++) {
        int f = frame_at(2.35) - ROUND + i;
        struct posed a = pose(r, ELDREDA, 0, f), b = pose(r, ELDREDA, 0, f + 1);
        speed[i] = turns_by(a.round[bone], b.round[bone]);
        top = max(top, speed[i]);
    }
    for (int k = 0; k < 2; k++) {
        double least = top * (k ? 0.1 : 0.9);
        int last = 2 * ROUND - 1;
        while (last > 0 && speed[last] < least) last--;
        at[k] = last + (speed[last] - least) / (speed[last] - speed[last + 1]);
    }
    return at[1] - at[0];
}
static void a_sharp_stop_stays_sharp(void)
{
    they = (struct changes){ .swings = 120 };
    write_readings();
    check(carry("stops") == 0, "an arm can swing up and stop dead");
    struct result r = carried("stops");
    double arm = arrives_in(&r, UPPER_ARM + RIGHT), fore = arrives_in(&r, FOREARM + RIGHT), hand = arrives_in(&r, HAND + RIGHT);
    printf("  a dead stop takes an upper arm %.1f frames, a forearm %.1f and a hand %.1f\n", arm, fore, hand);
    check(arm < 4.4 && fore < 4.4 && hand < 5.2, "and is there within 4 to 5 frames, as sharp as the evening leaves it");    /* by the bell curve, and calmed where it is quick: 5.4 and 6.8 */
    free_result(&r);
    they = (struct changes){ .trembles = 1.5 };
    write_readings();
    carry("trembles");
    r = carried("trembles");
    double trembles = 0;
    for (int f = frame_at(2.1); f < frame_at(2.4); f++) for (int later = 1; later <= 11; later++) {
        struct posed one = pose(&r, ELDREDA, 0, f), other = pose(&r, ELDREDA, 0, f + later);
        trembles = max(trembles, turns_by(one.own[HAND + RIGHT], other.own[HAND + RIGHT]) / 2);
    }
    printf("  a hand that is read to tremble by %.2f degrees to each side does so by %.2f\n", they.trembles, trembles);
    check(trembles < 0.5, "and a hand that trembles while it rests is calmed");
    free_result(&r);
    they = (struct changes){ 0 };
    write_readings();
}

/* ---- What belongs to the dance ---- */

static void what_the_text_says(void)
{
    static struct result r, plain;
    write_readings();
    carry("plain");
    plain = carried("plain");
    studio_floor = STUDIO_LARGER " 0.5 5.5";
    carry("floor");
    r = carried("floor");
    double aside = bone_at(&r, ELDREDA, 0, frame_at(2), PELVIS).x - bone_at(&plain, ELDREDA, 0, frame_at(2), PELVIS).x;
    printf("  half a metre further on the studio's floor they go %.1f cm further in the two steps that there are\n", aside * 100);
    check(aside > 0.02 && aside < 0.5, "it goes by the dance's text where the studio's floor lies on our stage");
    free_result(&r);
    studio_floor = STUDIO_LARGER " 0 5.5";
    of_her[LINDVERNE] = "shoulders 5\n";
    carry("shoulders");
    r = carried("shoulders");
    double higher[THREE];
    for (int who = 0; who < THREE; who++) {
        struct posed is = pose(&r, who, 0, frame_at(2.3)), was = pose(&plain, who, 0, frame_at(2.3));
        higher[who] = degrees_between(off(is.at[UPPER_ARM], is.at[NECK]), off(was.at[UPPER_ARM], was.at[NECK]));
    }
    printf("  shoulders %.2f degrees higher\n", higher[LINDVERNE]);
    check(fabs(higher[LINDVERNE] - 5) < 0.7 && higher[ELDREDA] < 0.01, "and by how much somebody's shoulders go higher");
    of_her[LINDVERNE] = "";
    free_result(&r);

    static const char *const LINES[2] = { "elsewhere 365-400 right 0.2 back 0.1\n", "elsewhere 365-400 front 0.15\n" };    /* while they stand still aside; at 403 they step back */
    static const struct place GO[2] = { { -0.2, 0, -0.1 }, { 0, 0, 0.15 } };
    double off_place = 0, foot_off = 0, slid = 0, at_ends = 0;
    for (int i = 0; i < 2; i++) {
        of_her[ELDREDA] = LINES[i];
        check(carry("elsewhere") == 0, "a dancer can stand elsewhere than the studio has her");
        r = carried("elsewhere");
        for (int who = 0; who < THREE; who++) {
            struct place by = who == ELDREDA ? GO[i] : (struct place){ 0 };
            for (int f = 368; f < 399; f++) {
                struct posed is = pose(&r, who, 0, f), next = pose(&r, who, 0, f + 1), was = pose(&plain, who, 0, f);
                off_place = max(off_place, length_of(off(off(is.at[PELVIS], was.at[PELVIS]), by)));
                for (int side = 0; side <= RIGHT; side += RIGHT) {
                    foot_off = max(foot_off, length_of(off(off(is.at[TOE + side], was.at[TOE + side]), by)));
                    slid = max(slid, length_of(off(next.at[TOE + side], is.at[TOE + side])));
                }
            }
            for (int k = 0; k < 2; k++) at_ends = max(at_ends, length_of(off(bone_at(&r, who, 0, k ? 509 : 270, PELVIS), bone_at(&plain, who, 0, k ? 509 : 270, PELVIS))));
        }
        free_result(&r);
    }
    printf("  who stands elsewhere has her hips up to %.1f cm off there and her feet %.1f, a foot slides %.2f mm a frame, and at the ends it is %.2f mm\n", off_place * 100, foot_off * 100, slid * 1000, at_ends * 1000);
    check(off_place < 0.02 && foot_off < 0.03, "and hips and feet are there, as far off as the line says, and nobody else's");
    check(slid < 0.001 && at_ends < 0.003, "without a foot that slides, and at both ends all is as it was, but for 3 mm that nobody sees");
    of_her[ELDREDA] = "elsewhere 365-382 right 0.2\nelsewhere 383-400 right 0.2\n";
    check(carry("one-after-another") == 0, "one line may follow right after another");
    r = carried("one-after-another");
    double furthest = 0, nearest = 1;
    for (int f = 300; f < 460; f++) {
        double right = bone_at(&plain, ELDREDA, 0, f, PELVIS).x - bone_at(&r, ELDREDA, 0, f, PELVIS).x;
        furthest = max(furthest, right);
        if (f >= 368 && f < 398) nearest = min(nearest, right);
    }
    printf("  and by two lines, one after another, that say 20 cm she is %.1f to %.1f cm off\n", nearest * 100, furthest * 100);
    check(furthest < 0.22 && nearest > 0.18, "and then the two do not add up");
    free_result(&r);
    of_her[ELDREDA] = "";
    free_result(&plain);
}

static int refused(const char *options, const char *because)
{
    int code = carry_with("", options, "refused");
    struct bytes none = read_bytes("out\\refused", "dance.txt");
    int right = code != 0 && !none.at && strstr(said, because) != NULL;
    if (!right) printf("  %s: \"%s\" is not said\n", options, because);
    free(none.at);
    return right;
}
static void what_is_refused(void)
{
    write_text();
    check(refused("Four", "the dance has no section \"Four\"") && refused("", "carry [--frames") && refused("Two --quick", "carry [--frames"), "a section that is not there is not carried over");
    check(refused("--frames 280-300 Two", "100 are needed") && refused("--frames 280 Two", "--frames needs"), "nor so few frames that nothing is left between its ends");
    check(refused("One", "cannot open it"), "nor one that was not read");
    check(refused("--reading " HERE_NARROW "\\7_read_again\\Two --frames 40-200 Two", "the frames asked for need"), "nor frames that the reading does not have");
    check(carry_with("", "--frames 280-460 --movement " HERE_NARROW "\\out\\plain Two", "frames") == 0 && strstr(said, "frames 280 to 460"), "but any other frames can be asked for, and another movement to lay them into");
    struct bytes was = read_bytes("out\\plain", "Eldreda.motion"), is = read_bytes("out\\frames", "Eldreda.motion");
    check(was.at && is.at && !memcmp(movement_at(&was, PELVIS, 249), movement_at(&is, PELVIS, 249), 28) && !memcmp(movement_at(&was, CALF, 431), movement_at(&is, CALF, 431), 28) && memcmp(movement_at(&was, CALF, 340), movement_at(&is, CALF, 340), 28),
          "and only those are others then");
    free(was.at);
    free(is.at);

    left_out = "movement ";
    write_text();
    left_out = "";
    check(carry_with("", "--movement " HERE_NARROW "\\movement Two", "named") == 0, "a text without the movement is enough if the command says where it is");
    struct bytes text = read_bytes("out\\named", "dance.txt");
    check(text.at && strstr((char *)text.at, "\nmovement out/named\n"), "and the text that comes out names the one that came out");
    free(text.at);
    write_text();

    write_file(HERE, L"out\\plain\\kept.txt", "kept", 4);
    char command[512] = "\"build\\tools\\carry.exe --data " HERE_NARROW " --dance " HERE_NARROW "\\dance.txt --into " HERE_NARROW "\\out\\plain Two >" HERE_NARROW "\\said.txt 2>&1\"";
    struct bytes before = read_bytes("out\\plain", "Eldreda.dance");
    int code = system(command);
    struct bytes after = read_bytes("out\\plain", "Eldreda.dance"), kept = read_bytes("out\\plain", "kept.txt"), told = read_bytes("", "said.txt");
    check(code && same_bytes(before, after) && kept.at && strstr((char *)told.at, "nothing is written over"), "what is there already is never written over");
    free(before.at); free(after.at); free(kept.at); free(told.at);

    static const char *const NEEDED[] = { "stored-on", "movement", "studio-floor", "studio" };
    int found = 0;
    for (int i = 0; i < _countof(NEEDED); i++) {
        char word[32], fault[64];
        sprintf_s(word, sizeof word, i == 3 ? "%s camera" : "%s ", NEEDED[i]);
        sprintf_s(fault, sizeof fault, "no line \"%s\"", NEEDED[i]);
        left_out = word;
        write_text();
        found += refused("Two", fault);
    }
    left_out = "";
    check(found == _countof(NEEDED), "it says which line it misses in the dance's text");

    static const char *const WRONG[][2] = {
        { "lost 6-5\n", "lost needs" }, { "lost 5-6 7\n", "lost needs" }, { "foot 5-9 left\n", "foot needs" }, { "foot 5-9 left lifted\n", "foot needs" }, { "foot 5-9 both stands\n", "foot needs" },
        { "foot 5-9 left stands 3\n", "foot needs" }, { "reach 5-9 left knee\n", "reach needs" }, { "reach 5-9 left hand Dracaene\n", "reach needs" }, { "reach 5-9 left hand right Nobody\n", "who is no other dancer" },
        { "reach 5-9 left hand right Eldreda\n", "who is no other dancer" }, { "shoulders high\n", "shoulders needs" },
        { "elsewhere 5-9\n", "elsewhere needs" }, { "elsewhere 5-9 right\n", "elsewhere needs" }, { "elsewhere 5-9 up 0.1\n", "elsewhere needs" }, { "elsewhere 5-9 right 0.1 left 0.1\n", "elsewhere needs" }, { "elsewhere 5-9 back 3\n", "elsewhere needs" },
    };
    found = 0;
    for (int i = 0; i < _countof(WRONG); i++) { of_her[ELDREDA] = WRONG[i][0]; write_text(); found += refused("Two", WRONG[i][1]); }
    of_her[ELDREDA] = "";
    studio_floor = "1.1 0";
    write_text();
    found += refused("Two", "studio-floor needs");
    studio_floor = STUDIO_LARGER " 0 5.5";
    check(found == _countof(WRONG) + 1, "and which line it cannot read");

    write_text();
    CopyFileW(L"" HERE_NARROW "\\7_read_again\\Two\\Dracaene.reading", L"" HERE_NARROW "\\7_read_again\\Two\\Eldreda.reading", FALSE);
    check(refused("Two", "it is a reading of Dracaene, and not of Eldreda"), "nor is somebody else's reading taken for hers");
    write_readings();
    static const char WITH_HOLE[] = "dances 0 220 one\ndances 320 400 two\n";
    write_file(HERE, L"stretches.txt", WITH_HOLE, sizeof WITH_HOLE - 1);
    check(refused("Two", "270 to 349"), "nor a list of stretches in which frames of the section are missing");
    check(carry_with("", "--frames 360-500 Two", "no-hole") == 0, "unless they are elsewhere");
    write_file(HERE, L"stretches.txt", STRETCHES, sizeof STRETCHES - 1);

    build_stored(0);
    write_file(HERE, L"stored.character", file_bytes, file_size);
    check(refused("Two", "no clip in which she dances"), "the stored figure has to show how the small bones go");
    build_stored(1);
    write_file(HERE, L"stored.character", file_bytes, file_size);
    struct bytes movement = read_bytes("movement", "Dracaene.motion");
    write_file(HERE, L"movement\\Dracaene.motion", movement.at, movement.size - 4);
    check(refused("Two", "it is not whole"), "and a movement that is not whole is not used");
    write_file(HERE, L"movement\\Dracaene.motion", movement.at, movement.size);
    free(movement.at);
}

int main(void)
{
    make_all();
    as_it_was = read_result("movement", "6_characters_and_dance");
    a_section();
    they_stood_on_one_leg();
    by_a_line_that_names_it();
    where_no_reading_is();
    where_they_are_hidden();
    lost_at_an_edge();
    which_foot_stands();
    a_step_over_a_border();
    lands_at_once();
    stands_tall_in_a_long_stride();
    on_the_tip_of_a_foot();
    a_foot_that_carries_nothing();
    who_stands_still_does_not_twitch();
    leans_the_neck();
    turns_on_the_ball_of_a_foot();
    crosses_the_feet_far_away("--frames 270-509 Two", "paces-early");
    crosses_the_feet_far_away("--frames 294-509 Two", "paces");
    lifted_at_its_ends();
    a_sharp_stop_stays_sharp();
    what_the_text_says();
    what_is_refused();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
