/* movement.c: a movement as it is stored: a .motion, on the skeleton of a figure that is not in the dance.
 * In:     the file
 * Out:    how the bones go in some of its frames; and the bytes of a new file, in which these frames are others and all else is the same bit by bit
 * Test:   tests/2_carry/test_carry.c */
#include "movement.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char MARK[] = "MOTION01";
struct movement_head { char mark[8]; uint32_t frames; float rate; uint32_t bones, shapes; };
_Static_assert(sizeof(struct movement_head) == 24, "as in the file");
enum { NUMBERS = 7 };                       /* of a bone in a frame */
enum { MOST_FRAMES = 1 << 20, MOST_IN_IT = 4096 };    /* four hours; and more bones or shapes than anybody has */

static size_t size_of_bone(const struct movement *f) { return NAME_ROOM + (size_t)f->frames * NUMBERS * sizeof(float); }

static float *keys_at(const struct movement *movement, int bone, int frame)
{
    return (float *)(movement->bytes + sizeof(struct movement_head) + movement->bones[bone] * size_of_bone(movement) + NAME_ROOM) + (size_t)frame * NUMBERS;
}

static bool read_whole(const wchar_t *path, struct movement *f, char *why)
{
    FILE *file = _wfopen(path, L"rb");
    if (!file) return refuse(why, "it cannot be opened.");
    long long size = !_fseeki64(file, 0, SEEK_END) ? _ftelli64(file) : 0;
    _fseeki64(file, 0, SEEK_SET);
    f->size = size > 0 ? (size_t)size : 0;
    f->bytes = room_for(f->size, 1);
    bool whole = fread(f->bytes, 1, f->size, file) == f->size;
    fclose(file);
    return whole || refuse(why, "it cannot be read whole.");
}

static bool find_bones(struct movement *f, const struct skeleton *s, char *why)
{
    f->bones = room_for(s->count, sizeof *f->bones);
    for (int i = 0; i < s->count; i++) f->bones[i] = -1;
    for (int k = 0; k < f->bone_count; k++) {
        const char *name = (const char *)f->bytes + sizeof(struct movement_head) + k * size_of_bone(f), *body;
        if (!memchr(name, 0, NAME_ROOM)) return refuse(why, "a bone in it has no proper name.");
        body = name_on_body(name);
        int bone = carries_all_of_her(name) ? s->is[HIPS] : skeleton_find(s, body ? body : name);
        if (bone < 0) return refuse(why, "it moves %s, which the skeleton that it is stored on has not.", name);
        f->bones[bone] = k;
    }
    for (int part = 0; part < PARTS_OF_BODY; part++) if (f->bones[s->is[part]] < 0) return refuse(why, "it does not move %s.", s->names[s->is[part]]);
    return true;
}

int movement_frames(const wchar_t *path)
{
    struct movement_head head = { 0 };
    FILE *file = _wfopen(path, L"rb");
    if (!file) return 0;
    bool right = fread(&head, sizeof head, 1, file) == 1 && !memcmp(head.mark, MARK, sizeof head.mark) && head.frames <= MOST_FRAMES;
    fclose(file);
    return right ? (int)head.frames : 0;
}

bool movement_open(const wchar_t *path, const struct skeleton *s, struct movement *f, char why[REASON_ROOM])
{
    *f = (struct movement){ 0 };
    bool right = read_whole(path, f, why);
    const struct movement_head *head = (const struct movement_head *)f->bytes;
    right = right && ((f->size >= sizeof *head && !memcmp(head->mark, MARK, sizeof head->mark)) || refuse(why, "it is no movement file."));
    right = right && ((head->frames && head->frames <= MOST_FRAMES && head->bones <= MOST_IN_IT && head->shapes <= MOST_IN_IT) || refuse(why, "its numbers make no sense."));
    if (right) {
        f->frames = (int)head->frames;
        f->bone_count = (int)head->bones;
        size_t size = sizeof *head + f->bone_count * size_of_bone(f) + head->shapes * (NAME_ROOM + f->frames * sizeof(float));
        right = (f->size == size || refuse(why, "it is not whole.")) && (head->rate == FRAMES_A_SECOND || refuse(why, "it has %g frames a second, and %d are needed.", head->rate, FRAMES_A_SECOND))
             && find_bones(f, s, why);
    }
    if (!right) movement_close(f);
    return right;
}

void movement_close(struct movement *f)
{
    free(f->bytes);
    free(f->bones);
    *f = (struct movement){ 0 };
}

void movement_take(const struct movement *movement, const struct skeleton *s, int first, int count, struct moves *m)
{
    moves_begin(m, s, count);
    for (int i = 0; i < s->count; i++) {
        if (movement->bones[i] < 0) continue;
        struct vec *place = moves_place(m, s, i);
        struct quat *turn = moves_turn(m, s, i);
        for (int f = 0; f < count; f++) {
            const float *k = keys_at(movement, i, max(0, min(first + f, movement->frames - 1)));
            place[f] = (struct vec){ k[0], k[1], k[2] };
            turn[f] = unit_quat((struct quat){ k[3], k[4], k[5], k[6] });
        }
    }
}

void movement_put(struct movement *movement, const struct skeleton *s, int first, const struct moves *m, const bool *moved)
{
    for (int i = 0; i < s->count; i++) {
        if (movement->bones[i] < 0 || !moved[i]) continue;
        for (int f = 0; f < m->frames; f++) {
            float *k = keys_at(movement, i, first + f);
            struct vec p = place_of(s, m, i, f);
            struct quat t = turn_in(s, m, i, f);
            const double numbers[NUMBERS] = { p.x, p.y, p.z, t.x, t.y, t.z, t.w };
            for (int n = 0; n < NUMBERS; n++) k[n] = (float)numbers[n];
        }
    }
}
