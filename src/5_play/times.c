/* times.c: counts pictures, and how long they take.
 * In:     the computer's clock, and what is told here of each picture
 * Out:    lines in shown.txt; README.md in this folder says how to read them
 * Test:   tests/5_play/test_times.c */
#include "times.h"
#include "report.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

static const double TOO_LONG = 1.0 / 60;    /* s; at 60 pictures a second, none may take longer */

struct spent { int count; double all, worst, at; };    /* s; at: when the worst was, counted from began */
static struct spent apart, computer, card;
enum { MOST_PARTS = 8 };
static struct { const char *what; struct spent spent; } parts[MOST_PARTS];    /* of what the card did; in the order in which they were first told */
static double began, last, waited;
static int too_long;

double times_now(void)
{
    LARGE_INTEGER rate, now;
    QueryPerformanceFrequency(&rate);
    QueryPerformanceCounter(&now);
    return (double)now.QuadPart / (double)rate.QuadPart;
}

void times_begin(void)
{
    apart = computer = card = (struct spent){ 0 };
    memset(parts, 0, sizeof parts);
    began = last = times_now();
    waited = 0;
    too_long = 0;
}

static void add(struct spent *to, double seconds)
{
    to->count++;
    to->all += seconds;
    if (seconds < to->worst) return;
    to->worst = seconds;
    to->at = times_now() - began;
}

void times_waited(double since) { waited += times_now() - since; }

void times_card(double seconds) { add(&card, seconds); }

void times_part(const char *what, double seconds)
{
    int i = 0;
    while (i < MOST_PARTS && parts[i].what && strcmp(parts[i].what, what)) i++;
    if (i == MOST_PARTS) return;
    parts[i].what = what;
    add(&parts[i].spent, seconds);
}

void times_picture(void)
{
    double now = times_now();
    add(&apart, now - last);
    add(&computer, now - last - waited);
    too_long += now - last > TOO_LONG;
    last = now;
    waited = 0;
}

static void write_down(const char *what, const struct spent *s)
{
    report_line("%s %.3f ms worst %.3f ms at %.2f s", what, s->count ? s->all / s->count * 1000 : 0, s->worst * 1000, s->at);
}

void times_write_down(void)
{
    report_line("pictures %d in %.2f s, %.2f a second, %d too long", apart.count, apart.all, apart.count ? apart.count / apart.all : 0, too_long);
    write_down("apart", &apart);
    write_down("computer", &computer);
    write_down("card", &card);
    for (int i = 0; i < MOST_PARTS && parts[i].what; i++) {
        char what[64];
        sprintf_s(what, sizeof what, "part %s", parts[i].what);
        write_down(what, &parts[i].spent);
    }
    times_begin();
}
