/* test_carry.c: the tool that carries a section over is tested at its files: a made-up small dance, a reading and characters go in, and only what comes out is read.
 * In:     build/carry.exe; made-up figures and what is read of made-up dancers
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
            if (f >= FIRST + 15 && f <= LAST - 15) {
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
    int film = 1, dance = 1, fingers = 1, differ = 0;
    for (int who = 0; who < THREE; who++) {
        const struct bytes *was = &as_it_was.films[who], *is = &r->films[who];
        film = film && was->size == is->size && !memcmp(was->at, is->at, 24);
        for (int b = ALL; film && b < BONES; b++) for (int f = 0; f < FRAMES; f++) {
            int same = !memcmp(film_at(was, b, f), film_at(is, b, f), 28);
            if (f < FIRST || f > LAST) film = film && same;
            else if (goes_on(b)) fingers = fingers && same;
            else differ += !same;
        }
        film = film && !memcmp(was->at + was->size - 64 - 4 * FRAMES, is->at + is->size - 64 - 4 * FRAMES, 64 + 4 * FRAMES);    /* the face */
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
    check(film && differ > 10000, "outside the section the stored movement is the same bit by bit, and in it it is not");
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
    check(carry_with("", "--film build\\tests\\carry\\on-one-leg Two", "on-one-leg") == 0, "a section can begin where they stand on one leg");
    struct result r = carried("on-one-leg");
    for (int who = 0; who < THREE && r.films[who].at; who++) for (int f = frame_at(2.1); f <= frame_at(2.6); f++) {
        struct posed p = pose(&r, who, 0, f);
        highest = max(highest, max(lowest_of_sole(&p, 0), lowest_of_sole(&p, 1)));
    }
    printf("  their soles are at most %.2f mm over the floor\n", highest * 1000);
    check(r.films[0].at && highest < 0.006, "and they stand on the floor in it all the same");
    free_result(&r);
}

static void a_section(void)
{
    check(carry("plain") == 0 && strstr(said, "The section is carried over."), "a section is carried over");
    struct result r = carried("plain");
    if (!r.films[0].at || !r.dances[0][1].at) { check(0, "with a movement and a dance in both outfits for everybody"); exit(1); }
    build_body("Bip001");
    goes_as_read(&r);
    rest_stays(&r);

    struct bytes text = read_bytes("out\\plain", "dance.txt"), was = read_bytes("", "dance.txt");
    check(text.at && strstr((char *)text.at, "movement   out/plain\n") && strstr((char *)text.at, "\ndance out/plain/Dracaene.dance\n") && strstr((char *)text.at, "\noutfit-dance out/plain/Eldreda.Moonlit.dance\n")
          && strstr((char *)text.at, "# What is said here stays as it is.\n") && strstr((char *)text.at, "\noutfit 6_characters_and_dance/Eldreda.Moonlit.outfit\n"), "a dance's text names what came out, and says the rest as before");
    write_file(HERE, L"dance.txt", text.at, text.size);
    check(carry_with("", "Two", "once-more") == 0, "and the next section can be carried over from there");
    free(text.at);
    free(was.at);

    write_text();
    check(carry_with("set OMP_NUM_THREADS=1&& ", "Two", "one-core") == 0, "it can do with one core");
    struct result one = carried("one-core");
    int same = 1;
    for (int who = 0; who < THREE; who++) same = same && same_bytes(one.films[who], r.films[who]) && same_bytes(one.dances[who][0], r.dances[who][0]) && same_bytes(one.dances[who][1], r.dances[who][1]);
    check(same, "and comes to the same, bit by bit");
    free_result(&one);

    check(carry_with("", "--earlier Two", "earlier") == 0, "an earlier reading, named by the dance's text, can be carried over too");
    struct result earlier = carried("earlier");
    double apart = 0;
    for (int who = 0; who < THREE && earlier.films[who].at; who++) for (int f = 0; f < FRAMES; f += 7) {
        struct posed a = pose(&r, who, 0, f), b = pose(&earlier, who, 0, f);
        for (int k = 0; k < BONES; k++) apart = max(apart, length_of(off(a.at[k], b.at[k])));
    }
    check(apart < 0.0002, "and comes to the same if the same was read");
    free_result(&earlier);
    free_result(&r);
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

    they = (struct changes){ .wrong_away = 0.15 };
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

static double goes_round(struct turn t)                      /* degrees about the bone itself, from -180 to 180 */
{
    double by = 2 * atan2(t.x, t.w) * 180 / 3.14159265358979;
    return by > 180 ? by - 360 : by < -180 ? by + 360 : by;
}

static void what_a_hand_reaches(void)
{
    static struct result r, plain;
    carry("plain");
    plain = carried("plain");
    of_her[ELDREDA] = "reach 380-410 left cheek\nreach 380-410 right hip\n";
    of_her[LINDVERNE] = "reach 380-410 right hip\nreach 380-410 left cheek\n";
    of_her[DRACAENE] = "reach 380-410 left hip\nreach 380-410 right cheek\n";
    check(carry("reach") == 0 && strstr(said, "the left hand of Eldreda is at their cheek from 380 to 410"), "the dance's text can say what a hand reaches, and it is told");
    r = carried("reach");
    double most = 0, before = 1, girdle = 0, fastest = 0, untouched = 0, least_elbow = 1000, most_elbow = 0, aside = 0;
    for (int who = 0; who < THREE; who++) for (int outfit = 0; outfit < 2; outfit++) {
        struct place palms[2] = { 0 };
        for (int f = FIRST; f <= LAST; f++) {
            struct posed p = pose(&r, who, outfit, f), was = pose(&plain, who, outfit, f);
            for (int right = 0; right < 2; right++) {
                int cheek = right == (who == DRACAENE), bone = right * RIGHT;
                struct place spot = cheek ? HER_CHEEK : HER_HIP;
                if (right) spot.x = -spot.x;
                struct place goal = hangs(&p, cheek ? HEAD : PELVIS, spot), is = palm(&p, right);
                if (f >= 350 && f <= 380) most = max(most, length_of(off(is, goal)));
                if (f == 320) before = min(before, length_of(off(is, goal)));
                if (f < 325 || f > 405) untouched = max(untouched, length_of(off(is, palm(&was, right))));
                if (f == 365) girdle = max(girdle, degrees_between(off(p.at[UPPER_ARM + bone], p.at[CLAVICLE + bone]), off(was.at[UPPER_ARM + bone], was.at[CLAVICLE + bone])));
                if (f > 325 && f < 405) fastest = max(fastest, length_of(off(is, palms[right])));
                palms[right] = is;
                least_elbow = min(least_elbow, elbow_bends(&p, right));
                most_elbow = max(most_elbow, elbow_bends(&p, right));
                aside = max(aside, hypot(p.own[FOREARM + bone].x, p.own[FOREARM + bone].y));
            }
        }
    }
    printf("  palms %.2f mm off cheek and hip, %.1f cm before; the shoulder girdle turns %.1f degrees; %.1f cm a frame at most; elbows %.1f to %.1f degrees\n", most * 1000, before * 100, girdle, fastest * 100, least_elbow, most_elbow);
    check(most < 0.001 && before > 0.05, "a palm is at her cheek or hip as long as the text says, on either side of all three");
    check(girdle > 0.5 && girdle < 6.5, "the shoulder girdle helps, but only a little");
    check(fastest < 0.12, "the hand comes and goes softly");
    check(untouched < 0.00002, "and goes as it was read otherwise");
    check(least_elbow > -0.01 && most_elbow < 151 && aside < 0.0001, "the elbow bends one way only");
    free_result(&r);

    /* On the way her arm goes round once, so that there is no shortest way to the cheek all the time. */
    of_her[ELDREDA] = "reach 380-410 right cheek\n";
    of_her[LINDVERNE] = of_her[DRACAENE] = "";
    they.circles = 1;
    write_readings();
    carry("circles");
    r = carried("circles");
    double turns_most = 0;
    for (int f = FIRST + 1; f <= LAST; f++) {
        struct posed one = pose(&r, ELDREDA, 0, f - 1), next = pose(&r, ELDREDA, 0, f);
        for (int b = UPPER_ARM + RIGHT; b <= TWIST3 + RIGHT; b++) {
            if (is_finger(b)) continue;
            struct turn by_now = then(undone(one.round[b]), next.round[b]);
            turns_most = max(turns_most, 2 * atan2(sqrt(by_now.x * by_now.x + by_now.y * by_now.y + by_now.z * by_now.z), fabs(by_now.w)) * 180 / 3.14159265358979);
        }
    }
    printf("  an arm that goes round turns %.1f degrees a frame at most\n", turns_most);
    check(turns_most > 10 && turns_most < 45, "a hand gets there softly from an arm that goes round, too");
    free_result(&r);
    they.circles = 0;

    /* A hand that is turned far the one way, and has to be turned the other way at the hip: it goes there as a wrist can. */
    double farthest = 0, twists_most = 0, was_at = 0, is_at = 0;
    of_her[ELDREDA] = "reach 380-410 right hip\n";
    they.twisted = 110;
    write_readings();
    carry("twisted");
    r = carried("twisted");
    for (int f = FIRST + 1; f <= LAST; f++) {
        struct posed one = pose(&r, ELDREDA, 0, f - 1), next = pose(&r, ELDREDA, 0, f);
        double now = goes_round(next.own[HAND + RIGHT]);
        farthest = max(farthest, fabs(now));
        twists_most = max(twists_most, fabs(goes_round(next.own[TWIST3 + RIGHT]) - goes_round(one.own[TWIST3 + RIGHT])));
        if (f == 320) was_at = now;
        if (f == 365) is_at = now;
    }
    printf("  a hand goes from %.0f to %.0f degrees round, %.0f at most, and the forearm goes along by %.1f a frame\n", was_at, is_at, farthest, twists_most);
    check(farthest < 126 && fabs(is_at - was_at) > 180, "a hand never goes further round than a wrist can");
    check(twists_most < 15, "and the bones in the forearm go along softly");
    free_result(&r);
    they.twisted = 0;
    write_readings();

    of_her[ELDREDA] = "reach 380-410 left hand right Dracaene\n";    /* Eldreda stands to the audience's left; so her right hand is nearer */
    of_her[LINDVERNE] = "";
    of_her[DRACAENE] = "";
    of_her[ELDREDA] = "reach 380-410 left hand right Dracaene\n";
    check(carry("too-far") == 0 && strstr(said, "the hand of Dracaene from 380 to 410, but for up to ") && strstr(said, "the arm does not stretch or bend so far"), "it says by how much an arm is too short");
    of_her[ELDREDA] = "reach 380-410 left hand right Dracaene\n";
    of_her[DRACAENE] = "reach 380-410 right hand left Eldreda\n";
    check(carry("hands") == 0, "two can hold hands");
    r = carried("hands");
    double met = 0, apart = 1, moved = 1;
    for (int f = 350; f <= 380; f += 5) {
        struct place marks = { MADE_UP[ELDREDA].mark[0] - MADE_UP[DRACAENE].mark[0], 0, MADE_UP[ELDREDA].mark[1] - MADE_UP[DRACAENE].mark[1] };
        struct posed one = pose(&r, ELDREDA, 0, f), other = pose(&r, DRACAENE, 0, f), one_was = pose(&plain, ELDREDA, 0, f), other_was = pose(&plain, DRACAENE, 0, f);
        met = max(met, length_of(off(sum(palm(&one, 0), marks), palm(&other, 1))));
        apart = min(apart, length_of(off(sum(palm(&one_was, 0), marks), palm(&other_was, 1))));
        moved = min(moved, min(length_of(off(palm(&one, 0), palm(&one_was, 0))), length_of(off(palm(&other, 1), palm(&other_was, 1)))));
    }
    printf("  held hands are %.2f mm apart, %.1f cm before, and each goes at least %.1f cm\n", met * 1000, apart * 100, moved * 100);
    check(met < 0.002 && apart > 0.1, "their palms meet");
    check(moved > 0.05, "and both go towards each other");
    free_result(&r);
    free_result(&plain);
    of_her[ELDREDA] = of_her[DRACAENE] = "";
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
    check(aside > 0.05 && aside < 0.5, "it goes by the dance's text where the studio's floor lies on our stage");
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
    check(refused("--reading build\\tests\\carry\\7_read_again\\Two --frames 40-200 Two", "the frames asked for need"), "nor frames that the reading does not have");
    check(carry_with("", "--frames 280-460 --film build\\tests\\carry\\out\\plain Two", "frames") == 0 && strstr(said, "frames 280 to 460"), "but any other frames can be asked for, and another movement to lay them into");
    struct bytes was = read_bytes("out\\plain", "Eldreda.motion"), is = read_bytes("out\\frames", "Eldreda.motion");
    check(was.at && is.at && !memcmp(film_at(&was, PELVIS, 249), film_at(&is, PELVIS, 249), 28) && !memcmp(film_at(&was, CALF, 431), film_at(&is, CALF, 431), 28) && memcmp(film_at(&was, CALF, 340), film_at(&is, CALF, 340), 28),
          "and only those are others then");
    free(was.at);
    free(is.at);

    write_file(HERE, L"out\\plain\\kept.txt", "kept", 4);
    char command[512] = "\"build\\carry.exe --data build\\tests\\carry --dance build\\tests\\carry\\dance.txt --into build\\tests\\carry\\out\\plain Two >build\\tests\\carry\\said.txt 2>&1\"";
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
    build_stored(0);
    write_file(HERE, L"stored.character", file_bytes, file_size);
    check(refused("Two", "no clip in which she dances"), "the stored figure has to show how the small bones go");
    build_stored(1);
    write_file(HERE, L"stored.character", file_bytes, file_size);
    struct bytes film = read_bytes("movement", "Dracaene.motion");
    write_file(HERE, L"movement\\Dracaene.motion", film.at, film.size - 4);
    check(refused("Two", "it is not whole"), "and a movement that is not whole is not used");
    write_file(HERE, L"movement\\Dracaene.motion", film.at, film.size);
    free(film.at);
}

int main(void)
{
    static const wchar_t *const FOLDERS[] = { L"", L"\\6_characters_and_dance", L"\\movement", L"\\on-one-leg", L"\\reading", L"\\7_read_again", L"\\7_read_again\\Two", L"\\out" };
    static const char STRETCHES[] = "dances 0 220 one\ngame 5 10 other\ndances 220 500 two\n";
    CreateDirectoryW(L"build\\tests", NULL);
    for (int i = 0; i < _countof(FOLDERS); i++) {
        wchar_t path[MAX_PATH];
        swprintf_s(path, MAX_PATH, L"%ls%ls", HERE, FOLDERS[i]);
        CreateDirectoryW(path, NULL);
    }
    write_bodies();
    write_camera_into(HERE);
    write_outlines_into(HERE, L"reading\\outlines.npz", 0);
    write_file(HERE, L"stretches.txt", STRETCHES, sizeof STRETCHES - 1);
    write_readings();
    as_it_was = read_result("movement", "6_characters_and_dance");
    a_section();
    they_stood_on_one_leg();
    where_they_are_hidden();
    which_foot_stands();
    what_a_hand_reaches();
    what_the_text_says();
    what_is_refused();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
