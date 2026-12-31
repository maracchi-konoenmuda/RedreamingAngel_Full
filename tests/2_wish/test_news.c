/* test_news.c: at each wish wish.exe says what is new of how she moves and holds herself, against the dancer in the video, and against how it was when it was opened.
 * In:     build/tools/wish.exe; three made-up dancers, and a reading of the video of one of them
 * Out:    ends with 0 if all is as it has to be */
#define OWN_FOLDER "news"
#define PROGRAM "change"
#include "../2_change/made_up_moves.h"
#include "open_wish.h"
#include "made_up_video.h"

/* So quick to and fro that no dancer does it. */
#define FLICK "change 372-384 Eldreda left-arm place up 0.16 comes 6 goes 6"
#define LOOKS_AWAY "change 330-420 Eldreda head turn 40 comes 16 goes 14"    /* to the audience's left */
#define NODS "change 330-420 Eldreda head turn 40 left comes 16 goes 14"    /* about that axis */
#define HER_WAY "change 330-400 Eldreda hips place right 0.03 comes 20 goes 20\n"

static bool says_of(const char *word, const char *whom, const char *more)    /* in one line of what was said */
{
    for (const char *at = said; (at = strstr(at, word)) != NULL; at++) {
        const char *ends = strchr(at, '\n'), *who = strstr(at, whom), *it = strstr(at, more);
        if (who && it && (!ends || (who < ends && it < ends))) return true;
    }
    return false;
}

static void what_is_new(void)
{
    dance_in_video(HER_WAY);
    put_text(HER_WAY, "work.txt");
    check(open_it(""), "it opens");
    check(wish("") == 0 && strstr(said, "0 new, 0 gone") != NULL, "nothing is new when nothing was changed");
    check(wish("--line \"" FLICK "\"") == 0 && says_of("NEW: ", "Eldreda's left wrist", "moved by line"), "a hand that goes to and fro where the dancer's does not is told at once, with the line");
    check(!strstr(said, "0 new") && strstr(said, "Dracaene") == NULL, "and nobody else is");
    check(wish("") == 0 && strstr(said, "0 new, 0 gone") != NULL, "without the line it is as it was");
    check(wish("--line \"" LOOKS_AWAY "\"") == 0 && !strstr(said, "the dancer to"), "where the reading has no eyes nobody can say how her face is turned");
    close_it();
}

static void what_is_gone(void)
{
    put_text(HER_WAY FLICK "\n", "work.txt");
    check(open_it(""), "it opens with a hand that goes to and fro");
    check(wish("") == 0 && strstr(said, "0 new, 0 gone") != NULL, "that is not told again as long as it is there");
    put_text(HER_WAY, "work.txt");
    check(wish("") == 0 && says_of("gone: ", "Eldreda's left wrist", "frames") && strstr(said, "0 new, "), "and that it is gone is told");
    close_it();
}

static void what_the_dancer_does(void)
{
    dance_in_video(HER_WAY FLICK "\n");
    put_text(HER_WAY, "work.txt");
    check(open_it(""), "it opens where the dancer's hand goes to and fro");
    check(wish("--line \"" FLICK "\"") == 0 && !strstr(said, "left wrist"), "and if hers does the same that is no fault");
    close_it();
}

static void what_the_video_hides(void)
{
    hidden_until = PICTURES / 2;                             /* and is seen for long enough behind that */
    dance_in_video(HER_WAY);
    hidden_until = 0;
    put_text(HER_WAY, "work.txt");
    check(open_it(""), "it opens where the video hides a hand now and then");
    read_said(SAID_AT_OPENING);
    check(says_of("not looked at, as the picture does not show it surely", "Eldreda's left wrist, ", " of the frames "), "and says in how many frames");
    close_it();
}

static void face_and_eyes(void)
{
    has_eyes = true;
    dance_in_video(HER_WAY);
    put_text(HER_WAY, "work.txt");
    check(open_it(""), "it opens with a reading that has eyes");
    check(wish("--line \"" LOOKS_AWAY "\"") == 0 && says_of("NEW: ", "Eldreda, the dancer to", "she to"), "a face that is turned away is told");
    check(wish("--line \"" NODS "\"") == 0 && !strstr(said, "the dancer to"), "but not one that only nods");
    check(wish("--line \"change 300-440 Eldreda head look audience left 20\"") == 0 && says_of("NEW: ", "Eldreda, to her own", "6."), "and so are eyes that stay aside, as the face points beside what she looks at");
    close_it();
    has_eyes = false;
}

int main(void)
{
    make_them_move();
    put_text("", "dance.txt");
    what_is_new();
    what_is_gone();
    what_the_dancer_does();
    what_the_video_hides();
    face_and_eyes();
    printf("%d right, %d wrong\n", passed, failed);
    return failed > 0;
}
