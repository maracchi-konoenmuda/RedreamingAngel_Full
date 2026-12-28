/* neck.c: how a neck is turned, so that it bends as far as the dancer's.
 * In:     where the dancer's neck points, how their chest and their head are turned
 * Out:    how the neck is turned, against how she stands with her arms held out
 * Test:   tests/2_carry/test_carry.c
 *
 * About its own length a neck is turned halfway between chest and head: the reading has that too stiff. Halfway it would bend too little, though, by a quarter and more: so it bends as the
 * dancer's was read to. How it is held on the whole stays as halfway has it. Read necks reach further forward all the time, as those of people do who stand easy, and hers is not built for that. */
#include "neck.h"
#include "memory.h"
#include <stdlib.h>

static const double WITH_HEAD = 0.5;                         /* of the way from the chest to the head */
static const struct vec AS_BUILT = { 0, 0.9557, 0.2942 };    /* where the neck of the AI model's figure points as it stands; ahead of it is z */

struct quat *neck_turns(const struct vec *points, const struct quat *chest, const struct quat *head, int count)
{
    struct quat *neck = room_for(count, sizeof *neck);
    struct vec *read = room_for(count, sizeof *read), all_read = { 0 }, all_halfway = { 0 };    /* as the chest sees them */
    for (int f = 0; f < count; f++) {
        neck[f] = mix_quats(near_to(chest[f], head[f]), head[f], WITH_HEAD);
        read[f] = turn_vec(back(chest[f]), unit_vec(points[f]));
        all_read = plus(all_read, read[f]);
        all_halfway = plus(all_halfway, turn_vec(both(back(chest[f]), neck[f]), AS_BUILT));
    }
    struct quat held = shortest(all_read, all_halfway);
    for (int f = 0; f < count; f++) {
        struct vec to = turn_vec(both(chest[f], held), read[f]);
        neck[f] = unit_quat(both(shortest(turn_vec(neck[f], AS_BUILT), to), neck[f]));
    }
    free(read);
    return neck;
}
