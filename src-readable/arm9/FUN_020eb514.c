// FUN_020eb514 - readable. matched: src/arm9/FUN_020eb514.c
/* Static initializer thunk setting stage camera pair slots, VecFx32 offsets, and fx params. */
#include "psz_upper_v6.h"

void StaticInit_StageCameraVectors(void)
{
    u32 unit_fx;
    StaticPair64 zero_pair = g_StaticZeroPair64;
    g_StaticCamPairs[4] = zero_pair.lo;
    g_StaticCamPairs[5] = zero_pair.hi;
    g_StaticCamPairs[10] = zero_pair.lo;
    g_StaticCamPairs[11] = zero_pair.hi;
    g_StaticCamPairs[16] = zero_pair.lo;
    g_StaticCamPairs[17] = zero_pair.hi;
    g_StaticCamPairs[22] = zero_pair.lo;
    g_StaticCamPairs[23] = zero_pair.hi;
    vec3_set(&g_StaticCamVec0, -0x5400, 0xccd, 0);
    vec3_set(&g_StaticCamVec1, 0, 0xccd, 0x5400);
    vec3_set(&g_StaticCamVec2, 0x5400, 0xccd, 0x5400);
    vec3_set(&g_StaticCamVec3, 0, 0x2800, -0x5400);
    vec3_set(&g_StaticCamVec4, 0x3400, -0x1000, -0x18000);
    Upper6_StaticFxParam_Init(&g_StaticCamFxA, STATIC_FX_PARAM_0X10E000);
    Upper6_StaticFxParam_Init(&unit_fx, STATIC_FX_PARAM_4096);
    Upper6_FxDiv_StoreResult(&g_StaticCamFxB, &unit_fx, &g_StaticCamFxA);
    Upper6_StaticFxParam_Init(&g_StaticCamFxC, STATIC_FX_PARAM_0XF66);
}
