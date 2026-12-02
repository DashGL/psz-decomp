// FUN_02052630 - readable. matched: src/arm9/FUN_02052630.c
/* Find and return the non-null target pointer associated with a knockback entry ID, or null. */
#include <psz_gameplay_v2.h>

void *BattleKnockback_FindTargetById(BattleKnockbackMgr *kb_mgr, u32 target_id)
{
    s32 slot_idx;
    s32 total_entries = kb_mgr->entry_count;
    if (target_id < GP2_TO_U32(total_entries)) {
        for (slot_idx = 0; slot_idx < total_entries; slot_idx++) {
            if (target_id == kb_mgr->entry_ids[slot_idx]) {
                void *target_ptr = kb_mgr->targets[slot_idx];
                if (target_ptr)
                    return target_ptr;
            }
        }
    }
    return 0;
}
