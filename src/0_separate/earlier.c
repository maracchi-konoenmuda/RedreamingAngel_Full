/* earlier.c: reads a character's file of the earlier project, and says what of it stays.
 * In:     a .character, .form or .outfit file of that project, and what the name of the dance's clip ends in
 * Out:    what is in it, and what of it stays
 * Test:   tests/0_separate/test_separate.c */
#include "earlier.h"
#include "character_inside.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const struct file_kind EARLIER_FILE = { "CHARACTR", 26, "a file of the earlier project" };
_Static_assert(sizeof(struct file_earlier_clip) == 556, "as in the file");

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

static bool pass_tracks(struct earlier_clip *clip, struct reader *r)
{
    clip->tracks = r->next;
    for (uint32_t i = 0; i < clip->head->tracks; i++) {
        const struct file_track *track = take(r, 1, sizeof *track, "a clip");
        if (!track) return false;
        uint32_t numbers = track_numbers(track->moves);
        if (!numbers) return refuse(r->why, "clip %s moves something that is not known.", clip->head->name);
        if (!take(r, track->keys, numbers * sizeof(float), "a clip")) return false;
    }
    clip->tracks_size = (size_t)(r->next - clip->tracks);
    return true;
}

static bool choose_fate(struct earlier *e, uint32_t number, const char *dance, char *why)
{
    struct earlier_clip *clip = &e->clips[number];
    const struct file_earlier_clip *head = clip->head;
    clip->fate = head->fights ? FIGHTS : head->why_not[0] ? HOLDS_NOTHING : is_dance(head->name, dance) ? IS_THE_DANCE : STAYS;
    clip->number = clip->fate == STAYS ? (int32_t)e->count[STAYS] : -1;
    if (clip->fate == IS_THE_DANCE) {
        if (e->count[IS_THE_DANCE]) return refuse(why, "the names of two clips end in %s: %s and %s.", dance, e->clips[e->dance].head->name, head->name);
        e->dance = number;
    }
    e->count[clip->fate]++;
    return true;
}

/* The tracks of one that stays, checked as the new file's will be, and joined to those of the default outfit. */
static bool take_tracks(struct earlier *e, const struct earlier *defaults, uint32_t number, char *why)
{
    const struct earlier_clip *from = &e->clips[number];
    char what[CLIP_NAME_ROOM + 8];
    sprintf_s(what, sizeof what, "clip %s", from->head->name);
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

static bool read_clips(struct earlier *e, const char *dance, const struct earlier *defaults, struct reader *r)
{
    if (!(e->clips = calloc((size_t)e->her.clip_count + 1, sizeof *e->clips))) return refuse(r->why, "there is no memory for it.");
    for (uint32_t i = 0; i < e->her.clip_count; i++) {
        struct earlier_clip *clip = &e->clips[i];
        const struct file_earlier_clip *head = clip->head = take(r, 1, sizeof *head, "a clip");
        if (!head) return false;
        if (!ends(head->name, sizeof head->name) || !ends(head->why_not, sizeof head->why_not)) return refuse(r->why, "a clip has no proper name.");
        if (!pass_tracks(clip, r) || !choose_fate(e, i, dance, r->why)) return false;
        int32_t like = defaults ? e->her.clips_in_default[i] : -1;
        if (like >= 0 && defaults->clips[like].fate != clip->fate) return refuse(r->why, "clip %s goes in one outfit and stays in the other.", head->name);
        if ((clip->fate == STAYS || clip->fate == IS_THE_DANCE) && !take_tracks(e, defaults, i, r->why)) return false;
    }
    if (!e->count[IS_THE_DANCE]) return refuse(r->why, "it holds no dance: no clip's name ends in %s.", dance);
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
        if (rest->moves[i].from >= rest->state_count || (rest->moves[i].to >= rest->state_count && rest->moves[i].to - rest->state_count >= rest->form_count))
            return refuse(why, "a move goes from or to a state that is not there.");
    return true;
}

bool earlier_move_stays(const struct earlier *e, const struct file_move *move)
{
    return e->states[move->from] >= 0 && move->to < e->rest.state_count && e->states[move->to] >= 0;
}

static bool read_earlier(struct earlier *e, const char *dance, const struct earlier *defaults, struct reader *r)
{
    struct character *her = &e->her;
    const uint32_t *goes_with;
    if (!(her->name = take(r, 2, NAME_ROOM, "its name")) || !(goes_with = take(r, 1, sizeof *goes_with, "its first numbers"))) return false;
    if (!ends(her->name, NAME_ROOM) || !ends(her->name + NAME_ROOM, NAME_ROOM)) return refuse(r->why, "she has no proper name.");
    if (!defaults && *goes_with) return refuse(r->why, "it is an outfit's file; the file of the character it belongs to has to be named before it.");
    if (defaults && (*goes_with != ((const struct file_head *)defaults->her.file)->checksum || strcmp(her->name, defaults->her.name)))
        return refuse(r->why, "it was not made together with the character's file that is named before it.");
    her->defaults = defaults ? &defaults->her : NULL;
    if (!character_read_body(her, r)) return false;
    size_t shared = defaults ? ((size_t)her->bone_count + her->texture_count + her->shape_count + her->clip_count) * sizeof(int32_t) : 0;
    e->body = (const uint8_t *)goes_with + sizeof *goes_with + COUNTS * sizeof(uint32_t) + shared;
    e->body_size = (size_t)(r->next - e->body);
    return read_clips(e, dance, defaults, r) && rest_read(&e->rest, her->cloth_count, true, r) && number_states(e, r->why);
}

bool earlier_open(const wchar_t *path, const char *dance, const struct earlier *defaults, struct earlier *e, char why[REASON_ROOM])
{
    struct reader r = { .why = why };
    *e = (struct earlier){ .her.file = file_open(path, &EARLIER_FILE, &r) };
    if (e->her.file && read_earlier(e, dance, defaults, &r)) return true;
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
