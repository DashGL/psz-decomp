// FUN_02033840 - readable. matched: src/arm9/FUN_02033840.c
/* Set the specified bits in the global stage flag word and return the updated flags. */
#include <psz_stage_col.h>

u32 StageGlobal_SetFlags(u32 flag_mask)
{
    u32 updated = *g_StageGlobalFlagSet | flag_mask;
    *g_StageGlobalFlagSet = updated;
    return updated;
}
