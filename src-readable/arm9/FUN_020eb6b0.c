// FUN_020eb6b0 - readable. matched: src/arm9/FUN_020eb6b0.c
/* Static initializer: initialize three static default fixed-point 3D vectors. */
#include "psz_upper_v4.h"

void StaticInit_DefaultVec3Triplet(void)
{
    vec3_set(&g_StaticVec3A, STATIC_FX_VAL_4096, 0, STATIC_FX_VAL_NEG_4096);
    vec3_set(&g_StaticVec3B, STATIC_FX_VAL_NEG_4096, 0, STATIC_FX_VAL_NEG_4096);
    vec3_set(&g_StaticVec3C, STATIC_FX_VAL_8192, 0, STATIC_FX_VAL_NEG_8192);
}
