// FUN_02030acc - readable. matched: src/arm9/FUN_02030acc.c
/* Return a pointer to the indexed area flag metadata word when within [0, 47), else null. */
#include <psz_stage_col.h>

u32 *AreaFlagMeta_GetRecord(s32 meta_idx)
{
    if (meta_idx < 0 || meta_idx >= AREA_FLAG_META_COUNT)
        return 0;
    return &g_AreaFlagMetaTable[meta_idx];
}
