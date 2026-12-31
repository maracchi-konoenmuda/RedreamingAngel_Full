/* 9_no_knee_snaps.c: a stretch of the dance in code: wishes, carried out from top to bottom, each on what those above it made.
 * In:     the dancers, moves and shapes of hands by name, redreaming-angel.h, and the words of src/shared/dance_words.h
 * Out:    these wishes, for all programs that read the dance's text, in the place where a line "code" of it names this file
 * Test:   tests/shared/test_dance_code.c */
#include "redreaming-angel.h"

THE_DANCE
{
    /* No knee starts or stops bending within a frame: in the hops and running steps they did by up to 16 degrees, the animators' in Drop 1 by less than 4. It comes last, so that no lift of the hips undoes it. */
    place(ELDREDA, HIPS, frames(2610, 2632), to(UP, 0.015), ease(10, 10));
    place(ELDREDA, HIPS, frames(2632, 2656), to(UP, 0.025), ease(10, 10));
    place(ELDREDA, HIPS, frames(2670, 2714), to(UP, 0.02), ease(14, 14));
    place(ELDREDA, HIPS, frames(2720, 2750), to(UP, 0.01), ease(10, 10));
    /* done: change     2870-2924  Eldreda    hips       place up 0.020 comes 14 goes 14 */
    place(LINDVERNE, HIPS, frames(2604, 2630), to(UP, 0.018), ease(10, 10));
    place(LINDVERNE, HIPS, frames(2656, 2712), to(UP, 0.01), ease(12, 12));
    place(LINDVERNE, HIPS, frames(2720, 2750), to(UP, 0.01), ease(10, 10));
    /* done: change     2874-2922  Lindverne  hips       place up 0.014 comes 12 goes 12 */
    place(DRACAENE, HIPS, frames(2618, 2644), to(UP, 0.025), ease(10, 10));
    place(DRACAENE, HIPS, frames(2682, 2718), to(UP, 0.02), ease(12, 12));
    place(DRACAENE, HIPS, frames(2718, 2752), to(UP, 0.012), ease(9, 8));
    place(LINDVERNE, HIPS, frames(2742, 2768), to(UP, 0.018), ease(10, 10));
    /* done: change     2872-2922  Dracaene   hips       place up 0.020 comes 14 goes 14 */
    /* done: change     2592-5175  all        legs       soft-knees 4.5 comes 10 goes 10 */
}
