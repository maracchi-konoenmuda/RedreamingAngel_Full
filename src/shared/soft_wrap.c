/* soft_wrap.c: columns that stand all round a dancer's chest, from her ribs to right over her clothes: where each begins and ends, and how soft she is there.
 * In:     her file, with one outfit, as she was built
 * Out:    the columns; and places as they see them, and back
 * Test:   tests/shared/test_soft_cage.c */
#include "soft_wrap.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const float PILLAR_BEHIND = 0.10f;                    /* m; behind the bone of her spine: so the columns look at her chest from ahead, and at her sides at some 45 degrees */
static const float ROUND_EACH_WAY = 1.25f;                   /* radians; so far to both sides there are columns: to under where the arm hangs on her */
static const float APART = 0.01f;                            /* m from column to column: a quarter of how thick a forearm is. Up her, and round her as far out as TAKEN_AT */
static const float TAKEN_AT = 0.22f;                         /* m from the pillar; between her side, at 0.15, and the furthest of her chest, at 0.28 */
static const float ABOVE_AND_BELOW = 0.05f;                  /* m; so far the columns go beyond what is soft: her skin is drawn along that far, and softness has to come down to 0 within it */
static const float ALREADY_SOFT = 0.1f;                      /* of 1; so much of a point has to go with her chest */
static const float OVER_HER = 0.0015f;                       /* m; so far over her clothes the columns end at least */
static const float STEEPEST = 2.5f;                          /* m further out for each m aside at most, as under a breast: steeper cells would be slivers */
static const float SPOTS_APART = 0.0025f;                    /* m; so near to one another her surface is looked at: four spots from column to column */
static const float ENOUGH = 5e-5f;                           /* m; a spot that is over the columns' end by less than that is not */
enum { SINKINGS = 400, FITS = 400 };                         /* times: found by trying. After so many of the second no spot is out by ENOUGH */
static const float SINKS = 0.0003f;                          /* m each time, to be lifted again by what is under it: so it comes to lie tight in hollows too, as between her chest and her side */
static const float EVENS = 0.02f;                            /* of the way to the mean of its four neighbours, each time: with 0.1 the hollows fill up by up to 2 cm */
static const float FLESH_ON_RIBS = 0.04f;                    /* m; so thick she is taken to be over her ribs, clothes and all, where her chest is not soft. Nothing in her file says so */
static const float GIVES_ON_RIBS = 0.55f;                    /* of 1; so soft that is: that lets it give way by all but nothing of these 4 cm, see FLESH_WAY in pressed_flesh.h; how far it does the cells decide, which push back without end before that */
static const float FADES = 0.045f;                           /* m from the edge over which softness comes up: nearly as far as ABOVE_AND_BELOW */
static const float FADES_ROUND = 0.025f;                     /* m; the same towards her back, where it comes up sooner, as her upper arms lie against her sides there */
static const float SOFT_BESIDE = 0.03f;                      /* m; from her chest to where she is as soft as on her ribs only */
enum { SMOOTHS = 3, FILLS = 2000 };                          /* times each column becomes the mean of those round it; and what is over her chest that of its neighbours, until nothing changes */

struct over { float x, y, out, soft; };                      /* a spot of her surface, as the columns see it */
struct overs { struct over *of; int count; };

/* ---- Places ---- */

struct vector wrap_seen(const struct wrap *w, struct vector built)
{
    const float ahead = built.z - w->behind;
    return (struct vector){ (ROUND_EACH_WAY - atan2f(built.x, ahead)) / w->turn, (built.y - w->lowest) / APART, hypotf(built.x, ahead) };
}
struct vector wrap_built(const struct wrap *w, struct vector seen)
{
    const float round = ROUND_EACH_WAY - seen.x * w->turn;
    return (struct vector){ sinf(round) * seen.z, w->lowest + seen.y * APART, cosf(round) * seen.z + w->behind };
}

float wrap_between(const struct wrap *w, const float *of, float x, float y)
{
    const int mx = (int)fminf(fmaxf(x, 0), (float)(w->wide - 2)), my = (int)fminf(fmaxf(y, 0), (float)(w->high - 2));
    const float *low = &of[my * w->wide + mx], *high = low + w->wide, a = x - (float)mx, b = y - (float)my;
    const float one = a > b ? low[0] + a * (low[1] - low[0]) + b * (high[1] - low[1]) : low[0] + b * (high[0] - low[0]) + a * (high[1] - high[0]);
    const float other = a + b < 1 ? low[0] + a * (low[1] - low[0]) + b * (high[0] - low[0]) : high[1] + (1 - a) * (high[0] - high[1]) + (1 - b) * (low[1] - high[1]);
    return fminf(one, other);
}

/* ---- Her surface ---- */

static bool take_spot(const struct wrap *w, struct overs *o, struct vector at, float soft)
{
    const struct vector seen = wrap_seen(w, at);
    if (seen.x < 0 || seen.y < 0 || seen.x > (float)(w->wide - 1) || seen.y > (float)(w->high - 1)) return false;
    o->of = more_room(o->of, o->count, sizeof *o->of);
    o->of[o->count++] = (struct over){ seen.x, seen.y, seen.z, soft };
    return true;
}
static void take_triangle(const struct wrap *w, struct overs *o, const struct vector at[3], const float soft[3])
{
    float longest = 0;
    for (int i = 0; i < 3; i++) longest = fmaxf(longest, vector_length(way_between(at[i], at[(i + 1) % 3])));
    const int steps = (int)fmaxf(ceilf(longest / SPOTS_APART), 1);
    /* NOT RIGHT: b is taken of what a leaves, so a strip along the edge from corner 1 to 2 is not looked at, how soft a spot is does not quite go with where it is, and a spot beside the columns gives its own
     * to the one before it. To mend it lays the cage up to 18 mm further out at its lower edge, and 1 to 10 where she is soft: every dent of a dance comes out a little different then. */
    for (int i = 0; i <= steps; i++) for (int k = 0; k + i <= steps; k++) {
        const float a = (float)i / (float)steps, b = (float)k / (float)steps;
        take_spot(w, o, mix_vectors(mix_vectors(at[0], at[1], a), at[2], a < 1 ? b : 0), 0);
        const float c = 1 - a - b;
        if (!o->count) continue;
        o->of[o->count - 1].soft = a * soft[1] + b * soft[2] + c * soft[0];
    }
}

/* Calls take for each triangle of which all corners go mostly with her trunk; or, with w NULL, finds how far what is soft reaches up and down. */
static void take_her(const struct wrap *w, struct overs *o, const struct sorted *s, const struct matrix *built, float *least, float *most)
{
    static const float MOSTLY = 0.5f;                        /* of 1: a triangle belongs to what each of its corners goes with by more than that */
    for (uint32_t i = 0; i < s->her->part_count; i++) {
        const struct part *part = &s->her->parts[i];
        if (!part->shown) continue;
        struct vector *at = room_for(part->head->vertices, sizeof *at);
        float *trunk = room_for(part->head->vertices, sizeof *trunk), *soft = room_for(part->head->vertices, sizeof *soft);
        for (uint32_t v = 0; v < part->head->vertices; v++) {
            struct pull pulls[4];
            at[v] = place_pulled(built, pulls, pulls_of(part, v, pulls));
            trunk[v] = share_whose(s, part, v, OF_TRUNK), soft[v] = share_of_chest(s, part, v);
            if (soft[v] >= ALREADY_SOFT) *least = fminf(*least, at[v].y), *most = fmaxf(*most, at[v].y);
        }
        for (uint32_t k = 0; w && k < part->head->patches; k++) {
            if (!is_seen(s, &part->patches[k])) continue;
            for (uint32_t t = part->patches[k].first; t + 2 < part->patches[k].first + part->patches[k].count; t += 3) {
                const uint32_t *n = &part->indices[t];
                if (!(trunk[n[0]] > MOSTLY && trunk[n[1]] > MOSTLY && trunk[n[2]] > MOSTLY)) continue;
                take_triangle(w, o, (struct vector[3]){ at[n[0]], at[n[1]], at[n[2]] }, (float[3]){ soft[n[0]], soft[n[1]], soft[n[2]] });
            }
        }
        free(at), free(trunk), free(soft);
    }
}

/* ---- Where the columns end ---- */

static int columns(const struct wrap *w) { return w->wide * w->high; }

/* Of the up to four columns beside that one: the mean. */
static float mean_beside(const struct wrap *w, const float *of, int x, int y)
{
    float sum = 0;
    int count = 0;
    if (x > 0) sum += of[y * w->wide + x - 1], count++;
    if (x < w->wide - 1) sum += of[y * w->wide + x + 1], count++;
    if (y > 0) sum += of[(y - 1) * w->wide + x], count++;
    if (y < w->high - 1) sum += of[(y + 1) * w->wide + x], count++;
    return sum / (float)count;
}
static void even_out(const struct wrap *w, float *of, float by)
{
    for (int y = 0; y < w->high; y++) for (int x = 0; x < w->wide; x++) of[y * w->wide + x] += by * (mean_beside(w, of, x, y) - of[y * w->wide + x]);
}
/* No column ends further in than one beside it by more than that. */
static void not_steeper(const struct wrap *w, float *of, float most)
{
    for (int back = 0; back < 2; back++) for (int i = 0; i < columns(w); i++) {    /* once from each end: so it gets from every column to every other */
        const int n = back ? columns(w) - 1 - i : i, y = n / w->wide, x = n % w->wide, before = back ? 1 : -1;
        if (x + before >= 0 && x + before < w->wide) of[n] = fmaxf(of[n], of[n + before] - most);
        if (y + before >= 0 && y + before < w->high) of[n] = fmaxf(of[n], of[n + before * w->wide] - most);
    }
}
/* Lifts the four columns round a spot, each by how near it is, until the spot is OVER_HER under them. How far that was at most. */
static float lift(const struct wrap *w, float *of, const struct overs *o)
{
    float most = 0;
    for (int i = 0; i < o->count; i++) {
        const struct over *p = &o->of[i];
        const float left = p->out + OVER_HER - wrap_between(w, of, p->x, p->y);
        if (left <= 0) continue;
        const int mx = (int)fminf(p->x, (float)(w->wide - 2)), my = (int)fminf(p->y, (float)(w->high - 2));
        const float a = p->x - (float)mx, b = p->y - (float)my, by[4] = { (1 - a) * (1 - b), a * (1 - b), (1 - a) * b, a * b };
        const float lifts = left / (by[0] * by[0] + by[1] * by[1] + by[2] * by[2] + by[3] * by[3]);
        for (int k = 0; k < 4; k++) of[(my + k / 2) * w->wide + mx + k % 2] += lifts * by[k];
        most = fmaxf(most, left);
    }
    return most;
}

/* As tight as it goes over all that was looked at: first the outermost spot near each column, and then let down, evened out and lifted by turns. chest: gets how soft the outermost spots are. */
static void end_columns(struct wrap *w, const struct overs *o, float *chest)
{
    for (int i = 0; i < o->count; i++) {
        const struct over *p = &o->of[i];
        const int n = (int)(p->y + 0.5f) * w->wide + (int)(p->x + 0.5f);
        if (p->out > w->out[n]) w->out[n] = p->out, chest[n] = p->soft;
    }
    float least = INFINITY;                                  /* where nothing of her is, as in an armhole: no further out than anything of her, until its neighbours draw it along */
    for (int n = 0; n < columns(w); n++) if (w->out[n] > 0) least = fminf(least, w->out[n]);
    bool *none = room_for(columns(w), sizeof *none);
    for (int n = 0; n < columns(w); n++) if (!(w->out[n] > 0)) none[n] = true, w->out[n] = least;
    for (int t = 0; t < FILLS; t++) for (int n = 0; n < columns(w); n++) if (none[n]) w->out[n] = mean_beside(w, w->out, n % w->wide, n / w->wide);
    for (int t = 0; t < SINKINGS; t++) {
        for (int n = 0; n < columns(w); n++) w->out[n] = none[n] ? mean_beside(w, w->out, n % w->wide, n / w->wide) : w->out[n] - SINKS;
        even_out(w, w->out, EVENS);
        lift(w, w->out, o);
        not_steeper(w, w->out, STEEPEST * APART);
    }
    free(none);
    for (int t = 0; t < FITS && lift(w, w->out, o) > ENOUGH; t++);
}

/* ---- Where they begin, and how soft she is ---- */

static float eased_up(float share) { share = fminf(fmaxf(share, 0), 1); return share * share * (3 - 2 * share); }

/* Her ribs lie under what is not soft; and under her chest as if they went on from there. No deeper than the bones by which it hangs on them. */
static void begin_columns(struct wrap *w, const float *chest, float deepest)
{
    for (int n = 0; n < columns(w); n++) w->ribs[n] = w->out[n] - FLESH_ON_RIBS;
    for (int t = 0; t < FILLS; t++) for (int n = 0; n < columns(w); n++) if (chest[n] > 0) w->ribs[n] = mean_beside(w, w->ribs, n % w->wide, n / w->wide);
    for (int t = 0; t < SMOOTHS; t++) even_out(w, w->ribs, 1);
    for (int n = 0; n < columns(w); n++) w->ribs[n] = fminf(chest[n] > 0 ? fmaxf(w->ribs[n], deepest) : w->ribs[n], w->out[n] - FLESH_ON_RIBS);
}

static void soften(struct wrap *w, const float *chest)
{
    float *soft = w->soft;
    memcpy(soft, chest, columns(w) * sizeof *soft);
    not_steeper(w, soft, APART / SOFT_BESIDE);
    for (int t = 0; t < SMOOTHS; t++) even_out(w, soft, 1);
    for (int y = 0; y < w->high; y++) for (int x = 0; x < w->wide; x++) {
        const int from_side = x < w->wide - 1 - x ? x : w->wide - 1 - x, from_end = y < w->high - 1 - y ? y : w->high - 1 - y;
        const float across = eased_up((float)from_side * w->turn * w->out[y * w->wide + x] / FADES_ROUND), up = eased_up((float)from_end * APART / FADES);
        soft[y * w->wide + x] = fminf(fmaxf(soft[y * w->wide + x], GIVES_ON_RIBS), 1) * across * up;
    }
}

bool wrap_lay(struct wrap *w, const struct sorted *s, const struct matrix *built)
{
    float least = INFINITY, most = -INFINITY;
    *w = (struct wrap){ 0 };
    if (s->trunk < 0) return false;
    take_her(NULL, NULL, s, built, &least, &most);
    if (!(most > least)) return false;
    w->behind = bone_place(&built[s->trunk]).z - PILLAR_BEHIND;
    w->lowest = least - ABOVE_AND_BELOW;
    w->high = (int)ceilf((most + ABOVE_AND_BELOW - w->lowest) / APART) + 1;
    w->wide = (int)ceilf(2 * ROUND_EACH_WAY * TAKEN_AT / APART) + 1;
    w->turn = 2 * ROUND_EACH_WAY / (float)(w->wide - 1);
    w->ribs = room_for(columns(w), sizeof *w->ribs), w->out = room_for(columns(w), sizeof *w->out), w->soft = room_for(columns(w), sizeof *w->soft);
    float *chest = room_for(columns(w), sizeof *chest), deepest = INFINITY;
    for (int side = 0; side < 2; side++) if (s->hangs_on[side] >= 0) deepest = fminf(deepest, wrap_seen(w, bone_place(&built[s->hangs_on[side]])).z);
    struct overs overs = { 0 };
    take_her(w, &overs, s, built, &least, &most);
    end_columns(w, &overs, chest);
    begin_columns(w, chest, deepest);
    soften(w, chest);
    free(chest), free(overs.of);
    return true;
}
void wrap_free(struct wrap *w)
{
    free(w->ribs);
    free(w->out);
    free(w->soft);
}
