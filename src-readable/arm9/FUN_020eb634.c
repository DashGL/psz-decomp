// FUN_020eb634 - readable. matched: src/arm9/FUN_020eb634.c
/* Static initializer thunk setting the global stage position tuple Y component to 1229. */
#include "psz_upper_v1.h"

u32 StaticInit_StagePosTuple(void)
{
    return StagePosTuple_InitY(g_StaticStagePosTuple, STAGE_POS_DEFAULT_Y_FX32);
}
