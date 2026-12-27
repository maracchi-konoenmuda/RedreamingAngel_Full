/* made_up_earlier.h: the made-up characters of tests/5_play in the form of the earlier project: the dance and combat are still in there.
 * In:     who
 * Out:    the bytes of her file, and of that of her Moonlit outfit. What is to be left of them, made_up_dance.h makes up
 *
 * What the real files have and is easily got wrong: clips that go stand before and between those that stay; one both fights and holds nothing; one that fights
 * holds movement, but the file of the default outfit says that it is made for the other one;
 * the outfit has its clips in another order, and one of them with a movement of another length; states and moves of combat stand between the others; a move leads into another form of her. */
#pragma once
#include "../5_play/made_up_dance.h"

static const char DANCE_CLIP[] = "Someone_Together_MadeUp", DANCE_ENDS_IN[] = "_Together_MadeUp";
enum earlier_clip { ATTACK = CLIPS, DODGE, NOTHING, EMPTY, THE_DANCE, EARLIER_CLIPS };    /* beside those that stay */
static const int EARLIER_ORDER[EARLIER_CLIPS] = { ATTACK, WALK, THE_DANCE, NOTHING, STAND, DODGE, STAND_OTHER, TURN, EMPTY };
static const int EARLIER_MOONLIT_ORDER[EARLIER_CLIPS] = { NOTHING, THE_DANCE, TURN, ATTACK, STAND_OTHER, STAND, EMPTY, WALK, DODGE };
static uint32_t earlier_place(const int *order, int clip) { uint32_t i = 0; while (order[i] != clip) i++; return i; }

enum earlier_fault { AS_IT_WAS, LEADS_INTO_COMBAT, TWO_DANCES, STAYS_IN_ONE, STATE_WITHOUT_CLIP, GOES_ON };
static enum earlier_fault earlier_fault;

static void put_earlier_clip(const char *name, const char *why_not, uint32_t use, uint32_t goes_round, uint32_t then, uint32_t frames, uint32_t tracks,
                             uint32_t leaves_outfit, uint32_t fights)
{
    put_words(name, 128);
    put_words(name, 64); put_words("made up", 64); put_words("a button", 64); put_words(why_not, 128);
    put_number(use); put_number(goes_round); put_number(then); put_number(frames); put_number(tracks);
    if (frames) { put_float(60); put_float((frames - 1) / 60.0); }
    else { put_float(0); put_float(0); }
    put_number(leaves_outfit);
    put_words("another", 64); put_float(0.5); put_number(fights); put_number(1);
}

static void put_earlier_clips(int who, const int *order, int moonlit)
{
    for (int i = 0; i < EARLIER_CLIPS; i++) {
        int clip = order[i];
        switch (clip) {
        case ATTACK:
            put_earlier_clip("Attack", moonlit ? "" : "it is made for the other outfit", 5, 0, earlier_place(order, WALK), 2, 2, 0, earlier_fault != STAYS_IN_ONE || !moonlit);
            put_track(0, 1, 2); for (int k = 0; k < 6; k++) put_float(k);
            put_track(3, 0, 1); put_float(1);
            break;
        case DODGE: put_earlier_clip("Dodge", "it is of nobody", 4, 1, UINT32_MAX, 0, 0, 0, 1); break;
        case NOTHING: put_earlier_clip("Nothing", "it holds nothing", 5, 0, earlier_place(order, ATTACK), 0, 0, 0, 0); break;
        case EMPTY: put_earlier_clip(earlier_fault == TWO_DANCES ? "Another_Together_MadeUp" : "Empty", earlier_fault == TWO_DANCES ? "" : "it holds nothing", 1, 0, UINT32_MAX, 2, 0, 0, 0); break;
        case THE_DANCE:
            put_earlier_clip(DANCE_CLIP, "", 5, 0, UINT32_MAX, DANCE_FRAMES, moonlit ? moonlit_dance_tracks(who) : DANCE_TRACKS, moonlit, 0);
            if (moonlit) put_moonlit_dance_tracks(who);
            else put_dance_tracks(who);
            break;
        default: {
            int then = followed_by(clip);
            if (earlier_fault == LEADS_INTO_COMBAT && clip == TURN) then = ATTACK;
            put_earlier_clip(HER_CLIPS[clip].name, "", HER_CLIPS[clip].use, HER_CLIPS[clip].goes_round, then < 0 ? UINT32_MAX : earlier_place(order, then),
                             moonlit ? HER_CLIPS[clip].moonlit_frames : HER_CLIPS[clip].frames, moonlit ? HER_CLIPS[clip].moonlit_tracks : HER_CLIPS[clip].tracks, moonlit ? HER_CLIPS[clip].leaves_outfit : 0, 0);
            put_clip_tracks(clip, moonlit);
        }
        }
    }
}

/* The states 0, 2 and 4 stay, and of the moves those with the numbers 1, 3, 6 and 8. */
static void put_earlier_rest(const int *order)
{
    enum { STATES = 6, MOVES = 10, FORMS = 2, OTHER_FORMS = 3, MARKS = 2 };
    put_cloths();
    put_looking();
    put_number(STATES); put_number(MOVES); put_number(FORMS); put_number(OTHER_FORMS);
    put_steps();
    put_state("Idle", earlier_fault == STATE_WITHOUT_CLIP ? EARLIER_CLIPS : earlier_place(order, STAND), 0, 61, 0);
    put_state("Hit", earlier_place(order, ATTACK), 2, 2, 1);
    put_state("Walk_Loop", earlier_place(order, WALK), 2, 3, 0);
    put_state("Dodge", earlier_place(order, DODGE), 2, 0, 0);
    put_state("TurnAround", earlier_place(order, TURN), 5, 2, 0);
    put_state("Empty", earlier_place(order, EMPTY), 2, 2, 0);
    put_move(0, 2, 1); put_move(0, 1, 2); put_move(0, 4, 3); put_move(0, STATES + 1, 4);
    put_move(1, 0, 5);
    put_move(2, 4, 6); put_move(2, 3, 7);
    put_move(4, 0, 8); put_move(4, STATES, 9);
    put_move(5, 0, 10);
    put_counted((FORMS * 128 + OTHER_FORMS * 216) / 4);
    put_words("Sharpness", 64); put_number(MARKS); put_counted(24 / 4 + MARKS * 24 / 4);
    if (earlier_fault == GOES_ON) put_number(0);
}

static uint32_t build_earlier(int who)
{
    file_size = 20;
    put_names(who, "Default");
    put_number(0);
    put_counts(EARLIER_CLIPS);
    put_body(who, 1, NO_FAULT);
    put_earlier_clips(who, EARLIER_ORDER, 0);
    put_earlier_rest(EARLIER_ORDER);
    return close_file("CHARACTR", 26);
}

static uint32_t build_earlier_outfit(int who, uint32_t goes_with)
{
    file_size = 20;
    put_names(who, "Moonlit");
    put_number(goes_with);
    put_moonlit_counts(EARLIER_CLIPS);
    for (int i = 0; i < EARLIER_CLIPS; i++) put_number(earlier_place(EARLIER_ORDER, EARLIER_MOONLIT_ORDER[i]));
    put_moonlit_body(who, 1);
    put_earlier_clips(who, EARLIER_MOONLIT_ORDER, 1);
    put_earlier_rest(EARLIER_MOONLIT_ORDER);
    return close_file("CHARACTR", 26);
}
