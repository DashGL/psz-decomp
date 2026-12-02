// FUN_02034700 - readable. matched: src/arm9/FUN_02034700.c
/* Zero a stage banner slot's active index and both descriptor words, returning the slot pointer. */
#include <psz_stage_col.h>

StageBannerSlot *StageBannerSlot_Reset(StageBannerSlot *banner_slot)
{
    int slot_idx;

    banner_slot->active_index = 0;
    for (slot_idx = 0; slot_idx < 2; slot_idx++)
        banner_slot->slots[slot_idx] = 0;
    return banner_slot;
}
