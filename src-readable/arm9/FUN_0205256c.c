// FUN_0205256c - readable. matched: src/arm9/FUN_0205256c.c
/* Find a battle knockback entry matching the given ID and copy its 12-byte vector into out_vec. */
#include <psz_gameplay_v2.h>

int BattleKnockback_CopyEntryById(BattleKnockbackMgr *kb_mgr, u32 target_id, KnockbackVec3 *out_vec)
{
    if (target_id < kb_mgr->entry_count) {
        s32 slot_idx;
        for (slot_idx = 0; slot_idx < KNOCKBACK_ENTRY_COUNT; slot_idx++) {
            if (target_id == kb_mgr->entry_ids[slot_idx]) {
                BattleKnockback_CopyVec3(out_vec, &kb_mgr->entries[slot_idx]);
                return 1;
            }
        }
    }
    return 0;
}
