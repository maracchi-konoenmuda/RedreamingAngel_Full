/* face.h: which way a face looks, and how far its eyes are aside in it.
 * In:     how head and eyes have turned since she was built
 * Out:    the way to her own left through her head, and an angle
 * Test:   tests/6_check/test_bearing.c */
#pragma once
#include "bone_name.h"
#include "exact.h"
#include <stdbool.h>

struct face { struct vec left; double eyes_aside; };    /* left: on the stage; eyes_aside: degrees in the head, to her own left */
/* built_left: which way her own left was as she was built. */
struct face face_of(struct vec built_left, struct quat head, const struct quat *eyes);    /* eyes: of both sides, or NULL if she has none that turn */
