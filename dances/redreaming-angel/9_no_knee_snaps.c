/* 9_no_knee_snaps.c: a stretch of the dance in code: wishes, carried out from top to bottom, each on what those above it made.
 * In:     the dancers, moves and shapes of hands by name, names.h, and the words of src/shared/dance_words.h
 * Out:    these wishes, for all programs that read the dance, in the place where the_dance.c has wishes(no_knee_snaps)
 * Test:   tests/shared/test_whole_dance.c */
#include "names.h"

WISHES(no_knee_snaps)
{
    /* No knee starts or stops bending within a frame: in the hops and running steps they did by up to 16 degrees, the animators' in Drop 1 by less than 4. It comes after all that lifts the hips in Build 1, so that none of it undoes this. */
         place     (ELDREDA,   HIPS, frames(2610, 2632), to(UP, 0.015), ease(10, 10));
         place     (ELDREDA,   HIPS, frames(2632, 2656), to(UP, 0.025), ease(10, 10));
         place     (ELDREDA,   HIPS, frames(2670, 2714), to(UP, 0.02), ease(14, 14));
         place     (ELDREDA,   HIPS, frames(2720, 2750), to(UP, 0.01), ease(10, 10));
    done(place     (ELDREDA,   HIPS, frames(2870, 2924), to(UP, 0.02), ease(14, 14)));
         place     (LINDVERNE, HIPS, frames(2604, 2630), to(UP, 0.018), ease(10, 10));
         place     (LINDVERNE, HIPS, frames(2656, 2712), to(UP, 0.01), ease(12, 12));
         place     (LINDVERNE, HIPS, frames(2720, 2750), to(UP, 0.01), ease(10, 10));
    done(place     (LINDVERNE, HIPS, frames(2874, 2922), to(UP, 0.014), ease(12, 12)));
         place     (DRACAENE,  HIPS, frames(2618, 2644), to(UP, 0.025), ease(10, 10));
         place     (DRACAENE,  HIPS, frames(2682, 2718), to(UP, 0.02), ease(12, 12));
         place     (DRACAENE,  HIPS, frames(2718, 2752), to(UP, 0.012), ease(9, 8));
         place     (LINDVERNE, HIPS, frames(2742, 2768), to(UP, 0.018), ease(10, 10));
    done(place     (DRACAENE,  HIPS, frames(2872, 2922), to(UP, 0.02), ease(14, 14)));
    done(soft_knees(ALL,       LEGS, frames(2592, 5175), 4.5, ease(10, 10)));
}
