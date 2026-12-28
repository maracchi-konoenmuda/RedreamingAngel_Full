/* kept_room.h: room on the graphics card and beside it, which is kept from one question to the next, as asking for new room takes longer than most questions.
 * In:     how many things there have to be room for
 * Out:    the room; what was in it before is gone if it had to grow
 * Test:   tests/shared/test_in_body.c */
#pragma once
#include <cuda_runtime.h>
#include <stddef.h>

bool failed(cudaError_t error);              /* keeps the first one, for whoever asks what went wrong */

/* ON_CARD: only the card reaches it. FETCHED: ours, but held where it is, so that the card copies it at full speed. */
enum lies_where { ON_CARD, FETCHED };

template <typename T, lies_where WHERE> struct kept_room {
    T *at;
    size_t room;

    bool for_so_many(size_t count)
    {
        if (count <= room) return true;
        leave();
        size_t bytes = (count + count / 4) * sizeof(T);      /* somewhat more, so that the next question finds enough */
        void *got = NULL;
        if (failed(WHERE == ON_CARD ? cudaMalloc(&got, bytes) : cudaMallocHost(&got, bytes))) return false;
        at = (T *)got;
        room = count + count / 4;
        return true;
    }
    void leave() { if (at) { if (WHERE == ON_CARD) cudaFree(at); else cudaFreeHost(at); } at = NULL; room = 0; }
};

template <typename T> bool to_card(kept_room<T, ON_CARD> &to, const kept_room<T, FETCHED> &from, size_t count) { return !failed(cudaMemcpyAsync(to.at, from.at, count * sizeof(T), cudaMemcpyHostToDevice, 0)); }
template <typename T> bool from_card(kept_room<T, FETCHED> &to, const kept_room<T, ON_CARD> &from, size_t count) { return !failed(cudaMemcpyAsync(to.at, from.at, count * sizeof(T), cudaMemcpyDeviceToHost, 0)); }

/* How many teams of threads it takes for so many things. */
enum { THREADS = 128 };                      /* in a team; what NVIDIA's cards hold ready in one of their cores at a time */
static inline int teams_for(size_t things) { return (int)((things + THREADS - 1) / THREADS); }
