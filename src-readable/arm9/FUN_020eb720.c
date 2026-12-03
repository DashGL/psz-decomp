// FUN_020eb720 - readable. matched: src/arm9/FUN_020eb720.c
/* Static initializer: initialize stage position tuple B with Y=16384. */
#include "psz_upper_v4.h"

u32 StaticInit_StagePosTupleB(void)
{
    return Upper4_StagePosTuple_InitY(g_StaticStagePosTupleB, STATIC_FX_VAL_16384);
}
