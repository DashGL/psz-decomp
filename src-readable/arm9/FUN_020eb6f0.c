// FUN_020eb6f0 - readable. matched: src/arm9/FUN_020eb6f0.c
/* Static initializer: initialize three static stage position tuples with default Y offsets. */
#include "psz_upper_v4.h"

u32 StaticInit_StagePosTriplet(void)
{
    Upper4_StagePosTuple_InitY(g_StaticStagePosTripletA, STATIC_FX_VAL_2048);
    Upper4_StagePosTuple_InitY(g_StaticStagePosTripletB, STATIC_FX_VAL_12288);
    return Upper4_StagePosTuple_InitY(g_StaticStagePosTripletC, STATIC_FX_VAL_16384);
}
