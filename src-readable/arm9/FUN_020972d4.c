// FUN_020972d4 - readable. matched: src/arm9/FUN_020972d4.c
/* Copy an indexed NPC slot record from NpcDataMgr into the caller's output record if in bounds. */
#include <psz_net_ext.h>

void NpcActionCtrl_FetchSlotRecord(NpcActionCtrl *ctrl, NpcSlotRecord *out_record, s32 record_idx)
{
    s32 record_count = NpcDataMgr_GetSlotCount(NpcDataMgr_GetInstance(), ctrl->category_id);

    if (record_idx >= 0 && record_idx < record_count) {
        NpcSlotRecord *records = NpcDataMgr_GetSlotTablePtr(NpcDataMgr_GetInstance(), ctrl->category_id);

        if (records) {
            out_record->head = records[record_idx].head;
            out_record->tail = records[record_idx].tail;
        }
    }
}
