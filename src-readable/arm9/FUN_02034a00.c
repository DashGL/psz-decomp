// FUN_02034a00 - readable. matched: src/arm9/FUN_02034a00.c
/* Search a stage object's land command list for the first entry whose predicate returns true. */
#include <psz_stage_v4.h>

StageObjCmdEntryV4 *StageObj_FindFirstActiveCmd(void *stage_obj)
{
    StageObjCmdSeqV4 *seq = StageObjBase_GetLandEntryV4(stage_obj);
    StageObjCmdEntryV4 *entry = seq->entries;
    u32 total = seq->count;
    u32 idx;
    for (idx = 0; idx < total; idx++, entry++) {
        u32 kind = entry->cmd_type;
        if (kind < STAGE_OBJ_SLOT_PRED_MAX) {
            StageV4SlotPredFn pred = g_StageObjPredTableV4[kind];
            if (pred && pred(stage_obj, entry->arg))
                return entry;
        }
    }
    return 0;
}
