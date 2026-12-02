// FUN_020a15a4 - readable. matched: src/arm9/FUN_020a15a4.c
/* Attempt to unlock the bounded title slot and set its bit in the unlocked mask. */
#include <psz_ui_v2.h>

void TitleLedger_TryUnlockSlot(TitleLedger *ledger, s32 progress_val, u32 title_id, s32 slot_idx)
{
    if (slot_idx >= 0 && slot_idx < TITLE_LEDGER_SLOT_COUNT &&
        TitleSlot_TryUnlock(&ledger->slots[slot_idx], progress_val, title_id))
        ledger->unlocked_mask |= 1u << slot_idx;
}
