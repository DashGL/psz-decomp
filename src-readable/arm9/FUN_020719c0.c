// FUN_020719c0 - readable. matched: src/arm9/FUN_020719c0.c
/* Reset all 20 damage popup slots owned by the manager. */
#include <psz_action_ui.h>

void DamagePopupMgr_ResetAllSlots(DamagePopupMgr *mgr)
{
    int slot_idx;

    for (slot_idx = 0; slot_idx < DAMAGE_POPUP_SLOT_COUNT; slot_idx++)
        DamagePopupSlot_Reset(&mgr->slots[slot_idx]);
}
