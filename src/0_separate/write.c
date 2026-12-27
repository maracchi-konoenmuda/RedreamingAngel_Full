/* write.c: puts together the bytes of the new files. The same earlier file always gives the same bytes.
 * In:     an earlier file
 * Out:    the file of her in that outfit, without the clips that go, and the file of her dance in it
 * Test:   tests/0_separate/test_separate.c */
#include "write.h"
#include "character_inside.h"
#include <stdlib.h>
#include <string.h>

/* A new file is never larger than the earlier one: it holds nothing that is not in there, and its clips begin with less. */
static bool begin(struct bytes *b, const struct earlier *e)
{
    *b = (struct bytes){ malloc(((const struct file_head *)e->her.file)->length), sizeof(struct file_head) };
    return b->all != NULL;
}

static void put(struct bytes *b, const void *from, size_t size)
{
    memcpy(b->all + b->size, from, size);
    b->size += size;
}
static void put_number(struct bytes *b, uint32_t number) { put(b, &number, sizeof number); }

static void end(struct bytes *b, const struct file_kind *kind)
{
    struct file_head head = { .version = kind->version, .length = (uint32_t)b->size, .checksum = file_checksum(b->all + sizeof head, b->size - sizeof head) };
    memcpy(head.mark, kind->mark, sizeof head.mark);
    memcpy(b->all, &head, sizeof head);
}

/* Of each of her things, which of the default outfit's it is. The clips have other numbers now. */
static void put_shared(struct bytes *b, const struct earlier *e, const struct earlier *defaults)
{
    const struct character *her = &e->her;
    size_t others = (size_t)her->bone_count + her->texture_count + her->shape_count;
    put(b, her->clips_in_default - others, others * sizeof *her->clips_in_default);    /* the four lists lie one after the other */
    for (uint32_t i = 0; i < her->clip_count; i++) {
        int32_t like = her->clips_in_default[i];
        if (e->clips[i].fate == STAYS) put_number(b, (uint32_t)(like < 0 ? -1 : defaults->clips[like].number));
    }
}

static void put_clips(struct bytes *b, const struct earlier *e)
{
    for (uint32_t i = 0; i < e->her.clip_count; i++) {
        const struct earlier_clip *clip = &e->clips[i];
        const struct file_earlier_clip *from = clip->head;
        if (clip->fate != STAYS) continue;
        struct file_clip head = {
            .use = from->use, .goes_round = from->goes_round, .then = from->then < 0 ? -1 : e->clips[from->then].number,
            .frames = from->frames, .tracks = from->tracks, .rate = from->rate, .length = from->length, .leaves_outfit = from->leaves_outfit,
        };
        memcpy(head.name, from->name, sizeof head.name);
        memcpy(head.plain, from->plain, sizeof head.plain);
        memcpy(head.group, from->group, sizeof head.group);
        put(b, &head, sizeof head);
        put(b, clip->tracks, clip->tracks_size);
    }
}

static void put_rest(struct bytes *b, const struct earlier *e)
{
    const struct rest *rest = &e->rest;
    uint32_t states = 0, moves = 0;
    for (uint32_t i = 0; i < rest->state_count; i++) states += e->states[i] >= 0;
    for (uint32_t i = 0; i < rest->move_count; i++) moves += earlier_move_stays(e, &rest->moves[i]);
    put(b, rest->swing, sizeof *rest->swing);
    put(b, rest->cloths, rest->cloths_size);
    put(b, rest->looking, sizeof *rest->looking);
    put_number(b, states);
    put_number(b, moves);
    put(b, rest->steps, sizeof *rest->steps);
    for (uint32_t i = 0; i < rest->state_count; i++) {
        if (e->states[i] < 0) continue;
        struct file_state state = *rest->states[i];
        state.clip = (uint32_t)e->clips[state.clip].number;
        put(b, &state, sizeof state);
        put(b, rest->states[i] + 1, rest_state_size(rest->states[i]) - sizeof state);
    }
    for (uint32_t i = 0; i < rest->move_count; i++) {    /* the numbers of the states keep their order, so the moves do too */
        if (!earlier_move_stays(e, &rest->moves[i])) continue;
        struct file_move move = rest->moves[i];
        move.from = (uint32_t)e->states[move.from];
        move.to = (uint32_t)e->states[move.to];
        put(b, &move, sizeof move);
    }
}

bool write_character(const struct earlier *e, const struct earlier *defaults, uint32_t goes_with, struct bytes *b)
{
    const struct character *her = &e->her;
    if (!begin(b, e)) return false;
    put(b, her->name, 2 * NAME_ROOM);
    if (defaults) put_number(b, goes_with);
    const uint32_t counts[COUNTS] = { her->bone_count, her->texture_count, her->material_count, her->part_count, her->shape_count, e->count[STAYS], her->cloth_count };
    put(b, counts, sizeof counts);
    if (defaults) put_shared(b, e, defaults);
    put(b, e->body, e->body_size);
    put_clips(b, e);
    put_rest(b, e);
    end(b, defaults ? &OUTFIT_FILE : &CHARACTER_FILE);
    return true;
}

bool write_dance(const struct earlier *e, uint32_t made_for, struct bytes *b)
{
    const struct earlier_clip *dance = &e->clips[e->dance];
    if (!begin(b, e)) return false;
    put(b, &(struct file_dance){ made_for, dance->head->frames, dance->head->tracks, dance->head->rate, dance->head->length, dance->head->leaves_outfit }, sizeof(struct file_dance));
    put(b, dance->tracks, dance->tracks_size);
    end(b, &DANCE_FILE);
    return true;
}

uint32_t bytes_checksum(const struct bytes *made) { return ((const struct file_head *)made->all)->checksum; }

void bytes_free(struct bytes *made)
{
    free(made->all);
    *made = (struct bytes){ 0 };
}
