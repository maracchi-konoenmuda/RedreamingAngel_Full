/* library.cu: the library that asks the graphics card: whether there is one, what went wrong, and the table of all that can be asked.
 * In:     the number that the program goes by (card_asks.h)
 * Out:    the table, or nothing if the program goes by another number
 * Test:   tests/shared/test_in_body.c */
#include "block.h"
#include "chest.h"
#include "drawing.h"
#include "hair.h"
#include "in_body.h"
#include "kept_room.h"
#include "level.h"
#include "light.h"
#include "painting.h"
#include "weighing.h"
#include <stdio.h>

static cudaError_t first_error = cudaSuccess;

bool failed(cudaError_t error)
{
    if (error == cudaSuccess) return false;
    if (first_error == cudaSuccess) first_error = error;
    return true;
}

static const char *went_wrong(void)
{
    static char words[300];
    if (first_error == cudaErrorInsufficientDriver) return "the driver of the graphics card is too old, or there is none of NVIDIA's";
    if (first_error == cudaErrorNoDevice) return "there is no graphics card of NVIDIA's";
    snprintf(words, sizeof words, "the graphics card did not do it: %s", cudaGetErrorString(first_error));
    return words;
}

/* Without a driver or a card that is said by an error, and nothing else happens. */
static const char *begin(void)
{
    int cards = 0;
    if (failed(cudaGetDeviceCount(&cards))) return went_wrong();
    if (cards == 0) failed(cudaErrorNoDevice);
    else failed(cudaSetDevice(0));
    return first_error == cudaSuccess ? NULL : went_wrong();
}

static const struct card_asks ASKS = { begin, went_wrong, body_begin, body_room, body_ask, body_end, hair_begin, hair_lay_room, hair_lay, hair_room, hair_push, hair_end,
                                       weighed_begin, weighed_do, weighed_scalars, weighed_numbers, weighed_end, PAINTS,
                                       chest_solve, figure_begin, figures_draw, figure_end,
                                       level_begin, level_fit, level_agree, level_apart, level_end,
                                       block_begin, block_work, block_end,
                                       light_begin, light_room, light_clean, light_end };

extern "C" __declspec(dllexport) const struct card_asks *card_asks(int asks_as) { return asks_as == CARD_ASKS_AS ? &ASKS : NULL; }
