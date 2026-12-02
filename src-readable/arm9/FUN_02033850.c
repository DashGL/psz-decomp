// FUN_02033850 - readable. matched: src/arm9/FUN_02033850.c
/* Clear the specified bits in the global stage flag word and return the updated flags. */
#include <psz_stage_col.h>

u32 StageGlobal_ClearFlags(u32 flag_mask)
{
    u32 updated = *g_StageGlobalFlagClear & ~flag_mask;
    *g_StageGlobalFlagClear = updated;
    return updated;
}
