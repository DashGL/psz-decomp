// FUN_0209ed6c - readable. matched: src/arm9/FUN_0209ed6c.c
/* Remove matching type entries from the pending array (compacting) and active array. */
#include <psz_world_fx.h>

void WorldFxSlotMgr_RemoveType(WorldFxSlotMgr *slot_mgr, s16 target_type)
{
    if (target_type >= 0 && target_type < WORLDFX_SLOT_TYPE_COUNT) {
        s32 removed_cnt = 0;
        s32 slot_idx;

        for (slot_idx = 0; slot_idx < WORLDFX_SLOT_ARRAY_LEN; slot_idx++) {
            if (target_type == slot_mgr->pending[slot_idx].type_id) {
                WorldFxSlot_Clear(&slot_mgr->pending[slot_idx]);
                removed_cnt++;
            } else if (removed_cnt > 0) {
                WorldFxSlot_Copy(&slot_mgr->pending[slot_idx - removed_cnt],
                                 &slot_mgr->pending[slot_idx]);
                WorldFxSlot_Clear(&slot_mgr->pending[slot_idx]);
            }
        }
        for (slot_idx = 0; slot_idx < WORLDFX_SLOT_ARRAY_LEN; slot_idx++) {
            if (target_type == slot_mgr->active[slot_idx].desc.type_id) {
                WorldFxSlot_Clear(&slot_mgr->active[slot_idx].desc);
                slot_mgr->active[slot_idx].value = 0;
            }
        }
    }
}
