// FUN_02040218 - readable. matched: src/arm9/FUN_02040218.c
/* Read a 32-bit lookup table entry by index from the stage sub-manager's table set. */
#include <psz_stage_ext.h>

u32 StageTable_GetLookupEntry(StageSubMgrExt *sub_mgr, s32 lookup_idx)
{
    return sub_mgr->tables->lookup_list[lookup_idx];
}
