/* test_any_words.c: thousands of wishes of every kind, whole dances and their faces, made up by rules and not by hand: each goes through the real translator and the real compiler, and the programs have to read the same from the code as from the text.
 * In:     build/tools/into_code.exe; build/obj/code.txt, in which build.cmd says how code is compiled. By hand also a seed, and how many rounds: build\tests\test_any_words.exe 7 20
 * Out:    how many tests passed and failed; ends with 1 if one failed. What failed stays in build/tests/any_words/, and the seed that made it is named
 *
 * And that a difference would be found: single numbers of the text become another one by their last bit, and each of them has to be told. */
#include <windows.h>
#include "by_rules.h"
#include "compiled_code.h"

#define HERE "build\\tests\\any_words\\"
#define TOOL "build\\tools\\into_code.exe "
#define CODE "any_words_by_chance"                           /* its library lies beside the real ones, as every program looks for it there */
enum { ROOM = 1 << 20, LINE_ROOM = 256, SEED = 122, EACH_KIND = 60, ALTERED_WISHES = 300, ALTERED_AGAIN = 12 };    /* bytes, letters; wishes of each kind; so many of them altered; how often a dance and its faces are */

static int passed, failed;
static unsigned long long seed = SEED;
static char said[1 << 16], text[ROOM];

static void check(int right, const char *what)
{
    if (right) { passed++; return; }
    failed++;
    printf("FAILED: %s, seed %llu; it said:\n  %.1500s\n", what, seed, said);
}
static void put_file(const char *path, const char *words) { FILE *file = fopen(path, "wb"); if (file) { fwrite(words, 1, strlen(words), file); fclose(file); } }
static int run(const char *command)                          /* what it ended with; what it said is in said */
{
    static char whole[8192];
    sprintf_s(whole, sizeof whole, "\"%s >" HERE "said.txt 2>&1\"", command);
    const int code = system(whole);
    FILE *file = fopen(HERE "said.txt", "rb");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    return code;
}
static void add(const char *line) { strcat_s(text, sizeof text, line); strcat_s(text, sizeof text, "\n"); }

/* ---- Wishes ---- */

/* Names of moves and of shapes, each with a number put in; a move may not have a quote or a \ in it. */
static const char *const MOVES[] = { "Step %d to the side", "%d, and on", "Turn (%d %% of it)", "why??! %d", "K\xC3\xB6ln %d", "it's %d; /* no */ end", "up-down_%d", "a  b %d" }, *const SHAPES[] = { "fist-%d", "%dth-one", "a_%d", "x??=%d" };
enum { MOVE_COUNT = 40, SHAPE_COUNT = 24 };
static char moves_said[2 * MOVE_COUNT * 40], shapes_said[SHAPE_COUNT * 40];    /* as ways for the rules */

static const struct rule OF_WISHES[] = {
    { "move", moves_said }, { "shape", shapes_said },
    { "blank", " |  |\t" }, { "who", "all|Ada|Bea|C-9|Ada,C-9|C-9,Bea|Bea,Ada,C-9" },
    { "arm", "left-arm|right-arm|arms|left-arm,right-arm" }, { "hands", "left-hand|right-hand|hands|right-hand,left-hand" }, { "leg", "left-leg|right-leg|legs|right-leg,left-leg" }, { "foot", "left-foot|right-foot|feet|right-foot,left-foot" },
    { "some", "chest,head|hips,chest|hips,legs|head,chest,head|left-arm,right-leg|head,left-hand,hips|left-leg,left-foot,right-arm,right-hand|hips,chest,head,arms|arms,legs|right-hand,chest|legs,hands" },
    { "any", "body|body,head|hips|chest|head|{arm}|{hands}|{leg}|{some}" }, { "hand", "body|{arm}|{hands}|{some}" }, { "one-arm", "left-arm|right-arm|{some}" }, { "one-leg", "left-leg|right-leg|{some}" },
    { "bar.beat", ".1|.2|.3|.4|.1.5|.4.9|.3.3|.4.7" }, { "early", "{p:0:80}|1{bar.beat}|1.1.1" }, { "late", "{p:2000:9000}|{p:30:60}{bar.beat}" }, { "moment", "{early}|{late}|{i:81:1999}" },
    { "span", "{f:0:11443}|{early}-{late}|{p:2:9}{bar.beat}-{p:10:29}{bar.beat}" }, { "when", "{span}|{span}|\"{move}\"" }, { "one-or-span", "{moment}|{span}" },
    { "way", "left|right|front|back|up|down|own-left|own-right|own-front|own-back|own-up|own-down" }, { "path-way", "{way}|{way}|along|beside" }, { "hand-way", "back|palm|thumb|little|in|out" },
    { "places", "{path-way} {n:-2:2}|{path-way} {n:-2:2} {places}" }, { "wrists", "{hand-way} {n:-90:90}|{hand-way} {n:-90:90} {wrists}" }, { "rolls", "{foot-way} {n:-90:90}|{foot-way} {n:0:90} {rolls}" }, { "foot-way", "inner|outer|out|in|heel|toes" },
    { "sways", "{sway-way} {n:-3:3}|{sway-way} {n:-3:3} {sways}" }, { "sway-way", "tilt|turn|lean|hips" }, { "beside", "{picture-way} {n:0:60}|{picture-way} {n:0:60} {beside}" }, { "picture-way", "left|right|up|down" },
    { "joined", "{way}|{way}+{joined}" }, { "ways", "{way}|{way} {ways}" }, { "tip", "thumb|index|middle|ring|little|palm|back|knuckles|wrist" },
    { "clip", "MC_Idle_Loop|Dancing01_Loop|a%sb.%d|x??=y|C\xC3\xB6|-5" }, { "table", "18_x/tables/arms-Ada.txt|a%%d/it's??/b.txt" },
    { "finger", "{one-finger} {n:-10:110} {n:-10:110}|{one-finger} {n:0:110} {n:0:110} {n:-9:90}|spread {n:-20:20}|thumb {n:0:90} {n:0:90} {n:0:90} {n:0:90}|thumb {n:0:90} {n:0:90} {n:0:90} {n:0:90} {n:0:90}" }, { "one-finger", "index|middle|ring|little|fingers" },
    { "bent", "{finger}|{finger} {finger}|{finger} {finger} {finger}" }, { "xyz", "{n:-1:1} {n:-1:1} {n:-1:1}" },
    { "by", " by {n:0:3}" }, { "comes", " comes {i:1:600}" }, { "goes", " goes {i:1:600}" }, { "options", "||{by}|{comes}|{goes}|{comes}{goes}|{goes}{by}{comes}|{by}{comes}{goes}|{comes}{by}" },
    { "about", " about key| about before| about {moment}" }, { 0 },
};

/* What each kind is told, with the parts that it has a use for. pose: whether it may go by one, as in "about 640", or needs one. */
enum pose { NO_POSE, MAY_GO_BY_ONE, NEEDS_ONE };
static const struct kind { const char *word, *when, *part, *told; enum pose pose; } KINDS[] = {
    { "place", "{when}", "{some}", "{places}" }, { "place", "{when}", "hips", "{places}" }, { "turn", "{when}", "{any}", "{n:-180:180}", MAY_GO_BY_ONE }, { "turn", "{when}", "{any}", "{n:-180:180} {way}", MAY_GO_BY_ONE }, { "turn", "{when}", "{hands}", "{n:-90:90} {hand-way}" }, { "turn", "{when}", "{any}", "audience" }, { "turn", "{when}", "{any}", "tilts {table}" },
    { "later", "{span}", "{any}", "{i:-20:20} at {one-or-span}" }, { "later", "\"{move}\"", "{any}", "{i:-20:20}" }, { "earlier", "{span}", "{any}", "{i:-20:20} at {one-or-span}" }, { "moving-hold", "\"{move}\"", "{any}", "{i:-20:20}" }, { "time", "{when}", "{any}", "{one-or-span} to {one-or-span}" },
    { "bend", "{when}", "{hands}", "{wrists}" }, { "palm", "{when}", "{hands}", "{joined} fingers {joined}" }, { "size", "{when}", "{any}", "{n:0:3}", NEEDS_ONE }, { "steps", "{when}", "body", "{n:0:3}", MAY_GO_BY_ONE }, { "arc", "{when}", "{arm}", "{n:0:3}" }, { "arc", "{when}", "{leg}", "{n:0:3}" },
    { "curve", "{when}", "{arm}", "{n:0:1}" }, { "curve", "{when}", "{arm}", "{n:0:1} {ways}" }, { "mirror", "{when}", "{any}", "", MAY_GO_BY_ONE }, { "hand", "{when}", "{hand}", "{clip} {i:0:999}" }, { "hand", "{when}", "{hand}", "{clip} {i:0:999} left" }, { "hand", "{when}", "{hand}", "{clip} {i:0:999} right" },
    { "fingers", "{when}", "{hand}", "{shape}" }, { "fingers", "{when}", "{hand}", "{bent}" }, { "read-fingers", "{when}", "{hand}", "" }, { "meet", "{when}", "arms", "{tip} {tip}" }, { "meet", "{when}", "{some}", "{tip} {tip} {places}" },
    { "life", "{when}", "{any}", "{clip}" }, { "life", "{when}", "{any}", "{clip} {i:0:999}" }, { "life", "{when}", "{any}", "{clip} {i:0:999} elbows {n:0:9}" }, { "life", "{when}", "{any}", "{clip} elbows {n:0:9}" }, { "bounce", "{when}", "hips", "{n:0:3}" }, { "bounce", "{when}", "hips,legs", "{n:0:3} hop {n:0:1}" },
    { "soft-knees", "{when}", "{leg}", "{n:0:9}" }, { "counter", "{when}", "chest", "{sways}" }, { "counter", "{when}", "{some}", "{sways}" }, { "drag", "{when}", "{hands}", "{n:0:45}" }, { "steady", "{when}", "{any}", "{n:0:1} {n:0:9}" }, { "steady", "{when}", "{any}", "{n:0:1} {n:0:9} level" },
    { "stand", "{when}", "body", "{clip} at {one-or-span}" }, { "stand", "{when}", "{some}", "{clip} at \"{move}\" sideways" }, { "step", "{when}", "{one-leg}", "{span} {places}" }, { "planted", "{when}", "{one-leg}", "{moment}" }, { "roll", "{when}", "{foot}", "{rolls}" }, { "held", "{when}", "{arm}", "" },
    { "look", "{when}", "head", "audience" }, { "look", "{when}", "chest,head", "Bea {beside}" }, { "look", "{when}", "head", "left-hand {beside}" }, { "look", "{when}", "head", "right-hand" }, { "look", "{when}", "head", "down" }, { "look", "{when}", "head", "read {beside}" },
    { "take", "{when}", "{any}", "{span}" }, { "take", "{when}", "{any}", "\"{move}\" from Bea" }, { "take", "{when}", "{any}", "{span} from C-9" }, { "take", "{when}", "{any}", "from Ada" }, { "poke", "{when}", "{one-arm}", "{xyz} index {xyz} thumb {xyz} elbow {xyz}" },
    { "through", "{when}", "{one-arm}", "{table}" }, { "footwork", "{when}", "body", "{table}" },
};
static int kinds_of_wishes(void) { int count = 0; for (int i = 0; i < _countof(KINDS); i++) count += !i || strcmp(KINDS[i].word, KINDS[i - 1].word); return count; }

/* A line has room for 255 letters, and what its kind is told for 127; written anew in code a number may be a little longer. */
enum { LONGEST_TOLD = 100, LONGEST_LINE = 225, MOST_AT_ONCE = 6 };
static bool too_many_ways(const char *told)                  /* a call takes six ways with a number each, or twelve without */
{
    int blanks = 0, joined = 0;
    for (; *told; told++) { blanks += *told == ' '; joined = *told == ' ' ? 0 : joined + (*told == '+'); if (joined >= 2 * MOST_AT_ONCE) return true; }
    return blanks >= 2 * MOST_AT_ONCE;
}
static void one_wish(const struct kind *k, char line[LINE_ROOM])
{
    char told[4096], options[256], about[64], when[256], who[64], part[128], all[8192];
    int since;
    do {
        since = numbers_made;
        by_rules(OF_WISHES, k->told, told, sizeof told);
        by_rules(OF_WISHES, "{options}", options, sizeof options);
        by_rules(OF_WISHES, k->pose == NEEDS_ONE || (k->pose && one_of_so_many(2)) ? "{about}" : "", about, sizeof about);
        by_rules(OF_WISHES, k->when, when, sizeof when);
        by_rules(OF_WISHES, "{who}", who, sizeof who);
        by_rules(OF_WISHES, k->part, part, sizeof part);
        const bool ahead = one_of_so_many(3) == 0;           /* the options may stand before the kind's own words */
        sprintf_s(all, sizeof all, "change %s%s%s%s%s %s%s%s %s%s%s", when, one_of_so_many(2) ? "  " : "\t", who, " ", part, k->word, ahead ? options : "", ahead ? about : "", told, ahead ? "" : about, ahead ? "" : options);
        if (strlen(told) > LONGEST_TOLD || strlen(all) > LONGEST_LINE || (strcmp(k->word, "poke") && too_many_ways(told))) numbers_made = since;    /* made up once more */
        else break;
    } while (true);
    strcpy_s(line, LINE_ROOM, all);
}

static void put_dance(const char *path, const char *lines)
{
    static char all[ROOM];
    char line[256], name[64];
    strcpy_s(all, sizeof all, "name Made up\nsong a.wav\nvideo a.mp4\ntempo 156\nbeats 4\nfirst-bar 0.1095\nbegins 0\nsection 1-200 open One\n");
    for (int i = 0; i < MOVE_COUNT; i++) { sprintf_s(name, sizeof name, MOVES[i % _countof(MOVES)], i); sprintf_s(line, sizeof line, "move %d-%d hips %s\n", 100 * i, 100 * i + 50, name); strcat_s(all, sizeof all, line); }
    strcat_s(all, sizeof all, lines);
    strcat_s(all, sizeof all, "dancer Ada\nmark 0 0\nfile a\ndance a\ndancer Bea\nmark 1 0\nfile b\ndance b\ndancer C-9\nmark 2 0\nfile c\ndance c\n");
    put_file(path, all);
}

static const char *wishes_of(int alter_so_many)              /* the same ones each time; alter: in so many of them one number is another */
{
    char line[LINE_ROOM];
    const int count = EACH_KIND * _countof(KINDS);
    text[0] = 0;
    number_to_alter = -1;
    by_rules_begin(seed);
    for (int i = 0, altered_ones = 0; i < count; i++) {
        const unsigned long long from = chance_is;
        const int numbers = numbers_made;
        one_wish(&KINDS[i % _countof(KINDS)], line);
        if (alter_so_many && numbers_made > numbers && altered_ones < alter_so_many) {    /* made up once more, by the same chance, with one of its numbers altered */
            const unsigned long long after = chance_is;
            const int count_of_it = numbers_made - numbers;
            number_to_alter = numbers + altered_ones % count_of_it;
            numbers_made = numbers;
            chance_is = from;
            one_wish(&KINDS[i % _countof(KINDS)], line);
            number_to_alter = -1;
            numbers_made = numbers + count_of_it;
            chance_is = after;
            altered_ones++;
        }
        add(line);
    }
    return text;
}

static void name_the_moves_and_shapes(char shapes[ROOM / 8])
{
    static char line[2048];
    char name[64], bent[1024];
    moves_said[0] = shapes_said[0] = shapes[0] = 0;
    by_rules_begin(seed ^ 0x5AA9E5);                          /* others than those of the wishes */
    for (int i = 0; i < MOVE_COUNT; i++) { sprintf_s(name, sizeof name, MOVES[i % _countof(MOVES)], i); strcat_s(moves_said, sizeof moves_said, i ? "|" : ""); strcat_s(moves_said, sizeof moves_said, name); }
    for (int i = 0; i < SHAPE_COUNT; i++) {
        sprintf_s(name, sizeof name, SHAPES[i % _countof(SHAPES)], i);
        strcat_s(shapes_said, sizeof shapes_said, i ? "|" : "");
        strcat_s(shapes_said, sizeof shapes_said, name);
        do by_rules(OF_WISHES, "{bent}", bent, sizeof bent); while (strlen(bent) > LONGEST_LINE);
        sprintf_s(line, sizeof line, "shape %s %s\n", name, bent);
        strcat_s(shapes, ROOM / 8, line);
    }
}

static void any_wish(void)
{
    static char lines[ROOM], shapes[ROOM / 8], in_code[ROOM];
    char command[1024], says[128];
    const int count = EACH_KIND * _countof(KINDS), before = 8 + MOVE_COUNT;    /* lines above the first shape */
    name_the_moves_and_shapes(shapes);
    sprintf_s(lines, sizeof lines, "%s%s", shapes, wishes_of(0));
    put_dance(HERE "wishes.txt", lines);
    DeleteFileA(HERE "wishes.h");
    DeleteFileA(HERE CODE ".c");
    check(run(TOOL "--names --dance " HERE "wishes.txt --into " HERE "wishes.h") == 0, "the names of moves and shapes are written");
    sprintf_s(command, sizeof command, TOOL "--dance " HERE "wishes.txt --lines %d-%d --into " HERE CODE ".c", before + 1, before + SHAPE_COUNT + count);
    sprintf_s(says, sizeof says, "%d lines are calls now", count);
    check(run(command) == 0 && strstr(said, says), "every wish becomes a call");
    char lines_of[3][1024] = { 0 };
    FILE *file = fopen("build\\obj\\code.txt", "r");
    for (int i = 0; file && i < 3; i++) if (fgets(lines_of[i], sizeof lines_of[i], file)) lines_of[i][strcspn(lines_of[i], "\r\n")] = 0;
    if (file) fclose(file);
    static char compile[4096];
    sprintf_s(compile, sizeof compile, "\"%s\" %s /Fo\"" HERE "o.obj\" /Fe\"build\\dances\\" CODE ".dll\" " HERE CODE ".c %s", lines_of[0], lines_of[1], lines_of[2]);
    check(run(compile) == 0, "the compiler takes every call");
    put_dance(HERE "in_code.txt", "code build/tests/any_words/" CODE ".c\n");
    sprintf_s(says, sizeof says, "The same %d changes", count);
#define SAME_WISHES TOOL "--dance " HERE "wishes.txt --same " HERE "in_code.txt"
    const bool same = run(SAME_WISHES) == 0 && strstr(said, says);
    check(same, "and says what the line said, in when, who, which part, kind, share, ease, pose and all that the kind is told");
    if (!same) return;
    alter_by = 0;
    sprintf_s(lines, sizeof lines, "%s%s", shapes, wishes_of(ALTERED_WISHES));
    put_dance(HERE "wishes.txt", lines);
    sprintf_s(says, sizeof says, "%d of %d changes differ", ALTERED_WISHES, count);
    check(run(SAME_WISHES) == 1 && strstr(said, says), "numbers that are another by their last bit are found, all of them and no others");
    sprintf_s(in_code, sizeof in_code, "%s%s", shapes, wishes_of(0));
    put_dance(HERE "wishes.txt", in_code);                   /* as it was, for whoever looks at it */
    printf("  %d wishes of %d kinds, and %d numbers altered by a last bit\n", count, kinds_of_wishes(), ALTERED_WISHES);
}

/* ---- Whole dances ---- */

#define FOLDER HERE "dance"
#define SAME_DANCE TOOL "--same-dance " FOLDER " --dance " HERE "dance.txt"

static const struct rule OF_DANCES[] = {
    { "word", "Ada|the|100 %|K\xC3\xB6ln|??!|C:\\x\\|\"live\"|/* no */|it's|x-5|a,b|%s%n|(x)|//" }, { "words", "{word}|{word} {word}|{word}  {word} {words-1}" }, { "words-1", "{word}|x" }, { "section", "{first}|{first} {words}|{first}, {words}" }, { "first", "Ada|100 %|K\xC3\xB6ln|\"live\"|/* no */|x-5|3rd" },    /* see known_faults for others */
    { "part-of-path", "19_x|a b|K\xC3\xB6ln|it's, 2nd half|50%d|x??=y" }, { "path", "{part-of-path}|{part-of-path}/{part-of-path}|{part-of-path}/{part-of-path}.dance" }, { "one-word-path", "a.npz|7/%s.outlines|x??!y|K\xC3\xB6.o" },
    { "accepted", "open|okayish|accepted|way-out-open" }, { "bones", "*_R_*|Bip*?L?Hand|Skn_01|*|a%sb|x??=" }, { "settings", "Her_Hair|H*|Her_Skirt|S??)" }, { "lies", "strand|long|ring|tight|on-her" }, { "side", "left|right" },
    { "a-way", "right {n:0.001:1}|left {n:0.001:1}|front {n:0.001:1}|back {n:0.001:1}|right {n:0.001:1} front {n:0.001:1}|back {n:0.001:1} left {n:0.001:1}" }, { "is", "stands|air|drags|lifted {n:0:2}" }, { "at", "cheek|hip" },
    { "of-the-dance", "open-again {f:0:9999}|open-again 7-7|better-than-read {f:0:9999}|hold-hands {f:0:9999}|# {words}|" },
    { "of-her", "lost {f:0:9999}|foot {f:0:9999} {side} {is}|foot {f:0:9999} {side} {is}|reach {f:0:9999} {side} {at}|elsewhere {f:0:9999} {a-way}|hangs {settings} {lies} {n:0.001:200} {n:0:1} {n:0:200} {n:0:100} {n:0:0.2}|hangs {settings} {lies} {n:0.001:200} {n:0:1} {n:0:200} {n:0:100} {n:0:0.2}"
        "|hangs-too {bones} Hair_1|hangs-too {bones} Hair_1 {settings}|turns-with {bones} {bones}|lies-on {bones}|lies-on {bones} {bones}|lies-on-back-of {bones}|sways {bones} {i:0:99} {f:0:9999} by {n:0.001:1} comes {i:0:600} goes {i:0:600}"
        "|kept-off {settings} {bones} {n:-1:1} {n:-1:1} {n:-1:1}  {n:-1:1} {n:-1:1} {n:-1:1} {n:0.001:0.3} {n:0.001:0.3}|goes-together {settings} {n:0.001:200}|turns-at-most {bones} {n:0.001:180}|# {words}|" },
    { 0 },
};
static void say(const char *form)                            /* one more line */
{
    char line[4096];
    by_rules(OF_DANCES, form, line, sizeof line);
    add(line);
}
static void sayf(const char *format, ...)                    /* the same, with numbers and names put into the form first */
{
    char form[FORM_ROOM];
    va_list with;
    va_start(with, format);
    vsprintf_s(form, sizeof form, format, with);
    va_end(with);
    say(form);
}

/* A dance with something of everything. alter: which of its numbers is to be another; -1 for none. */
static const char *any_dance(int alter)
{
    static const char *const NAMES[] = { "Ada %d", "Bea-%d", "%dth", "K\xC3\xB6ln %d", "it's %d", "50 %% %d" }, *const LEADS[] = { "hips", "chest", "head", "arms", "hands", "feet" }, *const NEEDED[] = { "name {words}", "song {path}", "video {path}", "tempo {n:20:400}", "beats 7", "first-bar {n:0:600}", "begins {n:0:600}" };
    static const char *const ONCE[] = { "studio {path}", "stored-on {path}", "movement {path}", "stretches {path}", "studio-floor {n:0.001:10} {n:-100:100} {n:-100:100}", "clean-colors {path}", "hands-read {path}" };
    static const char *const OF_HER[] = { "outline {p:1:64}", "takes-off {bones} x", "further-outfit {path}", "shoulders {g:-45:45}", "chest-gives {g:0.001:0.06}", "outfit {path}\noutfit-dance {path}", "clips {path}\noutfit-clips {path}\noutfit {path}\noutfit-dance {path}" };
    enum { SOME_MOVES = 60, LINES_OF_THE_DANCE = 30, LINES_OF_HER = 40 };
    char name[MOVE_COUNT * 2][64];
    text[0] = 0;
    by_rules_begin(seed);
    number_to_alter = alter;
    for (int i = 0; i < _countof(NEEDED); i++) say(NEEDED[i]);
    const int bars = whole_between(1, 60);
    for (int i = 0, bar = 1; i < bars; i++) { const int last = bar + whole_between(0, 15); sayf("section %d-%d {accepted} {section}", bar, last); bar = last + 1; }
    for (int i = 0; i < SOME_MOVES; i++) sprintf_s(name[i], sizeof name[i], MOVES[i % (_countof(MOVES))], i);
    for (int i = 0, first = 0; i < SOME_MOVES; i++) {
        first += whole_between(0, 90);
        const int last = first + whole_between(1, 90), other = (i + whole_between(1, SOME_MOVES - 1)) % SOME_MOVES;
        sayf("move %d-%d %s %s", first, last, LEADS[one_of_so_many(_countof(LEADS))], one_of_so_many(5) || i % 5 == 0 ? name[i] : "open");
        if (one_of_so_many(2)) say("tells {words}");
        if (one_of_so_many(3) == 0) sayf("moving-hold %d", last + whole_between(1, 60));
        if (one_of_so_many(3) == 0) sayf("like %s", name[other - other % 5 == i ? (i + 5) % SOME_MOVES : other - other % 5]);    /* each fifth has its name for sure */
    }
    for (int i = 0, first = 0; i < 20; i++) { const int last = first + whole_between(0, 400); sayf("reading %d-%d {n:0:3600} {path} {one-word-path}", first, last); first = last + 1; }
    for (int i = 0; i < _countof(ONCE); i++) if (one_of_so_many(4)) say(ONCE[i]);
    for (int i = 0; i < 12; i++) say("{of-the-dance}");      /* 16 times may they hold hands */
    const int dancers = whole_between(1, 8);
    for (int i = 0; i < dancers; i++) {
        sprintf_s(name[i], sizeof name[i], NAMES[(i + (int)(seed % 6)) % _countof(NAMES)], i);
        sayf("dancer %s\nmark {g:-100:100} {g:-100:100}\nfile {path}\ndance {path}\nhangs Hair_1 {lies} {n:0.001:200} {n:0:1} {n:0:200} {n:0:100} {n:0:0.2}", name[i]);
        for (int k = 0; k < 5; k++) if (one_of_so_many(2)) say(OF_HER[k]);
        if (one_of_so_many(3)) say(OF_HER[5 + one_of_so_many(2)]);
        for (int k = 0; k < LINES_OF_HER; k++) {
            if (dancers > 1 && !one_of_so_many(12)) { const int other = (i + 1) % dancers; char hers[64]; sprintf_s(hers, sizeof hers, NAMES[(other + (int)(seed % 6)) % _countof(NAMES)], other); sayf("reach {f:0:9999} {side} hand {side} %s", hers); }
            else say("{of-her}");
        }
    }
    number_to_alter = -1;
    return text;
}

static void any_whole_dance(void)
{
    system("if exist " FOLDER " rd /s /q " FOLDER);
    put_file(HERE "dance.txt", any_dance(-1));
    const int numbers = numbers_made;
    check(run(TOOL "--whole --into " FOLDER " --dance " HERE "dance.txt") == 0, "a whole dance becomes code");
    check(run(TOOL "--compile " FOLDER) == 0, "the compiler takes it");
    const bool same = run(SAME_DANCE) == 0 && strstr(said, "The same dance");
    check(same, "and it says the same in every field, numbers bit by bit");
    if (!same) return;
    alter_by = 0;
    for (int i = 0; i < ALTERED_AGAIN; i++) {
        put_file(HERE "dance.txt", any_dance((int)((i + 0.5) * numbers / ALTERED_AGAIN)));
        check(run(SAME_DANCE) == 1 && strstr(said, "1 things differ"), "one number that is another by its last bit is found, and it alone");
    }
    put_file(HERE "dance.txt", any_dance(-1));
    printf("  a whole dance with %d numbers, %d of them altered by a last bit, one after another\n", numbers, ALTERED_AGAIN);
}

/* ---- Faces ---- */

#define FACES HERE "faces"
#define SAME_FACES TOOL "--faces " HERE "any.faces --same " FACES "\\faces.c --dance " HERE "in_code_of_faces.txt"

static const struct rule OF_FACES[] = {
    { "face", "Happy|Her_Face|Her-Face|Her.Face|3rd|from|late|all|a%s|it's|x??=|K\xC3\xB6|FACE|made|\"q\"" }, { "bone", "Skn_L_Eye|Bone.R|a%d" }, { "shape", "Aa|Ee|1|smile|Her_Face|a??/b" }, { "who", "Ada|Bea|C-9" }, { "file", "4_x/faces-of|a%s.character|K\xC3\xB6/b" },
    { "moment", "{n:-9:900}|{n:0:900}|@{n:0:11443}" }, { "from-to", "{n:-9:100}-{n:101:900}|{n:0:9}-{n:10:20}" }, { "shut", " {n:-9:9} {n:0.001:60} {n:0.001:60}" }, { "blinks", "{moment}|{moment} {blinks}|{moment} {moment} {moment} {blinks}" }, { "faces", "{face}|{face} {face}|{face} {face} {face} {face} {face} {face} {face} {face}" },
    { "of-made", " mouth {face}| brows {face}| eyes {face}| never-angry| shape {shape} {n:0:1}" }, { "all-of-made", "|{of-made}|{of-made}{of-made}|{of-made}{of-made}{of-made}{of-made}" },
    { "of-all", "made {face} {face}{all-of-made}|made {face} {face}{all-of-made}|clip {who} {face} {file}|over {f:0:9999} {i:1:99}|# {who} \"100 %\" /* x */|" },
    { "counts", "frames|seconds {i:-99:9999}|beats|beats {i:0:9999}" },
    { "of-her", "blink {blinks}|blink {blinks}|smile {from-to}|wink {from-to}|shut {from-to}{shut}|shut-left {from-to}{shut}|shut-calm {from-to}{shut}|comes {i:1:99}|eyes-as-before|# x|" }, { 0 },
};
static void say_face(const char *form)                       /* a line with more than some 500 letters no reader takes */
{
    char line[8192];
    const unsigned long long from = chance_is;
    const int numbers = numbers_made;
    int tries = 0;
    do { chance_is = from + tries++; numbers_made = numbers; by_rules(OF_FACES, form, line, sizeof line); } while (strlen(line) > 480);
    add(line);
}
static const char *any_faces(int alter)
{
    enum { PARTS = 8 };
    text[0] = 0;
    by_rules_begin(seed);
    number_to_alter = alter;
    no_zero_below = true;                                    /* see known_faults */
    say_face("before {file}\nwords-from {file} {i:0:9999}\nvowels {shape} {shape} {shape}\ncorners-left {n:0:1}\nsmile-by {face} {face} {face}\nblink-by {face}");
    for (int i = 0; i < 12; i++) say_face("{of-all}");
    for (int p = 0; p < PARTS; p++) {
        char form[256];
        sprintf_s(form, sizeof form, "part %d-%d", 1000 * p, 1000 * p + 999);
        say_face(form);
        /* What of a part or a dancer in it counts only as it is said last stands there once, or a number that is altered could be one that is said again. */
        static const char *const OF_PART[] = { "counts {counts}", "lids {n:0:1}", "around {i:0:9}", "game {moment} {n:0.001:99}" };
        const int words_of = one_of_so_many(3);              /* for all of them, for each, or none */
        for (int i = 0; i < _countof(OF_PART); i++) if (one_of_so_many(3)) say_face(OF_PART[i]);
        if (!words_of) say_face(one_of_so_many(3) ? "words {n:0:1}" : "words");
        if (p && one_of_so_many(2)) { sprintf_s(form, sizeof form, "from-before {i:1:99}\nlives {face} {i:-99:%d}\nunder {face} {i:-99:%d}", 1000 * p, 1000 * p); say_face(form); }
        for (int who = 0; who < 3; who++) {
            static const char *const WHO[] = { "dancer Ada", "dancer Bea", "dancer C-9" };
            say_face(WHO[who]);
            if (one_of_so_many(2)) say_face("in-turn {n:0.001:9} {n:-9:9} {faces}");
            for (int i = 0; i < 10; i++) say_face("{of-her}");
            if (words_of == 1) say_face("words {n:0:1}");
            if (one_of_so_many(2)) say_face("eyes-aside {from-to} {n:0.001:9} {n:0.001:9} {n:-30:30} {n:-1:1} {n:-1:1} {n:-1:1} {bone} {bone}");
            if (one_of_so_many(2)) say_face("sings {from-to} {n:0.001:1}");
            for (int i = 0; i < 5; i++) { sprintf_s(form, sizeof form, "face %s{n:%d:%d} {face}", "@", 1000 * p + 100 * i, 1000 * p + 100 * i + 99); say_face(form); }    /* in their order, by the timeline whatever the part counts in */
        }
    }
    number_to_alter = -1;
    no_zero_below = false;
    return text;
}

/* ---- What was found and is not mended ---- */

/* Two things that this test found on 31 December 2026, and that the rules above therefore leave out. Neither can change a dance unseen: the first is refused by the comparison that has to come before a text goes, the second by the
 * compiler. Once one is mended this says so: then let the rules make such words again, and take it out here and in .claude/skills/verify-the-dance-stays-the-same/SKILL.md. */
static void known_faults(void)
{
    static const char FEW_FACES[] = "part 0-100\ndancer Ada\nface 0 Happy\neyes-aside 1-2 1 1 5 -0 1 0 Skn_L_Eye Skn_R_Eye\n", FEW_LINES[] = "name x\nsong a\nvideo a\ntempo 156\nbeats 4\nfirst-bar 0\nbegins 0\nsection 1-9 open -5\ndancer Ada\nmark 0 0\nfile a\ndance a\n";
    system("if exist " FACES " rd /s /q " FACES " & if exist " FOLDER " rd /s /q " FOLDER);
    CreateDirectoryA(FACES, NULL);
    put_file(HERE "any.faces", FEW_FACES);
    check(run(TOOL "--faces " HERE "any.faces --into " FACES "\\faces.c --dance " HERE "in_code_of_faces.txt") == 0 && compile_folder("build\\tests\\any_words\\faces") == 0, "faces with a -0 become code");
    check(run(SAME_FACES) == 1, "KNOWN FAULT: -0 in a line of the faces is written as -0 in code too, which in C is a whole number and so 0; if this is mended, see known_faults");
    put_file(HERE "dance.txt", FEW_LINES);
    check(run(TOOL "--whole --into " FOLDER " --dance " HERE "dance.txt") == 0 && run(TOOL "--compile " FOLDER) == 1, "KNOWN FAULT: a section or a move in whose name the first letter or figure is a figure behind a sign, as -5, gets the name 5 in code; if this is mended, see known_faults");
    printf("  2 known faults are as they were\n");
}

static void any_faces_at_all(void)
{
    static const char DANCE[] = "name Made up\nsong a.wav\nvideo a.mp4\ntempo 156\nbeats 4\nfirst-bar 0.1095\nbegins 0\nsection 1-60 open One\ndancer Ada\nmark 0 0\nfile a\ndance a\ndancer Bea\nmark 1 0\nfile b\ndance b\ndancer C-9\nmark 2 0\nfile c\ndance c\n";
    system("if exist " FACES " rd /s /q " FACES);
    CreateDirectoryA(FACES, NULL);
    put_file(HERE "in_code_of_faces.txt", DANCE);
    put_file(HERE "any.faces", any_faces(-1));
    const int numbers = numbers_made;
    check(run(TOOL "--faces " HERE "any.faces --into " FACES "\\faces.c --dance " HERE "in_code_of_faces.txt") == 0, "any faces become code");
    const bool compiled = compile_folder("build\\tests\\any_words\\faces") == 0;
    FILE *file = fopen(FACES "\\compiler.txt", "rb");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    check(compiled, "the compiler takes them");
    const bool same = run(SAME_FACES) == 0 && strstr(said, "The same ");
    check(same, "and they say the same, byte by byte");
    if (!same) return;
    alter_by = 1e-6;                                         /* a moment is counted from the beginning of the song, in which a last bit would be lost */
    for (int i = 0; i < ALTERED_AGAIN; i++) {
        put_file(HERE "any.faces", any_faces((int)((i + 0.5) * numbers / ALTERED_AGAIN)));
        check(run(SAME_FACES) == 1 && strstr(said, "They do not say the same"), "one number that is another by a millionth is found");
    }
    put_file(HERE "any.faces", any_faces(-1));
    printf("  faces with %d numbers, %d of them altered by a millionth, one after another\n", numbers, ALTERED_AGAIN);
}

int main(int count, char **word)
{
    const int rounds = count > 2 ? atoi(word[2]) : 1;
    if (count > 1) seed = strtoull(word[1], NULL, 10);
    CreateDirectoryA("build\\tests\\any_words", NULL);
    CreateDirectoryA("build\\dances", NULL);
    for (int i = 0; i < rounds && !failed; i++, seed++) { any_wish(); any_whole_dance(); any_faces_at_all(); }
    DeleteFileA("build\\dances\\" CODE ".dll");
    known_faults();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
