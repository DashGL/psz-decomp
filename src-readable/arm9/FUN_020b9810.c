// FUN_020b9810 - readable. matched: src/arm9/FUN_020b9810.c
/* Look up a stage mode parameter value for mode_sel in 5..7, returning 0 otherwise. */
#include <psz_engine_v2.h>

u32 StageParam_GetModeValue(s32 mode_sel)
{
    if (mode_sel >= STAGE_PARAM_SEL_MIN && mode_sel <= STAGE_PARAM_SEL_MAX)
        return g_StageParamTable[mode_sel - STAGE_PARAM_SEL_MIN];
    return 0;
}
