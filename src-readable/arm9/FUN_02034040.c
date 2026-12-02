// FUN_02034040 - readable. matched: src/arm9/FUN_02034040.c
/* Update pending and active stage area slots, tick dynamic slots, and reload area VRAM buffers. */
#include <psz_stage_v5.h>

void StageAreaCtrl_UpdateSlotsV5(StageAreaCtrlV5 *ctrl)
{
    s32 target_idx = ctrl->pending_buf_idx;

    if (target_idx < 1) {
        s32 slot_idx;
        ctrl->active_buf_idx = target_idx;
        if (ctrl->slots) {
            for (slot_idx = 0; slot_idx < ctrl->slot_count; slot_idx++) {
                StageAreaSlotV5 *slot = &ctrl->slots[slot_idx];
                if (slot) {
                    if (slot->pending) {
                        slot->pending = 0;
                        StageAreaCtrl_DispatchPendingV5(ctrl, STAGE_V5_U16(slot_idx), slot->slot_arg);
                    } else if (STAGE_V5_AREA_SLOT_ACTIVE(slot)) {
                        StageAreaSlot_CleanupV5(slot);
                        StageAreaCtrl_ClearSlotV5(ctrl, STAGE_V5_U16(slot_idx));
                    }
                }
            }
        }
        if (ctrl->dyn_slots) {
            for (slot_idx = 0; slot_idx < ctrl->dyn_count; slot_idx++) {
                StageAreaDynSlotV5 *dyn_slot = &ctrl->dyn_slots[slot_idx];
                if (dyn_slot)
                    StageAreaDynSlot_UpdateV5(dyn_slot);
            }
        }
        StageAreaCtrl_FreeBuffersV5(ctrl);
        StageAreaCtrl_LoadAreaBuffersV5(ctrl);
    } else
        ctrl->pending_buf_idx = ctrl->active_buf_idx;
}
