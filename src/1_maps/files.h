/* files.h: what this step and its launcher hand to each other: make.c writes the list, maps.py reads it and writes the maps.
 * In:     nothing
 * Out:    how the list is laid out, and what the maps are called
 * Test:   tests/1_maps/test_make_maps.c
 *
 * What is to be made, "SUN MAPS": file_wanted; so many file_cut, in the order in which they are to be made.
 * Little-endian, without gaps, and behind file_head of form.h.
 * The maps: <into>\depth\<frame, five digits>.png and <into>\facing\<frame, five digits>.png, as large as the video, black outside the cut. src/shared/maps_file.h says how they hold their values. */
#pragma once
#include <stdint.h>

enum map_kind { DEPTH, FACING, MAP_KINDS };
struct file_wanted { int32_t kind, count; };                 /* kind: enum map_kind */
struct file_cut { int32_t frame, left, top, wide, high; };   /* frame of the video, counted from 0; pixels, wide and high in multiples of 16, as the model wants them */

static const wchar_t *const FOLDER_OF[MAP_KINDS] = { L"depth", L"facing" };
enum { CARD_FULL = 3 };                                      /* what maps.py ends with if all programs together held too much of the graphics card's memory */
