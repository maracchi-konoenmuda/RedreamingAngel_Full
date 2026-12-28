/* time.c: the kinds of change in which she does the same at another time: a key pose later or earlier, a tsume shorter or longer, a longer moving hold,
 *         and a part that begins later than the others.
 * In:     which moments are to be seen when
 * Out:    how she goes then. Where the change begins and ends she is as before, and as fast
 * Test:   tests/2_change/test_change.c */
#include "kinds.h"
#include "warp.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

/* seen: moments as they were; at: in which frames they come. Both of the timeline, in order, and by share so much of the way there. */
static bool make_later(struct change *c, const struct frames *seen, const struct frames *at, int count, char *why)
{
    struct warp w = { .count = 1 };
    const struct frames all = c->when.all;
    for (int i = 0; i < count; i++) for (int end = 0; end < (seen[i].last > seen[i].first ? 2 : 1); end++) {
        double was = end ? seen[i].last : seen[i].first, is = end ? at[i].last : at[i].first;
        is = was + (is - was) * c->line->by;
        if (was <= all.first || was >= all.last || is <= all.first || is >= all.last) return refuse(why, "frames %.0f and %.0f have to lie between the ends of the change, %d and %d, which stay.", was, is, all.first, all.last);
        w.seen[w.count] = was - all.first;
        w.at[w.count++] = is - all.first;
    }
    w.at[w.count] = w.seen[w.count] = c->count - 1;
    w.count++;
    if (!warp_make(&w, 1, all.first, why)) return false;
    double fastest = 0, slowest = INFINITY;
    for (int f = 0; f < c->count; f++) {
        double moment = warp_at(&w, f), pace = warp_at(&w, f + 0.5) - warp_at(&w, f - 0.5);
        if (f && f < c->count - 1) { fastest = fmax(fastest, pace); slowest = fmin(slowest, pace); }
        for (int i = 0; i < c->her->s.count; i++) {
            if (c->was->places[i]) c->to->places[i][f] = place_seen(c->was->places[i], c->count, moment);
            if (c->was->turns[i]) c->to->turns[i][f] = turn_seen(c->was->turns[i], c->count, moment);
        }
    }
    if (c->line->by != 0) change_tell(c, "she goes at %.2f to %.2f times her pace; ", slowest, fastest);
    return true;
}

/* One moment or two, in frames or in bars and beats, as everywhere in a dance's text; but no move, as that says when the whole change is. */
static bool two_moments(const struct change *c, const char *words, struct frames *f, int *end)
{
    const char *at = words + strspn(words, " ");
    int move;
    bool right = *at != '"' && dance_changes_when(c->text, &at, f, &move);
    *end = (int)(at - words);
    return right;
}

/* ---- time: these moments in those frames ---- */

static bool make_time(struct change *c, const char *words, char *why)
{
    struct frames seen = { 0 }, at = { 0 };
    char to[4];
    int end, behind = 0, last;
    bool right = two_moments(c, words, &seen, &end) && sscanf(words + end, "%3s%n", to, &behind) == 1 && !strcmp(to, "to") && two_moments(c, words + end + behind, &at, &last)
              && !words[end + behind + last + strspn(words + end + behind + last, " ")] && (seen.first == seen.last) == (at.first == at.last);
    return right ? make_later(c, &seen, &at, 1, why) : refuse(why, "time needs %s", c->kind->needs);
}
const struct kind KIND_TIME = { "time", "what is seen in some frames, and in which it is to be seen, as in: time 620-630 to 618-634, or: time 620 to 626; or by bars and beats, as in: time 29.3-29.4 to 29.3-29.4.5", AT_KEY_POSE, BY_ITSELF, FEET_IN_TIME, make_time };

/* ---- later, earlier: the key pose, or some frames, by so many ---- */

static bool shift(struct change *c, const char *words, int way, char *why)
{
    struct frames seen = { 0 }, at = { 0 };
    char word[4] = "";
    int by, end = 0, behind = 0, last = 0;
    bool right = sscanf(words, " %d%n %3s%n", &by, &end, word, &behind) >= 1 && by > 0;
    if (right && !*word) {
        if (c->when.key == NO_FRAME) return refuse(why, "%s on frames needs at, and which of them come %s; a written move has its key pose for that.", c->kind->word, c->kind->word);
        seen = (struct frames){ c->when.key, c->when.key };
    } else right = right && !strcmp(word, "at") && two_moments(c, words + behind, &seen, &last) && !words[behind + last + strspn(words + behind + last, " ")];
    if (!right) return refuse(why, "%s needs %s", c->kind->word, c->kind->needs);
    at = (struct frames){ seen.first + way * by, seen.last + way * by };
    int held = c->line->move == NO_MOVE || *word ? NO_FRAME : c->text->moves[c->line->move].held;    /* what follows a moving hold begins when it did */
    const struct frames both_seen[] = { seen, { held, held } }, both_at[] = { at, { held, held } };
    return make_later(c, both_seen, both_at, held == NO_FRAME ? 1 : 2, why);
}
static bool make_later_by(struct change *c, const char *words, char *why) { return shift(c, words, 1, why); }
static bool make_earlier_by(struct change *c, const char *words, char *why) { return shift(c, words, -1, why); }
const struct kind KIND_LATER = { "later", "by how many frames, and on frames also which of them, as in: later 6, or: later 6 at 620-630, or: later 6 at 29.3", AT_KEY_POSE, BY_ITSELF, FEET_IN_TIME, make_later_by };
const struct kind KIND_EARLIER = { "earlier", "by how many frames, and on frames also which of them, as in: earlier 6, or: earlier 6 at 620-630, or: earlier 6 at 29.3", AT_KEY_POSE, BY_ITSELF, FEET_IN_TIME, make_earlier_by };

/* ---- moving-hold: that of a written move, longer or shorter ---- */

static bool make_moving_hold(struct change *c, const char *words, char *why)
{
    int by, end = 0;
    if (sscanf(words, " %d %n", &by, &end) != 1 || !end || words[end] || !by) return refuse(why, "moving-hold needs %s", c->kind->needs);
    int held = c->line->move == NO_MOVE ? NO_FRAME : c->text->moves[c->line->move].held;
    if (held == NO_FRAME) return refuse(why, "moving-hold needs a written move with a line moving-hold; for any other frames say time, as in: time 620-630 to 620-642");
    struct frames seen = { c->when.key, held }, at = { c->when.key, held + by };
    return make_later(c, &seen, &at, 1, why);
}
const struct kind KIND_MOVING_HOLD = { "moving-hold", "by how many frames it is to be longer, as in: moving-hold 12; below 0 it is shorter", INTO_THE_NEXT, BY_ITSELF, FEET_IN_TIME, make_moving_hold };
