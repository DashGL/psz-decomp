// FUN_0203d4e8 - readable. matched: src/arm9/FUN_0203d4e8.c
/* Fetch an active actor panel slot's knockback entry 0 and convert its 2D XZ offset to a VecFx32. */
#include <psz_stage_v4.h>

s32 ActorPanel_GetKnockbackPos(void *panel, VecFx32 *out_pos, void *query_arg)
{
    ActorPanelSlotV4 *slot = ActorPanel_GetSlotV4(panel, query_arg);
    if (slot && slot->active_flag) {
        u32 entry_buf[17];
        if (BattleKnockback_HasEntryV4(slot, 0, entry_buf) == 1) {
            VecFx32 raw_vec;
            if (BattleKnockback_CopyEntryV4(slot, 0, &raw_vec)) {
                VecFx32 xz_pos;
                xz_pos.x = raw_vec.x;
                xz_pos.y = 0;
                xz_pos.z = raw_vec.y;
                *out_pos = xz_pos;
                return 1;
            }
        }
    }
    return 0;
}
