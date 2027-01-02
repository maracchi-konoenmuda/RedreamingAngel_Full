/* unit.hlsli: a way made 1 long, for every shader that needs one.
 * In:     nothing
 * Out:    unit
 * Test:   tests/5_play/test_look.c */
#ifndef UNIT_HLSLI
#define UNIT_HLSLI

/* As v, 1 long; but a bone without any size leaves nothing of it. */
float3 unit(float3 v) { return v / max(length(v), 1e-9); }
#endif
