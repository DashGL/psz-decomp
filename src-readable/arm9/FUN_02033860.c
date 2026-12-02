// FUN_02033860 - readable. matched: src/arm9/FUN_02033860.c
/* Acquire a ref-counted stage resource slot, binding the backing data on first acquire. */
#include <psz_stage_v2.h>

s32 StageRefSlot_Acquire(StageRefSlot *slot, void *resource, u16 res_id, u32 mode)
{
    if (resource) {
        u32 prev_refs = slot->ref_count;
        if (!prev_refs) {
            slot->resource_id = res_id;
            slot->mode = mode;
            slot->ref_count++;
            return StageRefSlot_BindData(slot, resource, mode);
        }
        slot->ref_count = prev_refs + 1;
        return 1;
    }
    return 0;
}
