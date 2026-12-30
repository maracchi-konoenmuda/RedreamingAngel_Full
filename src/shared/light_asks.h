/* light_asks.h: what the graphics card is given to take the grain out of the light of the ray-traced stage.
 * In:     buffers that Direct3D and CUDA both work in, four floats for each pixel, row after row
 * Out:    nothing; card_asks.h has the questions
 * Test:   tests/5_play/test_hall_motion.c
 *
 * Read by C and by CUDA. */
#pragma once
#include <stdint.h>

/* What lies in each buffer. hall_trace.hlsl writes all but the last. */
enum light_buffer {
    LIGHT_CLEAR,          /* what shines by itself, or is drawn: it has no grain but at its edges */
    LIGHT_GRAINY,         /* what lamps, mirrors and haze bring, by chance. w: the mean of its brightness squared, sample by sample */
    LIGHT_COLORS,         /* of what is seen. w: 1 on a dancer */
    LIGHT_WAYS,           /* xyz: which way it faces, 0 on a dancer; w: how far away, m */
    LIGHT_CAME_FROM,      /* xy: the pixel in which it was seen in the picture before, counted from 0; z: how far away it was then; w: how far it is now, below 0 if it moves by itself */
    LIGHT_CLEANED,        /* the picture without grain */
    LIGHT_BUFFERS
};

enum light_film {         /* what the pictures before give to this one */
    LIGHT_BEGINS,         /* nothing: there are none, or they showed something else */
    LIGHT_GOES_ON,        /* what they saw of the same things, wherever these were */
    LIGHT_RESTS           /* it is the same picture as before, with more samples in it */
};

/* The card waits until Direct3D's fence has come to `after`, and brings it to `then` when it is done: the processor waits for neither. samples: in each pixel of this picture; followed: so many of them brought grainy light. */
struct light_asked { enum light_film film; int samples, followed; uint64_t after, then; };
