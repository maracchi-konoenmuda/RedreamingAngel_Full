/* line_as_call.c: one line of a text beside the dance's own as a call in C, and the names of things that such calls use.
 * In:     a line, in a text that was read and found right
 * Out:    the call, in the words of src/shared/faces_words.h, look_words.h, sheet_words.h or clothes_words.h; the names, each with its type
 * Test:   tests/shared/test_text_code.c
 *
 * What a call looks like stands in the tables below: all but a letter behind % is written as it is.
 *   %n number  %i whole number  %R two of these, from-to  %m moment  %r two moments, from-to  %q a name or a file, in quotes  %w the rest of the line, in quotes
 *   %d dancer  %D dancer, to the end of the line  %f face  %F face that this line puts together  %s shape  %b bone  %t texture
 *   %M, %N, %S as many moments, faces or shapes as there are  %? a number, or none
 *   %p what a face that is put together has from elsewhere  %u what moments are counted in, and since when  %a a place on a texture  %h how it is mended  %o one of the two outfits */
#include "line_as_call.h"
#include "as_call.h"
#include "memory.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct form_of_call { const char *word, *is; };
static const struct form_of_call OF_FACES[] = {
    { "before", "before(%q)" }, { "words-from", "words_from(%q, %i)" }, { "vowels", "vowels(%S)" }, { "corners-left", "corners_left(%n)" }, { "blink-by", "blink_by(%f)" }, { "smile-by", "smile_by(%f, %f, %f)" }, { "clip", "clip(%d, %f, %q)" },
    { "made", "made(%F, %f%p)" }, { "part", "part(%R)" }, { "again", "again(%R, %i)" }, { "over", "over(%R, %i)" }, { "dancer", "dancer(%d)" }, { "counts", "counts(%u)" }, { "lives", "lives(%f, %i)" }, { "under", "under(%f, %i)" },
    { "from-before", "from_before(%i)" }, { "into-after", "into_after(%i)" }, { "around", "around(%i)" }, { "lids", "lids(%n)" }, { "words", "words(%?)" }, { "game", "game(%m, %n)" }, { "face", "face(%m, %f)" }, { "comes", "comes(%i)" },
    { "blink", "blink(%M)" }, { "smile", "smile(%r)" }, { "wink", "wink(%r)" }, { "shut", "shut(%r, early(%n), ease(%n, %n))" }, { "shut-left", "shut_left(%r, early(%n), ease(%n, %n))" }, { "shut-calm", "shut_calm(%r, early(%n), ease(%n, %n))" },
    { "sings", "sings(%r, %n)" }, { "in-turn", "in_turn(%n, %n, %N)" }, { "eyes-as-before", "eyes_as_before()" }, { "eyes-aside", "eyes_aside(%r, ease(%n, %n), %n, about(%n, %n, %n), %b, %b)" }, { 0 },
}, OF_LOOK[] = { { "texture", "texture(%t)" }, { "leave", "leave(%a, %w)" }, { "mend", "mend(%h, %a, %w)" }, { "painted", "painted(%a, %q, %w)" }, { 0 } }, OF_SHEET[] = {
    { "title", "title(%w)" }, { "outfit", "outfit(%o)" }, { "about", "about(%w)" }, { "dancer", "dancer(%D)" }, { "height", "height(%w)" }, { "color", "color(%t, %i, %i, %w)" }, { "point", "point(%n, %n, %w)" }, { 0 },
}, OF_CLOTHES[] = {
    { "outfit", "outfit(%w)" }, { "character", "character(%w)" }, { "folder", "folder(%w)" }, { "into", "into(%w)" }, { "instead-of", "instead_of(%w)" }, { "leaves-off", "leaves_off(%w)" }, { "places", "places(%w)" }, { "weights", "weights(%w)" },
    { "uvs", "uvs(%w)" }, { "triangles", "triangles(%w)" }, { "colors", "colors(%w)" }, { "normals", "normals(%w)" }, { "made-of", "made_of(%w)" }, { "finish", "finish(%w)" }, { "piece", "piece(%i, %i, %w)" }, { 0 },
};
static const struct form_of_call *const FORMS[] = { [TEXT_OF_FACES] = OF_FACES, [TEXT_OF_LOOK] = OF_LOOK, [TEXT_OF_SHEET] = OF_SHEET, [TEXT_OF_CLOTHES] = OF_CLOTHES };

enum { MOMENTS_OF_A_CALL = 60 };                             /* blink() takes 64 */

static bool put(char *to, const char *format, ...)
{
    const size_t has = strlen(to);
    va_list with;
    va_start(with, format);
    const int more = _vsnprintf_s(to + has, LINE_AS_CALL_ROOM - has, _TRUNCATE, format, with);
    va_end(with);
    return more >= 0;
}

/* ---- What stands in the line. Each goes on to what stands behind it, as the readers do ---- */

static bool take_word(const char **line, char to[NAME_ROOM * 2])
{
    int end = 0;
    if (sscanf(*line, "%127s %n", to, &end) != 1) return false;
    *line += end;
    return true;
}
static bool put_number(char *to, const char **line)
{
    char *end, is[NUMBER_ROOM];
    const double n = strtod(*line, &end);
    if (end == *line) return false;
    number_in_code(n, is);
    *line = end + strspn(end, " \t");
    return put(to, "%s", is);
}
static bool put_whole(char *to, const char **line)           /* its call takes no -0.0 */
{
    char *end;
    const double n = strtod(*line, &end);
    if (n || end == *line) return put_number(to, line);
    *line = end + strspn(end, " \t");
    return put(to, "0");
}
static bool put_moment(char *to, const char **line)
{
    const bool of_timeline = **line == '@';
    *line += of_timeline;
    return put(to, of_timeline ? "timeline(" : "") && put_number(to, line) && put(to, of_timeline ? ")" : "");
}
static bool put_from_to(char *to, const char **line)
{
    if (!put_moment(to, line) || **line != '-') return false;
    ++*line;
    return put(to, ", ") && put_moment(to, line);
}
static bool put_whole_from_to(char *to, const char **line)
{
    if (!put_whole(to, line) || **line != '-') return false;
    ++*line;
    return put(to, ", ") && put_whole(to, line);
}
static bool put_in_quotes(char *to, const char *words)
{
    if (!put(to, "\"")) return false;
    for (; *words; words++) if (!put(to, *words == '\t' ? "\\t" : strchr("\"\\?", *words) ? "\\%c" : "%c", *words)) return false;    /* ? too: two of them begin a sign of old */
    return put(to, "\"");
}
static bool put_rest(char *to, const char **line)
{
    char rest[LINE_AS_CALL_ROOM / 8];
    strcpy_s(rest, sizeof rest, *line);
    for (size_t n = strlen(rest); n && strchr(" \t", rest[n - 1]); n--) rest[n - 1] = 0;
    *line += strlen(*line);
    return rest[0] && put_in_quotes(to, rest);
}

/* ---- Names ---- */

/* Those of the words themselves, which no name may have. */
static const char *const TAKEN[] = {
    "ALL", "ALONG", "EVEN", "DEFAULT", "MOONLIT", "IN_FRAMES", "IN_SECONDS", "IN_BEATS", "NEVER_ANGRY", "THE_TEXT", "THE_FACES", "THE_LOOK", "THE_SHEET", "FROM", "FROM_HERE", "SAY", "COUNT_OF", "MOMENT", "EACH_MOMENT", "NEXT_MOMENT", "NEXT_MOMENT_AGAIN",
    "NO_MORE_THAN", "NOTHING_THERE", "ONCE_MORE", "ONCE_MORE_1", "ONCE_MORE_2", "ONCE_MORE_3", "FACES_SAY", "LOOK_SAYS", "SHEET_SAYS", "CLOTHES_SAY", "FORM_OF_TEXT_CALLS", "PIECE_NAME", "PIECE_WORDS", "PIECE_NUMBER", "PIECE_TIMELINE",
    "PIECE_UNTIL", "PIECE_UNTIL_TIMELINE",
};

static bool is_taken(const struct names *n, const char *code)
{
    for (int i = 0; i < _countof(TAKEN); i++) if (!strcmp(TAKEN[i], code)) return true;
    for (int i = 0; i < n->count; i++) if (!strcmp(n->all[i].code, code)) return true;
    return false;
}
static const char *name_put(struct names *n, enum name_of of, const char *is)    /* what it is called in the code */
{
    char code[CALL_ROOM];
    const bool is_face = of == NAME_OF_CLIP || of == NAME_OF_MADE;
    for (int i = 0; i < n->count; i++) {
        struct name_in_text *one = &n->all[i];
        if (strcmp(one->is, is) || (one->of != of && !(is_face && (one->of == NAME_OF_CLIP || one->of == NAME_OF_MADE)))) continue;
        if (of == NAME_OF_MADE) one->of = of;                /* it was asked for before it was put together */
        return one->code;
    }
    name_in_code(is, code);
    while (is_taken(n, code)) strcat_s(code, sizeof code, "_");
    n->all = more_room(n->all, n->count, sizeof *n->all);
    struct name_in_text *one = &n->all[n->count++];
    *one = (struct name_in_text){ .of = of };
    strcpy_s(one->is, sizeof one->is, is);
    strcpy_s(one->code, sizeof one->code, code);
    return one->code;
}
static bool put_name(char *to, const char **line, struct names *n, enum name_of of)
{
    char is[NAME_ROOM * 2];
    return take_word(line, is) && put(to, "%s", name_put(n, of, is));
}

void names_put(const struct names *names, struct bytes *to)
{
    static const struct { const char *type, *are; } TYPES[KINDS_OF_NAMES] = {
        [NAME_OF_WHO] = { "who", "The dancers, as the dance calls them" }, [NAME_OF_CLIP] = { "face", "Clips of the game, by how their names end" }, [NAME_OF_MADE] = { "face", "Faces that are put together below" },
        [NAME_OF_SHAPE] = { "shape_of_face", "Single shapes of a face, as the game calls them" }, [NAME_OF_BONE] = { "bone", "Bones" }, [NAME_OF_TEXTURE] = { "texture", "Textures, as the game calls them" },
    };
    for (int of = 0; of < KINDS_OF_NAMES; of++) {
        bool is_first = true;
        for (int i = 0; i < names->count; i++) {
            char quoted[LINE_AS_CALL_ROOM] = "";
            if (names->all[i].of != (enum name_of)of) continue;
            if (is_first) bytes_say(to, "/* %s. */\n", TYPES[of].are);
            is_first = false;
            put_in_quotes(quoted, names->all[i].is);
            bytes_say(to, "static const struct %s %s = { %s };\n", TYPES[of].type, names->all[i].code, quoted);
        }
        if (!is_first) bytes_say(to, "\n");
    }
}

/* ---- What takes more than one word ---- */

static bool put_some(char *to, const char **line, struct names *n, char what)
{
    for (int i = 0; **line && (i < MOMENTS_OF_A_CALL || what != 'M'); i++)
        if (!put(to, i ? ", " : "") || !(what == 'M' ? put_moment(to, line) : put_name(to, line, n, what == 'N' ? NAME_OF_CLIP : NAME_OF_SHAPE))) return false;
    return true;
}

static bool put_from_elsewhere(char *to, const char **line, struct names *n)
{
    char word[NAME_ROOM * 2];
    while (take_word(line, word)) {
        if (!strcmp(word, "never-angry")) { if (!put(to, ", NEVER_ANGRY")) return false; continue; }
        if (!put(to, ", %s(", word)) return false;           /* shape, mouth, brows, eyes: the same word in both */
        const bool is_shape = !strcmp(word, "shape");
        if (!put_name(to, line, n, is_shape ? NAME_OF_SHAPE : NAME_OF_CLIP) || (is_shape && !(put(to, ", ") && put_number(to, line))) || !put(to, ")")) return false;
    }
    return true;
}

static bool put_counted_in(char *to, const char **line)
{
    char unit[NAME_ROOM * 2];
    if (!take_word(line, unit) || !put(to, !strcmp(unit, "frames") ? "IN_FRAMES" : !strcmp(unit, "seconds") ? "IN_SECONDS" : "IN_BEATS")) return false;
    return !**line || (put(to, ", ") && put_whole(to, line));
}

static bool put_area(char *to, const char **line)
{
    const char *next = *line;
    char word[NAME_ROOM * 2];
    int numbers = 4;
    if (!take_word(&next, word)) return false;
    if (!strcmp(word, "all")) { *line = next; return put(to, "ALL"); }
    if (!strcmp(word, "piece")) { *line = next; numbers = 2; }
    if (!put(to, numbers == 2 ? "piece(" : "area(")) return false;
    for (int i = 0; i < numbers; i++) if (!put(to, i ? ", " : "") || !put_whole(to, line)) return false;
    return put(to, ")");
}

static bool put_way_or_outfit(char *to, const char **line, char what)
{
    char word[NAME_ROOM * 2], code[CALL_ROOM];
    if (!take_word(line, word)) return false;
    name_in_code(word, code);
    return put(to, "%s", code) && (what == 'h' ? !strcmp(code, "ALONG") || !strcmp(code, "EVEN") : !strcmp(code, "DEFAULT") || !strcmp(code, "MOONLIT"));
}

static bool put_dancer_to_the_end(char *to, const char **line, struct names *n)
{
    char is[NAME_ROOM * 2];
    strncpy_s(is, sizeof is, *line, _TRUNCATE);
    for (size_t length = strlen(is); length && strchr(" \t", is[length - 1]); length--) is[length - 1] = 0;
    *line += strlen(*line);
    return is[0] && put(to, "%s", name_put(n, NAME_OF_WHO, is));
}

/* ---- The line ---- */

static bool put_as_asked(char *to, const char **line, struct names *n, char what)
{
    char is[NAME_ROOM * 2];
    switch (what) {
    case 'n': return put_number(to, line);
    case 'i': return put_whole(to, line);
    case 'R': return put_whole_from_to(to, line);
    case '?': return !**line || put_number(to, line);
    case 'm': return put_moment(to, line);
    case 'r': return put_from_to(to, line);
    case 'q': return take_word(line, is) && put_in_quotes(to, is);
    case 'w': return put_rest(to, line);
    case 'd': return put_name(to, line, n, NAME_OF_WHO);
    case 'D': return put_dancer_to_the_end(to, line, n);
    case 'f': return put_name(to, line, n, NAME_OF_CLIP);
    case 'F': return put_name(to, line, n, NAME_OF_MADE);
    case 's': return put_name(to, line, n, NAME_OF_SHAPE);
    case 'b': return put_name(to, line, n, NAME_OF_BONE);
    case 't': return put_name(to, line, n, NAME_OF_TEXTURE);
    case 'M': case 'N': case 'S': return put_some(to, line, n, what);
    case 'p': return put_from_elsewhere(to, line, n);
    case 'u': return put_counted_in(to, line);
    case 'a': return put_area(to, line);
    default: return put_way_or_outfit(to, line, what);
    }
}

bool line_as_call(enum text_kind kind, const char **line, struct names *names, char to[LINE_AS_CALL_ROOM])
{
    static char rest[LINE_AS_CALL_ROOM / 8];
    char word[NAME_ROOM * 2];
    const struct form_of_call *f = FORMS[kind];
    const char *said = *line;
    to[0] = 0;
    if (!take_word(&said, word)) return false;
    while (f->word && strcmp(f->word, word)) f++;
    if (!f->word) return false;
    for (const char *is = f->is; *is; is++) if (!(*is == '%' ? put_as_asked(to, &said, names, *++is) : put(to, "%c", *is))) return false;
    if (*said) {                                             /* more blinks than one call takes: the others get one more */
        char more[sizeof rest];
        if (strcmp(word, "blink")) return false;
        sprintf_s(more, sizeof more, "%s %s", word, said);
        strcpy_s(rest, sizeof rest, more);
        said = rest;
    }
    *line = said;
    return true;
}
