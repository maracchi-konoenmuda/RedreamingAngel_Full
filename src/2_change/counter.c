/* counter.c: the kind of change that has chest and hips work against each other, as the game's animators have it where hips sway or pop: as one side of the hips goes up, that shoulder goes down,
 *         and the chest turns further on the hips than it did. It may also lean to one side by more or less than it did all the while.
 * In:     how far hips and chest tilt and turn in the frames of the line, each against its own middle over a while
 * Out:    back, shoulders, neck and head turned otherwise, and the hips if they are asked for. As she tilts against the hips the back bends as an S, so that the head stays nearly where it was; as she leans it goes to that side with her. The face goes
 *         along by a quarter only. Hands stay where they were on the stage, or with the body where they are close to it. Her feet stay
 * Test:   tests/2_change/test_change_counter.c
 *
 * Only what of the chest goes along with the hips is turned the other way about; what it does by itself, such as a lean into a reach, stays. */
#include "kinds.h"
#include "bend.h"
#include "memory.h"
#include "said_words.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { A_WHILE = 90, SEEN_AROUND = 2 * A_WHILE };       /* frames; 1.5 s, longer than a sway from side to side and shorter than a pose is kept: tilts and turns count against the middle of that */
static const double MOST_HIPS = 12, MOST_TILT = 20, MOST_TURN = 25;    /* degrees more or less than before; from half of it on more and more is held back, as a back does. A lean comes on top of the tilt */
static const double SHOULDERS_GIVE = 0.4;               /* of each degree by which the line of the shoulders tips, as in the game's own dance: one goes up and the other down, and the back gives the rest */

struct asked { double hips, tilt, turn, lean; bool is_hips, is_tilt, is_turn, is_lean; };    /* so many times as far; so many degrees against each one of the hips, or along with them if it is less than 0; so many times as far; so many degrees, her left shoulder up */
struct way_of_going { double hips, chest, turn, lean; };   /* radians: how far her own left side is up at hips and shoulders, the chest turned on the hips, and how far she leans besides */

/* ---- How she goes ---- */

static double side_is_up(const struct skeleton *s, struct quat round, int bone)
{
    static const struct vec OWN_LEFT = { -1, 0, 0 };     /* of who faces the audience, as she was built */
    return asin(limit(turn_vec(both(round, back(s->round[bone])), OWN_LEFT).y, -1, 1));
}
static double faces(const struct posed *p, int part) { return body_faces(p->s, p->round[p->s->is[part]], p->s->is[part]); }

/* Of each frame of the line, how far she is off the middle of a while. */
static struct way_of_going *off_the_middle(const struct change *c)
{
    const struct skeleton *s = &c->her->s;
    const int all = c->count + 2 * SEEN_AROUND, hips = s->is[HIPS], chest = s->is[SPINE2];
    struct way_of_going *goes = room_for(all, sizeof *goes), *off = room_for(c->count, sizeof *off);
    for (int f = 0; f < all; f++) {
        struct danced one;
        const bool is_own = change_frame(c, c->when.all.first + f - SEEN_AROUND, &one);
        const struct quat of_hips = danced_round(&one, 0, hips), of_chest = danced_round(&one, 0, chest);
        goes[f] = (struct way_of_going){ side_is_up(s, of_hips, hips), side_is_up(s, of_chest, chest), same_round(body_faces(s, of_chest, chest) - body_faces(s, of_hips, hips)) };
        if (is_own) danced_free(&one);
    }
    for (int f = 0; f < c->count; f++) {
        struct way_of_going middle = { 0 };
        double counted = 0;
        for (int k = -SEEN_AROUND; k <= SEEN_AROUND; k++) {
            const struct way_of_going *at = &goes[f + SEEN_AROUND + k];
            const double counts = exp(-0.5 * k * k / ((double)A_WHILE * A_WHILE));
            middle.hips += at->hips * counts;
            middle.chest += at->chest * counts;
            middle.turn += at->turn * counts;
            counted += counts;
        }
        const struct way_of_going *is_now = &goes[f + SEEN_AROUND];
        off[f] = (struct way_of_going){ is_now->hips - middle.hips / counted, is_now->chest - middle.chest / counted, is_now->turn - middle.turn / counted };
    }
    free(goes);
    return off;
}

/* How many degrees the chest tilts along with each one of the hips. */
static double goes_along(const struct way_of_going *off, int count)
{
    static const double MOST = 2;                    /* where hips hardly tilt the number says nothing, and so may not grow */
    double together = 0, hips = 0;
    for (int f = 0; f < count; f++) { together += off[f].chest * off[f].hips; hips += off[f].hips * off[f].hips; }
    return hips > 0 ? limit(together / hips, -MOST, MOST) : 0;
}

/* ---- Her back and her head ---- */

static double held_back(double by, double most) { return most / DEGREES * tanh(by * DEGREES / most); }
static struct quat tilted(double up, double face, double round)    /* her own left side up, for who faces there, and turned round */
{
    return both(turn_up(round), turn_of((struct vec){ -up * sin(face), 0, -up * cos(face) }));
}
static void turn_to(struct posed *p, int bone, struct quat round) { body_turn(p, bone, both(round, back(p->round[bone]))); }

/* How far down her back the other way goes for each degree of the chest, below 0, so that the head stays over its spot: at SPINE1, and by HALF more at SPINE. That bends the joint between SPINE1 and the chest by nearly twice as much;
 * no joint of a back in the game's own dance is bent by more than 16 degrees, and so the S gets softer as the tilt grows, and the head gives way instead. */
static const double HALF = 0.5;
static double low_down(double tilt)
{
    static const double AT_THE_CHEST = 1.9, MOST_OF_A_JOINT = 10;    /* times the tilt; degrees, besides those by which it is bent already */
    const double all = fabs(tilt) * AT_THE_CHEST;
    return 1 - AT_THE_CHEST * (all > 0 ? held_back(all, MOST_OF_A_JOINT) / all : 1);
}

/* How much of a tip her own shoulders give, and by how much more than that both collarbones have to turn, as they do not begin in one point. */
static double shoulders_give(const struct change *c, const struct posed *p, double *more)
{
    const int *is = p->s->is, left = is[on_side(UPPER_ARM, 0)], right = is[on_side(UPPER_ARM, 1)];
    *more = long_is(minus(p->at[left], p->at[right])) / (long_is(minus(p->at[left], p->at[is[on_side(CLAVICLE, 0)]])) + long_is(minus(p->at[right], p->at[is[on_side(CLAVICLE, 1)]])));
    return change_asks(c, CHANGES_LEFT_ARM) && change_asks(c, CHANGES_RIGHT_ARM) ? SHOULDERS_GIVE : 0;
}

static void turn_otherwise(const struct change *c, struct posed *p, const struct posed *was, struct way_of_going by)
{
    double more;
    const double own = shoulders_give(c, was, &more), tips = by.chest + by.lean, chest = by.chest * (1 - own), lean = by.lean * (1 - own), low = low_down(chest);
    /* Tilted against the hips it is an S. Where she leans, which may be by far more, the S is softer, and the head goes to the side by half as much as a straight back would take it. Turned it is one curve. */
    const struct { int bone; double tilts, leans, turns; } BACK[] = { { SPINE, low - HALF, -0.5, 0.2 }, { SPINE1, low, 0.1, 0.6 }, { SPINE2, 1, 1, 1 } };
    static const double FACE_GOES = 0.25, NECK_TILTS = 0.6;    /* the face stays with who it looks at, though not as if nailed there; a head is turned by itself, and tilted by the neck too */
    const int *is = p->s->is;
    const double face = faces(was, SPINE2);
    const struct quat hips = tilted(by.hips, faces(was, HIPS), 0);
    if (by.hips != 0) turn_to(p, is[HIPS], both(hips, was->round[is[HIPS]]));
    for (int k = 0; k < _countof(BACK); k++) turn_to(p, is[BACK[k].bone], both(tilted(by.hips * (1 - BACK[k].turns) + chest * BACK[k].tilts + lean * BACK[k].leans, face, by.turn * BACK[k].turns), was->round[is[BACK[k].bone]]));
    if (own > 0) for (int side = 0; side < SIDES; side++) turn_to(p, is[on_side(CLAVICLE, side)], both(tilted(chest + lean + tips * own * more, face, by.turn), was->round[is[on_side(CLAVICLE, side)]]));
    if (!change_asks(c, CHANGES_HEAD)) return;
    turn_to(p, is[NECK], both(tilted(tips * NECK_TILTS, face, by.turn), was->round[is[NECK]]));
    turn_to(p, is[HEAD], both(tilted(tips * FACE_GOES, face, by.turn * FACE_GOES), was->round[is[HEAD]]));
}

/* ---- Her hands ---- */

/* How much of a hand goes by the body: all of one that is close to it, none of one that is away. In along: how far up her back it is, 0 at the hips to 1 at the chest. */
static double by_the_body(const struct posed *was, struct vec hand, double *along)
{
    static const double CLOSE = 0.2, AWAY = 0.34;    /* m, from the middle of her back; she is some 15 cm thick there */
    const struct vec from = was->at[was->s->is[HIPS]], up = minus(was->at[was->s->is[SPINE2]], from);
    *along = limit(inner(minus(hand, from), up) / inner(up, up), 0, 1);
    return fades(long_is(minus(hand, plus_times(from, up, *along))), CLOSE, AWAY);
}

/* Gives back by how much the arm falls short, m. The shoulder stays as it was turned: that change_reach has it go along with the arm would undo its share. */
static double put_hand(struct change *c, struct posed *p, const struct posed *was, int side, int f)
{
    static const double STRAIGHT = 0.8, AS_STRAIGHT = 0.19;    /* of an arm's length: from there on it stays more and more as straight as it is, and the hand gives way; else the elbow would jump */
    const struct limb arm = limb_of(p->s, UPPER_ARM, side);
    const int chest = p->s->is[SPINE2];
    const struct vec stays = was->at[arm.end], shoulder = p->at[arm.upper];
    const struct quat went = both(p->round[chest], back(was->round[chest]));
    const struct vec goes = minus(plus_times(p->at[chest], turn_vec(went, minus(stays, was->at[chest])), 1), stays);    /* where it would be if it hung on the chest */
    double along, body = by_the_body(was, stays, &along);
    struct vec to = plus_times(stays, goes, body * along);
    const struct quat round = both(body_share(went, body * along), was->round[arm.end]);
    const double is_long = long_is(minus(was->at[arm.lower], was->at[arm.upper])) + long_is(minus(was->at[arm.end], was->at[arm.lower]));
    const double was_off = long_is(minus(stays, was->at[arm.upper])), off = long_is(minus(to, shoulder)), keeps = eased((was_off / is_long - STRAIGHT) / AS_STRAIGHT);
    to = plus_times(shoulder, minus(to, shoulder), (off + (was_off - off) * keeps) / off);
    const double lacks = limb_reach(p, arm, to);
    p->turn[arm.end] = unit_quat(both(back(p->round[arm.lower]), round));
    posed_follow(p);
    change_follow_arm(c, p, side, f);
    return lacks;
}

/* ---- The line ---- */

static bool read_asked(const char *words, struct asked *a)
{
    char word[16];
    double much;
    int end = 0, said = 0;
    *a = (struct asked){ .hips = 1, .turn = 1 };
    const struct { const char *word; double least, most; double *to; bool *is_said; } WORDS[] = {    /* times, or degrees for one; beyond 3 nothing of what the dancer did is left. Then degrees */
        { "hips", 0, 3, &a->hips, &a->is_hips }, { "tilt", -3, 3, &a->tilt, &a->is_tilt }, { "turn", 0, 3, &a->turn, &a->is_turn }, { "lean", -15, 15, &a->lean, &a->is_lean },
    };
    for (; sscanf(words, " %15s %lf%n", word, &much, &end) == 2 && end; words += end, end = 0, said++) {
        int k = 0;
        while (k < _countof(WORDS) && strcmp(word, WORDS[k].word)) k++;
        if (k == _countof(WORDS) || *WORDS[k].is_said || !(much >= WORDS[k].least && much <= WORDS[k].most)) return false;
        *WORDS[k].to = much;
        *WORDS[k].is_said = true;
    }
    return said && !words[strspn(words, " ")];
}

static bool make_counter(struct change *c, const char *words, char *why)
{
    static const double TOLD = 0.01;                 /* m; a hand that is nearer than that is there */
    struct asked a;
    if (!read_asked(words, &a) || !change_asks(c, CHANGES_CHEST) || a.is_hips != change_asks(c, CHANGES_HIPS)) return refuse(why, "counter needs %s", c->kind->needs);
    struct way_of_going *off = off_the_middle(c), most = { 0 };
    const double along = goes_along(off, c->count);
    double lacks[SIDES] = { 0 };
    struct posed p, was;
    if (a.is_hips) for (int side = 0; side < SIDES; side++) change_ankles(c, side);    /* her feet are to be just where they were, also between two steps */
    posed_begin(&p, &c->her->s);
    posed_begin(&was, &c->her->s);
    for (int f = 0; f < c->count; f++) {
        const struct way_of_going by = {
            held_back(off[f].hips * (a.hips - 1), MOST_HIPS),
            a.is_tilt ? held_back(-off[f].hips * (along + a.tilt * a.hips), MOST_TILT) : 0,
            held_back(off[f].turn * (a.turn - 1), MOST_TURN),
            a.lean / DEGREES,
        };
        posed_of(&was, c->was, f);
        posed_of(&p, c->was, f);
        turn_otherwise(c, &p, &was, by);
        for (int part = HIPS; part <= HEAD; part++) if (part != PELVIS) other_store(&p, c->her->s.is[part], c->to, f);
        for (int side = 0; side < SIDES; side++) if (change_asks(c, CHANGES_LEFT_ARM + side)) lacks[side] = fmax(lacks[side], put_hand(c, &p, &was, side, f));
        most.hips = fmax(most.hips, fabs(by.hips));
        most.chest = fmax(most.chest, fabs(by.chest));
        most.turn = fmax(most.turn, fabs(by.turn));
    }
    posed_end(&p);
    posed_end(&was);
    free(off);
    if (a.is_tilt) change_tell(c, "her shoulders tilted by %.1f degrees along with each one of her hips, and now by %.1f %s, up to %.0f degrees otherwise; ", along, fabs(a.tilt), a.tilt < 0 ? "along" : "against it", most.chest * DEGREES);
    if (a.is_lean) change_tell(c, "she leans by %.1f degrees more, her %s shoulder up; ", fabs(a.lean), a.lean < 0 ? "right" : "left");
    if (a.is_turn) change_tell(c, "her chest turns up to %.0f degrees further; ", most.turn * DEGREES);
    if (a.is_hips) change_tell(c, "her hips tilt up to %.0f degrees further; ", most.hips * DEGREES);
    for (int side = 0; side < SIDES; side++) if (lacks[side] > TOLD) change_tell(c, "HER %s HAND " SAYS_TOO_SHORT " by up to %.0f cm; ", side ? "RIGHT" : "LEFT", lacks[side] * 100);
    return true;
}
const struct kind KIND_COUNTER = { "counter", "chest, better chest,head,arms, and how many degrees her shoulders tilt against each one of the hips, less than 0 if along with them, how many times as far the chest turns on them, or both; and with hips among the parts how many times as far "
                                              "these tilt, all up to 3; and how many degrees she leans besides, up to 15, less than 0 with her right shoulder up, as in: chest,head,arms counter tilt 0.7 turn 1.8 lean -4 or hips,chest,head,arms counter hips 1.4 tilt 0.6", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_counter };
