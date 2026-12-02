// FUN_020b800c - readable. matched: src/arm9/FUN_020b800c.c
/* Preload all door FX entries for the category and trigger the chosen entry at pos. */
#include <psz_engine_v2.h>

void StageDoorFx_PlayCategory(s32 fx_type, s32 chosen_idx, s32 cat_idx, const DoorFxPos *pos, u16 angle)
{
    s32 *fx_ids = 0;
    s32 entry_count = 0;

    if (StageDoorFx_GetEntryList(&fx_ids, &entry_count, fx_type, cat_idx) && fx_ids) {
        s32 entry_idx;
        for (entry_idx = 0; entry_idx < entry_count; entry_idx++)
            StageFxMgr_PreloadEntry(StageFxMgr_GetInstance(), fx_ids[entry_idx]);
        if (chosen_idx < entry_count)
            StageFxMgr_TriggerAtPos(StageFxMgr_GetInstance(), pos->x, pos->z, fx_ids[chosen_idx], angle);
    }
}
