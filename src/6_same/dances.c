/* dances.c: opens two made dances side by side and holds them against each other, by a few launches on the graphics card.
 * In:     the texts of both, and the files that they name in the data folder
 * Out:    of each frame how far the bones are apart, and how many of the stored numbers differ
 * Test:   tests/6_same/test_same.c */
#include "dances.h"
#include "block.h"
#include "memory.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#undef far                                   /* a word of 16-bit Windows */

/* ---- The files ---- */

static bool name_path(const wchar_t *data, const wchar_t *file, wchar_t path[2 * MAX_PATH], char *why)
{
    return _snwprintf_s(path, 2 * MAX_PATH, _TRUNCATE, L"%s/%s", data, file) >= 0 || refuse(why, "the path of %ls is too long.", file);
}
static bool open_dance(const wchar_t *data, const wchar_t *file, const struct character *her, const struct dance *in_default, struct dance *dance, char *why)
{
    wchar_t path[2 * MAX_PATH];
    char because[REASON_ROOM];
    return name_path(data, file, path, why) && (dance_file_open(path, her, in_default, dance, because) || refuse(why, "%ls: %s", file, because));
}
static bool same_words(const wchar_t *a, const wchar_t *b) { return a == b || (a && b && !wcscmp(a, b)); }

static bool open_her(struct dances *d, int dancer, int outfit, const struct side_by_side *in_default, const wchar_t *data, char *why)
{
    const struct dancer_text *who[BOTH] = { &d->texts[ONE]->dancers[dancer], &d->texts[OTHER]->dancers[dancer] };
    const wchar_t *files[BOTH] = { outfit ? who[ONE]->outfit : who[ONE]->file, outfit ? who[OTHER]->outfit : who[OTHER]->file };
    wchar_t path[2 * MAX_PATH];
    char because[REASON_ROOM];
    if (strcmp(who[ONE]->name, who[OTHER]->name) || !same_words(files[ONE], files[OTHER])) return refuse(why, "%s is not the same in both dances: her files have to be the same ones.", who[ONE]->name);
    if (!files[ONE]) return true;            /* she has no such outfit */
    struct side_by_side *s = &d->those[d->count];
    s->dancer = dancer;
    s->outfit = outfit;
    if (!name_path(data, files[ONE], path, why)) return false;
    if (!(outfit ? character_open_outfit(path, &in_default->character, &s->character, because) : character_open(path, &s->character, because))) return refuse(why, "%ls: %s", files[ONE], because);
    for (int k = 0; k < BOTH; k++) {
        if (!open_dance(data, outfit ? who[k]->outfit_dance : who[k]->dance, &s->character, outfit ? &in_default->dances[k] : NULL, &s->dances[k], why)) return false;
        d->frames = d->count || k ? min(d->frames, (int)s->dances[k].clip.frames) : (int)s->dances[k].clip.frames;
    }
    d->count++;
    return true;
}

bool dances_open(struct dances *d, const struct dance_text *one, const struct dance_text *other, const wchar_t *data, char *why)
{
    *d = (struct dances){ .texts = { one, other } };
    if (one->dancer_count != other->dancer_count) return refuse(why, "there are not as many dancers in both dances.");
    for (int i = 0; i < one->dancer_count; i++) {
        const struct side_by_side *in_default = &d->those[d->count];
        for (int outfit = 0; outfit < OUTFITS; outfit++) if (!open_her(d, i, outfit, in_default, data, why)) return false;
    }
    return d->count > 0 || refuse(why, "there is nobody in it.");
}

/* ---- What is stored, frame by frame ---- */

static const float *key_of(const struct track *t, int frame) { return t->keys + (size_t)(t->head.keys == 1 ? 0 : frame) * track_numbers(t->head.moves); }

/* As it is stored, but in doubles: a turn is made 1 long where it is used. What no track moves stays as she was built. */
static void take_frame(const struct character *her, const struct clip *clip, int frame, struct on_parent *to)
{
    for (uint32_t b = 0; b < her->bone_count; b++) {
        const struct placement *p = &her->bones[b].built;
        to[b] = (struct on_parent){ { p->position.x, p->position.y, p->position.z }, { p->turn.x, p->turn.y, p->turn.z, p->turn.w }, { p->scale.x, p->scale.y, p->scale.z } };
    }
    for (uint32_t i = 0; i < clip->track_count; i++) {
        const struct track *t = &clip->tracks[i];
        const float *k = t->head.moves <= TRACK_SCALE ? key_of(t, frame) : NULL;
        if (!k) continue;
        struct on_parent *h = &to[t->head.target];
        if (t->head.moves == TRACK_POSITION) h->place = vec_of_floats(k);
        else if (t->head.moves == TRACK_TURN) h->turn = quat_is(k[0], k[1], k[2], k[3]);
        else h->size = vec_of_floats(k);
    }
}

static void take_face(const struct clip *clip, int frame, float *shapes)
{
    for (uint32_t i = 0; i < clip->track_count; i++) if (clip->tracks[i].head.moves == TRACK_SHAPE) shapes[clip->tracks[i].head.target] = *key_of(&clip->tracks[i], frame);
}
static int faces_apart(const struct side_by_side *s, int first, int last)
{
    const size_t shapes = s->character.shape_count;
    float *face[BOTH] = { room_for(shapes, sizeof(float)), room_for(shapes, sizeof(float)) };
    int others = 0;
    for (int f = first; f <= last; f++) {
        for (int k = 0; k < BOTH; k++) { memset(face[k], 0, shapes * sizeof(float)); take_face(&s->dances[k].clip, f, face[k]); }
        for (size_t i = 0; i < shapes; i++) others += memcmp(&face[ONE][i], &face[OTHER][i], sizeof(float)) != 0;
    }
    for (int k = 0; k < BOTH; k++) free(face[k]);
    return others;
}

/* ---- Both against each other ---- */

static int *parents_of(const struct character *her)
{
    int *parents = room_for(her->bone_count, sizeof *parents);
    for (uint32_t b = 0; b < her->bone_count; b++) parents[b] = her->bones[b].parent;
    return parents;
}

static void hold_frames(struct dances *d, int first, int count, int done)    /* done: how many of the stretch were held before */
{
    struct block b = { 0 };
    int one;
    for (int k = 0; k < BOTH; k++) for (int i = 0; i < d->count; i++) {
        int *parents = parents_of(&d->those[i].character);
        block_add(&b, (int)d->those[i].character.bone_count, parents, false, count);
        free(parents);
    }
    block_room(&b, true);
#pragma omp parallel for schedule(dynamic, 16)
    for (one = 0; one < b.frames; one++) {
        const int part = one / count, f = one % count;
        const struct side_by_side *s = &d->those[part % d->count];
        take_frame(&s->character, &s->dances[part / d->count].clip, first + f, b.hung + block_at(&b, part, f));
    }
    struct frame_apart *apart = room_for((size_t)count * d->count, sizeof *apart);
    block_apart(&b, apart);
    for (int i = 0; i < d->count; i++) memcpy(d->those[i].apart + done, apart + (size_t)i * count, count * sizeof *apart);
    free(apart);
    block_end(&b);
}

void dances_hold(struct dances *d, int first, int last)
{
    enum { AT_ONCE = 1500 };                 /* frames of all dancers in both dances: 1.3 GB on the card. A section fits in one launch, the whole dance takes 8 */
    int i;
#pragma omp parallel for schedule(dynamic, 1)
    for (i = 0; i < d->count; i++) {
        d->those[i].apart = room_for((size_t)last - first + 1, sizeof *d->those[i].apart);
        d->those[i].faces = faces_apart(&d->those[i], first, last);
    }
    for (int f = first; f <= last; f += AT_ONCE) hold_frames(d, f, min(AT_ONCE, last - f + 1), f - first);
}
