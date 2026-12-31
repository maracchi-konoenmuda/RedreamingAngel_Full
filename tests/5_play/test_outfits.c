/* test_outfits.c: changes the made-up three into their other outfits and back while they dance, and gives the viewer outfits that are wrong.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "seen_dance.h"
#include "made_up_driving.h"
#include "made_up_further.h"

/* What her body looks like where she dances at a moment of the song: in Moonlit its colors are the other way round. */
enum worn { DEFAULT, MOONLIT, NEITHER };
static enum worn seen_in(const struct picture *p, const struct seen_camera *c, int who, double at)
{
    static const enum color LEFT[THREE] = { RED, GREEN, CYAN }, RIGHT[THREE] = { CYAN, YELLOW, RED };
    double x = hips_x(who, at), y = 0.9, front = hips_z(who, at) + 0.1, aside = 0.9 * MADE_UP[who].half_width;
    enum color left = color_at(p, c, x - aside, y, front), right = color_at(p, c, x + aside, y, front);
    return left == LEFT[who] && right == RIGHT[who] ? DEFAULT : left == RIGHT[who] && right == LEFT[who] ? MOONLIT : NEITHER;
}

/* The three, in the order Eldreda, Lindverne, Dracaene. */
static int all_seen_in(const char *picture, const struct seen_camera *c, double at, enum worn eldreda, enum worn lindverne, enum worn dracaene)
{
    struct picture p = open_picture(picture);
    enum worn worn[THREE] = { seen_in(&p, c, ELDREDA, at), seen_in(&p, c, LINDVERNE, at), seen_in(&p, c, DRACAENE, at) };
    int right = worn[ELDREDA] == eldreda && worn[LINDVERNE] == lindverne && worn[DRACAENE] == dracaene;
    if (!right) printf("%s: %d %d %d\n", picture, worn[ELDREDA], worn[LINDVERNE], worn[DRACAENE]);
    free(p.pixels);
    return right;
}

static void each_by_her_key(const wchar_t *data)
{
    show("outfits-each", data, "0 write\n0 picture stands\n0 key F3\n0 picture lindverne-stands\n0 key F3\n0 key F6\n1.5 picture before\n1.5 key F2\n1.5 picture eldreda\n1.5 write\n"
                               "1.75 key F3\n1.75 picture lindverne\n1.75 write\n3 key F4\n3 picture dracaene\n3 write\n"
                               "3.5 key F2\n3.5 picture without\n3.5 key F3\n3.5 key F4\n3.5 picture back\n3.5 write\n");
    struct seen_camera c = camera_written(0);
    check(all_seen_in("before", &c, 1.5, DEFAULT, DEFAULT, DEFAULT), "at first all wear their default outfits");
    check(all_seen_in("eldreda", &c, 1.5, MOONLIT, DEFAULT, DEFAULT), "F2 puts Eldreda in Moonlit, at once");
    check(all_seen_in("lindverne", &c, 1.75, MOONLIT, MOONLIT, DEFAULT), "F3 puts Lindverne in it");
    check(all_seen_in("dracaene", &c, 3, MOONLIT, MOONLIT, MOONLIT), "F4 puts Dracaene in it");
    check(all_seen_in("without", &c, 3.5, DEFAULT, MOONLIT, MOONLIT), "F2 once more puts Eldreda back in her default outfit");
    check(all_seen_in("back", &c, 3.5, DEFAULT, DEFAULT, DEFAULT), "and so do F3 and F4 the others");
    struct moment at[4] = { moment_written(1), moment_written(2), moment_written(3), moment_written(4) };
    check(all_dance_at(&at[0], 1.5, 0.002) && all_dance_at(&at[1], 1.75, 0.002) && all_dance_at(&at[2], 3, 0.002) && all_dance_at(&at[3], 3.5, 0.002),
          "and all dance on through it");
    struct picture stands = open_picture("stands"), moonlit = open_picture("lindverne-stands");
    double x = MADE_UP[LINDVERNE].mark[0] - 0.27, front = MADE_UP[LINDVERNE].mark[1] + 0.1;
    check(color_at(&stands, &c, x, 1, front) == GREEN && color_at(&moonlit, &c, x, 1, front) == YELLOW, "it also works while they stand");
}

/* V: all into Moonlit, unless all of them wear it already. */
static void all_by_v(const wchar_t *data)
{
    show("outfits-all", data, "0 write\n0 key F6\n1.5 key V\n1.5 picture all\n1.75 key V\n1.75 picture back\n1.75 key F3\n1.75 key V\n1.75 picture rest\n1.75 write\n"
                              "1.75 press V\n1.75 press V\n1.75 picture held\n");
    struct seen_camera c = camera_written(0);
    struct moment after = moment_written(1);
    check(all_seen_in("all", &c, 1.5, MOONLIT, MOONLIT, MOONLIT), "V puts all three in Moonlit");
    check(all_seen_in("back", &c, 1.75, DEFAULT, DEFAULT, DEFAULT), "and once more puts all three back");
    check(all_seen_in("rest", &c, 1.75, MOONLIT, MOONLIT, MOONLIT), "if one wears it already, V puts it on the others");
    check(all_seen_in("held", &c, 1.75, DEFAULT, DEFAULT, DEFAULT), "held down, it changes them once");
    check(all_dance_at(&after, 1.75, 0.002), "and all dance on through it");
}

/* What she is written down to wear, the nth time, counted from 0. */
static int written_to_wear(int nth, int who, const char *worn)
{
    char line[32], wears[32];
    sprintf_s(line, sizeof line, "\n%s ", MADE_UP[who].name);
    sprintf_s(wears, sizeof wears, " wears %s\n", worn);
    const char *at = nth_shown(line, nth), *end = at ? strchr(at + 1, '\n') : NULL;
    return end && strstr(at, wears) && strstr(at, wears) < end;
}

/* The color at a place beside her hips, which lies in front of all else of hers. */
static enum color beside_hips(const struct picture *p, const struct seen_camera *c, int who, double at, double x, double y, double out)
{
    return color_at(p, c, hips_x(who, at) + x, y, hips_z(who, at) + out);
}

/* What is in both files moves as in the default outfit, though it is counted otherwise in this one. */
static void moves_as_stored(const wchar_t *data)
{
    show("outfits-moves", data, "0 write\n0 key V\n0 key F6\n1.5 picture early\n1.5 write\n3 picture late\n");
    struct seen_camera c = camera_written(0);
    struct picture early = open_picture("early"), late = open_picture("late");
    static const enum color LEFT[THREE] = { GREEN, RED, YELLOW }, RIGHT[THREE] = { YELLOW, CYAN, GREEN };    /* of the lower half of the default outfit's texture */
    for (int who = 0; who < THREE; who++) {
        check(written_to_wear(0, who, "default") && written_to_wear(1, who, "Moonlit"), "what each wears is written down");
        check(beside_hips(&early, &c, who, 1.5, 0, 1.7, 0.05) == LEFT[who] && beside_hips(&late, &c, who, 3, -0.1, 1.6, 0.05) == LEFT[who],
              "the hair of Moonlit goes by the movement of the default outfit");
        check(beside_hips(&early, &c, who, 1.5, 0, 0.4, 0.1) == RIGHT[who] && beside_hips(&late, &c, who, 3, 0.4, 0.4, 0.1) == RIGHT[who], "and so does the skirt");
        check(beside_hips(&early, &c, who, 1.5, 0, 1.2, 0.1) != RIGHT[who] && beside_hips(&late, &c, who, 3, 0, 1.2, 0.25) == RIGHT[who], "and the face");
        check(beside_hips(&early, &c, who, 1.5, 0, 0.2, 0.05) == LEFT[who] && beside_hips(&late, &c, who, 3, who == DRACAENE ? 0 : 0.4, 0.2, 0.05) == LEFT[who],
              "what only Moonlit has goes by its own movement, or stays where it is if there is none");
        check(beside_hips(&early, &c, who, 1.5, 0, 1.9, 0.05) == RIGHT[who] && beside_hips(&late, &c, who, 3, -0.3, 1.6, 0.05) == RIGHT[who],
              "and what has none follows what it hangs on");
    }
}

static int same_camera(int one, int other)
{
    struct seen_camera a = camera_written(one), b = camera_written(other);
    return !memcmp(&a, &b, sizeof a);
}

/* Song, dance and camera go on as if nothing had been changed, whatever is going on. */
static void at_any_moment(const wchar_t *data)
{
    show("outfits-any", data, "0 record heard\n0 key F6\n1 drag left 100 20\n1 write\n1 key V\n1 write\n1.5 picture moves\n1.5 write\n"
                              "1.5 key Space\n1.5 key F2\n1.5 write\n1.5 picture paused\n1.5 key F2\n1.6 write\n1.6 key Space\n1.6 key -\n2.6 key F3\n2.6 write\n3.1 write\n");
    struct moment before = moment_written(0), after = moment_written(1), on = moment_written(2), paused = moment_written(3), still = moment_written(4),
                  slow = moment_written(5), slow_on = moment_written(6);
    struct seen_camera c = camera_written(0);
    check(!memcmp(&before, &after, sizeof before) && all_dance_at(&on, 1.5, 0.0002), "a change leaves the song and the dance where they are");
    check(same_camera(0, 1) && same_camera(0, 2) && same_camera(0, 6), "and the camera, which was turned");
    check(all_seen_in("moves", &c, 1.5, MOONLIT, MOONLIT, MOONLIT), "each is seen where she would have danced");
    check(!strcmp(paused.song, "paused") && all_dance_at(&paused, 1.5, 0.0002) && all_dance_at(&still, 1.5, 0.0002), "it leaves them paused");
    check(all_seen_in("paused", &c, 1.5, DEFAULT, MOONLIT, MOONLIT), "and is seen at once");
    check(all_dance_at(&slow, 2, 0.0002) && all_dance_at(&slow_on, 2.25, 0.0002), "in slow motion they go on slowly");

    /* The song as the sound card got it: in one piece from the beginning to the pause. */
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\heard.raw", place);
    FILE *file = _wfopen(path, L"rb");
    int16_t sample = 0;
    long whole = 0;
    while (file && fread(&sample, sizeof sample, 1, file) == 1 && sample == numbered_sample((int)whole)) whole++;
    if (file) fclose(file);
    check(whole >= (long)(1.49 * SONG_RATE), "and the song is heard without a gap");

    show("outfits-repeat", data, "0 key F6\n1 key R\n2.25 key V\n2.45 write\n2.75 write\n2.75 picture round\n");
    struct moment last = moment_written(0), round = moment_written(1);
    c = camera_written(0);
    check(all_dance_at(&last, 2.45, 0.0002) && all_dance_at(&round, 0.75, 0.0002), "a section that is repeated goes on being repeated");
    check(all_seen_in("round", &c, 0.75, MOONLIT, MOONLIT, MOONLIT), "in Moonlit");
}

/* Where the clip of that name begins in the file that was built last. */
static size_t clip_begins_at(const char *name)
{
    for (size_t at = 0; at + 64 < file_size; at++) if (!memcmp(file_bytes + at, name, strlen(name) + 1)) return at;
    return 0;
}

/* A new try at the dance changes only the file of the dance: it is danced in both outfits, and nothing is refused. */
static void a_new_try(const wchar_t *data)
{
    new_try = 0.25;
    build_dance(ELDREDA, build_character(ELDREDA, 1, NO_FAULT));
    new_try = 0;
    write_file(data, MADE_UP[ELDREDA].dance, file_bytes, file_size);
    show("outfits-new-try", data, "0 key F6\n1.5 write\n1.5 key V\n1.5 write\n");
    struct moment before = moment_written(0), in_moonlit = moment_written(1);
    check(!strstr(shown, "damaged ") && near_to(before.her[ELDREDA].hips[0], hips_x(ELDREDA, 1.5) + 0.25, 0.001), "a new try at her dance needs no other file");
    check(near_to(in_moonlit.her[ELDREDA].hips[0], hips_x(ELDREDA, 1.5) + 0.25, 0.001) && written_to_wear(1, ELDREDA, "Moonlit"), "and she dances it in Moonlit too");
    write_character(data, ELDREDA, 1, NO_FAULT);
}

/* An outfit that is wrong is named with what is wrong; she dances on in her default one, and the others change. */
static void with_wrong_outfit(const wchar_t *data, const char *says)
{
    show("outfits-wrong", data, "0 write\n0 key F6\n1.5 key V\n1.5 write\n1.5 picture all\n1.5 key F2\n1.5 picture alone\n1.5 key V\n1.5 picture back\n");
    struct seen_camera c = camera_written(0);
    struct moment m = moment_written(1);
    check(strstr(shown, says) != NULL, says);
    if (!strstr(shown, says)) printf("wrote:\n%s\n", shown);
    check(all_dance_at(&m, 1.5, 0.002) && all_seen_in("all", &c, 1.5, DEFAULT, MOONLIT, MOONLIT), "without her Moonlit outfit she dances in her default one");
    check(all_seen_in("alone", &c, 1.5, DEFAULT, MOONLIT, MOONLIT), "and her key does nothing");
    check(all_seen_in("back", &c, 1.5, DEFAULT, DEFAULT, DEFAULT), "V puts the others back without her");
}

/* The same if only her dance in it is wrong. */
static void wrong_dance(const wchar_t *data)
{
    static const char *const WHY[] = { "it was made for another version of her outfit's file.", "the dance is not as long as that of the default outfit.", "the dance moves what is not there." };
    uint32_t outfit = build_outfit(ELDREDA, 1, build_character(ELDREDA, 1, NO_FAULT));
    for (int i = 0; i < _countof(WHY); i++) {
        build_moonlit_dance(ELDREDA, i == 0 ? outfit + 1 : outfit);
        if (i == 1) memcpy(file_bytes + AT_LENGTH, &(float){ 3 }, 4);
        if (i == 2) number_at(AT_TARGET, 6);
        close_file(DANCE_MARK, MADE_UP_VERSION);
        write_file(data, MADE_UP[ELDREDA].moonlit_dance, file_bytes, file_size);
        char says[256];
        sprintf_s(says, sizeof says, "damaged 6_characters_and_dance/Eldreda.Moonlit.dance: %s", WHY[i]);
        with_wrong_outfit(data, says);
    }
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%s", data, MADE_UP[ELDREDA].moonlit_dance);
    DeleteFileW(path);
    with_wrong_outfit(data, "missing 6_characters_and_dance/Eldreda.Moonlit.dance");
    write_character(data, ELDREDA, 1, NO_FAULT);
}

static void wrong(const wchar_t *data)
{
    /* Where the file says what it shares: the checksum at 148, then seven counts, six bones, two textures, three shapes and four clips. */
    enum { CHECKSUM = 148, BONES = 180, TEXTURES = 204, SHAPES = 212, CLIPS = 224, GOES_ROUND = 260, FRAMES = 268 };
    static const char *const WHY[] = {
        "it is damaged: its checksum is wrong.", "it is cut off: ", "it was not made together with the file of her default outfit.",
        "it was not made together with the file of her default outfit.",
        "it shares something with the default outfit that is not there.", "it shares something with the default outfit that is not there.",
        "it shares something with the default outfit that is not there.", "it shares something with the default outfit that is not there.",
        "it holds no clip in which she stands.", "clip Stand is not that of the default outfit.", "clip Stand is not as long as that of the default outfit.",
        "it is a character's file, not an outfit's file.",
    };
    uint32_t checksum = build_character(ELDREDA, 1, NO_FAULT);
    for (int i = 0; i < _countof(WHY); i++) {
        if (i == 11) build_character(ELDREDA, 1, NO_FAULT);
        else build_outfit(ELDREDA, 1, checksum);
        if (i == 2) number_at(CHECKSUM, checksum + 1);
        if (i == 3) file_bytes[20] = 'Z';
        if (i == 4) number_at(BONES, 4);
        if (i == 5) number_at(BONES, 1);    /* as the next */
        if (i == 6) number_at(TEXTURES + 4, 1);
        if (i == 7) number_at(SHAPES + 4, UINT32_MAX - 1);
        if (i == 8) number_at(CLIPS + 8, UINT32_MAX)    /* the clip Stand */;
        if (i == 9) number_at(clip_begins_at("Stand") + GOES_ROUND, 0);
        if (i == 10) number_at(clip_begins_at("Stand") + FRAMES, 60);
        if (i >= 2 && i < 11) close_file(OUTFIT_MARK, MADE_UP_VERSION);
        if (i == 0) file_bytes[file_size / 2] ^= 1;
        write_file(data, MADE_UP[ELDREDA].moonlit, file_bytes, i == 1 ? file_size / 2 : file_size);
        char says[256];
        sprintf_s(says, sizeof says, "damaged 6_characters_and_dance/Eldreda.Moonlit.outfit: %s", WHY[i]);
        with_wrong_outfit(data, says);
    }
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%s", data, MADE_UP[ELDREDA].moonlit);
    DeleteFileW(path);
    with_wrong_outfit(data, "missing 6_characters_and_dance/Eldreda.Moonlit.outfit");
    write_character(data, ELDREDA, 1, NO_FAULT);
    wrong_dance(data);

    write_character(data, ELDREDA, 1, NO_FAULT);
    swprintf_s(path, MAX_PATH, L"%s\\%s", data, MADE_UP[ELDREDA].file);
    DeleteFileW(path);
    show("outfits-nobody", data, "0 key F6\n1.5 key F2\n1.5 key V\n1.5 write\n1.5 picture all\n");
    struct seen_camera c = camera_written(0);
    struct picture all = open_picture("all");
    check(strstr(shown, "missing 6_characters_and_dance/Eldreda.character") && strstr(shown, "\nEldreda missing ") && !strstr(shown, "damaged "), "she whose own file is missing is not there in Moonlit either");
    check(seen_in(&all, &c, ELDREDA, 1.5) == NEITHER && seen_in(&all, &c, LINDVERNE, 1.5) == MOONLIT, "but the others are");
    write_character(data, ELDREDA, 1, NO_FAULT);
}

/* A dance in which one of them takes something off. */
static void takes_off(const wchar_t *data)
{
    static const char AFTER[] = "dance " IN_HER_FOLDER "Eldreda.dance\n";
    static char text[4096];
    const char *cut = strstr(DANCE_TEXT, AFTER) + sizeof AFTER - 1;
    double at = 1.5, y = 1.8, out = 0.05;                    /* in the upper half of her hair */
    show("outfits-all-on", data, "0 write\n0 key F6\n1.5 picture on\n");
    struct seen_camera c = camera_written(0);
    struct picture on = open_picture("on");
    enum color hair = beside_hips(&on, &c, ELDREDA, at, 0, y, out), hers = beside_hips(&on, &c, LINDVERNE, at, 0, y, out);
    check(hair != NONE && hers != NONE, "the test itself: hair is seen there");
    sprintf_s(text, sizeof text, "%.*stakes-off Ha*\n%s", (int)(cut - DANCE_TEXT), DANCE_TEXT, cut);
    write_file(data, L"takes-off.txt", text, strlen(text));
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\takes-off.txt", data);
    dance_file = path;
    show("outfits-off", data, "0 key F6\n1.5 picture off\n1.5 key V\n1.5 picture moonlit\n");
    struct picture off = open_picture("off"), moonlit = open_picture("moonlit");
    check(beside_hips(&off, &c, ELDREDA, at, 0, y, out) == NONE && seen_in(&off, &c, ELDREDA, at) == DEFAULT, "what the dance's text says that she takes off is not seen, and all else of hers is");
    check(beside_hips(&off, &c, LINDVERNE, at, 0, y, out) == hers, "the others keep theirs");
    check(beside_hips(&moonlit, &c, ELDREDA, at, 0, 1.7, out) == GREEN, "and in Moonlit she wears all of it");
    sprintf_s(text, sizeof text, "%.*stakes-off Cloak\n%s", (int)(cut - DANCE_TEXT), DANCE_TEXT, cut);
    write_file(data, L"takes-off.txt", text, strlen(text));
    show("outfits-off-wrong", data, "0 write\n");
    check(strstr(shown, "damaged 6_characters_and_dance/Eldreda.character: she wears nothing called \"Cloak\"") != NULL, "a name of nothing that she wears is told");
    dance_file = NULL;
    free(on.pixels); free(off.pixels); free(moonlit.pixels);
}

/* ---- A further outfit, without a dance of its own ---- */

/* In its colors, green is where red is in the default outfit, and yellow where cyan is; and the other way round. */
static enum color in_further(enum color in_default) { return (enum color)(in_default ^ 2); }

static int eldreda_in_further(const char *picture, const struct seen_camera *c, double at)
{
    struct picture p = open_picture(picture);
    double x = hips_x(ELDREDA, at), front = hips_z(ELDREDA, at) + 0.1;
    int right = color_at(&p, c, x - 0.18, 0.9, front) == GREEN && color_at(&p, c, x + 0.18, 0.9, front) == YELLOW;
    free(p.pixels);
    return right;
}

/* Hair, skirt, face and all else of her lie where they do in the default outfit, in the other colors: seen at so many places round her hips, and none is off. */
static int lies_as_in_default(const char *in_default, const char *further, const struct seen_camera *c, double at)
{
    struct picture a = open_picture(in_default), b = open_picture(further);
    int hers = 0, off = 0;
    for (double x = -0.45; x < 0.55; x += 0.02) for (double y = 0.1; y < 2; y += 0.02) {
        enum color one = color_at(&a, c, hips_x(ELDREDA, at) + x, y, hips_z(ELDREDA, at)), other = color_at(&b, c, hips_x(ELDREDA, at) + x, y, hips_z(ELDREDA, at));
        hers += one != NONE;
        const int blends = color_at(&a, c, hips_x(ELDREDA, at) + x - 0.03, y, hips_z(ELDREDA, at)) != one || color_at(&a, c, hips_x(ELDREDA, at) + x + 0.03, y, hips_z(ELDREDA, at)) != one;
        off += one != NONE && !blends && other != in_further(one);    /* halfway from red to cyan is grey, and from green to yellow is not */
    }
    free(a.pixels); free(b.pixels);
    return hers > 400 && !off;
}

static void round_by_her_key(const wchar_t *data)
{
    dance_file = text_with_further(data, 0);
    show("further-each", data, "0 keys\n0 write\n0 key F6\n1.5 key F2\n1.5 key F3\n1.5 picture one\n1.5 write\n1.5 key F2\n1.5 key F3\n1.5 picture two\n1.5 write\n"
                               "3 write\n3 key F2\n3 picture three\n3 write\n");
    struct seen_camera c = camera_written(0);
    check(!strstr(shown, "missing ") && !strstr(shown, "damaged "), "the dance's text may name a further outfit");
    check(all_seen_in("one", &c, 1.5, MOONLIT, MOONLIT, DEFAULT) && written_to_wear(1, ELDREDA, "Moonlit"), "her key puts her in Moonlit first");
    check(eldreda_in_further("two", &c, 1.5) && written_to_wear(2, ELDREDA, FURTHER_NAME) && written_to_wear(2, LINDVERNE, "default"),
          "then in her further outfit, which is written down by its own name, while who has none goes back");
    check(all_seen_in("three", &c, 3, DEFAULT, DEFAULT, DEFAULT) && written_to_wear(4, ELDREDA, "default"), "and then back into her default one");
    struct moment at[2] = { moment_written(2), moment_written(3) };
    check(all_dance_at(&at[0], 1.5, 0.0002) && all_dance_at(&at[1], 3, 0.0002), "she dances on through it");
    check(strstr(shown, "\nkey F2: changes Eldreda into Moonlit, then into her further outfit, then back\n") && strstr(shown, "\nkey F3: changes Lindverne into Moonlit, or back\n"),
          "the list of keys says so of who has one");
    show("further-lies", data, "0 write\n0 key F6\n1 picture early\n1 key F2\n1 key F2\n1 picture early-further\n4 picture late-further\n4 key F2\n4 picture late\n");    /* nobody is near her then */
    check(lies_as_in_default("early", "early-further", &c, 1) && lies_as_in_default("late", "late-further", &c, 4), "all of her goes by the dance of her default outfit");

    show("further-all", data, "0 write\n0 key F6\n1.5 key F2\n1.5 key F2\n1.5 key V\n1.5 picture all\n1.5 key V\n1.5 picture back\n1.5 key V\n1.5 key F2\n1.5 picture further\n");
    c = camera_written(0);
    check(all_seen_in("all", &c, 1.5, MOONLIT, MOONLIT, MOONLIT), "V takes her out of her further outfit into Moonlit, with the others");
    check(all_seen_in("back", &c, 1.5, DEFAULT, DEFAULT, DEFAULT), "and then all back");
    check(eldreda_in_further("further", &c, 1.5), "and from Moonlit her key goes on as before");
    show("further-one-left", data, "0 write\n0 key F6\n1.5 key V\n1.5 key F2\n1.5 picture one-left\n1.5 write\n1.5 key V\n1.5 picture all-again\n");
    c = camera_written(0);
    check(eldreda_in_further("one-left", &c, 1.5) && written_to_wear(1, LINDVERNE, "Moonlit") && written_to_wear(1, DRACAENE, "Moonlit"), "the test itself: she alone is not in Moonlit");
    check(all_seen_in("all-again", &c, 1.5, MOONLIT, MOONLIT, MOONLIT), "then V takes her there too, and sends nobody back");
}

/* It is there at once in this outfit, without another file. */
static void a_new_try_in_further(const wchar_t *data)
{
    new_try = 0.25;
    build_dance(ELDREDA, build_character(ELDREDA, 1, NO_FAULT));
    new_try = 0;
    write_file(data, MADE_UP[ELDREDA].dance, file_bytes, file_size);
    show("further-new-try", data, "0 key F2\n0 key F2\n0 key F6\n1.5 write\n");
    struct moment m = moment_written(0);
    check(!strstr(shown, "damaged ") && written_to_wear(0, ELDREDA, FURTHER_NAME) && near_to(m.her[ELDREDA].hips[0], hips_x(ELDREDA, 1.5) + 0.25, 0.001), "a new try at her dance is danced in it too");
    write_character(data, ELDREDA, 1, NO_FAULT);
}

/* Which of her outfits is there: her key passes over what is not. */
static void without_some(const wchar_t *data)
{
    static const char SCRIPT[] = "0 write\n0 key F6\n1.5 key F2\n1.5 write\n1.5 key F2\n1.5 write\n1.5 key V\n1.5 write\n1.5 keys\n";
    static const char *const WHY[] = { "it is damaged: its checksum is wrong.", "it was not made together with the file of her default outfit.", "it is a character's file, not an outfit's file." };
    wchar_t path[MAX_PATH];
    for (int i = 0; i < _countof(WHY); i++) {
        build_character(ELDREDA, 1, NO_FAULT);
        if (i < 2) build_further(ELDREDA);
        if (i == 0) file_bytes[file_size / 2] ^= 1;
        if (i == 1) { number_at(148, 7); close_file(OUTFIT_MARK, MADE_UP_VERSION); }
        write_file(data, FURTHER_FILE, file_bytes, file_size);
        show("further-wrong", data, SCRIPT);
        char says[256];
        sprintf_s(says, sizeof says, "damaged 6_characters_and_dance/Eldreda." FURTHER_NAME ".outfit: %s", WHY[i]);
        check(strstr(shown, says) != NULL, says);
        check(written_to_wear(1, ELDREDA, "Moonlit") && written_to_wear(2, ELDREDA, "default") && written_to_wear(3, ELDREDA, "Moonlit"), "if her further outfit is wrong, she keeps the other two");
    }
    swprintf_s(path, MAX_PATH, L"%s\\%s", data, FURTHER_FILE);
    DeleteFileW(path);
    show("further-missing", data, SCRIPT);
    check(strstr(shown, "missing 6_characters_and_dance/Eldreda." FURTHER_NAME ".outfit") && !strstr(shown, "damaged "), "a further outfit that is not there is named");
    check(written_to_wear(1, ELDREDA, "Moonlit") && written_to_wear(2, ELDREDA, "default"), "and she keeps the other two");
    write_further(data);

    swprintf_s(path, MAX_PATH, L"%s\\%s", data, MADE_UP[ELDREDA].moonlit);
    DeleteFileW(path);
    show("further-no-moonlit", data, SCRIPT);
    check(strstr(shown, "missing ") && written_to_wear(1, ELDREDA, FURTHER_NAME) && written_to_wear(2, ELDREDA, "default") && written_to_wear(3, ELDREDA, "default"),
          "without her Moonlit file her key goes to the further outfit alone, and V passes over her");
    write_character(data, ELDREDA, 1, NO_FAULT);

    dance_file = text_with_further(data, 1);
    show("further-alone", data, SCRIPT);
    check(!strstr(shown, "missing ") && !strstr(shown, "damaged ") && written_to_wear(1, ELDREDA, FURTHER_NAME) && written_to_wear(2, ELDREDA, "default"), "a dance's text may name it for one who has no Moonlit outfit");
    check(strstr(shown, "\nkey F2: changes Eldreda into her other outfit, or back\n") != NULL, "and then the list of keys says it so");
}

/* What was written down of where she goes and what swings on her, line by line, without what she wears. */
static void driven_lines(char *to, size_t room)
{
    to[0] = 0;
    for (const char *at = shown; (at = strchr(at, '\n')) != NULL;) {
        at++;
        if (!strncmp(at, "feet Eldreda ", 13) || !strncmp(at, "swing Eldreda ", 14)) strncat_s(to, room, at, strcspn(at, "\n") + 1);
    }
}

/* With legs, and with a tail and a cape that swing. She changes while she runs, and goes on as if she had not. */
static void driven_in_further(const wchar_t *data)
{
    static const char GOES[] = "0 key 1\n0 press S\n1 %s\n1 %s\n1 feet\n1 swing\n1.5 feet\n1.5 swing\n2 release S\n2 press D\n2.7 feet\n2.7 swing\n2.7 write\n4 release D\n6 swing\n6 write\n";
    static char in_default[65536], in_further_one[65536], script[1024];
    swinging = 1;
    write_legged(data, ELDREDA, 0);
    write_further(data);
    dance_file = text_with_further(data, 0);
    sprintf_s(script, sizeof script, GOES, "wheel 0", "wheel 0");
    show("further-driven", data, script);
    driven_lines(in_default, sizeof in_default);
    check(strstr(in_default, "feet Eldreda runs ") && strstr(in_default, "swing Eldreda 1.000 "), "the test itself: she runs, and something swings");
    sprintf_s(script, sizeof script, GOES, "key F2", "key F2");
    show("further-driven", data, script);
    driven_lines(in_further_one, sizeof in_further_one);
    check(!strstr(shown, "damaged ") && written_to_wear(0, ELDREDA, FURTHER_NAME) && written_to_wear(1, ELDREDA, FURTHER_NAME), "she wears it while she is driven");
    check(!strcmp(in_default, in_further_one), "she is driven in it as in her default outfit, and all that swings does as well");
    swinging = 0;
    dance_file = NULL;
}

int main(void)
{
    const wchar_t *data = made_up_data("outfits");
    for (int who = 0; who < THREE; who++) write_character(data, who, 1, NO_FAULT);
    each_by_her_key(data);
    all_by_v(data);
    moves_as_stored(data);
    write_a_song(data, 0, 1);
    at_any_moment(data);
    a_new_try(data);
    takes_off(data);
    wrong(data);
    write_further(data);
    round_by_her_key(data);
    a_new_try_in_further(data);
    without_some(data);
    driven_in_further(data);
    return finish();
}
