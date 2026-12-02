// FUN_0203382c - readable. matched: src/arm9/FUN_0203382c.c
/* Return 1 if bit 0 of the global stage flag word is set, else 0. */
#include <psz_stage_col.h>

int StageGlobal_IsBit0Set(void)
{
    return (g_StageGlobalFlagWord & STAGE_GLOBAL_BIT0_MASK) != 0;
}
