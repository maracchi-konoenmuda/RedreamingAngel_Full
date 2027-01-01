/* kinds_as_calls.c: what each kind of change is told in a line of a dance's text, put in the words of the calls in C.
 * In:     the kind's own words, one by one, without the options that all kinds have
 * Out:    the same in the words of src/shared/dance_kinds.h; or that this is not what the kind needs
 * Test:   tests/shared/test_dance_code.c
 *
 * A new kind needs its call in dance_kinds.h, and its line in the list at the end. */
#include "kinds_as_calls.h"
#include <stdlib.h>
#include <string.h>

static const struct in_code STAGE_WAYS[] = {
    { "left", "LEFT" }, { "right", "RIGHT" }, { "front", "FRONT" }, { "back", "BACK" }, { "up", "UP" }, { "down", "DOWN" }, { "own-left", "OWN_LEFT" }, { "own-right", "OWN_RIGHT" }, { "own-front", "OWN_FRONT" },
    { "own-back", "OWN_BACK" }, { "own-up", "OWN_UP" }, { "own-down", "OWN_DOWN" }, { 0 },
}, PATH_WAYS[] = { { "along", "ALONG" }, { "beside", "BESIDE" }, { 0 } }, HAND_WAYS[] = { { "back", "BACK" }, { "palm", "PALM" }, { "thumb", "THUMB" }, { "little", "LITTLE" }, { "in", "IN" }, { "out", "OUT" }, { 0 } },
  FOOT_WAYS[] = { { "inner", "INNER" }, { "outer", "OUTER" }, { "out", "TOES_OUT" }, { "in", "TOES_IN" }, { "heel", "HEEL_UP" }, { "toes", "TOES_UP" }, { 0 } },
  SWAYS[] = { { "tilt", "TILT" }, { "turn", "CHEST_TURNS" }, { "lean", "LEAN" }, { "hips", "HIPS_TILT" }, { 0 } },
  PICTURE_WAYS[] = { { "left", "LEFT" }, { "right", "RIGHT" }, { "up", "UP" }, { "down", "DOWN" }, { 0 } },
  LOOKED_AT[] = { { "audience", "AUDIENCE" }, { "left-hand", "HER_LEFT_HAND" }, { "right-hand", "HER_RIGHT_HAND" }, { "down", "THE_FLOOR" }, { "read", "AS_BEFORE" }, { 0 } },
  PLACES[] = { { "thumb", "THUMB_TIP" }, { "index", "INDEX_TIP" }, { "middle", "MIDDLE_TIP" }, { "ring", "RING_TIP" }, { "little", "LITTLE_TIP" }, { "palm", "IN_PALM" }, { "back", "ON_BACK" }, { "knuckles", "KNUCKLES" }, { "wrist", "WRIST" }, { 0 } },
  HER_HANDS[] = { { "left", "LEFT_HAND" }, { "right", "RIGHT_HAND" }, { 0 } },
  FINGERS[] = { { "index", "index_finger" }, { "middle", "middle_finger" }, { "ring", "ring_finger" }, { "little", "little_finger" }, { "fingers", "four_fingers" }, { "spread", "spread" }, { "thumb", "thumb" }, { 0 } };
enum { MOST_WAYS = 6, MOST_JOINED = 12 };                    /* as many pairs and as many ways as dance_words.h takes */

/* ---- What several kinds are told alike ---- */

static bool is(const struct said *s, int nth, const char *word) { return nth < s->count && !strcmp(s->is[nth], word); }

/* Ways, each with its number, from a word on to the last one. */
static bool put_pairs(char *to, const char *call, const struct in_code *of, const struct in_code *or_of, const struct said *s, int from)
{
    if (from >= s->count || (s->count - from) % 2 || s->count - from > 2 * MOST_WAYS || !put(to, ", %s(", call)) return false;
    for (int i = from; i < s->count; i += 2) {
        const char *way = code_for(of, s->is[i]);
        if (!way && or_of) way = code_for(or_of, s->is[i]);
        if (!way || !put(to, "%s%s, ", i > from ? ", " : "", way) || !put_number(to, s->is[i + 1])) return false;
    }
    return put(to, ")");
}
/* Ways alone: some words, or one with a + between them. */
static bool put_joined(char *to, const char *call, const char *words)
{
    char each[CHANGE_ROOM], *rest = NULL;
    int count = 0;
    strcpy_s(each, sizeof each, words);
    if (!put(to, ", %s(", call)) return false;
    for (char *one = strtok_s(each, "+", &rest); one; one = strtok_s(NULL, "+", &rest)) {
        const char *way = code_for(STAGE_WAYS, one);
        if (!way || count == MOST_JOINED || !put(to, "%s%s", count++ ? ", " : "", way)) return false;
    }
    return count && put(to, ")");
}
/* One moment, or a stretch, or if it may be one a written move. */
static bool put_time(char *to, const char *call, const char *word, bool may_be_move)
{
    if (*word == '"' && !may_be_move) return false;
    return put(to, ", %s(", call) && (*word == '"' || strchr(word, '-') ? put_when(to, word) : put_moment(to, word)) && put(to, ")");
}
static bool put_name(char *to, const char *word) { return !strpbrk(word, "\"\\") && put(to, "\"%s\"", word); }
static bool whole_number(const char *word) { return word[strspn(word, "+-0123456789")] == 0; }

static bool put_nothing(char *to, const struct said *s) { (void)to; return !s->count; }
static bool put_one_number(char *to, const struct said *s) { return s->count == 1 && put(to, ", ") && put_number(to, s->is[0]); }
static bool put_two_numbers(char *to, const struct said *s) { return s->count == 2 && put(to, ", ") && put_number(to, s->is[0]) && put(to, ", ") && put_number(to, s->is[1]); }
static bool put_three_numbers(char *to, const struct said *s) { return s->count == 3 && put(to, ", ") && put_number(to, s->is[0]) && put(to, ", ") && put_number(to, s->is[1]) && put(to, ", ") && put_number(to, s->is[2]); }
static bool put_one_count(char *to, const struct said *s) { return s->count == 1 && whole_number(s->is[0]) && put_one_number(to, s); }
static bool put_table(char *to, const struct said *s) { return s->count == 1 && put(to, ", table(") && put_name(to, s->is[0]) && put(to, ")"); }

/* ---- What one kind alone is told ---- */

static bool put_place(char *to, const struct said *s) { return put_pairs(to, "to", STAGE_WAYS, PATH_WAYS, s, 0); }
static bool put_bend(char *to, const struct said *s) { return put_pairs(to, "wrist", HAND_WAYS, NULL, s, 0); }
static bool put_roll(char *to, const struct said *s) { return put_pairs(to, "over", FOOT_WAYS, NULL, s, 0); }
static bool put_counter(char *to, const struct said *s) { return put_pairs(to, "sway", SWAYS, NULL, s, 0); }

static bool put_turn(char *to, const struct said *s)
{
    if (s->count == 1 && is(s, 0, "audience")) return put(to, ", TO_AUDIENCE");
    if (s->count == 2 && is(s, 0, "tilts")) return put(to, ", tilts(") && put_name(to, s->is[1]) && put(to, ")");
    const char *way = s->count == 1 ? "UP" : s->count == 2 ? code_for(STAGE_WAYS, s->is[1]) : NULL;    /* without a word it is about up */
    if (s->count == 2 && !way) way = code_for(HAND_WAYS, s->is[1]);
    return way && put(to, ", about(%s, ", way) && put_number(to, s->is[0]) && put(to, ")");
}
static bool put_palm(char *to, const struct said *s) { return s->count == 3 && is(s, 1, "fingers") && put_joined(to, "looks", s->is[0]) && put_joined(to, "point", s->is[2]); }
static bool put_later(char *to, const struct said *s)
{
    if (!(s->count == 1 || (s->count == 3 && is(s, 1, "at"))) || !whole_number(s->is[0]) || !put(to, ", ") || !put_number(to, s->is[0])) return false;
    return s->count == 1 || put_time(to, "at", s->is[2], false);
}
static bool put_moved(char *to, const struct said *s) { return s->count == 3 && is(s, 1, "to") && put_time(to, "seen_in", s->is[0], false) && put_time(to, "comes_in", s->is[2], false); }
static bool put_curve(char *to, const struct said *s)
{
    if (!s->count || s->count - 1 > MOST_JOINED || !put(to, ", ") || !put_number(to, s->is[0])) return false;
    for (int i = 1; i < s->count; i++) {
        const char *way = code_for(STAGE_WAYS, s->is[i]);
        if (!way || !put(to, "%s%s", i == 1 ? ", toward(" : ", ", way)) return false;
    }
    return s->count == 1 || put(to, ")");
}
static bool put_clip(char *to, const struct said *s, int count)    /* its name, and which frame of it */
{
    if (s->count < count || !put(to, count > 1 ? ", clip_at(" : ", clip(") || !put_name(to, s->is[0])) return false;
    return count == 1 || (whole_number(s->is[1]) && put(to, ", ") && put_number(to, s->is[1]) && put(to, ")"));
}
static bool put_hand(char *to, const struct said *s)
{
    const char *which = s->count == 3 ? code_for(HER_HANDS, s->is[2]) : NULL;
    return put_clip(to, s, 2) && (s->count == 2 || (which && put(to, ", as_its(%s)", which)));
}
static bool put_life(char *to, const struct said *s)
{
    const int named = s->count > 1 && !is(s, 1, "elbows") ? 2 : 1;
    if (!put_clip(to, s, named) || (named == 1 && !put(to, ")"))) return false;
    return s->count == named || (s->count == named + 2 && is(s, named, "elbows") && put(to, ", elbows(") && put_number(to, s->is[named + 1]) && put(to, ")"));
}
static bool put_stand(char *to, const struct said *s)
{
    if (s->count < 3 || !is(s, 1, "at") || !put_clip(to, s, 1) || !put(to, ")") || !put_time(to, "standing_in", s->is[2], true)) return false;
    return s->count == 3 || (s->count == 4 && is(s, 3, "sideways") && put(to, ", sideways()"));
}
bool put_fingers(char *to, const struct said *s)
{
    for (int i = 0; i < s->count;) {
        const char *finger = code_for(FINGERS, s->is[i]);
        const bool is_thumb = is(s, i, "thumb"), is_spread = is(s, i, "spread");
        if (!finger || !put(to, "%s%s(", i ? ", " : "", finger)) return false;
        int count = 0;
        for (i++; i < s->count && !code_for(FINGERS, s->is[i]); i++) if (!put(to, count++ ? ", " : "") || !put_number(to, s->is[i])) return false;
        if (is_spread ? count != 1 : is_thumb ? count != 4 && count != 5 : count != 2 && count != 3) return false;
        put(to, ")");
    }
    return s->count > 0;
}
static bool put_shaped(char *to, const struct said *s)
{
    char name[CALL_ROOM];
    if (s->count != 1) return put(to, ", bent(") && put_fingers(to, s) && put(to, ")");
    name_in_code(s->is[0], name);
    return put(to, ", %s", name);
}
static bool put_meet(char *to, const struct said *s)
{
    const char *left = s->count > 1 ? code_for(PLACES, s->is[0]) : NULL, *right = left ? code_for(PLACES, s->is[1]) : NULL;
    return right && put(to, ", left_at(%s), right_at(%s)", left, right) && (s->count == 2 || put_pairs(to, "apart", STAGE_WAYS, PATH_WAYS, s, 2));
}
static bool put_bounce(char *to, const struct said *s)
{
    if (!s->count || !put(to, ", ") || !put_number(to, s->is[0])) return false;
    return s->count == 1 || (s->count == 3 && is(s, 1, "hop") && put(to, ", hop(") && put_number(to, s->is[2]) && put(to, ")"));
}
static bool put_steady(char *to, const struct said *s)
{
    if (!(s->count == 2 || (s->count == 3 && is(s, 2, "level")))) return false;
    return put(to, ", within(") && put_number(to, s->is[0]) && put(to, ", ") && put_number(to, s->is[1]) && put(to, s->count == 3 ? "), level()" : ")");
}
static bool put_step(char *to, const struct said *s) { return s->count && strchr(s->is[0], '-') && *s->is[0] != '"' && put(to, ", ") && put_when(to, s->is[0]) && put_pairs(to, "halfway", STAGE_WAYS, PATH_WAYS, s, 1); }
static bool put_planted(char *to, const struct said *s) { return s->count == 1 && put(to, ", ") && put_moment(to, s->is[0]); }
static bool put_look(char *to, const struct said *s)
{
    const char *at = s->count ? code_for(LOOKED_AT, s->is[0]) : NULL;
    if (!s->count || !put(to, ", ") || !(at ? put(to, "%s", at) : put_dancer(to, s->is[0]))) return false;
    return s->count == 1 || put_pairs(to, "face_beside", PICTURE_WAYS, NULL, s, 1);
}
static bool put_take(char *to, const struct said *s)
{
    const int from = is(s, 0, "from") ? 0 : 1;
    char name[CHANGE_ROOM] = "";
    if (!s->count || (from && !(put(to, ", done_in(") && put_when(to, s->is[0]) && put(to, ")")))) return false;
    if (from == s->count) return true;
    if (!is(s, from, "from") || from + 1 == s->count) return false;
    for (int i = from + 1; i < s->count; i++) { if (name[0]) strcat_s(name, sizeof name, " "); strcat_s(name, sizeof name, s->is[i]); }    /* here one may have blanks in it */
    return put(to, ", done_by(") && put_dancer(to, name) && put(to, ")");
}
static bool put_poke(char *to, const struct said *s)
{
    static const struct { const char *word, *call; } SAID[] = { { NULL, "spot" }, { "index", "index_points" }, { "thumb", "thumb_points" }, { "elbow", "elbow_hangs" } };
    int at = 0;
    for (int k = 0; k < _countof(SAID); k++) {
        if ((SAID[k].word && !is(s, at++, SAID[k].word)) || at + 3 > s->count || !put(to, ", %s(", SAID[k].call)) return false;
        for (int i = 0; i < 3; i++) if (!put(to, i ? ", " : "") || !put_number(to, s->is[at++])) return false;
        put(to, ")");
    }
    return at == s->count;
}

/* ---- All kinds ---- */

static const struct kind_as_call KINDS[] = {
    { "later", "later", put_later }, { "earlier", "earlier", put_later }, { "moving-hold", "moving_hold", put_one_count }, { "time", "time", put_moved }, { "place", "place", put_place }, { "turn", "turn", put_turn, "path_round" },
    { "bend", "bend", put_bend }, { "palm", "palm", put_palm }, { "size", "size", put_one_number, "stays", true }, { "steps", "steps", put_one_number, "stays" }, { "arc", "arc", put_one_number }, { "curve", "curve", put_curve }, { "round-elbows", "round_elbows", put_one_number }, { "round-knees", "round_knees", put_one_number }, { "tame", "tame", put_two_numbers }, { "tsume", "tsume", put_one_number },
    { "mirror", "mirror", put_nothing, "path_round" }, { "hand", "hand", put_hand }, { "fingers", "fingers", put_shaped }, { "read-fingers", "read_fingers", put_nothing }, { "meet", "meet", put_meet }, { "life", "life", put_life },
    { "bounce", "bounce", put_bounce }, { "soft-knees", "soft_knees", put_one_number }, { "sure-feet", "sure_feet", put_one_number }, { "counter", "counter", put_counter }, { "glide", "glide", put_two_numbers }, { "hops", "hops", put_three_numbers }, { "drag", "drag", put_one_number }, { "soft-hands", "soft_hands", put_one_number }, { "soft-elbows", "soft_elbows", put_one_number }, { "steady", "steady", put_steady }, { "stand", "stand", put_stand },
    { "step", "step", put_step }, { "planted", "planted", put_planted }, { "roll", "roll", put_roll }, { "held", "held", put_nothing }, { "look", "look", put_look }, { "take", "take", put_take }, { "poke", "poke", put_poke },
    { "through", "through", put_table }, { "footwork", "footwork", put_table },
};
const struct kind_as_call *kind_as_call(const char *word)
{
    for (int i = 0; i < _countof(KINDS); i++) if (!strcmp(KINDS[i].word, word)) return &KINDS[i];
    return NULL;
}
