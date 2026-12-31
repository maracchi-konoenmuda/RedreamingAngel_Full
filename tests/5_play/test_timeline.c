/* test_timeline.c: compares the timeline with the spec's table, jumps along it by keys and mouse, plays another dance,
 *                  and gives the viewer damaged dance files.
 * In:     build/RedreamingAngel.exe, dances/redreaming-angel.txt
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"

/* Pixels from the timeline's top. */
enum { NAMES_FROM = 46, NAMES_TO = 70, SIGNS_FROM = 73, SIGNS_TO = 84, ON_NAMES = 58 };

/* The spec's table, and for each section its first and last frame at 60 a second, worked out by hand with fractions. */
#define CLIP "game's clip accepted, its way out open"
static const struct in_spec { int first, last; double from; const char *name, *accepted; int first_frame; const char *first_time; int last_frame; const char *last_time; } SPEC[] = {
    { 1, 8, 0.11, "Intro", "accepted", 7, "0:00.12", 745, "0:12.42" },
    { 9, 16, 12.42, "Verse 1", "accepted", 746, "0:12.43", 1483, "0:24.72" },
    { 17, 24, 24.72, "Verse 1, second half", "accepted", 1484, "0:24.73", 2221, "0:37.02" },
    { 25, 28, 37.03, "Pre-chorus 1", "accepted", 2222, "0:37.03", 2591, "0:43.18" },
    { 29, 32, 43.19, "Build 1", "accepted", 2592, "0:43.20", 2960, "0:49.33" },
    { 33, 48, 49.34, "Chorus 1", "open", 2961, "0:49.35", 4437, "1:13.95" },
    { 49, 56, 73.96, "Post-chorus 1", "open", 4438, "1:13.97", 5175, "1:26.25" },
    { 57, 64, 86.26, "Drop 1", CLIP, 5176, "1:26.27", 5914, "1:38.57" },
    { 65, 72, 98.57, "Verse 2", "open", 5915, "1:38.58", 6652, "1:50.87" },
    { 73, 80, 110.88, "Verse 2, second half", "open", 6653, "1:50.88", 7391, "2:03.18" },
    { 81, 84, 123.19, "Pre-chorus 2", "open", 7392, "2:03.20", 7760, "2:09.33" },
    { 85, 87, 129.34, "Build 2", "open", 7761, "2:09.35", 8037, "2:13.95" },
    { 88, 92, 133.96, "Break", "open", 8038, "2:13.97", 8498, "2:21.63" },
    { 93, 104, 141.65, "Chorus 2", "open", 8499, "2:21.65", 9606, "2:40.10" },
    { 105, 112, 160.11, "Post-chorus 2", "open", 9607, "2:40.12", 10345, "2:52.42" },
    { 113, 120, 172.42, "Drop 2", CLIP, 10346, "2:52.43", 11083, "3:04.72" },
    { 121, 124, 184.72, "Ending", "open", 11084, "3:04.73", 11452, "3:10.87" },
};
enum { SECTIONS = _countof(SPEC) };

struct drawn { int first, last, left, right; double from; char accepted[64], name[64], shortened[64]; };

/* The sections as written down the nth time by the word "sections". Gives back how many. */
static int sections_written(int nth, struct drawn *to, int most)
{
    const char *at = nth_shown("timeline from ", nth);
    int count = 0;
    for (at = at ? strchr(at, '\n') : NULL; at && count < most && !strncmp(at + 1, "section ", 8); at = strchr(at + 1, '\n'), count++) {
        struct drawn *d = &to[count];
        *d = (struct drawn){ 0 };
        sscanf(at + 1, "section %d-%d from %lf at %d-%d %63[^:]: %63[^/\n]/%*[ ]%63[^\n]", &d->first, &d->last, &d->from, &d->left, &d->right,
               d->accepted, d->name, d->shortened);
        size_t length = strlen(d->name);
        if (length && d->name[length - 1] == ' ') d->name[length - 1] = 0;
    }
    return count;
}

struct now { char song[16], time[16], section[64], under[64]; double at, hips; int bar, beat, frame, marker; };

/* What was written down the nth time, counted from 0; hips: x of the first dancer's. */
static struct now now_written(int nth)
{
    struct now n = { 0 };
    const char *at = nth_shown("\nsong ", nth);
    int read = at ? sscanf(at, "\nsong %15s %lf", n.song, &n.at) : 0;
    const char *hips = at ? strstr(at, " hips ") : NULL, *bar = at ? strstr(at, "\nbar ") : NULL;
    read += hips ? sscanf(hips, " hips %lf", &n.hips) : 0;
    read += bar ? sscanf(bar, "\nbar %d beat %d time %15s frame %d marker %d section %63[^\n]\nunder the mouse: %63[^\n]",
                         &n.bar, &n.beat, n.time, &n.frame, &n.marker, n.section, n.under) : 0;
    check(read == 10, "song, dancers and timeline are written down");
    return n;
}

static int near_to(double a, double b) { return fabs(a - b) <= 0.0021; }

/* Eldreda's hips go to the right and evenly, from her mark less 1 m, with 0.5 m/s. */
static int dances_at(const struct now *n, double at) { return near_to(n->at, at) && fabs(n->hips - 0.5 * (min(max(at, 0.5), 4.5) - 0.5)) < 0.0021; }

static double grey(const struct picture *p, int x, int y)
{
    const unsigned char *at = pixel(p, x, y);
    return (at[0] * 0.114 + at[1] * 0.587 + at[2] * 0.299);
}

/* ReDreaming Angel, as it comes without --dance: the only text in dances/. */
static const wchar_t *data_without_dance(void)
{
    const wchar_t *data = made_up_data("timeline-own");
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\dance.txt", data);
    DeleteFileW(path);
    return data;
}

/* At a section's first whole frame, so that all that is shown says the same. */
static int begins(const struct now *n, const struct in_spec *s)
{
    int right = n->bar == s->first && n->beat == 1 && n->frame == s->first_frame && !strcmp(n->time, s->first_time) && !strcmp(n->section, s->name)
             && fabs(n->at - s->first_frame / 60.0) <= 0.0006;
    if (!right) printf("%s: bar %d beat %d %s frame %d at %.4f\n", s->name, n->bar, n->beat, n->time, n->frame, n->at);
    return right;
}

/* F7 to the end and Shift+F7 back to the beginning, and one further each way. */
static void through_all(const wchar_t *data, const char *name, const char *before, const char *song)
{
    char script[8192];
    strcpy_s(script, sizeof script, before);
    for (int i = 0; i < SECTIONS + 1; i++) strcat_s(script, sizeof script, "0 key F7\n0 write\n");
    strcat_s(script, sizeof script, "0 press Shift\n");
    for (int i = 0; i < SECTIONS; i++) strcat_s(script, sizeof script, "0 key F7\n0 write\n");
    show(name, data, script);
    for (int i = 0; i < SECTIONS; i++) {
        struct now there = now_written(i), back = now_written(SECTIONS + max(0, SECTIONS - 1 - i));
        check(begins(&there, &SPEC[i]) && !strcmp(there.song, song), "F7 goes through the sections one by one, each to its first whole frame");
        check(begins(&back, &SPEC[i]) && !strcmp(back.song, song), "Shift+F7 goes back through them, to the same frames");
    }
    struct now last = now_written(SECTIONS), first = now_written(2 * SECTIONS);
    check(begins(&last, &SPEC[SECTIONS - 1]) && begins(&first, &SPEC[0]), "after the last and before the first it stays there");
}

static void as_in_spec(const wchar_t *data)
{
    static char script[8192];
    strcpy_s(script, sizeof script, "0 size 64 200\n0 key F6\n");
    for (int i = 0; i < SECTIONS; i++) {
        char lines[64];
        sprintf_s(lines, sizeof lines, "%.6f write\n%.6f write\n", SPEC[i].first_frame / 60.0, SPEC[i].last_frame / 60.0);
        strcat_s(script, sizeof script, lines);
    }
    strcat_s(script, sizeof script, "191 write\n");
    show("timeline-frames", data, script);
    for (int i = 0; i < SECTIONS; i++) {
        const struct in_spec *s = &SPEC[i];
        struct now first = now_written(2 * i), last = now_written(2 * i + 1);
        int right = first.bar == s->first && first.beat == 1 && first.frame == s->first_frame && !strcmp(first.time, s->first_time) && !strcmp(first.section, s->name)
                 && last.bar == s->last && last.beat == 4 && last.frame == s->last_frame && !strcmp(last.time, s->last_time) && !strcmp(last.section, s->name);
        check(right, "section, bar, beat, time and frame are right at a section's first and last frame");
        if (!right) printf("%s: bar %d beat %d %s frame %d; bar %d beat %d %s frame %d\n", s->name, first.bar, first.beat, first.time, first.frame,
                           last.bar, last.beat, last.time, last.frame);
    }
    struct now over = now_written(2 * SECTIONS);
    check(!strcmp(over.section, "none") && over.bar == 0 && !strcmp(over.song, "still"), "after the last bar there is no section and no bar");

    show("timeline-spec", data, "0 sections\n0 write\n");
    check(strstr(shown, "\ntitle ReDreaming Angel\n") != NULL, "the window's title is ReDreaming Angel");
    struct drawn drawn[SECTIONS + 1];
    check(sections_written(0, drawn, SECTIONS + 1) == SECTIONS, "there are the spec's 17 sections");
    check(!strcmp(now_written(0).section, "none"), "before bar 1 there is no section");
    for (int i = 0; i < SECTIONS; i++) {
        const struct in_spec *s = &SPEC[i];
        const struct drawn *d = &drawn[i];
        check(d->first == s->first && d->last == s->last && fabs(d->from - s->from) <= 0.0051, "a section stands at the spec's bars and time");
        check(!strcmp(d->name, s->name) && !strcmp(d->accepted, s->accepted), "it has the spec's name and what is accepted of it");
    }
    through_all(data, "timeline-paused", "", "paused");
    through_all(data, "timeline-playing", "0 key F6\n", "plays");
}

/* In the made-up dance bar 1 begins at 0.5 s, bar 2 at 2.5 s, and all ends 0.35 s after 4.5 s. */
static const double WHOLE = 4.85;
static double moment_at(int x, int width) { return (x - 16) * WHOLE / (width - 32); }

static void keys(const wchar_t *data)
{
    show("timeline-keys", data, "0 key F6\n1 key F7\n1 write\n1.5 write\n1.5 key Space\n1.5 press Shift\n1.5 key F7\n1.5 write\n1.5 picture back\n2 write\n"
                                "2 release Shift\n2 key F7\n2 write\n2 key F7\n2 write\n2 key Space\n2.5 write\n5 write\n5 press Shift\n5 key F7\n5 write\n"
                                "5 key F6\n6 key F7\n6 write\n");
    struct now next = now_written(0), on = now_written(1), back = now_written(2), waits = now_written(3), again = now_written(4),
               last = now_written(5), goes_on = now_written(6), over = now_written(7), from_end = now_written(8), first = now_written(9);
    check(dances_at(&next, 2.5) && !strcmp(next.song, "plays"), "F7 takes dance and song to the next section");
    check(dances_at(&on, 3), "both play on from there");
    check(dances_at(&back, 0.5) && !strcmp(back.song, "paused"), "Shift+F7 takes both to the section before, also while paused");
    check(dances_at(&waits, 0.5), "paused, they wait there");
    check(dances_at(&again, 2.5) && dances_at(&last, 2.5), "after the last section there is no next");
    check(dances_at(&goes_on, 3) && !strcmp(goes_on.song, "plays"), "Space goes on from there");
    check(!strcmp(over.song, "still"), "the dance still ends by itself");
    check(dances_at(&from_end, 2.5) && !strcmp(from_end.song, "paused"), "from the end, Shift+F7 goes to the last section");
    check(dances_at(&first, 0.5) && !strcmp(first.song, "plays"), "and within the first to its beginning");
}

static void mouse(const wchar_t *data)
{
    /* At 1280 by 720 the timeline begins at 626. */
    show("timeline-mouse", data, "0 write\n0 mouse down 400 690\n0 mouse up 400 690\n0 write\n0.5 write\n"
                                 "0.5 key Space\n0.5 mouse down 700 690\n0.5 write\n0.75 write\n0.75 mouse to 900 300\n0.75 write\n0.75 mouse up 900 300\n1 write\n"
                                 "1 key Space\n1 mouse down 300 680\n1 mouse to -500 680\n1 write\n1 mouse to 5000 680\n1 write\n1 mouse to 640 680\n1 mouse up 640 680\n1.5 write\n"
                                 "1.5 mouse down 640 640\n1.5 mouse to 900 640\n1.5 mouse up 900 640\n1.5 write\n"
                                 "1.5 mouse down 640 300\n1.5 mouse to 740 690\n1.5 write\n1.5 mouse up 740 690\n");
    struct now shows = now_written(1), waits = now_written(2), pressed = now_written(3), held = now_written(4), dragged = now_written(5),
               let_go = now_written(6), far_left = now_written(7), far_right = now_written(8), paused = now_written(9), writing = now_written(10), stage = now_written(11);
    check(dances_at(&shows, moment_at(400, 1280)) && dances_at(&waits, moment_at(400, 1280)) && !strcmp(waits.song, "paused"), "before F6 a click shows its moment, and waits there");
    check(dances_at(&pressed, moment_at(700, 1280)), "while they play, a click takes both to its moment");
    check(dances_at(&held, moment_at(700, 1280)), "they wait while the button is held");
    check(dances_at(&dragged, moment_at(900, 1280)), "dragging takes both along, also above the timeline");
    check(dances_at(&let_go, moment_at(900, 1280) + 0.25) && !strcmp(let_go.song, "plays"), "let go, they play on from there");
    check(near_to(far_left.at, 0) && far_right.at > 4.8 && far_right.at < WHOLE, "beyond the ends it stays within the dance");
    check(dances_at(&paused, moment_at(640, 1280)) && !strcmp(paused.song, "paused"), "paused, a drag leaves it paused");
    check(near_to(writing.at, paused.at) && near_to(stage.at, paused.at), "a drag from the written line or the stage does not move the song");
    struct seen_camera at_first = camera_written(0), after = camera_written(10), turned = camera_written(11);
    check(!memcmp(&at_first, &after, sizeof after), "no drag that begins on the timeline turns the camera");
    check(fabs(turned.eye[1] - after.eye[1]) > 0.1, "one that begins on the stage does, also when it comes to the timeline");

    show("timeline-both", data, "0 key F6\n1 mouse down 700 690\n1 key Space\n1 mouse up 700 690\n1.5 write\n1.5 mouse down 700 690\n1.5 key Space\n2 write\n2 mouse up 700 690\n2.5 write\n"
                                "2.5 mouse down 700 690\n2.5 key F6\n2.5 mouse to 720 690\n2.5 mouse up 720 690\n3 write\n");
    struct now stopped = now_written(0), on = now_written(1), plays = now_written(2), anew = now_written(3);
    check(!strcmp(stopped.song, "paused") && dances_at(&stopped, moment_at(700, 1280)), "Space during a drag stops both");
    check(dances_at(&on, moment_at(700, 1280)) && dances_at(&plays, moment_at(700, 1280) + 0.5), "or has them go on once the button is let go");
    check(near_to(anew.at, 0.5), "F6 during a drag begins anew, and ends the drag");

    show("timeline-card", data, "0 card none\n0 key F6\n0.5 key F7\n1 write\n");
    struct now by_timer = now_written(0);
    check(dances_at(&by_timer, 3), "without a sound card too, F7 takes the dance along");
}

/* The marker is the only strong orange that reaches from the numbers down to the signs. */
static int marker_at(const struct picture *p, int x)
{
    for (int y = p->height - TIMELINE + NAMES_FROM; y < p->height - TIMELINE + SIGNS_TO; y++) {
        const unsigned char *at = pixel(p, x, y);
        if (at[2] < 240 || at[1] > 130 || at[0] > 70) return 0;
    }
    return 1;
}

/* How much of the sign's inside is filled, in grey, over a share of its width. */
static double filled(const struct picture *p, const struct drawn *d, double from, double to)
{
    int top = p->height - TIMELINE + SIGNS_FROM + 2, bottom = p->height - TIMELINE + SIGNS_TO - 2, count = 0, all = 0;
    double empty = grey(p, 4, top);    /* the panel, left of the first section */
    for (int y = top; y < bottom; y++)
        for (int x = d->left + 2 + (int)((d->right - d->left - 4) * from); x < d->left + 2 + (int)((d->right - d->left - 4) * to); x++, all++)
            count += grey(p, x, y) > empty + 60;
    return all ? (double)count / all : -1;
}

static int bright_in(const struct picture *p, int left, int top, int right, int bottom, double above)
{
    int count = 0;
    for (int y = top; y < bottom; y++) for (int x = left; x < right; x++) count += grey(p, x, y) > above;
    return count;
}

static void looks(const wchar_t *data)
{
    static const struct { int width, height; } SIZES[] = { { 1280, 720 }, { 360, 640 }, { 1000, 603 }, { 2560, 700 }, { 3840, 1000 } };
    char script[1024];
    for (int i = 0; i < _countof(SIZES); i++) {
        sprintf_s(script, sizeof script, "0 size %d %d\n0 key F7\n0 key F7\n0 key F7\n0 key F7\n0 key F7\n0 key F7\n0 sections\n0 write\n0 picture without\n"
                  "0 mouse to %d %d\n0 write\n0 picture over\n", SIZES[i].width, SIZES[i].height,
                  (int)(16 + (SIZES[i].width - 32) * 28.0 / 190.95), SIZES[i].height - TIMELINE + ON_NAMES);
        char name[32];
        sprintf_s(name, sizeof name, "timeline-size-%d", i);
        show(name, data, script);
        struct picture p = open_picture("without"), over = open_picture("over");
        struct drawn d[SECTIONS];
        check(sections_written(0, d, SECTIONS) == SECTIONS, "in each size there are all sections");
        int top = p.height - TIMELINE, in_order = d[0].left >= 16 && d[SECTIONS - 1].right <= p.width - 16, parted = 1, to_length = 1;
        double by_bar = (d[SECTIONS - 1].right - d[0].left) / 124.0;
        for (int s = 0; s < SECTIONS; s++) {
            in_order = in_order && d[s].left < d[s].right && (!s || d[s].left >= d[s - 1].right);
            to_length = to_length && fabs(d[s].right - d[s].left - by_bar * (d[s].last - d[s].first + 1)) <= 2.5;
            if (s && s != 5) parted = parted && bright_in(&p, d[s].left - 1, top + NAMES_FROM, d[s].left, top + NAMES_TO, 40) == 0;
        }
        check(in_order, "the sections fit into the window, one after another");
        check(to_length, "each is as long as its bars");
        check(parted, "and no name reaches over its section's edge");
        check(marker_at(&p, now_written(0).marker) && abs(now_written(0).marker - d[5].left) <= 1, "the marker is at the current moment");
        check(grey(&p, (d[5].left + 3 * d[5].right) / 4, top + NAMES_FROM + 3) > 200 && grey(&p, (d[4].left + d[4].right) / 2, top + NAMES_FROM + 3) < 80
              && grey(&p, (d[6].left + d[6].right) / 2, top + NAMES_FROM + 3) < 80, "the current section is lit, and no other");
        check(bright_in(&p, 0, top + 7, p.width, top + 28, 180) > 100 && bright_in(&p, d[0].left, top + 28, d[0].right, top + 42, 120) > 3, "the moment and bar numbers are written");
        check(!strcmp(now_written(1).under, "Verse 1, second half"), "the mouse is over a section");
        if (p.width < 2560) check(strcmp(d[2].shortened, d[2].name) && (strstr(d[2].shortened, "\xE2\x80\xA6") || !d[2].shortened[0]), "a name that does not fit is shortened");
        else check(!strcmp(d[2].shortened, d[2].name), "a name that fits is whole");
        check(bright_in(&over, 0, top - 60, p.width, top - 4, 200) > bright_in(&p, 0, top - 60, p.width, top - 4, 200) + 200,
              "with the mouse over it, it is shown whole above the timeline");
    }

    show("timeline-far", data, "0 size 3840 2160\n0 sections\n0 picture far\n");
    check(strstr(shown, "timeline from 1972\n") != NULL, "in a very large window it is twice as high");
}

/* Two dancers of other names on other marks, in 3/4 time, without other outfits, and one section of each state. */
static const char OTHER[] =
    "# another dance\n\nname Frühling\nsong 1_source/song.wav\nvideo 1_source/rehearsal.mp4\ntempo 180\nbeats 3\nfirst-bar 0.25\n# its dance\nbegins 0.75\n"
    "section 1-1 open Begin\nsection 2-2 okayish Middle, the longest name of all\nsection 3-3 accepted More\nsection 4-4 way-out-open End\n"
    "dancer Ada\nmark 0.5 0.25\n" HER_FILE_LINES("Lindverne") "dancer Bea of the North\nmark -2 1\n" HER_FILE_LINES("Dracaene");

static void another_dance(void)
{
    const wchar_t *data = made_up_data("timeline-other");
    write_character(data, LINDVERNE, 1, NO_FAULT);
    write_character(data, DRACAENE, 1, NO_FAULT);
    write_file(data, L"waltz.txt", OTHER, sizeof OTHER - 1);
    dance_file = L"build\\tests\\timeline-other-data\\waltz.txt";
    show("timeline-other", data, "0 sections\n0 picture signs\n0 key F6\n1.75 write\n1.75 key F7\n1.75 write\n");
    dance_file = NULL;
    check(strstr(shown, "\ntitle Frühling\n") != NULL, "the window's title is the dance's name");
    check(!strstr(shown, "missing ") && !strstr(shown, "damaged ") && !strstr(shown, "Eldreda"), "another dance needs its own files only");
    /* A bar of three beats lasts 1 s. At 1.75 s both are 1 s into their clip. */
    double ada[3] = { 0 }, bea[3] = { 0 };
    const char *of_ada = strstr(shown, "\nAda dances hips "), *of_bea = strstr(shown, "\nBea of the North dances hips ");
    if (of_ada) sscanf(of_ada, "\nAda dances hips %lf %lf %lf", &ada[0], &ada[1], &ada[2]);
    if (of_bea) sscanf(of_bea, "\nBea of the North dances hips %lf %lf %lf", &bea[0], &bea[1], &bea[2]);
    check(of_ada && near_to(ada[0], 0.5) && near_to(ada[2], 0.25 - 0.5 + 0.25), "its first dancer dances on her own mark");
    check(of_bea && near_to(bea[0], -2 + 2.5 - 0.75) && near_to(bea[2], 1), "and so does its second");
    struct now middle = now_written(0), next = now_written(1);
    check(middle.bar == 2 && middle.beat == 2 && middle.frame == 105 && !strcmp(middle.section, "Middle, the longest name of all"), "its bars and beats go by its own tempo");
    check(next.bar == 3 && next.beat == 1 && near_to(next.at, 2.25) && !strcmp(next.section, "More"), "F7 goes by its own sections");

    struct drawn d[5];
    check(sections_written(0, d, 5) == 4 && near_to(d[3].from, 3.25), "it has its own sections");
    struct picture p = open_picture("signs");
    double striped = filled(&p, &d[1], 0, 1);
    check(filled(&p, &d[0], 0, 1) == 0, "without color, open is empty");
    check(striped > 0.35 && striped < 0.65, "okayish is striped");
    check(filled(&p, &d[2], 0, 1) == 1, "accepted is full");
    check(filled(&p, &d[3], 0, 0.7) == 1 && filled(&p, &d[3], 0.8, 1) == 0, "and an open way out is empty behind the full clip");
}

static void refused(const char *text, const char *says)
{
    write_file(L"build\\tests\\timeline-other-data", L"wrong.txt", text, strlen(text));
    dance_file = L"build\\tests\\timeline-other-data\\wrong.txt";
    int code = run_viewer("timeline-wrong", L"build\\tests\\timeline-other-data", "0 write\n");
    dance_file = NULL;
    int right = code != 0 && strstr(shown, "stopped: ") && strstr(shown, "wrong.txt") && strstr(shown, says);
    check(right, says);
    if (!right) printf("ended with %d and wrote:\n%s\n", code, shown);
}

/* The other dance with one of its pieces put in another's place. */
static void refused_with(const char *piece, const char *instead, const char *says)
{
    static char text[2048];
    const char *at = strstr(OTHER, piece);
    if (!at) { check(0, piece); return; }
    sprintf_s(text, sizeof text, "%.*s%s%s", (int)(at - OTHER), OTHER, instead, at + strlen(piece));
    refused(text, says);
}

static void damaged(void)
{
    refused("", "a line \"name\" is missing.");
    refused_with("tempo 180\n", "", "a line \"tempo\" is missing.");
    refused_with("tempo 180", "tempo fast", "line 6: tempo needs the beats a minute, from 20 to 400.");
    refused_with("tempo 180", "tempo", "line 6: nothing stands after \"tempo\".");
    refused_with("beats 3", "beats 2.5", "line 7: beats needs a whole number.");
    refused_with("# its dance", "clip _Alone", "line 9: there is no word \"clip\".");
    refused_with("begins 0.75", "name Frühling", "line 10: \"name\" stands here a second time.");
    refused_with("begins 0.75", "begins -1", "line 10: begins needs the seconds at which the dance begins, from 0 to 600.");
    refused_with("section 3-3", "section 4-4", "line 13: this section has to begin at bar 3, as sections leave no gap.");
    refused_with("section 3-3", "section 3-2", "line 13: this section ends before it begins.");
    refused_with("accepted More", "fine More", "line 13: what is accepted has to be open, okayish, accepted or way-out-open.");
    refused_with("open Begin", "open", "line 11: section needs its bars, what is accepted, and its name");
    refused_with("begins 0.75", "crowd-jumps 4", "line 10: crowd-jumps needs its first and its last bar, as in: crowd-jumps 29-64");
    refused_with("begins 0.75", "crowd-jumps 4-3", "line 10: crowd-jumps needs its first and its last bar, as in: crowd-jumps 29-64");
    refused_with("mark -2 1", "mark -2", "line 20: mark needs two numbers of metres, none beyond 100.");
    refused_with("mark -2 1\n", "", "Bea of the North has no line \"mark\".");
    refused_with("dancer Ada\n", "", "line 15: a line \"dancer\" with a name has to come before this one.");

    refused_with("mark -2 1", "outfit a\noutfit b", "line 21: this dancer has an outfit already.");
    refused_with("mark -2 1", "further-outfit a\nfurther-outfit b", "line 21: this dancer has a further outfit already.");
    refused_with("mark -2 1", "dance a\ndance b", "line 21: this dancer has a dance already.");
    refused_with("mark -2 1", "mark -2 1\noutfit a", "Bea of the North has no line \"outfit-dance\".");
    refused_with("mark -2 1", "mark -2 1\noutfit-dance a", "Bea of the North has no line \"outfit\".");
    refused_with("mark -2 1", "clips a\nclips b", "line 21: this dancer has clips already.");
    refused_with("mark -2 1", "takes-off a\ntakes-off b", "line 21: this dancer takes something off already.");
    refused_with("mark -2 1", "outfit-clips a\noutfit-clips b", "line 21: this dancer has clips for her outfit already.");
    refused_with("mark -2 1", "mark -2 1\noutfit-clips a", "Bea of the North has no line \"clips\".");
    refused_with("dance 6_characters_and_dance/Dracaene.dance\n", "", "Bea of the North has no line \"dance\".");
    refused_with("file 6_characters_and_dance/Dracaene.character\n", "", "Bea of the North has no line \"file\".");

    dance_file = L"build\\tests\\timeline-other-data\\nowhere.txt";
    check(run_viewer("timeline-wrong", L"build\\tests\\timeline-other-data", "0 write\n") != 0 && strstr(shown, "The dance's text file: it cannot be opened.")
          && strstr(shown, "nowhere.txt"), "a dance file that is not there is named");
    dance_file = NULL;
}

/* So many of the same letter. */
static const char *letters(int count)
{
    static char many[2048];
    memset(many, 'a', (size_t)count);
    many[count] = 0;
    return many;
}

static void refused_if_long(const char *piece, const char *before, int count, const char *after, const char *says)
{
    char instead[1024];
    sprintf_s(instead, sizeof instead, "%s%s%s", before, letters(count), after);
    refused_with(piece, instead, says);
}

/* Whatever is too long is named with its line, and what just fits is taken. */
static void too_long(void)
{
    static const char NAME[] = "this is too long; 63 letters are the most.";
    char says[128];
    const struct { const char *piece, *before; int line; } names[] = {
        { "name Frühling", "name ", 3 }, { "open Begin", "open ", 11 }, { "dancer Ada", "dancer ", 15 },
    };
    for (int i = 0; i < _countof(names); i++) {
        sprintf_s(says, sizeof says, "line %d: %s", names[i].line, NAME);
        refused_if_long(names[i].piece, names[i].before, 64, "", says);
        refused_if_long(names[i].piece, names[i].before, 400, "", says);
    }
    refused_if_long("song 1_source/song.wav", "song ", 128, "", "line 4: the name of this file is too long.");
    refused_if_long("file 6_characters_and_dance/Dracaene.character", "outfit ", 400, "", "line 21: the name of this file is too long.");
    refused_if_long("tempo 180", "", 400, " 180", "line 6: there is no word \"aaaa");
    refused_if_long("section 2-2 okayish", "section 2-2 ", 400, "", "line 12: ");
    refused_if_long("tempo 180", "tempo ", 600, "", "line 6: this line is too long.");

    /* 63 letters everywhere, and as many dancers and files as may be, all with the longest name and none of them there. */
    static char text[8192];
    sprintf_s(text, sizeof text, "name %s\ntempo 180\nbeats 3\nfirst-bar 0.25\nbegins 0.75\n", letters(63));
    size_t used = strlen(text);
    used += sprintf_s(text + used, sizeof text - used, "section 1-1000 way-out-open ");
    used += sprintf_s(text + used, sizeof text - used, "%s\ndancer ", letters(63));
    used += sprintf_s(text + used, sizeof text - used, "%s\nmark 0 0\nfile ", letters(63));
    used += sprintf_s(text + used, sizeof text - used, "%s\nsong ", letters(127));
    used += sprintf_s(text + used, sizeof text - used, "%s\nvideo ", letters(127));
    used += sprintf_s(text + used, sizeof text - used, "%s\n", letters(127));
    static const char *const HERS[] = { "file", "dance", "outfit", "outfit-dance", "further-outfit" };
    for (int i = 0; i < 8; i++) {
        if (i) used += sprintf_s(text + used, sizeof text - used, "dancer %s\nmark 0 0\n", letters(63));
        for (int k = i ? 0 : 1; k < _countof(HERS); k++) used += sprintf_s(text + used, sizeof text - used, "%s %s\n", HERS[k], letters(127));
    }
    write_file(L"build\\tests\\timeline-other-data", L"wrong.txt", text, used);
    dance_file = L"build\\tests\\timeline-other-data\\wrong.txt";
    show("timeline-longest", L"build\\tests\\timeline-other-data", "0 key F7\n0 mouse to 640 690\n0 write\n0 sections\n0 picture longest\n");
    int count = 0;
    for (const char *at = shown; (at = strstr(at, "missing aaa")) != NULL; at++) count++;
    check(count == 2 + 5 * 8 && !strcmp(now_written(0).section, letters(63)), "the longest names are all taken");

    wchar_t far_away[1500];
    swprintf_s(far_away, _countof(far_away), L"build\\tests\\timeline-other-data\\%hs.txt", letters(1200));
    dance_file = far_away;
    check(run_viewer("timeline-wrong", L"build\\tests\\timeline-other-data", "0 write\n") != 0 && strstr(shown, "The dance's text file: it cannot be opened."),
          "a path that is too long is told");
    dance_file = NULL;
}

static void found_from_everywhere(const wchar_t *data)
{
    static const wchar_t *const FOLDERS[] = { L"build", L"C:\\" };
    for (int i = 0; i < _countof(FOLDERS); i++) {
        started_in = FOLDERS[i];
        show("timeline-from", data, "0 sections\n");
        started_in = NULL;
        check(strstr(shown, "Verse 1, second half") != NULL, "ReDreaming Angel is found from wherever the program is started");
    }
}

int main(void)
{
    const wchar_t *folder = data_without_dance();
    wchar_t own[MAX_PATH], made_up[MAX_PATH];
    wcscpy_s(own, MAX_PATH, folder);
    wcscpy_s(made_up, MAX_PATH, made_up_data("timeline"));
    as_in_spec(own);
    looks(own);
    found_from_everywhere(own);
    keys(made_up);
    mouse(made_up);
    another_dance();
    damaged();
    too_long();
    return finish();
}
