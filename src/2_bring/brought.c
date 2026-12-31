/* brought.c: one dancer in one outfit in some frames of her dance, as a clip of hers has them that was made elsewhere.
 * In:     she and her dance; the same character in the earlier project's form, with that clip; which of its frames goes with the dance's first
 * Out:    her dance with the clip's keys, bone by bone by their names; what stays as it was
 * Test:   tests/2_bring/test_bring.c
 *
 * Where all of the clip is there its keys are taken bit by bit. The shapes of her face are never taken: those come from the text of faces. */
#include "brought.h"
#include "in_the_room.h"
#include "memory.h"
#include <windows.h>
#include <math.h>
#include <string.h>

static const double BUILT_ALIKE = 1e-5;           /* m, and of a turn's numbers; what lies nearer was only written down twice */
static const double HARDLY = 0.001;               /* m, and of a turn's numbers, about a tenth of a degree: nobody sees less */

bool leaves_it(const struct leaves *l, const char *bone)
{
    for (int i = 0; i < l->count; i++) if (name_fits(bone, l->bones[i])) return true;
    return false;
}

static bool is_built_alike(const struct file_bone *a, const struct file_bone *b)
{
    const float *one = (const float *)&a->built, *other = (const float *)&b->built;
    bool alike = !strcmp(a->name, b->name) && a->parent == b->parent;
    for (size_t i = 0; alike && i < sizeof a->built / sizeof *one; i++) alike = fabs(one[i] - other[i]) <= BUILT_ALIKE;
    return alike;
}
static bool has_same_bones(const struct character *her, const struct character *theirs, char *why)
{
    if (her->bone_count != theirs->bone_count) return refuse(why, "it has %u bones, and she has %u.", theirs->bone_count, her->bone_count);
    for (uint32_t i = 0; i < her->bone_count; i++) if (!is_built_alike(&her->bones[i], &theirs->bones[i]))
        return refuse(why, "its bone %s is not her %s, or is built otherwise.", theirs->bones[i].name, her->bones[i].name);
    return true;
}

static bool is_of_her_pose(const struct track *t) { return t->head.moves <= TRACK_SCALE; }
static const struct track *track_among(const struct clip *clip, const struct file_track *head, uint32_t from, uint32_t until)
{
    for (uint32_t i = until; i-- > from;) if (clip->tracks[i].head.moves == head->moves && clip->tracks[i].head.target == head->target) return &clip->tracks[i];
    return NULL;
}
static const struct track *track_for(const struct clip *clip, const struct file_track *head) { return track_among(clip, head, 0, clip->track_count); }    /* its own before one that it borrows; NULL if there is neither */
static const float *key_at(const struct track *t, int f) { return t->keys + (t->head.keys == 1 ? 0 : f * (size_t)track_numbers(t->head.moves)); }

/* Whether the clip of another outfit has a bone there otherwise than that of the default outfit, in the frames that are brought. */
static bool goes_its_own_way(const struct brought *b, const struct track *own)
{
    const struct track *borrowed = track_among(b->clip, &own->head, 0, b->clip->borrowed);
    if (!borrowed) return true;
    for (int f = b->of.first - b->earlier; f <= b->of.last - b->earlier; f++) for (uint32_t k = 0; k < track_numbers(own->head.moves); k++) if (fabs(key_at(own, f)[k] - key_at(borrowed, f)[k]) > HARDLY) return true;
    return false;
}

/* What moves her in the one has to move her in the other. In another outfit what goes its own way in the clip needs a movement of its own in the dance as well, as it would get that of the default outfit. */
static bool moves_the_same(const struct brought *b, char *why)
{
    static const char *const WHAT[] = { "a place", "a turn", "a size" };
    const struct clip *dance = &b->dance->clip;
    for (int back = 0; back < 2; back++) {
        const struct clip *a = back ? b->clip : dance;
        for (uint32_t i = back ? a->borrowed : 0; i < a->track_count; i++) {
            const struct track *t = &a->tracks[i];
            if (!is_of_her_pose(t) || leaves_it(b->leaves, b->her.her->bones[t->head.target].name)) continue;
            if (back ? track_among(dance, &t->head, dance->borrowed, dance->track_count) || !goes_its_own_way(b, t) : track_for(b->clip, &t->head) != NULL) continue;
            return refuse(why, "%s has %s of its own for %s, and %s has not.", back ? "the clip" : "the dance", WHAT[t->head.moves], b->her.her->bones[t->head.target].name, back ? "the dance" : "the clip");
        }
    }
    return true;
}

bool brought_begin(struct brought *b, const struct character *her, struct dance *dance, const struct earlier *from, const struct skeleton *like, struct frames of, int earlier, const struct leaves *leaves, bool in_the_room, char why[REASON_ROOM])
{
    const struct clip *clip = &from->her.clips[from->dance];
    const int count = of.last - of.first + 3;     /* with one on either side */
    struct danced clips_own;
    *b = (struct brought){ .dance = dance, .clip = clip, .of = of, .earlier = earlier, .leaves = leaves };
    if (!has_same_bones(her, &from->her, why)) return false;
    if (clip->rate != dance->clip.rate) return refuse(why, "clip %s has %g frames a second, and the dance %g.", from->clips[from->dance].head->name, clip->rate, dance->clip.rate);
    if (of.first < earlier || of.last - earlier >= (int)clip->frames) return refuse(why, "clip %s has frames 0 to %d, and its frames %d to %d are asked for.", from->clips[from->dance].head->name, (int)clip->frames - 1, of.first - earlier, of.last - earlier);
    if (!body_open(&b->her, her, &dance->clip, like, why) || !body_open(&b->theirs, her, clip, like, why) || !moves_the_same(b, why)) return false;
    body_take(&b->her, of.first - 1, count, &b->was);
    body_take(&b->theirs, of.first - 1 - earlier, count, &b->to);
    danced_copy(&b->goes, &b->was, 0, count);
    if (in_the_room) danced_copy(&clips_own, &b->to, 0, count);
    for (int i = 0; i < b->her.s.count; i++) {    /* what stays goes over into itself */
        if (!leaves_it(leaves, her->bones[i].name)) continue;
        for (int f = 0; f < count; f++) {
            const struct on_parent *was = &danced_at(&b->was, f)[i];
            struct on_parent *to = &danced_at(&b->to, f)[i];
            if (b->was.placed[i]) to->place = was->place;
            if (b->was.turned[i]) to->turn = was->turn;
        }
    }
    if (in_the_room) {
        b->is_set = room_for(b->her.s.count, sizeof *b->is_set);
        chest_in_the_room(&clips_own, &b->to, b->is_set);
        danced_free(&clips_own);
    }
    for (uint32_t i = dance->clip.borrowed; i < dance->clip.track_count; i++) if (is_of_her_pose(&dance->clip.tracks[i])) b->left += leaves_it(leaves, her->bones[dance->clip.tracks[i].head.target].name);
    return true;
}

void brought_lead(struct brought *b, const struct way *way, struct way_told told[SIDES])
{
    b->small_ones = small_learn(&b->her);
    way_lead(way, &b->her, b->small_ones, &b->was, &b->to, &b->goes, told);
}

/* The key of one frame: the clip's own where all of it is there, and on the way what lies between. */
static void key_now(const struct brought *b, const struct way *way, const struct track *was, const struct track *clip, int f, float key[4])
{
    const int nth = f - b->of.first + 1, bone = (int)was->head.target;
    const float *theirs = key_at(clip, f - b->earlier), *hers = key_at(was, f);
    memcpy(key, theirs, track_numbers(was->head.moves) * sizeof *key);
    if (way->share[nth] == 1 && !(b->is_set && b->is_set[bone] && was->head.moves == TRACK_TURN)) return;
    if (was->head.moves == TRACK_TURN) {
        const struct quat q = near_to(danced_at(&b->goes, nth)[bone].turn, (struct quat){ hers[0], hers[1], hers[2], hers[3] });
        key[0] = (float)q.x, key[1] = (float)q.y, key[2] = (float)q.z, key[3] = (float)q.w;
    } else if (was->head.moves == TRACK_POSITION) {
        const struct vec p = danced_at(&b->goes, nth)[bone].place;
        key[0] = (float)p.x, key[1] = (float)p.y, key[2] = (float)p.z;
    } else for (int k = 0; k < 3; k++) key[k] = (float)(hers[k] + (theirs[k] - hers[k]) * way->share[nth]);
}

void brought_store(const struct brought *b, const struct way *way, struct tracks *tracks)
{
    const struct clip *now = &b->dance->clip;
    for (uint32_t i = now->borrowed; i < now->track_count; i++) {
        const struct track was = now->tracks[i];  /* its keys as they are now: the place where they are kept changes once one is another */
        const size_t each = track_numbers(was.head.moves);
        if (!is_of_her_pose(&was) || leaves_it(b->leaves, b->her.her->bones[was.head.target].name)) continue;
        const struct track *clip = track_for(b->clip, &was.head);
        float *keys = NULL, key[4];
        for (int f = b->of.first; f <= b->of.last; f++) {
            key_now(b, way, &was, clip, f, key);
            if (!keys && !memcmp(key, key_at(&was, f), each * sizeof *key)) continue;
            if (!keys) keys = tracks_keys(tracks, (int)was.head.target, was.head.moves);
            memcpy(keys + f * each, key, each * sizeof *key);
        }
    }
}
