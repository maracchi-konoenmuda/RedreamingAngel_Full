/* block.cu: all bones of several dancers in all frames of a stretch, worked out by one launch: a thread for each frame of each of them.
 * In:     how each bone hangs on its parent, in each frame
 * Out:    how each is in the room; or of two dances how far they are apart, frame by frame
 * Test:   tests/shared/test_block.c
 *
 * What is worked out stands in src/shared/block_frame.h, and C reads it too. A thread writes only the bones of its own frame. The block goes over once. If two dances are held against
 * each other all bones stay on the card, and only one short answer for each frame comes back. */
#include "block.h"
#include "kept_room.h"
#include <new>

struct card_block {
    long long bones;
    kept_room<struct on_parent, FETCHED> given_hung;
    kept_room<union bone_matrix, FETCHED> given_is;
    kept_room<struct quat, FETCHED> given_round;
    kept_room<struct on_parent, ON_CARD> hung;
    kept_room<union bone_matrix, ON_CARD> is;
    kept_room<struct quat, ON_CARD> round;
    kept_room<struct block_part, ON_CARD> parts;
    kept_room<int, ON_CARD> parents;
    kept_room<struct frame_apart, ON_CARD> apart;
};

struct card_block *block_begin(long long bones, struct on_parent **hung, union bone_matrix **is, struct quat **round)
{
    card_block *b = new (std::nothrow) card_block();
    if (!b) return NULL;
    b->bones = bones;
    if (!b->given_hung.for_so_many(bones) || !b->given_is.for_so_many(bones) || !b->given_round.for_so_many(bones) || !b->hung.for_so_many(bones) || !b->is.for_so_many(bones) || !b->round.for_so_many(bones)) {
        block_end(b);
        return NULL;
    }
    *hung = b->given_hung.at;
    *is = b->given_is.at;
    *round = b->given_round.at;
    return b;
}

__device__ static int part_of(const struct block_part *parts, int i)    /* there are a dozen at most */
{
    int part = 0;
    while (i >= parts[part].frame + parts[part].frames) part++;
    return part;
}

__global__ void follow_all(const struct block_part *parts, int frames, const int *parents, const struct on_parent *hung, union bone_matrix *is, struct quat *round)
{
    const int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= frames) return;
    const struct block_part *p = &parts[part_of(parts, i)];
    block_follow(p, parents, hung, i - p->frame, is, round);
}

/* The bones of both dances have to be there, so each is worked out by the thread that needs it. */
__global__ void follow_and_hold(const struct block_part *parts, int half, int frames, const int *parents, const struct on_parent *hung, union bone_matrix *is, struct quat *round, struct frame_apart *apart)
{
    const int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i >= frames) return;
    const int part = part_of(parts, i), f = i - parts[part].frame;
    block_follow(&parts[part], parents, hung, f, is, round);
    block_follow(&parts[part + half], parents, hung, f, is, round);
    block_hold(&parts[part], &parts[part + half], hung, is, round, f, &apart[i]);
}

bool block_work(struct card_block *b, const struct block_part *parts, int part_count, const int *parents, int parent_count, struct frame_apart *apart)
{
    const struct block_part *last = &parts[(apart ? part_count / 2 : part_count) - 1];
    const int frames = last->frame + last->frames;
    if (!b->parts.for_so_many(part_count) || !b->parents.for_so_many(parent_count) || (apart && !b->apart.for_so_many(frames))) return false;
    if (failed(cudaMemcpy(b->parts.at, parts, part_count * sizeof *parts, cudaMemcpyHostToDevice)) || failed(cudaMemcpy(b->parents.at, parents, parent_count * sizeof *parents, cudaMemcpyHostToDevice)) ||
        !to_card(b->hung, b->given_hung, b->bones)) return false;
    if (apart) {
        follow_and_hold<<<teams_for(frames), THREADS>>>(b->parts.at, part_count / 2, frames, b->parents.at, b->hung.at, b->is.at, b->round.at, b->apart.at);
        return !failed(cudaGetLastError()) && !failed(cudaMemcpy(apart, b->apart.at, frames * sizeof *apart, cudaMemcpyDeviceToHost));
    }
    follow_all<<<teams_for(frames), THREADS>>>(b->parts.at, frames, b->parents.at, b->hung.at, b->is.at, b->round.at);
    return !failed(cudaGetLastError()) && from_card(b->given_is, b->is, b->bones) && from_card(b->given_round, b->round, b->bones) && !failed(cudaDeviceSynchronize());
}

void block_end(struct card_block *b)
{
    b->given_hung.leave(); b->given_is.leave(); b->given_round.leave();
    b->hung.leave(); b->is.leave(); b->round.leave();
    b->parts.leave(); b->parents.leave(); b->apart.leave();
    delete b;
}
