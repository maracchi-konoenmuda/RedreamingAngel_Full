/* test_outfits.c: changes the made-up three into their Moonlit outfits and back while they dance, and gives the viewer outfits that are wrong.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "seen_dance.h"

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

int main(void)
{
    const wchar_t *data = made_up_data("outfits");
    for (int who = 0; who < THREE; who++) write_character(data, who, 1, NO_FAULT);
    each_by_her_key(data);
    all_by_v(data);
    return finish();
}
