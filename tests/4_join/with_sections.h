/* with_sections.h: the made-up dance's text, with other words for its sections.
 * In:     the lines that it has instead of its own, and some on top of it
 * Out:    dance.txt in the test's folder */
#pragma once
#include "../2_carry/run_carry.h"

static void write_text_with_tempo(const char *tempo)
{
    static const char WAS[] = "tempo 120\n";
    char text[8192];
    write_text();
    struct bytes all = read_bytes("", "dance.txt");
    char *at = strstr((char *)all.at, WAS);
    *at = 0;
    sprintf_s(text, sizeof text, "%stempo %s\n%s", (char *)all.at, tempo, at + sizeof WAS - 1);
    write_file(HERE, L"dance.txt", text, strlen(text));
    free(all.at);
}

static void write_text_with(const char *lines, const char *more)
{
    static const char SECTIONS[] = "section 1-2 open One\nsection 3-4 okayish Two\nsection 5-6 open Three\n";
    char text[8192];
    more_text = more;
    write_text();
    more_text = "";
    struct bytes was = read_bytes("", "dance.txt");
    char *at = strstr((char *)was.at, SECTIONS);
    *at = 0;
    sprintf_s(text, sizeof text, "%s%s%s", (char *)was.at, lines, at + sizeof SECTIONS - 1);
    write_file(HERE, L"dance.txt", text, strlen(text));
    free(was.at);
}
