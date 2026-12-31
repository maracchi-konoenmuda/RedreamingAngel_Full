/* earlier.c: reads a character's file of the earlier project, and says what of it stays.
 * In:     a .character, .form or .outfit file of that project, and what the names of certain clips say
 * Out:    what is in it, and what of it stays
 * Test:   tests/0_separate/test_separate.c */
#include "earlier.h"
#include "character_inside.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

_Static_assert(sizeof(struct file_earlier_clip) == 556, "as in the file");

struct form { uint8_t unknown[128]; };            /* a move leads into it as into a state; their numbers go on after the states' */
struct other_form { uint8_t unknown[216]; };
struct gauge { char name[NAME_ROOM]; uint32_t marks; uint8_t unknown[24]; };
struct gauge_mark { uint8_t unknown[24]; };
enum { FORMS, OTHER_FORMS, COUNTS_OF_COMBAT };    /* beside those of states and moves */

enum { GOES_WITH_AT = sizeof(struct file_head) + 2 * NAME_ROOM };    /* the checksum of the default outfit's file, or 0 */

bool earlier_is_outfit(const wchar_t *path)
{
    uint32_t goes_with = 0;
    FILE *file = _wfopen(path, L"rb");
    if (!file) return false;
    bool read = !fseek(file, GOES_WITH_AT, SEEK_SET) && fread(&goes_with, sizeof goes_with, 1, file) == 1;
    fclose(file);
    return read && goes_with;
}

/* What ends the name of a clip belongs to the dance: what stands before that is each dancer's own. */
static bool is_dance(const char *name, const char *dance)
{
    size_t length = strlen(name), end = strlen(dance);
    return length > end && !strcmp(name + length - end, dance);
}

/* Without a frame there is nothing to keep. */
static bool is_asked_for(const struct file_earlier_clip *head, const char *keep)
{
    return keep && head->fights && head->frames && strstr(head->name, keep);
}

/* Of a clip that goes, only where it ends counts: it need not make sense, as clip_read_tracks asks of one that stays. */
static bool pass_tracks(struct earlier_clip *clip, struct reader *r)
{
    clip->tracks = r->next;
    char what[CALLED_ROOM];
    struct track track;
    clip_call(what, clip->head->name);
    for (uint32_t i = 0; i < clip->head->tracks; i++) if (!track_take(&track, what, r)) return false;
    clip->tracks_size = (size_t)(r->next - clip->tracks);
    return true;
}

static bool choose_fate(struct earlier *e, uint32_t number, const struct clip_names *wanted, char *why)
{
    struct earlier_clip *clip = &e->clips[number];
    const struct file_earlier_clip *head = clip->head;
    bool asked_for = is_asked_for(head, wanted->keep);
    clip->fate = asked_for ? STAYS : head->fights ? FIGHTS : head->why_not[0] ? HOLDS_NOTHING : is_dance(head->name, wanted->dance) ? IS_THE_DANCE : STAYS;
    e->asked_for += asked_for;
    clip->number = clip->fate == STAYS ? (int32_t)e->count[STAYS] : -1;
    if (clip->fate == IS_THE_DANCE) {
        if (e->count[IS_THE_DANCE]) return refuse(why, "the names of two clips end in %s: %s and %s.", wanted->dance, e->clips[e->dance].head->name, head->name);
        e->dance = number;
    }
    e->count[clip->fate]++;
    return true;
}

/* The tracks of one that stays, checked as the new file's will be, and joined to those of the default outfit. */
static bool take_tracks(struct earlier *e, const struct earlier *defaults, uint32_t number, char *why)
{
    const struct earlier_clip *from = &e->clips[number];
    char what[CALLED_ROOM];
    clip_call(what, from->head->name);
    struct clip *clip = &e->her.clips[number];
    *clip = (struct clip){ .frames = from->head->frames, .rate = from->head->rate, .length = from->head->length, .goes_round = from->head->goes_round != 0,
                           .leaves_outfit = from->head->leaves_outfit != 0 };
    struct reader tracks = { from->tracks, from->tracks_size, why };
    if (!clip_read_tracks(clip, from->head->tracks, e->her.bone_count, e->her.shape_count, what, &tracks)) return false;
    int32_t like = defaults ? e->her.clips_in_default[number] : -1;
    if (like < 0) return true;
    const struct clip *in_default = &defaults->her.clips[like];
    if (from->fate == STAYS && from->head->use != CLIP_STAND && !clip_is_as_long(clip, in_default)) return true;    /* a movement of its own */
    return outfit_join_clip(&e->her, clip, in_default, what, why);
}

static bool read_clips(struct earlier *e, const struct clip_names *wanted, const struct earlier *defaults, struct reader *r)
{
    if (!(e->clips = calloc((size_t)e->her.clip_count + 1, sizeof *e->clips))) return refuse(r->why, "there is no memory for it.");
    for (uint32_t i = 0; i < e->her.clip_count; i++) {
        struct earlier_clip *clip = &e->clips[i];
        const struct file_earlier_clip *head = clip->head = take(r, 1, sizeof *head, "a clip");
        if (!head) return false;
        if (!ends(head->name, sizeof head->name) || !ends(head->why_not, sizeof head->why_not)) return refuse(r->why, "a clip has no proper name.");
        if (!pass_tracks(clip, r) || !choose_fate(e, i, wanted, r->why)) return false;
        int32_t like = defaults ? e->her.clips_in_default[i] : -1;
        if (like >= 0 && defaults->clips[like].fate != clip->fate) return refuse(r->why, "clip %s goes in one outfit and stays in the other.", head->name);
        if ((clip->fate == STAYS || clip->fate == IS_THE_DANCE) && !take_tracks(e, defaults, i, r->why)) return false;
    }
    if (!e->count[IS_THE_DANCE]) return refuse(r->why, "it holds no dance: no clip's name ends in %s.", wanted->dance);
    for (uint32_t i = 0; i < e->her.clip_count; i++) {
        int32_t then = e->clips[i].head->then;
        if (e->clips[i].fate == STAYS && then != -1 && (then < 0 || (uint32_t)then >= e->her.clip_count || e->clips[then].fate != STAYS))
            return refuse(r->why, "clip %s stays, but leads into one that does not.", e->clips[i].head->name);
    }
    return true;
}

/* A state stays if its clip does. */
static bool number_states(struct earlier *e, char *why)
{
    const struct rest *rest = &e->rest;
    if (!(e->states = malloc(((size_t)rest->state_count + 1) * sizeof *e->states))) return refuse(why, "there is no memory for it.");
    int32_t count = 0;
    for (uint32_t i = 0; i < rest->state_count; i++) {
        if (rest->states[i]->clip >= e->her.clip_count) return refuse(why, "state %s has a clip that is not there.", rest->states[i]->name);
        e->states[i] = e->clips[rest->states[i]->clip].fate == STAYS ? count++ : -1;
    }
    for (uint32_t i = 0; i < rest->move_count; i++)
        if (rest->moves[i].from >= rest->state_count || (rest->moves[i].to >= rest->state_count && rest->moves[i].to - rest->state_count >= e->form_count))
            return refuse(why, "a move goes from or to a state that is not there.");
    return true;
}

bool earlier_move_stays(const struct earlier *e, const struct file_move *move)
{
    return e->states[move->from] >= 0 && move->to < e->rest.state_count && e->states[move->to] >= 0;
}

static bool pass_combat(const uint32_t counts[COUNTS_OF_COMBAT], struct reader *r)
{
    static const char WHAT[] = "what belongs to combat";
    if (!take(r, counts[FORMS], sizeof(struct form), WHAT) || !take(r, counts[OTHER_FORMS], sizeof(struct other_form), WHAT)) return false;
    const struct gauge *gauge = take(r, 1, sizeof *gauge, WHAT);
    return gauge && take(r, gauge->marks, sizeof(struct gauge_mark), WHAT);
}

static bool read_rest(struct earlier *e, struct reader *r)
{
    const uint32_t *counts;
    if (!rest_read(&e->rest, e->her.cloth_count, COUNTS_OF_COMBAT, &counts, r)) return false;
    e->form_count = counts[2 + FORMS];
    return pass_combat(counts + 2, r) && rest_ends(r);
}

static bool read_earlier(struct earlier *e, const struct clip_names *wanted, const struct earlier *defaults, struct reader *r)
{
    struct character *her = &e->her;
    const uint32_t *goes_with;
    if (!(her->name = take(r, 2, NAME_ROOM, "its name")) || !(goes_with = take(r, 1, sizeof *goes_with, "its first numbers"))) return false;
    if (!ends(her->name, NAME_ROOM) || !ends(her->name + NAME_ROOM, NAME_ROOM)) return refuse(r->why, "she has no proper name.");
    if (!defaults && *goes_with) return refuse(r->why, "it is an outfit's file; the file of the character it belongs to has to be named before it.");
    if (defaults && (*goes_with != checksum_in_head(defaults->her.file) || strcmp(her->name, defaults->her.name)))
        return refuse(r->why, "it was not made together with the character's file that is named before it.");
    her->defaults = defaults ? &defaults->her : NULL;
    if (!character_read_body(her, r)) return false;
    e->body = (const uint8_t *)her->bones;
    e->body_size = (size_t)(r->next - e->body);
    return read_clips(e, wanted, defaults, r) && read_rest(e, r) && number_states(e, r->why);
}

bool earlier_open(const wchar_t *path, const struct clip_names *wanted, const struct earlier *defaults, struct earlier *e, char why[REASON_ROOM])
{
    struct reader r = { .why = why };
    *e = (struct earlier){ .her.file = file_open(path, &EARLIER_FILE, &r) };
    if (e->her.file && read_earlier(e, wanted, defaults, &r)) return true;
    earlier_close(e);
    return false;
}

void earlier_close(struct earlier *e)
{
    character_close(&e->her);
    rest_free(&e->rest);
    free(e->clips);
    free(e->states);
    *e = (struct earlier){ 0 };
}
