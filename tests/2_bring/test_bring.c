/* test_bring.c: brings a made-up clip of the earlier project into the dance of three made-up dancers, and holds what comes out against both.
 * In:     build/tools/bring.exe, build/tools/into_code.exe
 * Out:    what was wrong; ends with 1 if anything was
 *
 * In the clip they dance the same steps, but ASIDE further to one side, with their elbows further bent, and in Moonlit with an upper arm of its own, as two of the real ones have.
 * What the real files have and is easily got wrong: the clip begins in the middle of the song and is shorter than the dance; what an outfit's clip holds is what is different there,
 * and stands beside what it borrows; one of them says once more what the default outfit's says. The left foot stands all through both ways, so that it has to step by itself. */
#define OWN_FOLDER "bring"
#define PROGRAM "bring"
#include "../2_change/made_up_moves.h"

enum { CLIP_BEGINS = 151, CLIP_LONG = 400 };                 /* which frame of the timeline its first one is; its frames, up to 550 */
static int way_long = 28;                                    /* frames in which it comes, and goes */
static const double ELBOW_MORE = 17, ARM_IN_MOONLIT = 6;     /* degrees */
static double aside = 0.05, up;                              /* m, as the stored figure is built, that they stand further aside, and that their hips are higher */

static double hips_more;                                     /* degrees that their hips are turned further there, and with them all that hangs on them */

/* ---- The clip ---- */

static struct place hips_there(int who, int f) { struct place p = hips_are(who, f); p.x += aside; p.y += up; return p; }
static int they_move_there(int who, int moonlit, int b, int at, struct turn *own)
{
    const int of = b >= OF_LEFT && b < SKIRT ? b - RIGHT : b;
    hips_go = hips_are;                                      /* a leg goes from where the hips are to where the foot is: both are moved aside alike, and what they are higher the knees give */
    int moves = they_move(who, moonlit, b, at, own);
    if (of == ALL && hips_more != 0) *own = then(faces(hips_more), *own);
    hips_go = hips_there;
    if (up != 0 && of >= THIGH && of <= FOOT) {
        const int right = of != b, f = at + BEGINS;
        struct turn hips = faces(yaw(f));
        struct place ankle = foot_is(right, f), hip = sum(sum(hips_are(who, at), (struct place){ 0, up, 0 }), turned_by(hips, (struct place){ right ? 0.1 : -0.1, -0.05, 0 })), way = off(ankle, hip), ahead = turned_by(hips, (struct place){ 0, 0, 1 });
        double length = length_of(way), bows = sqrt(0.16 - length * length / 4);
        way = one_long(way);
        ahead = one_long(off(ahead, by(way, times_each(ahead, way))));
        struct place hinge = square_to(ahead, way), knee = sum(hip, sum(by(way, length / 2), by(ahead, bows))), x = one_long(off(hip, knee)), below = one_long(off(knee, ankle));
        struct turn thigh = to_axes(x, square_to(hinge, x), hinge), calf = to_axes(below, square_to(hinge, below), hinge);
        *own = of == THIGH ? then(undone(hips), thigh) : of == CALF ? then(undone(thigh), calf) : then(undone(calf), built[b].round);
    }
    if (of == FOREARM) *own = then(built[b].turn, round_about((struct place){ 0, 0, 1 }, elbow_is(who, at + BEGINS) + ELBOW_MORE));
    if (b == UPPER_ARM && moonlit) *own = then(*own, round_about((struct place){ 0, 1, 0 }, ARM_IN_MOONLIT));
    return moves;
}
static void dance_there(int there) { danced = there ? they_move_there : they_move; hips_go = there ? hips_there : hips_are; }

static int row_of(int f) { return f - CLIP_BEGINS; }          /* f: of the timeline */
static void put_clip_track(uint32_t moves, int b, double larger)
{
    put_track(moves, (uint32_t)b, CLIP_LONG);
    for (int row = 0; row < CLIP_LONG; row++) {
        const int f = row + CLIP_BEGINS - BEGINS;
        struct turn t = turn_as_it_is(b, f);
        struct place p = by(place_as_it_is(b, f), larger);
        if (moves) put_floats(4, &t.x); else put_floats(3, &p.x);
    }
}
static void put_earlier_end(void)
{
    put_no_felt();
    put_looking();
    for (int i = 0; i < 4; i++) put_number(0);               /* no states, moves or forms */
    put_steps();
    put_words("Sharpness", 64); put_number(0); put_counted(24 / 4);
}

static int own_forearm;                                      /* 1: the clip of the other outfit says once more how a forearm goes; 2: and has it otherwise */
static int hangs_elsewhere, is_longer;                       /* 1: her hair hangs on another bone there; a forearm is a little longer */
static void write_earlier(int who)
{
    static const int OF_ITS_OWN[] = { UPPER_ARM, HAND, RIBBON };
    wchar_t name[64];
    build_body(MADE_UP[who].hips);
    if (hangs_elsewhere) built[HAIR].parent = NECK;
    if (is_longer) built[HAND].place.x *= 1.001;
    dance_there(1);
    now_who = who;
    now_moonlit = 0;
    file_size = 20;
    put_names(who, "Default");
    put_number(0);
    put_counts_of(0, 2);
    put_whole_body(LARGER[who], 0);
    put_earlier_clip("Stand", "", 1, 1, UINT32_MAX, 2, 0, 0, 0);
    put_earlier_clip("Someone_Together_MadeUp", "", 5, 0, UINT32_MAX, CLIP_LONG, 2 * (BONES - ALL), 0, 0);
    for (int b = ALL; b < BONES; b++) { put_clip_track(0, b, LARGER[who]); put_clip_track(1, b, LARGER[who]); }
    put_earlier_end();
    uint32_t goes_with = close_file("CHARACTR", 26);
    swprintf_s(name, _countof(name), L"%hs.earlier", MADE_UP[who].name);
    write_file(HERE, name, file_bytes, file_size);

    now_moonlit = 1;
    file_size = 20;
    put_names(who, "Moonlit");
    put_number(goes_with);
    put_counts_of(1, 2);
    for (uint32_t b = 0; b < BONES; b++) put_number(b);
    put_number(UINT32_MAX);
    put_number(0);
    for (uint32_t i = 0; i < _countof(SHAPES); i++) put_number(i);
    put_number(1); put_number(0);                            /* its clips stand the other way about */
    put_whole_body(LARGER[who], 1);
    put_earlier_clip("Someone_Together_MadeUp", "", 5, 0, UINT32_MAX, CLIP_LONG, _countof(OF_ITS_OWN) + (own_forearm != 0), 0, 0);
    for (int i = 0; i < _countof(OF_ITS_OWN); i++) put_clip_track(1, OF_ITS_OWN[i], LARGER[who]);
    if (own_forearm) { now_who = own_forearm == 1 ? who : !who * DRACAENE; put_clip_track(1, FOREARM + RIGHT, LARGER[who]); now_who = who; }
    put_earlier_clip("Stand", "", 1, 1, UINT32_MAX, 2, 0, 0, 0);
    put_earlier_end();
    close_file("CHARACTR", 26);
    swprintf_s(name, _countof(name), L"%hs.Moonlit.earlier", MADE_UP[who].name);
    write_file(HERE, name, file_bytes, file_size);
    dance_there(0);
}
/* Her movement for that clip, as it is stored: as many frames as the clip has. */
static void write_earlier_movement(int who, int bones)
{
    wchar_t name[64];
    build_body("Bip001");
    dance_there(1);
    now_who = who;
    now_moonlit = 0;
    file_size = 0;
    put("MOTION01", 8);
    put_number(CLIP_LONG); put_float(60); put_number((uint32_t)bones); put_number(1);
    for (int b = ALL; b < ALL + bones; b++) {
        put_words(built[b].name, 64);
        for (int row = 0; row < CLIP_LONG; row++) { const int f = row + CLIP_BEGINS - BEGINS; struct place p = place_as_it_is(b, f); struct turn t = turn_as_it_is(b, f); put_floats(3, &p.x); put_floats(4, &t.x); }
    }
    put_words("Smiles", 64);
    for (int row = 0; row < CLIP_LONG; row++) put_float(0.25);
    swprintf_s(name, _countof(name), L"%hs%ls.motion", MADE_UP[who].name, bones == BONES - ALL ? L"" : L".fewer");
    write_file(HERE, name, file_bytes, file_size);
    dance_there(0);
}

/* ---- The command ---- */

#define OF(who, in_moonlit, movement) " --of " who " " HERE_NARROW "\\" who ".earlier " in_moonlit " " movement
#define OF_WHOLE(who) OF(who, HERE_NARROW "\\" who ".Moonlit.earlier", HERE_NARROW "\\" who ".motion")
#define LEAVES " --leave Skn_?_Chest*,Ctr_Hair_01"
#define WAYS " --comes 28 --goes 28"
#define CLIP " --clip Together_MadeUp --begins 151"
static int bring(const char *options, const char *into) { write_text(); return run_on("dance.txt", "", options, into); }
static int refuses(const char *options, const char *because)
{
    int code = bring(options, "refused");
    return code == 1 && strstr(said, because) != NULL && GetFileAttributesA(HERE_NARROW "\\out\\refused") == INVALID_FILE_ATTRIBUTES;
}

/* ---- What has to come out ---- */

static int stays(int b) { return (b >= CHEST && b <= CHEST4) || (b >= CHEST + RIGHT && b <= CHEST4 + RIGHT) || b == HAIR; }
static int wholly(int f) { return f >= FROM - 1 + way_long && f <= TO + 1 - way_long; }

/* The clip's own numbers where all of it is there, bit by bit; of what stays those of before; and elsewhere nothing but as it was. */
static int keys_are_right(const struct result *r, int who)
{
    static const int NUMBERS[] = { 3, 4 };
    build_body(MADE_UP[who].hips);
    now_who = who;
    for (int outfit = 0; outfit < 2; outfit++) for (int b = ALL; b < MOONLIT_BONES; b++) for (uint32_t moves = 0; moves < 2; moves++) for (int f = BEGINS; f < BEGINS + FRAMES; f++) {
        const float *was = track_at(&as_it_was.dances[who][outfit], moves, (uint32_t)b, f - BEGINS), *is = track_at(&r->dances[who][outfit], moves, (uint32_t)b, f - BEGINS);
        const int same = f < FROM || f > TO || stays(b);
        float clip[4];
        if (!was != !is) { printf("  %s: %s came or went\n", MADE_UP[who].name, built[b].name); return 0; }
        if (!is || (!same && !wholly(f))) continue;
        now_moonlit = outfit;
        dance_there(1);
        struct turn t = turn_as_it_is(b, f - BEGINS);
        struct place p = by(place_as_it_is(b, f - BEGINS), LARGER[who]);
        dance_there(0);
        const double numbers[2][4] = { { p.x, p.y, p.z }, { t.x, t.y, t.z, t.w } };
        for (int k = 0; k < NUMBERS[moves]; k++) clip[k] = (float)numbers[moves][k];
        if (memcmp(is, same ? was : clip, NUMBERS[moves] * sizeof *is)) { printf("  %s, outfit %d: %s is not as in the %s in frame %d\n", MADE_UP[who].name, outfit, built[b].name, same ? "dance" : "clip", f); return 0; }
    }
    for (int f = 0; f < FRAMES; f++) if (*track_at(&as_it_was.dances[who][0], 3, 0, f) != *track_at(&r->dances[who][0], 3, 0, f)) { printf("  her face is another one in frame %d\n", f + BEGINS); return 0; }
    return 1;
}

static int movement_is_right(const struct result *r, int who)
{
    build_body("Bip001");
    now_who = who;
    now_moonlit = 0;
    for (int b = ALL; b < BONES; b++) for (int f = BEGINS; f < BEGINS + FRAMES; f++) {
        const int same = f < FROM || f > TO || stays(b);
        float clip[7];
        if (!same && !wholly(f)) continue;
        dance_there(1);
        struct turn t = turn_as_it_is(b, f - BEGINS);
        struct place p = place_as_it_is(b, f - BEGINS);
        dance_there(0);
        const double numbers[7] = { p.x, p.y, p.z, t.x, t.y, t.z, t.w };
        for (int k = 0; k < 7; k++) clip[k] = (float)numbers[k];
        if (memcmp(movement_at(&r->movements[who], b, f - BEGINS), same ? movement_at(&as_it_was.movements[who], b, f - BEGINS) : clip, sizeof clip)) { printf("  the movement of %s is wrong in frame %d\n", built[b].name, f); return 0; }
    }
    const size_t shapes = 24 + (size_t)(BONES - ALL) * (64 + FRAMES * 28);
    return r->movements[who].size == as_it_was.movements[who].size && !memcmp(r->movements[who].at + shapes, as_it_was.movements[who].at + shapes, as_it_was.movements[who].size - shapes);
}

/* On both ways a foot is where it was or where the clip has it, but for one step of a third of a second; and it does not go through the floor. */
static int feet_step(const struct result *r, int who)
{
    static const double SAME = 0.0005;                       /* m */
    enum { STEP_LONGEST = 20 };
    for (int right = 0; right < 2; right++) for (int way = 0; way < 2; way++) {
        const int from = way ? TO + 1 - way_long : FROM, until = way ? TO : FROM - 1 + way_long;
        int on_its_way = 0;
        for (int f = from; f <= until; f++) {
            struct posed p = at_frame(r, who, 0, f);
            struct place was = by(foot_is(right, f), LARGER[who]), there = was, at = p.at[FOOT + right * RIGHT];
            there.x += aside * LARGER[who];
            on_its_way += length_of(off(at, was)) > SAME && length_of(off(at, there)) > SAME;
            if (at.y < was.y - SAME) { printf("  frame %d: a foot is %.4f m too low\n", f, was.y - at.y); return 0; }
        }
        if (on_its_way > STEP_LONGEST) { printf("  %s: a foot is on its way in %d frames\n", MADE_UP[who].name, on_its_way); return 0; }
    }
    return 1;
}
static int text_has(const char *folder, const char *line)
{
    char path[64];
    sprintf_s(path, sizeof path, "out\\%s", folder);
    struct bytes b = read_bytes(path, "dance.txt");
    int has = b.at && strstr((char *)b.at, line) != NULL;
    free(b.at);
    return has;
}

/* ---- The tests ---- */

static void it_is_brought(void)
{
    more_text = "changed 270-509 1234abcd before\nchanged-by 300-400 Eldreda hips place up 0.01\nmade 200-400 1234abcd before | 1234abcd before\nchest-done 200-600\n";
    check(bring(CLIP WAYS LEAVES OF_WHOLE("Eldreda") OF_WHOLE("Dracaene") " Two", "brought") == 0, "two of them are brought");
    more_text = "";
    struct result r = carried("brought");
    check(keys_are_right(&r, ELDREDA) && keys_are_right(&r, DRACAENE), "where all of the clip is there its keys are taken bit by bit in both outfits, and all else is as it was");
    check(movement_is_right(&r, ELDREDA) && movement_is_right(&r, DRACAENE), "so is the movement as it is stored, but for its face");
    check(same_file(&r, &as_it_was, LINDVERNE) && same_bytes(r.movements[LINDVERNE], as_it_was.movements[LINDVERNE]), "who is not named stays");
    build_body(MADE_UP[ELDREDA].hips);
    check(body_is_sound(&r, ELDREDA), "Eldreda's body goes over without a jump");
    check(feet_step(&r, ELDREDA) && feet_step(&r, DRACAENE), "each foot goes over by one step, and else stands still where it stands");
    check(text_has("brought", "chest-done 200-269") && text_has("brought", "chest-done 510-600"), "the chest is not done any more in these frames");
    check(!text_has("brought", "changed ") && !text_has("brought", "changed-by") && !text_has("brought", "270-") && text_has("brought", "made       200-269"), "what was done to these frames before is gone from the text");
    free_result(&r);
}

/* The same dance named by the folder with its code, as nobody has a record of it before the first step. */
static void from_code(void)
{
    system("if exist " HERE_NARROW "\\polka rd /s /q " HERE_NARROW "\\polka");
    write_text();
    check(system("\"build\\tools\\into_code.exe --whole --into " HERE_NARROW "\\polka --dance " HERE_NARROW "\\dance.txt >nul 2>&1\"") == 0 && system("\"build\\tools\\into_code.exe --compile " HERE_NARROW "\\polka >nul 2>&1\"") == 0, "the made-up dance becomes code");
    struct result lined, coded;
    check(bring(CLIP WAYS LEAVES OF_WHOLE("Eldreda") " Two", "lined") == 0, "she is brought into the text");
    lined = carried("lined");
    check(run_on("polka", "", CLIP WAYS LEAVES OF_WHOLE("Eldreda") " Two", "coded") == 0, "and into the code");
    coded = carried("coded");
    for (int who = 0; who < THREE; who++) check(same_file(&lined, &coded, who) && same_bytes(lined.movements[who], coded.movements[who]), "both come to the same, bit by bit");
    struct bytes record = read_bytes("out\\coded", "polka.made");
    check(record.at && strstr((char *)record.at, "lies-in    out/coded"), "beside it lies the record");
    free(record.at);
    free_result(&lined);
    free_result(&coded);
}

static void a_leg_is_too_short_between(void)
{
    aside = 0.3, up = 0.04, way_long = 100;                                 /* in both her legs reach; but not from the one's hips to the other's foot */
    write_earlier(ELDREDA);
    check(bring(CLIP " --comes 100 --goes 100" LEAVES OF_WHOLE("Eldreda") " Two", "high") == 0 && !strstr(said, "FALLS SHORT"), "no foot falls short");
    struct result r = carried("high");
    build_body(MADE_UP[ELDREDA].hips);
    may_jerk = 0.025;                                        /* m a frame; for a step of 36 cm in a third of a second a knee that is all but straight goes aside quickly */
    check(body_is_sound(&r, ELDREDA), "her hips come down for a leg that is too short");
    check(feet_step(&r, ELDREDA), "and the feet are where they are to be");
    may_jerk = 0.005;
    free_result(&r);
    aside = 0.05, up = 0, way_long = 28;
    write_earlier(ELDREDA);
}

/* Hips and legs of the dance, and above them the clip. */
#define HIPS_AND_LEGS " --leave Bip00?,Bip*Pelvis,Bip*Thigh,Bip*Calf,Bip*Foot,Bip*Toe0"
static int is_below(int b) { const int of = b >= OF_LEFT && b < SKIRT ? b - RIGHT : b; return b == ALL || b == PELVIS || (of >= THIGH && of <= TOE); }

static int legs_stay(const struct result *r, int who)
{
    static const int NUMBERS[] = { 3, 4 };
    for (int b = ALL; b < BONES; b++) for (int f = 0; f < FRAMES && is_below(b); f++) {
        for (uint32_t moves = 0; moves < 2; moves++) {
            const float *was = track_at(&as_it_was.dances[who][0], moves, (uint32_t)b, f), *is = track_at(&r->dances[who][0], moves, (uint32_t)b, f);
            if (was && memcmp(was, is, NUMBERS[moves] * sizeof *is)) { printf("  %s is another one in frame %d\n", built[b].name, f + BEGINS); return 0; }
        }
        if (memcmp(movement_at(&as_it_was.movements[who], b, f), movement_at(&r->movements[who], b, f), 7 * sizeof(float))) { printf("  %s is another one in the movement in frame %d\n", built[b].name, f + BEGINS); return 0; }
    }
    return 1;
}

/* By how many degrees a bone is turned in the room otherwise than in the clip, at most; hips: how much of what her hips are turned further is to be left in it. */
static double off_the_clip(const struct result *r, int who, int outfit, int bone, double hips)
{
    double most = 0;
    for (int f = FROM - 1 + way_long; f <= TO + 1 - way_long; f++) {
        struct turn there = { 0, 0, 0, 1 };
        now_who = who;
        now_moonlit = outfit == 1;
        dance_there(1);
        for (int b = bone; b >= ALL; b = built[b].parent) there = then(turn_as_it_is(b, f - BEGINS), there);
        dance_there(0);
        there = then(faces(-hips_more * hips), there);
        const struct posed now = at_frame(r, who, outfit, f);
        const struct turn is = now.round[bone];
        const float one[] = { (float)is.x, (float)is.y, (float)is.z, (float)is.w }, other[] = { (float)there.x, (float)there.y, (float)there.z, (float)there.w };
        most = max(most, turned_apart(one, other));
    }
    return most;
}

static void the_chest_faces_the_room(void)
{
    static const double SAME = 0.1;                          /* degrees */
    static const int CARRIED[] = { SPINE2, HEAD, FOREARM, HAND + RIGHT };
    hips_more = 24;
    write_earlier(DRACAENE);
    write_earlier_movement(DRACAENE, BONES - ALL);
    check(bring(CLIP WAYS HIPS_AND_LEGS " --chest-in-the-room" OF_WHOLE("Dracaene") " Two", "room") == 0, "the clip is brought above the hips alone");
    struct result r = carried("room");
    build_body(MADE_UP[DRACAENE].hips);
    check(legs_stay(&r, DRACAENE), "hips and legs stay bit by bit");
    check(body_is_sound(&r, DRACAENE), "and her body goes over without a jump");
    for (int outfit = 0; outfit <= STORED; outfit++) {
        int right = 1;
        build_body(outfit == STORED ? "Bip001" : MADE_UP[DRACAENE].hips);
        for (int i = 0; i < _countof(CARRIED); i++) right &= off_the_clip(&r, DRACAENE, outfit, CARRIED[i], 0) < SAME;
        check(right, "chest, head and arms are turned in the room as in the clip");
        check(off_the_clip(&r, DRACAENE, outfit, SPINE, 2. / 3) < SAME && off_the_clip(&r, DRACAENE, outfit, SPINE1, 1. / 3) < SAME, "each joint of her back takes up a third of what her hips do otherwise");
    }
    free_result(&r);
    check(bring(CLIP WAYS HIPS_AND_LEGS OF_WHOLE("Dracaene") " Two", "hips") == 0, "it is brought without that word too");
    r = carried("hips");
    build_body(MADE_UP[DRACAENE].hips);
    check(off_the_clip(&r, DRACAENE, 0, SPINE2, 1) < SAME, "without it the chest goes along with her hips");
    free_result(&r);
    hips_more = 0;
    write_earlier(DRACAENE);
    write_earlier_movement(DRACAENE, BONES - ALL);
}

static void what_does_not_fit(void)
{
    static const char HERS[] = CLIP WAYS LEAVES OF_WHOLE("Eldreda");
    char options[1024];
    check(refuses(CLIP WAYS LEAVES " --of Eldreda " HERE_NARROW "\\Dracaene.earlier " HERE_NARROW "\\Dracaene.Moonlit.earlier - Two", "or is built otherwise"), "another one's bones are refused");
    check(refuses(" --clip Together_Nobody --begins 151" WAYS LEAVES OF_WHOLE("Eldreda") " Two", "Together_Nobody"), "a clip that is not there is refused");
    check(refuses(" --clip Together_MadeUp --begins 100" WAYS LEAVES OF_WHOLE("Eldreda") " Two", "has frames 0 to 399, and its frames 170 to 409 are asked for"), "a clip that is over before is refused");
    check(refuses(" --clip Together_MadeUp --begins 300" WAYS LEAVES OF_WHOLE("Eldreda") " Two", "its frames -30 to 209 are asked for"), "a clip that begins later is refused");
    check(refuses(CLIP WAYS LEAVES OF("Eldreda", "-", "-") " Two", "no file of hers in it is named"), "her other outfit has to be brought too");
    check(refuses(CLIP WAYS LEAVES OF("Eldreda", HERE_NARROW "\\Eldreda.Moonlit.earlier", HERE_NARROW "\\Eldreda.fewer.motion") " Two", "it moves other bones"), "a movement of other bones is refused");
    check(refuses(CLIP WAYS LEAVES OF_WHOLE("Nobody") " Two", "Nobody is no dancer"), "who is no dancer is refused");
    sprintf_s(options, sizeof options, "%s%s", HERS, OF_WHOLE("Eldreda") " Two");
    check(refuses(options, "is named twice"), "nobody is brought twice");
    check(refuses(CLIP LEAVES " --comes 3 --goes 28" OF_WHOLE("Eldreda") " Two", "has to come and to go in 4 frames or more"), "a way that is none is refused");
    check(refuses(CLIP LEAVES " --comes 121 --goes 120" OF_WHOLE("Eldreda") " Two", "both ways have to fit into the 240"), "ways that do not fit are refused");
    hangs_elsewhere = 1;
    write_earlier(ELDREDA);
    sprintf_s(options, sizeof options, "%s Two", HERS);
    check(refuses(options, "Ctr_Hair_01 is not her Ctr_Hair_01, or is built otherwise"), "a bone that hangs elsewhere is refused");
    hangs_elsewhere = 0, is_longer = 1;
    write_earlier(ELDREDA);
    check(refuses(options, "L Hand, or is built otherwise"), "a bone that is built otherwise is refused");
    is_longer = 0;
    own_forearm = 2;
    write_earlier(ELDREDA);
    sprintf_s(options, sizeof options, "%s Two", HERS);
    check(refuses(options, "the clip has a turn of its own for Bip001 R Forearm, and the dance has not"), "what goes its own way in the other outfit and has no movement there is refused");
    own_forearm = 1;
    write_earlier(ELDREDA);
    check(bring(options, "brought") == 0, "but not what only says the same once more");
    own_forearm = 0;
    write_earlier(ELDREDA);

    write_text();
    struct bytes text = read_bytes(".", "dance.txt");
    char *okayish = strstr((char *)text.at, "3-4 okayish"), accepted[1 << 14];
    sprintf_s(accepted, sizeof accepted, "%.*s3-4 accepted%s", (int)(okayish - (char *)text.at), (char *)text.at, okayish + strlen("3-4 okayish"));
    write_file(HERE, L"accepted.txt", accepted, strlen(accepted));
    check(run_on("accepted.txt", "", options, "refused") == 1 && strstr(said, "frame 270 is accepted"), "accepted frames are refused");
    free(text.at);
}

int main(void)
{
    make_them_move();
    for (int who = 0; who < THREE; who++) { write_earlier(who); write_earlier_movement(who, BONES - ALL); write_earlier_movement(who, BONES - ALL - 1); }
    it_is_brought();
    from_code();
    a_leg_is_too_short_between();
    the_chest_faces_the_room();
    what_does_not_fit();
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
