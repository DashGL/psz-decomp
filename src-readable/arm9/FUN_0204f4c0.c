// FUN_0204f4c0 - readable. matched: src/arm9/FUN_0204f4c0.c
/* Look up a Mag zone table entry by descriptor and category on the global stage info. */
#include <psz_stage_v3.h>

void *MagMgr_FindEntry(void *unused_mgr, void *descriptor, s32 category)
{
    return ZoneTable_FindByCoordAndKindV3(MagStage_GetInfoV3(), descriptor, category);
}
