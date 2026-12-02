// FUN_02035144 - readable. matched: src/arm9/FUN_02035144.c
/* Mark an indexed stage ground cache slot (0..10) inactive. */
#include <psz_stage_v2.h>

void StageGroundCtrl_ClearSlot(StageGroundCtrl *ctrl, s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < STAGE_GROUND_SLOT_COUNT)
        ctrl->slots[slot_idx].active = 0;
}
