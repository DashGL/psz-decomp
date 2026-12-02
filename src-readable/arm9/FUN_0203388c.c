// FUN_0203388c - readable. matched: src/arm9/FUN_0203388c.c
/* Release one reference on a stage resource slot, unloading backing data at zero. */
#include <psz_stage_v2.h>

s32 StageRefSlot_Release(StageRefSlot *slot)
{
    if (slot->backing) {
        slot->ref_count--;
        if (!slot->ref_count)
            StageRefSlot_ReleaseData(slot);
    }
    return 0;
}
