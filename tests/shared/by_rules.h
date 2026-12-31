/* by_rules.h: for tests that need more words than anybody writes by hand: makes lines up by rules, by chance and yet the same ones each time for the same seed.
 * In:     a seed; rules, each a name and the ways in which it may be said, with | between them; and a form such as "turn {n:-90:90} {way}"
 * Out:    a line, with every {...} in it put in: the name of another rule, or
 *           {n:from:to}  a number in one of the many ways to write one: 7, 007.50, .5, 5., -0, 1e-3, or with all its digits
 *           {g:from:to}  the same, for one that is kept in four bytes
 *           {i:from:to}  a whole number, sometimes with a + or zeros in front
 *           {p:from:to}  the same without these, for one that stands beside others, as in 57.2-58.1
 *           {f:from:to}  two whole numbers with a - between them, the second one larger
 *         One of all numbers can be made another by as little as there is: so a test sees whether that would be found
 * Use:    by_rules_begin(seed), then by_rules(rules, form, line, room) */
#pragma once
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct rule { const char *name, *ways; };                    /* a list of them ends with an empty one */
enum { FORM_ROOM = 512, DEEPEST = 12 };                      /* letters of one way to say something; rules within rules, after which the first way of each is taken */

static unsigned long long chance_is;
static int numbers_made, number_to_alter = -1;               /* which one is to be another; -1 for none */
static bool no_zero_below;                                   /* whether -0 is left out */
static double alter_by;                                      /* 0: by the last bit; else by this share of it, and as much besides */

static void by_rules_begin(unsigned long long seed) { chance_is = seed; numbers_made = 0; }
static unsigned long long by_chance_bits(void)               /* SplitMix64 */
{
    unsigned long long z = chance_is += 0x9E3779B97F4A7C15ull;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}
static int one_of_so_many(int count) { return (int)(by_chance_bits() % (unsigned)count); }
static int whole_between(int from, int to) { return from + one_of_so_many(to - from + 1); }

static double altered(double is, double from, double to, bool in_four_bytes)
{
    const double middle = (from + to) / 2, towards = is < middle ? to : from;    /* so that it stays between the two */
    if (alter_by) return is + (towards > is ? 1 : -1) * alter_by * (fabs(is) + 1);
    return in_four_bytes ? nextafterf((float)is, (float)towards) : nextafter(is, towards);
}

static void write_number(char *to, size_t room, double from, double until, bool in_four_bytes)
{
    static const char *const FORMS[] = { "%.0f", "%.1f", "%.2f", "%.3f", "%.5f", "%.17g", "%.19f", "%.3e", "0%.2f", "+%.1f", "%.0f." };
    char said[FORM_ROOM];
    double is;
    do {
        said[0] = 0;
        const double share = (double)(by_chance_bits() >> 11) / (1ull << 53);
        const int form = one_of_so_many(sizeof FORMS / sizeof *FORMS + 2);
        is = from + share * (until - from);
        if (form >= (int)(sizeof FORMS / sizeof *FORMS)) strcpy_s(said, sizeof said, form & 1 ? "0" : "-0.0");
        else if (is < 0 && strchr("0+", *FORMS[form])) continue;    /* no sign stands behind another, nor behind a zero */
        else sprintf_s(said, sizeof said, FORMS[form], is);
        if (!one_of_so_many(4) && !strncmp(said, "0.", 2) && said[2]) memmove(said, said + 1, strlen(said));    /* .5 */
        is = strtod(said, NULL);
    } while (!(is >= from && is <= until) || !said[0]);
    if (is == 0 && signbit(is) && no_zero_below) memmove(said, said + 1, strlen(said));
    if (numbers_made++ == number_to_alter) sprintf_s(said, sizeof said, "%.17g", altered(is, from, until, in_four_bytes));
    strcat_s(to, room, said);
}
static void write_whole(char *to, size_t room, int is)
{
    char said[32];
    static const char *const FORMS[] = { "%d", "%d", "%d", "%d", "%03d", "+%d" };
    sprintf_s(said, sizeof said, FORMS[is < 0 ? 0 : one_of_so_many(sizeof FORMS / sizeof *FORMS)], is);
    strcat_s(to, room, said);
}

static void take_way(const char *ways, int nth, char way[FORM_ROOM])
{
    while (nth--) ways = strchr(ways, '|') + 1;
    strncpy_s(way, FORM_ROOM, ways, strcspn(ways, "|"));
}

static void by_rules_deeper(const struct rule *rules, const char *form, char *to, size_t room, int deep)
{
    for (; *form; form++) {
        char name[64], way[FORM_ROOM];
        double from, until;
        if (*form != '{') { const char letter[2] = { *form }; strcat_s(to, room, letter); continue; }
        strncpy_s(name, sizeof name, form + 1, strcspn(form, "}") - 1);
        form += strcspn(form, "}");
        if (name[1] == ':' && sscanf(name + 2, "%lf:%lf", &from, &until) == 2) {
            const int first = whole_between((int)from, (int)until - (name[0] == 'f'));
            if (name[0] == 'n' || name[0] == 'g') { write_number(to, room, from, until, name[0] == 'g'); continue; }
            if (name[0] == 'i') { write_whole(to, room, first); continue; }
            if (name[0] == 'p') sprintf_s(way, sizeof way, "%d", first); else sprintf_s(way, sizeof way, "%d-%d", first, whole_between(first + 1, (int)until));
            strcat_s(to, room, way);
            continue;
        }
        const struct rule *r = rules;
        while (r->name && strcmp(r->name, name)) r++;
        if (!r->name) { printf("there is no rule {%s}\n", name); exit(1); }
        int ways = 1;
        for (const char *at = r->ways; (at = strchr(at, '|')) != NULL; at++) ways++;
        take_way(r->ways, deep < DEEPEST ? one_of_so_many(ways) : 0, way);
        by_rules_deeper(rules, way, to, room, deep + 1);
    }
}
static void by_rules(const struct rule *rules, const char *form, char *to, size_t room) { to[0] = 0; by_rules_deeper(rules, form, to, room, 0); }
