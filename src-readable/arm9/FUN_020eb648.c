// FUN_020eb648 - readable. matched: src/arm9/FUN_020eb648.c
/* Static initializer: initialize stage position tuple A with Y=8192. */
#include "psz_upper_v4.h"

u32 StaticInit_StagePosTupleA(void)
{
    return Upper4_StagePosTuple_InitY(g_StaticStagePosTupleA, STATIC_FX_VAL_8192);
}
