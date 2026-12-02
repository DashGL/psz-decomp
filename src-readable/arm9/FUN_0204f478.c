// FUN_0204f478 - readable. matched: src/arm9/FUN_0204f478.c
/* Copy the active stage Mag entry payload into the output buffer when active. */
#include <psz_stage_v3.h>

s32 MagMgr_CopyActiveEntry(void *unused_mgr, void *out_entry)
{
    s32 copied = 0;
    if (MagMgr_IsStageActiveV3()) {
        MagStageEntryRecV3 *rec = ZoneTable_FindActiveV3(MagStage_GetInfoV3());
        if (rec) {
            BattleItemEntry_CopyV3(out_entry, rec->item_data);
            copied = 1;
        }
    }
    return copied;
}
