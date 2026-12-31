/* test_feet_point.c: has feet of a made-up dance point elsewhere than a table says that the dancers' do, and looks at which stands the checks name; and what they say of a table that is not right.
 * In:     build/tools/check.exe
 * Out:    what was wrong; ends with 1 if anything was */
#define FOLDER "build\\tests\\feet_point"
#include "run_check.h"

static const char MARKED[] = "where marks in the picture say how", BY_EYE[] = "where it was told by eye", ANY[] = "Feet that point elsewhere";
enum { FROM = 320, UNTIL = 380 };                       /* frames of the dance, in the second section; its frame 0 is the timeline's BEGINS_IN */

static char table[4096];
static void table_begins(void) { strcpy_s(table, sizeof table, "\xEF\xBB\xBF" "first,last,dancer,own foot,stands or air,degrees,sure\r\n"); }    /* as a spreadsheet writes it */
static void line(int first, int last, const char *dancer, const char *foot, const char *stands, const char *degrees, const char *sure)
{
    const size_t length = strlen(table);
    sprintf_s(table + length, sizeof table - length, "%d,%d,%s,%s,%s,%s,%s\r\n", first + BEGINS_IN, last + BEGINS_IN, dancer, foot, stands, degrees, sure);
}
static int look_with_table(const char *section)
{
    write_file(HERE, L"where-the-feet-point.csv", table, strlen(table));
    return look(section);
}
static void begin(void)
{
    nothing_wrong();
    table_begins();
}

/* Her foot points so far to the audience's right, which is her own left. */
static void points(int who, int foot, int first, int last, double degrees) { turn_aside(who, foot, first, last, -degrees); }

static void without_a_table(void)
{
    begin();
    DeleteFileW(L"" FOLDER "\\where-the-feet-point.csv");    /* of the run before this one */
    points(ELDREDA, L_FOOT_TURNS, FROM, UNTIL, 50);
    check(look("2") != CANNOT && !says(ANY, "", ""), "without a table nothing is said of where feet point");
}

static void marked_ones(void)
{
    begin();
    points(LINDVERNE, L_FOOT_TURNS, FROM, UNTIL, 60);
    points(DRACAENE, R_FOOT_TURNS, FROM, UNTIL, -40);
    line(FROM, UNTIL, "Eldreda", "left", "stands", "60", "marked");
    line(FROM, UNTIL, "Eldreda", "right", "stands", "-17", "marked");
    line(FROM, UNTIL, "Lindverne", "left", "stands", "60", "marked");
    line(FROM, UNTIL, "Dracaene", "right", "stands", "-170", "marked");
    check(look_with_table("2") == FAULTS && names("60.0 degrees", "Eldreda's left foot, points to 0, the dancer's to 60; no line moves it", FROM, UNTIL, 0), "a foot that points to the front where the dancer's points to the side is named, with both and what moves it");
    check(!says("points to", "Eldreda's right foot", ""), "one that is a little off is not");
    check(!says("points to", "Lindverne's left foot", ""), "nor one that points to the side as the dancer's does");
    check(names("130.0 degrees", "Dracaene's right foot, points to -40, the dancer's to -170", FROM, UNTIL, 0), "to the left it is less than 0");
    check(!says(BY_EYE, "", ""), "and where nothing was told by eye nothing is said of that");

    begin();
    points(ELDREDA, L_FOOT_TURNS, FROM, UNTIL, 170);
    line(FROM, UNTIL, "Eldreda", "left", "stands", "-175", "marked");
    check(look_with_table("2") != CANNOT && says("ok ", MARKED, ""), "to the back it goes on round");
}

static void by_eye(void)
{
    begin();
    line(FROM, UNTIL, "Eldreda", "left", "stands", "23", "eye");
    line(FROM, UNTIL, "Eldreda", "right", "stands", "23", "marked");
    line(FROM, UNTIL, "Lindverne", "left", "stands", "35", "eye");
    check(look_with_table("2") == FAULTS && names("35.0 degrees", "Lindverne's left foot, points to 0, the dancer's to 35", FROM, UNTIL, 0), "what was told by eye counts too");
    check(!says("points to", "Eldreda's left foot", "") && names("23.0 degrees", "Eldreda's right foot", FROM, UNTIL, 0), "but may be further off than what is marked");
}

static void only_stands(void)
{
    begin();
    points(DRACAENE, L_FOOT_TURNS, FROM, FROM + 20, 60);     /* of the stand, the first third */
    line(FROM, UNTIL, "Eldreda", "left", "air", "60", "eye");
    line(FROM, UNTIL, "Eldreda", "right", "air", "", "hidden");
    line(FROM, UNTIL, "Dracaene", "left", "stands", "0", "marked");
    line(FROM, UNTIL, "Lindverne", "right", "stands", "", "hidden");
    line(FROM - 5, FROM - 1, "Lindverne", "right", "stands", "0", "eye");
    check(look_with_table("2") != CANNOT && !says("degrees", "Eldreda's left foot, points", ""), "a foot in the air is not held against the dancer's");
    check(says("ok ", MARKED, ""), "nor is one that turns while it stands, if it is right on the whole");
    check(says("NOT ALL SEEN", BY_EYE, "") && says("not looked at", "as the picture does not show how the dancer's stands", "Lindverne's right foot") && !says("as the picture does not show how", "Eldreda's right foot", ""), "where a stand is hidden, that is said");
}

/* On tiptoe the ankle stands nearly over the ball, or before it. */
static void on_tiptoe(void)
{
    begin();
    for (int f = FROM; f <= UNTIL; f++) {                    /* first the heel comes up by 50 degrees, then she turns to her own right by 40 */
        const double up = 25 / 57.29577951308232, aside_by = 20 / 57.29577951308232;
        float *q = turned[ELDREDA][L_FOOT_TURNS][f];
        q[0] = (float)(cos(aside_by) * sin(up)); q[1] = (float)(sin(aside_by) * cos(up)); q[2] = (float)(-sin(aside_by) * sin(up)); q[3] = (float)(cos(aside_by) * cos(up));
    }
    aside(ELDREDA, L_FOOT, FROM, UNTIL, 0, 0.12, 0.13);
    line(FROM, UNTIL, "Eldreda", "left", "stands", "-85", "marked");
    check(look_with_table("2") == FAULTS && names("45.0 degrees", "Eldreda's left foot, points to -40, the dancer's to -85", FROM, UNTIL, 0), "on tiptoe a foot points where its sole does, and not from the ankle to the toes");
}

static void sections(void)
{
    begin();
    line(100, 150, "Eldreda", "left", "stands", "60", "marked");
    check(look_with_table("2") != CANNOT && !says(ANY, "", ""), "of a section that the table has nothing of nothing is said");
    check(look_with_table("1") == FAULTS && names("60.0 degrees", "Eldreda's left foot", 100, 150, 0), "and of the one that it has something of, that is");
    begin();
    line(200, 299, "Eldreda", "left", "stands", "60", "marked");
    check(look_with_table("1") == FAULTS && names("60.0 degrees", "Eldreda's left foot", 200, 299, 0) && look_with_table("2") == FAULTS && names("60.0 degrees", "Eldreda's left foot", 200, 299, 0), "a stand across the border of two sections is told whole in both");
}

static void damaged(void)
{
    static const char *const WRONG[] = { "350,340,Eldreda,left,stands,10,eye", "350,360,Nobody,left,stands,10,eye", "350,360,Eldreda,up,stands,10,eye", "350,360,Eldreda,left,sits,10,eye",
                                         "350,360,Eldreda,left,stands,,eye", "350,360,Eldreda,left,stands,ten,eye", "350,360,Eldreda,left,stands,10,perhaps", "350,360,Eldreda,left,stands" };
    for (int i = 0; i < _countof(WRONG); i++) {
        begin();
        line(FROM, UNTIL, "Eldreda", "left", "stands", "0", "marked");
        strcat_s(table, sizeof table, WRONG[i]);
        check(look_with_table("2") != ALL_WELL && says("NOT MEASURED", ANY, "") && says("not looked at", "where-the-feet-point.csv", "line 3"), WRONG[i]);
    }
}

int main(void)
{
    make_folders();
    write_dancers();
    write_camera();
    more_text = STUDIO_LINE FLOOR_LINE;
    without_a_table();
    marked_ones();
    by_eye();
    only_stands();
    on_tiptoe();
    sections();
    damaged();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
