// FUN_020eb748 - readable. matched: src/arm9/FUN_020eb748.c
/* Static initializer thunk setting up stage index permutation and packed curve LUTs. */
#include "psz_upper_v6.h"

void StaticInit_StageCurvesAndPos(void)
{
    g_StaticStageCurvesA[8] = g_StaticStageCurvesA[3];
    g_StaticStageCurvesA[9] = g_StaticStageCurvesA[1];
    g_StaticStageCurvesA[10] = g_StaticStageCurvesA[4];
    g_StaticStageCurvesA[11] = g_StaticStageCurvesA[2];
    g_StaticStageCurvesA[12] = g_StaticStageCurvesA[0];
    Upper6_StagePosTuple_InitY(g_StaticStagePosY, STATIC_FX_PARAM_4096);
    g_StaticStageCurvesA[16] = 0x5d53491f;
    g_StaticStageCurvesA[17] = 0x6e6c6762;
    g_StaticStageCurvesA[18] = 0x76747270;
    g_StaticStageCurvesA[19] = 0x76767676;
    g_StaticStageCurvesA[20] = 0x76767676;
    g_StaticStageCurvesA[21] = 0x76767676;
    g_StaticStageCurvesA[22] = 0x76767676;
    g_StaticStageCurvesA[23] = 0x76767676;
    g_StaticStageCurvesA[27] = 0x46403122;
    g_StaticStageCurvesA[28] = 0x5856514b;
    g_StaticStageCurvesA[29] = 0x605e5c5a;
    g_StaticStageCurvesA[30] = 0x64636362;
    g_StaticStageCurvesA[31] = 0x66666565;
    g_StaticStageCurvesB[0] = 0x69686867;
    g_StaticStageCurvesB[1] = 0x6b6b6a6a;
    g_StaticStageCurvesB[2] = 0x6e6d6d6c;
}
