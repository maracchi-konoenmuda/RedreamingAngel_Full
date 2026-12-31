/* run_carry.h: carries the made-up section over, and reads what came out.
 * In:     build/tools/carry.exe, options, and lines that a test adds to the dance's text
 * Out:    what it said; the files that came out; where every bone of a dancer is in any frame, in either outfit or in the movement as it is stored */
#pragma once
#include "made_up_dancing.h"

static int passed, failed;
static char said[1 << 16];
static void check(int right, const char *what)
{
    if (right) passed++;
    else { failed++; printf("FAILED: %s; it said:\n%s\n", what, said); }
}

/* ---- The dance's text, and the command ---- */

static const char *more_text = "";                           /* lines on top of it */
static const char *of_her[THREE] = { "", "", "" };           /* lines below a dancer's name */
static const char *studio_floor = STUDIO_LARGER " 0 5.5";    /* the camera stands 5 m from their middle */
static const char *dance_begins = SONG_BEGINS;               /* s of the song */
static const char *tempo = "120";                            /* beats a minute */
static const char *reading_frames = "260-600";               /* that the earlier reading is used for */
static const char *left_out = "";                            /* a word whose line is not there */

/* What the text says of a move. Carrying over changes nothing of it. */
#define MOVES_TEXT "move       290-345 hips Step to the side\ntells      light, on the beat\nmoving-hold 360\nmove 400-460 feet Step back\nlike Step to the side\n"

static void write_text(void)
{
    static char text[288 << 10];                             /* letters: a test may ask for as many changes as a text can hold */
    static const char *const MARKS[THREE] = { "1 -0.85", "-1 -0.85", "0 0" };
    int at = sprintf_s(text, sizeof text,
                       "# What is said here stays as it is.\nname Made up\nsong 1_source/song.wav\nvideo 1_source/rehearsal.mp4\ntempo %s\nbeats 4\nfirst-bar 0.5\nbegins %s\n"
                       "section 1-2 open One\nsection 3-4 okayish Two\nsection 5-6 open Three\nstudio camera.json\nreading %s " READING_BEGINS " reading outlines.npz\n"
                       "stored-on stored.character\nmovement   movement\nstretches stretches.txt\nstudio-floor %s\n" MOVES_TEXT "%s", tempo, dance_begins, reading_frames, studio_floor, more_text);
    for (int who = 0; who < THREE; who++) {
        const char *name = MADE_UP[who].name, *in = "6_characters_and_dance/";
        at += sprintf_s(text + at, sizeof text - at, "dancer %s\nmark %s\noutline %d\nfile %s%s.character\ndance %s%s.dance\noutfit %s%s.Moonlit.outfit\noutfit-dance %s%s.Moonlit.dance\n%s",
                        name, MARKS[who], who + 1, in, name, in, name, in, name, in, name, of_her[who]);
    }
    if (*left_out) { char *line = strstr(text, left_out); line[0] = '#'; }
    write_file(HERE, L"dance.txt", text, strlen(text));
}

#ifndef PROGRAM
#define PROGRAM "carry"
#endif
/* What it ended with; into names a folder in out\, which is made anew. dance: the text it goes by. */
static int run_on(const char *dance, const char *before, const char *options, const char *into)
{
    char command[1024];
    sprintf_s(command, sizeof command, "\"for %%d in (%s %s.part) do @if exist " HERE_NARROW "\\out\\%%d rd /s /q " HERE_NARROW "\\out\\%%d\"", into, into);
    system(command);
    sprintf_s(command, sizeof command, "\"%sbuild\\tools\\" PROGRAM ".exe --data " HERE_NARROW " --dance " HERE_NARROW "\\%s --into " HERE_NARROW "\\out\\%s %s >" HERE_NARROW "\\said.txt 2>&1\"", before, dance, into, options);
    int code = system(command);
    FILE *file = fopen(HERE_NARROW "\\said.txt", "rb");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    return code;
}
static int carry_with(const char *before, const char *options, const char *into) { return run_on("dance.txt", before, options, into); }
static int carry(const char *into) { write_text(); return carry_with("", "Two", into); }

/* ---- What came out ---- */

struct bytes { uint8_t *at; size_t size; };
static struct bytes read_bytes(const char *folder, const char *name)
{
    char path[MAX_PATH];
    struct bytes b = { 0 };
    sprintf_s(path, sizeof path, HERE_NARROW "\\%s\\%s", folder, name);
    FILE *file = fopen(path, "rb");
    if (!file) return b;
    fseek(file, 0, SEEK_END);
    b.size = (size_t)ftell(file);
    rewind(file);
    b.at = malloc(b.size + 1);
    if (!b.at || fread(b.at, 1, b.size, file) != b.size) { printf("cannot read %s\n", path); exit(1); }
    b.at[b.size] = 0;
    fclose(file);
    return b;
}
static int same_bytes(struct bytes a, struct bytes b) { return a.at && b.at && a.size == b.size && !memcmp(a.at, b.at, a.size); }

struct result { struct bytes movements[THREE], dances[THREE][2]; };
static struct result read_result(const char *movements, const char *dances)
{
    struct result r;
    for (int who = 0; who < THREE; who++) {
        char name[64];
        sprintf_s(name, sizeof name, "%s.motion", MADE_UP[who].name);
        r.movements[who] = read_bytes(movements, name);
        sprintf_s(name, sizeof name, "%s.dance", MADE_UP[who].name);
        r.dances[who][0] = read_bytes(dances, name);
        sprintf_s(name, sizeof name, "%s.Moonlit.dance", MADE_UP[who].name);
        r.dances[who][1] = read_bytes(dances, name);
    }
    return r;
}
static void free_result(struct result *r)
{
    for (int who = 0; who < THREE; who++) { free(r->movements[who].at); free(r->dances[who][0].at); free(r->dances[who][1].at); }
}
static struct result carried(const char *into)
{
    char folder[64];
    sprintf_s(folder, sizeof folder, "out\\%s", into);
    return read_result(folder, folder);
}

/* A track's numbers in a frame; NULL if the dance has none for it. moves: 0 where a bone is, 1 how it is turned, 3 a shape. */
static const float *track_at(const struct bytes *dance, uint32_t moves, uint32_t target, int f)
{
    static const int NUMBERS[] = { 3, 4, 3, 1 };
    if (!dance->at) return NULL;
    uint32_t tracks, head[3];
    memcpy(&tracks, dance->at + AT_TRACKS, sizeof tracks);
    const uint8_t *at = dance->at + AT_MOVES;
    for (uint32_t i = 0; i < tracks; i++) {
        memcpy(head, at, sizeof head);
        at += sizeof head;
        if (head[0] == moves && head[1] == target) return (const float *)at + (size_t)(head[2] == 1 ? 0 : f) * NUMBERS[moves];
        at += (size_t)head[2] * NUMBERS[head[0]] * sizeof(float);
    }
    return NULL;
}
static const float *movement_at(const struct bytes *movement, int bone, int f) { return (const float *)(movement->at + 24 + (size_t)(bone - ALL) * (64 + FRAMES * 28) + 64) + (size_t)f * 7; }

/* Where all bones are, seen from her mark, and how they are turned in the room and against what they hang on. */
struct posed { struct place at[MOONLIT_BONES]; struct turn round[MOONLIT_BONES], own[MOONLIT_BONES]; double larger; int moonlit; };
enum { STORED = 2 };                                         /* instead of an outfit: the movement as it is stored */
static struct posed pose(const struct result *r, int who, int outfit, int f)
{
    struct posed p = { .larger = outfit == STORED ? 1 : LARGER[who], .moonlit = outfit == 1 };
    for (int b = 0; b < MOONLIT_BONES; b++) {
        struct place place = by(built[b].place, p.larger);
        struct turn turn = built[b].turn;
        const float *to = NULL, *round = NULL;
        if (outfit == STORED && b >= ALL && b < BONES) { to = movement_at(&r->movements[who], b, f); round = to + 3; }
        else if (outfit != STORED) {
            if (outfit) { to = track_at(&r->dances[who][1], 0, b, f); round = track_at(&r->dances[who][1], 1, b, f); }
            if (b < BONES && !to) to = track_at(&r->dances[who][0], 0, b, f);
            if (b < BONES && !round) round = track_at(&r->dances[who][0], 1, b, f);
        }
        if (to) place = (struct place){ to[0], to[1], to[2] };
        if (round) turn = (struct turn){ round[0], round[1], round[2], round[3] };
        int on = built[b].parent;
        p.own[b] = turn;
        p.at[b] = on < 0 ? place : sum(p.at[on], turned_by(p.round[on], place));
        p.round[b] = on < 0 ? turn : then(p.round[on], turn);
    }
    return p;
}

static struct place bone_at(const struct result *r, int who, int outfit, int f, int bone) { struct posed p = pose(r, who, outfit, f); return p.at[bone]; }

/* Where a spot is that hangs on a bone; spot: in the room as she is built, but for how large she is. */
static struct place hangs(const struct posed *p, int bone, struct place spot)
{
    return sum(p->at[bone], turned_by(p->round[bone], by(turned_by(undone(built[bone].round), off(spot, built[bone].at)), p->larger)));
}
static double lowest_of_sole(const struct posed *p, int right)
{
    double least = 1;
    for (int part = 2 * right; part < 2 * right + 2; part++) for (int i = 0; i < PARTS[part].count; i++) least = min(least, hangs(p, PARTS[part].bone, point_of(&PARTS[part], i, p->moonlit)).y);
    return least;
}
/* The middle of her palm: three quarters of the way to the knuckles, under the skin of the hand. */
static struct place palm(const struct posed *p, int right)
{
    int hand = HAND + right * RIGHT;
    return sum(p->at[hand], sum(by(off(p->at[FINGER + right * RIGHT], p->at[hand]), 0.75), turned_by(p->round[hand], (struct place){ 0, 0.018, 0 })));
}
/* By how many degrees a bone is turned otherwise in the room than one that stood as built and was turned so. */
static double turned_off(const struct posed *p, int bone, struct turn turned)
{
    struct turn is = then(p->round[bone], undone(then(turned, built[bone].round)));
    return 2 * atan2(sqrt(is.x * is.x + is.y * is.y + is.z * is.z), fabs(is.w)) * 180 / 3.14159265358979;
}
static double elbow_bends(const struct posed *p, int right)    /* degrees; about its hinge, z */
{
    struct turn t = p->own[FOREARM + right * RIGHT];
    return 2 * atan2(t.w < 0 ? -t.z : t.z, fabs(t.w)) * 180 / 3.14159265358979;
}

/* ---- What goes in ---- */

static const char STRETCHES[] = "dances 0 220 one\ngame 5 10 other\ndances 220 500 two\n";
static void make_all(void)
{
    static const wchar_t *const FOLDERS[] = { L"", L"\\6_characters_and_dance", L"\\movement", L"\\on-one-leg", L"\\reading", L"\\7_read_again", L"\\7_read_again\\Two", L"\\out" };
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
}

enum { FIRST = 240, LAST = 479 };                            /* the section, in frames of the dance */
static double section_seconds(int f) { return atof(SONG_BEGINS) + f / 60.0 - SECTION_BEGINS; }
static int frame_at(double seconds) { return (int)floor((seconds + SECTION_BEGINS - atof(SONG_BEGINS)) * 60 + 0.5); }
